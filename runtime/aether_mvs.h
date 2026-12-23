// runtime/aether_mvs.h  (v0.3.0.1)
// Aether Host/Device Memory Runtime (Kerno MVS + Perceus FBIP + Static/Dynamic Arena + Native Jagged Tensors)
// Abhaengigkeitsfreier C11-Header.
#ifndef AETHER_MVS_H
#define AETHER_MVS_H

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AETHER_ALIGN 64u

// ============================================================================
// 1. Statische / Dynamische 64-Byte-Arena mit Checkpoint-Watermark
// ============================================================================
typedef struct {
    uint8_t *base;
    size_t   cap;
    size_t   used;
    size_t   peak;
} AetherArena;

static inline size_t aether_align_up(size_t n, size_t align) {
    return (n + align - 1u) & ~(align - 1u);
}

static inline AetherArena aether_arena_create(size_t bytes) {
    AetherArena a = {0};
    size_t padded = aether_align_up(bytes < 4096u ? 4096u : bytes, AETHER_ALIGN);
    if (posix_memalign((void **)&a.base, AETHER_ALIGN, padded) != 0 || !a.base) {
        fprintf(stderr, "fatal: Arena-Allokation (%zu Bytes) fehlgeschlagen\n", padded);
        exit(1);
    }
    memset(a.base, 0, padded);
    a.cap = padded;
    return a;
}

static inline void *aether_arena_alloc(AetherArena *a, size_t bytes) {
    size_t off = aether_align_up(a->used, AETHER_ALIGN);
    if (off + bytes > a->cap) {
        fprintf(stderr, "fatal: Arena-Ueberlauf (benoetigt %zu, frei %zu, cap %zu)\n",
                bytes, a->cap - off, a->cap);
        exit(1);
    }
    void *ptr = a->base + off;
    a->used = off + bytes;
    if (a->used > a->peak) a->peak = a->used;
    return ptr;
}

static inline size_t aether_arena_mark(const AetherArena *a) { return a->used; }

static inline void aether_arena_reset(AetherArena *a, size_t mark) {
    if (mark <= a->used) a->used = mark;
}

static inline void aether_arena_destroy(AetherArena *a) {
    free(a->base);
    a->base = NULL;
    a->cap = a->used = a->peak = 0;
}

// ============================================================================
// 2. Perceus-Referenzzaehlung mit FBIP (Functional But In-Place) + Telemetrie
// ============================================================================
typedef struct {
    uint64_t total_allocs;
    uint64_t total_frees;
    uint64_t total_reuse_hits;
    int64_t  live_blocks;
} AetherRcStats;

static AetherRcStats AETHER_RC_STATS = {0, 0, 0, 0};

typedef struct {
    uint32_t refcount;
    uint32_t flags;
    size_t   byte_cap;
    uint64_t reuse_hits;
} AetherRcHeader;

static inline AetherRcHeader *aether_rc_hdr(void *payload) {
    return ((AetherRcHeader *)payload) - 1;
}

static inline void *aether_rc_alloc(size_t bytes) {
    size_t hdr_pad = aether_align_up(sizeof(AetherRcHeader), 16u);
    size_t total = hdr_pad + bytes;
    uint8_t *raw = NULL;
    if (posix_memalign((void **)&raw, 16u, total) != 0 || !raw) {
        fprintf(stderr, "fatal: Perceus RC-Allokation (%zu Bytes) fehlgeschlagen\n", bytes);
        exit(1);
    }
    void *payload = raw + hdr_pad;
    AetherRcHeader *h = aether_rc_hdr(payload);
    h->refcount = 1u;
    h->flags = 0u;
    h->byte_cap = bytes;
    h->reuse_hits = 0u;
    memset(payload, 0, bytes);
    AETHER_RC_STATS.total_allocs++;
    AETHER_RC_STATS.live_blocks++;
    return payload;
}

static inline void *aether_rc_dup(void *payload) {
    if (!payload) return NULL;
    aether_rc_hdr(payload)->refcount++;
    return payload;
}

static inline bool aether_rc_is_unique(void *payload) {
    return payload && aether_rc_hdr(payload)->refcount == 1u;
}

static inline void aether_rc_drop(void *payload) {
    if (!payload) return;
    AetherRcHeader *h = aether_rc_hdr(payload);
    if (h->refcount == 0u) {
        fprintf(stderr, "fatal: Double-drop in Perceus RC erkannt\n");
        exit(1);
    }
    if (--h->refcount == 0u) {
        size_t hdr_pad = aether_align_up(sizeof(AetherRcHeader), 16u);
        free((uint8_t *)payload - hdr_pad);
        AETHER_RC_STATS.total_frees++;
        AETHER_RC_STATS.live_blocks--;
    }
}

static inline void *aether_rc_reuse_or_alloc(void *existing, size_t needed_bytes, bool *did_reuse) {
    if (existing) {
        AetherRcHeader *h = aether_rc_hdr(existing);
        if (h->refcount == 1u && h->byte_cap >= needed_bytes) {
            h->reuse_hits++;
            AETHER_RC_STATS.total_reuse_hits++;
            if (did_reuse) *did_reuse = true;
            return existing;
        }
        aether_rc_drop(existing);
    }
    if (did_reuse) *did_reuse = false;
    return aether_rc_alloc(needed_bytes);
}

// Jagged Tensors und weitere Funktionen folgen im vollständigen Header.
// Siehe Drive-Archiv aether_v03_0_1_complete.zip für die komplette Datei.

#endif // AETHER_MVS_H

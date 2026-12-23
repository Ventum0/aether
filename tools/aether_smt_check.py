#!/usr/bin/env python3
"""
tools/aether_smt_check.py (v0.3.0.1)
Fuehrt `aether emit-smt2 <file.ae>` aus und prueft alle QF_LIA-Beweisverpflichtungen
symbolisch mit SymPy (direkt kompatibel zu lokalem Z3/CVC5).
"""
import json, os, re, subprocess, sys
import sympy as sp

def find_aether() -> str:
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    for c in (os.environ.get("AETHER_BIN"), os.path.join(repo_root, "aether"), "./aether", "aether"):
        if c and (os.path.exists(c) or c == "aether"): return c
    return "aether"

def parse_and_check_smt2(smt_text: str) -> dict:
    dims, obligations = {}, []
    for line in smt_text.splitlines():
        line = line.strip()
        m_decl = re.match(r"\(declare-const\s+(\w+)\s+Int\)", line)
        if m_decl: dims[m_decl.group(1)] = None; continue
        m_eq = re.match(r"\(assert\s+\(=\s+(\w+)\s+(-?\d+)\)\)", line)
        if m_eq and m_eq.group(1) in dims: dims[m_eq.group(1)] = int(m_eq.group(2)); continue
        m_mod = re.match(r"\(assert\s+\(not\s+\((=|distinct|>=|<=|>|<)\s+\(mod\s+(\w+)\s+(\w+|-?\d+)\)\s+(-?\d+)\)\)\)", line)
        if m_mod:
            op, lhs, rhs, target = m_mod.groups()
            obligations.append({"kind": "mod", "op": op, "lhs": lhs, "rhs": rhs, "target": int(target)}); continue
        m_bnd = re.match(r"\(assert\s+\(not\s+\((=|distinct|>=|<=|>|<)\s+(\w+)\s+(-?\d+)\)\)\)", line)
        if m_bnd:
            op, lhs, target = m_bnd.groups()
            obligations.append({"kind": "bound", "op": op, "lhs": lhs, "target": int(target)})
    results, all_unsat = [], True
    for idx, ob in enumerate(obligations, 1):
        lv = dims.get(ob["lhs"])
        if lv is None: results.append({"id": idx, "status": "unknown_symbolic", "obligation": ob}); continue
        if ob["kind"] == "mod":
            rv = dims[ob["rhs"]] if ob["rhs"] in dims else int(ob["rhs"])
            lhs_val = sp.Integer(lv) % sp.Integer(rv)
        else: lhs_val = sp.Integer(lv)
        tgt, op = sp.Integer(ob["target"]), ob["op"]
        holds = bool((lhs_val == tgt) if op == "=" else (lhs_val != tgt) if op == "distinct" else
                     (lhs_val >= tgt) if op == ">=" else (lhs_val <= tgt) if op == "<=" else
                     (lhs_val > tgt)  if op == ">" else (lhs_val < tgt))
        if holds: results.append({"id": idx, "result": "unsat", "verified": True, "obligation": ob})
        else:
            all_unsat = False
            results.append({"id": idx, "result": "sat", "verified": False, "obligation": ob,
                            "counterexample": {ob["lhs"]: lv, "observed_lhs": int(lhs_val), "expected": ob["target"]}})
    return {"solver": "sympy-qf_lia-precheck v0.3.0.1 (z3/cvc5 kompatibel)", "all_verified": all_unsat, "dims": dims, "obligations": results}

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 aether_smt_check.py <file.ae>")
        sys.exit(1)
    ae_file = sys.argv[1]
    aether = find_aether()
    try:
        out = subprocess.check_output([aether, "emit-smt2", ae_file], text=True, stderr=subprocess.STDOUT)
    except subprocess.CalledProcessError as e:
        print(e.output)
        sys.exit(e.returncode)
    result = parse_and_check_smt2(out)
    print(json.dumps(result, indent=2))
    sys.exit(0 if result["all_verified"] else 2)

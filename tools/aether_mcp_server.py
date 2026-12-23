#!/usr/bin/env python3
"""
tools/aether_mcp_server.py (v0.3.0.1)
MCP JSON-RPC-2.0 Server für Aether mit 8 Tools.
"""
import json, os, subprocess, sys

def find_binary(name: str) -> str:
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    for c in (os.environ.get(f"AETHER_{name.upper()}"), os.path.join(repo_root, name), f"./{name}", name):
        if c and os.path.exists(c):
            return c
    return name

def run_tool(tool: str, args: list) -> dict:
    bin_map = {
        "aether_check": "aether",
        "aether_ast": "aether",
        "aether_emit_mlir": "aether",
        "aether_lower": "aether",
        "aether_tilesight": "aether",
        "aether_profile": "aether-run",
        "aether_language_ref": "aether",
        "aether_smt_check": "aether",
    }
    binary = find_binary(bin_map.get(tool, "aether"))
    cmd = [binary] + args
    try:
        out = subprocess.check_output(cmd, text=True, stderr=subprocess.STDOUT, timeout=30)
        return {"ok": True, "output": out}
    except subprocess.CalledProcessError as e:
        return {"ok": False, "error": e.output, "code": e.returncode}
    except Exception as e:
        return {"ok": False, "error": str(e)}

def handle_request(req: dict) -> dict:
    method = req.get("method")
    params = req.get("params", {})
    rid = req.get("id")
    if method == "tools/list":
        return {"jsonrpc": "2.0", "id": rid, "result": {
            "tools": [
                {"name": "aether_check", "description": "Semantische Prüfung"},
                {"name": "aether_ast", "description": "AST ausgeben"},
                {"name": "aether_emit_mlir", "description": "MLIR emittieren"},
                {"name": "aether_lower", "description": "Lowering"},
                {"name": "aether_tilesight", "description": "TileSight-Metriken"},
                {"name": "aether_profile", "description": "Profiling"},
                {"name": "aether_language_ref", "description": "Sprachreferenz"},
                {"name": "aether_smt_check", "description": "SMT-Vorabcheck"},
            ]
        }}
    if method == "tools/call":
        tool = params.get("name")
        arguments = params.get("arguments", [])
        result = run_tool(tool, arguments)
        return {"jsonrpc": "2.0", "id": rid, "result": result}
    return {"jsonrpc": "2.0", "id": rid, "error": {"code": -32601, "message": "Method not found"}}

def main():
    print("Aether MCP Server v0.3.0.1 (stdio)", file=sys.stderr)
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            req = json.loads(line)
            resp = handle_request(req)
            print(json.dumps(resp), flush=True)
        except Exception as e:
            print(json.dumps({"jsonrpc": "2.0", "error": {"code": -32700, "message": str(e)}}), flush=True)

if __name__ == "__main__":
    main()

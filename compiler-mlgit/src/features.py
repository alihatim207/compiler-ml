from pathlib import Path
import re, json
import lizard
import pandas as pd

LOOP_RE = re.compile(r"\b(for|while)\b")
IF_RE = re.compile(r"\bif\b")
SWITCH_RE = re.compile(r"\bswitch\b")
INCLUDE_RE = re.compile(r"^\s*#\s*include", re.MULTILINE)
TEMPLATE_RE = re.compile(r"\btemplate\s*<")

def file_features(p: Path) -> dict:
    text = p.read_text(encoding="utf-8", errors="ignore")
    liz = lizard.analyze_file(str(p))
    total_ccn = sum(fn.cyclomatic_complexity for fn in liz.function_list)
    avg_ccn = total_ccn / max(1, len(liz.function_list))
    return {
        "file": p.name,
        "nloc": liz.nloc,
        "n_functions": len(liz.function_list),
        "avg_ccn": avg_ccn,
        "loops": len(LOOP_RE.findall(text)),
        "ifs": len(IF_RE.findall(text)),
        "switches": len(SWITCH_RE.findall(text)),
        "includes": len(INCLUDE_RE.findall(text)),
        "templates": len(TEMPLATE_RE.findall(text)),
        "bytes": p.stat().st_size,
    }

def build_features(program_dir: Path) -> pd.DataFrame:
    rows = []
    for p in program_dir.glob("*.c*"):
        rows.append(file_features(p))
    return pd.DataFrame(rows)

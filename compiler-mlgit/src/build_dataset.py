from pathlib import Path
import json
import pandas as pd
from features import build_features

root = Path(__file__).resolve().parents[1]
prog_dir = root / "data/programs"
timings_path = root / "data/timings.json"
out_path = root / "data/dataset.csv"

def _med(run_rec, flag):
    x = run_rec.get("runtimes", {}).get(flag)
    return None if x is None else x.get("median")

def main():
    if not timings_path.exists() or timings_path.stat().st_size == 0:
        raise FileNotFoundError("timings.json missing or empty. Run collect.py first.")

    feats = build_features(prog_dir)

    with open(timings_path) as f:
        timings = json.load(f)

    rows = []
    for r in timings:
        best = r.get("best_opt")
        if best is None:
            # nothing ran for this program; skip it
            continue
        rows.append({
            "file": r["file"],
            "best_opt": best,
            "O0_med": _med(r, "O0"),
            "O1_med": _med(r, "O1"),
            "O2_med": _med(r, "O2"),
            "O3_med": _med(r, "O3"),
        })

    labels = pd.DataFrame(rows)
    if labels.empty:
        raise RuntimeError("No valid timing rows. Check data/timings.json errors.")

    df = feats.merge(labels, on="file", how="inner")
    if df.empty:
        raise RuntimeError("Merge produced 0 rows; filenames may not match.")
    df.to_csv(out_path, index=False)
    print(f"Saved {len(df)} rows → {out_path}")

if __name__ == "__main__":
    main()

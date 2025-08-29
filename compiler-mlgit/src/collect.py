import subprocess, time, statistics, shutil, json, sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
CXX = shutil.which("clang++") or shutil.which("g++")
if not CXX:
    raise SystemExit("No C++ compiler found (clang++/g++). Install Xcode Command Line Tools.")

FLAGS = {"O0":"-O0", "O1":"-O1", "O2":"-O2", "O3":"-O3"}
REPS = 3
SIZE = 20000       # <- smaller so -O0 won't stall
TIMEOUT = 10

def compile_one(src: Path, flag: str, outbin: Path):
    cmd = [CXX, str(src), "-std=c++17", flag, "-o", str(outbin)]
    return subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE)

def run_bin(binpath: Path, size: int):
    t0 = time.perf_counter()
    cp = subprocess.run([str(binpath), str(size)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=TIMEOUT)
    return time.perf_counter() - t0, cp

def compile_and_run(src: Path, outdir: Path):
    outdir.mkdir(parents=True, exist_ok=True)
    runtimes, errors = {}, {}
    for k, flag in FLAGS.items():
        binp = outdir / f"{src.stem}_{k}"
        cpr = compile_one(src, flag, binp)
        if cpr.returncode != 0:
            errors[k] = ("compile failed", cpr.stderr.decode("utf-8", "ignore")[:200])
            continue
        times = []
        for _ in range(REPS):
            try:
                dt, cp = run_bin(binp, SIZE)
                if cp.returncode != 0:
                    errors[k] = (f"run failed (exit {cp.returncode})", "")
                    times = []
                    break
                times.append(dt)
            except subprocess.TimeoutExpired:
                errors[k] = ("timeout", "")
                times = []
                break
        if times:
            runtimes[k] = {
                "median": statistics.median(times),
                "mean": statistics.mean(times),
                "stdev": statistics.pstdev(times),
                "runs": times
            }
    best = min(runtimes, key=lambda k: runtimes[k]["median"]) if runtimes else None
    return runtimes, errors, best

def main():
    programs = sorted((root/"data/programs").glob("*.c*"))
    if not programs:
        print("No .c/.cpp files found in data/programs/", file=sys.stderr)
    results = []
    for src in programs:
        rt, errs, best = compile_and_run(src, root/"data/runs"/src.stem)
        print(f"{src.name}: best={best} ok={list(rt.keys())} errs={list(errs.keys())}")
        if errs:
            for k,v in errs.items():
                print(f"  {k}: {v[0]} :: {v[1]}")
        results.append({"file": src.name, "best_opt": best, "runtimes": rt, "errors": errs})
    outp = root/"data"/"timings.json"
    print("WRITING:", outp)
    with open(outp, "w") as f:
        json.dump(results, f, indent=2)
    print(f"Saved timings for {len(results)} programs to {outp}")

if __name__ == "__main__":
    main()

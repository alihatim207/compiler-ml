from sklearn.model_selection import StratifiedKFold, cross_val_score
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.ensemble import RandomForestClassifier

X = df.drop(columns=["file","best_opt","O0_med","O1_med","O2_med","O3_med"])
y = df["best_opt"]

pipe = Pipeline([
    ("sc", StandardScaler()),
    ("clf", RandomForestClassifier(n_estimators=400, random_state=0))
])

n_samples = len(X)
min_class = y.value_counts().min()  # need at least this many per fold for StratifiedKFold
n_splits = min(5, n_samples, min_class)

if n_splits >= 2:
    cv = StratifiedKFold(n_splits=n_splits, shuffle=True, random_state=0)
    scores = cross_val_score(pipe, X, y, cv=cv, scoring="accuracy")
    print(f"RandomForest {n_splits}-fold accuracy: {scores.mean():.3f} ± {scores.std():.3f}")
else:
    # Too few samples to cross-validate—just fit once and show training accuracy
    pipe.fit(X, y)
    train_acc = pipe.score(X, y)
    print(f"Trained on {n_samples} samples; training accuracy: {train_acc:.3f} (add more programs for CV)")

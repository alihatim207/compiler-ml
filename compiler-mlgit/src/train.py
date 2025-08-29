import pandas as pd
from sklearn.model_selection import StratifiedKFold, cross_val_score
from sklearn.preprocessing import StandardScaler
from sklearn.pipeline import Pipeline
from sklearn.compose import ColumnTransformer
from sklearn.metrics import accuracy_score
from sklearn.ensemble import RandomForestClassifier
from sklearn.linear_model import LogisticRegression

df = pd.read_csv("data/dataset.csv")
y = df["best_opt"]
X = df.drop(columns=["file","best_opt","O0_med","O1_med","O2_med","O3_med"])

num_cols = X.columns.tolist()
pre = Pipeline([("sc", StandardScaler())])

rf = RandomForestClassifier(n_estimators=400, random_state=0)
lr = LogisticRegression(max_iter=2000, multi_class="multinomial")

def eval_model(model, name):
    pipe = Pipeline([("pre", pre), ("clf", model)])
    skf = StratifiedKFold(n_splits=5, shuffle=True, random_state=0)
    scores = cross_val_score(pipe, X, y, cv=skf, scoring="accuracy")
    print(f"{name} 5-fold accuracy: {scores.mean():.3f} ± {scores.std():.3f}")

eval_model(rf, "RandomForest")
eval_model(lr, "LogReg")


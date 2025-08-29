# Compiler-ML

Predicts the best C++ compiler optimization flag (-O0/-O1/-O2/-O3) from static code features.

## Setup
python -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt

## Pipeline
python src/collect.py
python src/build_dataset.py
jupyter lab notebooks/main.ipynb

## Trained model
data/model_random_forest.joblib

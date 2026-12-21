"""Forced-cell outcome models (Track A3 pilot). Train on one seed, test on another.

    build/a7/research/venv/bin/python a7/research/ml/rank_pilot.py TRAIN TEST [OUTWEIGHTS]
Columns: 12 features (see ils.cpp St::features), delta = |S_new|-|S_cur|, iteration.
Label: delta >= 0. Writes standardized-free logistic weights (bias first) for ils MODEL=.
"""
import sys
import numpy as np
import lightgbm as lgb
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import roc_auc_score

NAMES = "blk p1 p2 p3 odd cheb shell near age freq deficit size".split()
tr, te = np.loadtxt(sys.argv[1]), np.loadtxt(sys.argv[2])
Xtr, ytr = tr[:, :12], (tr[:, 12] >= 0).astype(int)
Xte, yte = te[:, :12], (te[:, 12] >= 0).astype(int)
print("base rate", ytr.mean(), yte.mean())
for i, nm in enumerate(NAMES):
    if np.std(Xte[:, i]) > 0:
        print(f"  single {nm:8s} AUC {roc_auc_score(yte, -Xte[:, i]):.3f}")
g = lgb.LGBMClassifier(n_estimators=300, learning_rate=0.05, num_leaves=31, verbose=-1).fit(Xtr, ytr)
print("LGBM AUC", roc_auc_score(yte, g.predict_proba(Xte)[:, 1]))
imp = sorted(zip(g.feature_importances_, NAMES), reverse=True)
print("importance", imp[:8])
# exclude state-only features (deficit,size) from the deployed ranking: constant across candidates
cols = list(range(10))
mu, sd = Xtr[:, cols].mean(0), Xtr[:, cols].std(0) + 1e-9
lr = LogisticRegression(max_iter=2000).fit((Xtr[:, cols] - mu) / sd, ytr)
print("LR AUC", roc_auc_score(yte, lr.decision_function((Xte[:, cols] - mu) / sd)))
g2 = lgb.LGBMClassifier(n_estimators=300, learning_rate=0.05, num_leaves=31, verbose=-1).fit(Xtr[:, cols], ytr)
print("LGBM (candidate features only) AUC", roc_auc_score(yte, g2.predict_proba(Xte[:, cols])[:, 1]))
if len(sys.argv) > 3:
    w = lr.coef_[0] / sd
    b = lr.intercept_[0] - (lr.coef_[0] * mu / sd).sum()
    full = [b] + list(w) + [0.0, 0.0]
    open(sys.argv[3], "w").write(" ".join(f"{v:.6g}" for v in full) + "\n")
    print("weights", dict(zip(["bias"] + NAMES, np.round(full, 3))))

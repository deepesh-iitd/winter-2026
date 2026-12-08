# Day 4 — End-to-End ML Pipeline Notes (CampusX Lecture 13)

## 1. The 6-Step ML Pipeline Skeleton (Strict Order)
1. **Data Preprocessing & EDA:** Inspect schema, handle missing values/anomalies, explore distributions, and select relevant features.
2. **Feature/Target Separation:** Split input features (`X`) from the target label (`y`).
3. **Train-Test Split (BEFORE Any Scaling/Imputation):** Hold out the test set first so evaluation mimics unseen production data.
4. **Fit Preprocessing on Train Only:** Call `fit_transform(X_train)` and only `transform(X_test)` using the training parameters.
5. **Model Training & Evaluation:** Train the model on scaled/processed training data and evaluate on the untouched test set using task-appropriate metrics.
6. **Artifact Serialization & Deployment:** Save the entire preprocessing + model pipeline together (not just the raw model) and serve predictions.

## 2. Data Leakage Trap (`train_test_split` vs. `StandardScaler`)
* **Strict Rule:** Always run `train_test_split` **before** calling `StandardScaler`. Order is non-negotiable.
* **What Leaks:** `StandardScaler` computes mean ($\mu$) and standard deviation ($\sigma$). Running `fit_transform()` on the full dataset leaks test-set statistics into training features, inflating validation metrics because the model indirectly sees future data distributions.

## 3. Why `accuracy_score` Lies on Imbalanced Data
* **Accuracy Paradox:** Dataset size does not fix accuracy—**class imbalance** breaks it. On hospital 30-day readmission data (~11% positive, ~89% negative), a naive model that predicts `"No Readmission"` for every patient scores **89% accuracy** while catching **0%** of actual readmissions.
* **Asymmetric Cost:** Missing a high-risk patient (False Negative) carries much higher clinical and financial cost than a preventive follow-up call (False Positive). Imbalanced clinical problems require **PR-AUC, Recall/Precision, Probability Calibration (Brier Score), and cost-sensitive thresholding** instead of accuracy.

## 4. Deployment Trap (`pickle` Without the Scaler)
* **Silent Failure in Production:** If you pickle only the trained model and forget the fitted scaler, incoming raw inputs (e.g., `age = 72`, `glucose = 240`) will **not** raise an out-of-bounds error. Instead, the model treats raw values as z-scores, slams predicted probabilities toward `0.0` or `1.0`, and fails silently.
* **Engineering Fix:** Wrap all transformers and the estimator inside a single `sklearn.pipeline.Pipeline` so preprocessing and inference are serialized and executed as one inseparable unit.

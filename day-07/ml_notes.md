# Machine Learning Foundations, Problem Framing & Data Understanding
*(CampusX Videos 1–10, 14, 15, 19 — Verified & Updated for Pandas 2.x)*

---

## Part 1: Types of Machine Learning

### A. Based on Supervision
1. **Supervised Learning** *(labeled data)*
   - **Regression:** Predicts continuous numerical values.
   - **Classification:** Predicts discrete categories/classes.
2. **Unsupervised Learning** *(unlabeled data)*
   - **Clustering:** Grouping similar data points.
   - **Dimensionality Reduction:** Compressing features while retaining key information.
   - **Anomaly Detection:** Identifying rare or unusual data points.
   - **Association:** Discovering co-occurrence rules (e.g., market basket analysis).
3. **Semi-Supervised Learning:** Uses a small amount of labeled data + a large amount of unlabeled data.
4. **Reinforcement Learning:** An agent learns a policy via **rewards and punishments** by interacting with an environment.

---

### B. Based on Working Process (Production Training)
1. **Batch (Offline) Learning**
   - Trains on the entire dataset at once, offline.
   - Static in production until retrained from scratch on fresh data.
2. **Online (Incremental) Learning**
   - Updates model parameters continuously as new data arrives sequentially.
   - **Key Factors & Risks:**
     - **Learning Rate:** Controls how quickly the model adapts to new data vs. forgets older patterns.
     - **Bad Incoming Data (Model Degradation):** Noisy or corrupted live data can rapidly degrade the model—requires active **monitoring and rollback** (`MLOps`).
3. **Out-of-Core Learning**
   - Runs **offline** on massive datasets **too large to fit into RAM** by streaming data in small chunks (mini-batches) and updating the model incrementally (e.g., `pd.read_csv(..., chunksize=...)` with `partial_fit()`).

---

### C. Based on How They Generalize (Learners)
1. **Instance-Based (Memory-Based) Learning**
   - Memorizes training data and predicts by measuring **similarity / distance** to stored points.
   - **Lazy learning:** Minimal/no upfront training; computation happens at query time.
   - **Examples:** K-Nearest Neighbors (`KNN`), `SVM with RBF Kernel` *(stores support vectors and predicts via similarity)*.
2. **Model-Based (Generalizing) Learning**
   - Learns an underlying mathematical relationship (parameters/rules) from training data *before* seeing test points.
   - Once trained, the raw training data is no longer needed for inference.
   - **Examples:** Linear/Logistic Regression (`LR`), Decision Trees (`DT`).

**Instance-Based vs. Model-Based Comparison:**
- **Preprocessing:** Data cleaning is needed for both. Feature scaling is essential for distance- and gradient-based models (`KNN`, `LR`, `SVM`), but **not** required for tree-based models (`DT`, `Random Forest`).
- **Training vs. Inference Speed:** Instance-based skips upfront training but is slow at query time on large datasets ($O(n)$); Model-based pays training cost upfront for fast inference.
- **Storage:** Instance-based must retain training data in memory; Model-based only stores learned parameters.

---

## Part 2: Real-World Applications & Data Team Roles

**Applications:**
1. **Retail:** Recommendations & demand forecasting (e.g., Amazon)
2. **Banking & Finance:** Fraud detection, credit risk scoring
3. **Manufacturing:** Automation & autonomous driving (e.g., Tesla)
4. **Transport:** Dynamic pricing & ETA routing (e.g., Ola)
5. **Consumer Internet:** Sentiment analysis & content feeds (e.g., Twitter/X)

**Core Data Team Roles:**
`Data Engineer` → `Data Analyst` → `Data Scientist` → `ML Engineer` *(supported by `DevOps` / `MLOps`)*

---

## Part 3: 10 Core Challenges in Machine Learning

1. **Data Collection:** Gathering reliable data via databases, APIs, or web scraping.
2. **Insufficient (Labeled) Data:** Too few training examples for the model to generalize.
3. **Non-Representative Data:**
   - *Sampling Noise:* Random distortion caused by a sample that is **too small**.
   - *Sampling Bias:* Systematic distortion caused by a **flawed collection method**, regardless of sample size.
4. **Poor Quality Data:** Missing values, duplicates, noise, and measurement errors.
5. **Irrelevant Features:** *Garbage In, Garbage Out*—weak or noisy features ruin strong algorithms.
6. **Overfitting:** Memorizing training noise; high training score, poor test score.
7. **Underfitting:** Model is too simple to capture real patterns; poor training and test scores.
8. **Software Integration:** Embedding trained models cleanly into real production software.
9. **Offline Learning & Deployment:** Handling real-world data drift and retraining pipelines (`MLOps`).
10. **Cost Involved:** Compute, storage, data labeling, and engineering costs.

---

## Part 4: Machine Learning Development Life Cycle (MLDLC)

*(ML equivalent of `SDLC` — end-to-end engineering blueprint)*

1. **Frame the Problem:** Convert business objective into ML task, target, and success metrics.
2. **Data Gathering:** Collect raw datasets (CSVs, SQL databases, APIs, web scraping).
3. **Data Preprocessing:** Remove duplicates, fix data types, handle missing values, treat outliers, and scale features.
   - *Leakage Rule:* Basic structural fixes (deduplication, type parsing) can happen before EDA, **never fit imputers, outlier bounds, or scalers before `train_test_split`**—fit strictly on `X_train`.
4. **Exploratory Data Analysis (EDA):** Univariate/bivariate visualizations, distributions, correlations, and class imbalance checks.
5. **Feature Engineering & Selection:** Create informative features and drop redundant or noisy ones.
6. **Model Training, Evaluation & Selection:** Train baselines and candidate models, compare using proper validation metrics, and select the winner.
7. **Model Deployment:** Expose the model via an API or web app.
8. **Testing:** Live production validation (e.g., **A/B Testing**) against the existing baseline.
9. **Optimize:** Monitor live drift, collect feedback, retrain, and iterate.

---

## Part 5: Framing an ML Problem (Business → Math)

*Example Case: Increasing Netflix Revenue*

1. **Business Problem → Mathematical Goal**
   - Revenue levers: acquire new users, convert monthly to yearly plans, or **reduce existing customer churn**.
   - Measurable target: e.g., reduce monthly churn rate from **4.0% to 3.95%**.
2. **Identify the ML Problem Type (Big Picture → End Product)**
   - End product: identify *who* is likely to leave and *why*, then trigger targeted retention (e.g., discounts).
   - Naive framing: Binary Classification (`Will Churn` / `Won't Churn`).
   - Deeper framing: Output a continuous **churn probability (`0%–100%`)** to rank high-risk users.
     - *Technical Note:* While a continuous 0–100% score *feels* like regression, in real ML this is **Probabilistic Binary Classification** (`predict_proba()`), because standard linear regression is unbounded and can output illegal probabilities (`< 0` or `> 1`).
3. **Audit the Current Solution**
   - Study existing business rules or heuristics used to flag churn—this is your baseline to beat.
4. **Getting Data (Data Engineering Pipeline)**
   - Data Engineers extract operational logs from **OLTP** *(Online Transaction Processing — live app database)* into a **Data Warehouse (DW)** for analytical/ML use.
   - Example behavioral features: watch time, searches with no results, content abandoned mid-way, recommendation clicks (and rank/order of clicked recommendations).
5. **Define Metrics to Measure**
   - Track both ML metrics (e.g., Recall, PR-AUC) and business KPIs (e.g., actual churn reduction, retention ROI).
6. **Online vs. Batch Architecture**
   - Decide between true **Online** learning (higher freshness, harder reliability) vs. **Frequent Batch** retraining (`OLTP → DW → Model`).
7. **Check Assumptions**
   - Test whether assumptions hold universally (e.g., a sudden drop in watch time does not always mean churn—the user may simply have exams or be traveling).

---

## Part 6: Understanding Your Data & `pd.read_csv()` (Pandas 2.x)

### Pre-EDA Audit Workflow
`1. Ask 7 Basic Questions` → `2. Univariate EDA` → `3. Bivariate / Multivariate EDA` *(optional: automated profiling via `ydata-profiling`)*

### The 7 Basic Questions Before Modeling
1. **How big is the data?** → `df.shape`
2. **How does the data look?** → `df.head()` and **`df.sample(5)`** *(random rows avoid ordering bias)*
3. **What are the data types & memory usage?** → `df.info()`
4. **Are there missing values?** → `df.isnull().sum()`
5. **How does the data look mathematically?** → `df.describe()`
6. **Are there duplicate rows?** → `df.duplicated().sum()` *(inspect before calling `df.drop_duplicates()`)*
7. **How are numerical columns correlated?** → `df.corr(numeric_only=True)` *(required in Pandas 2.x when text columns exist)*

---

### Gathering Data & 15 Essential `pd.read_csv()` Patterns (Pandas 2.x)

Common data sources: `CSV files`, `JSON / SQL databases`, `APIs`, `Web Scraping`.

```python
import pandas as pd

# 1. Open local CSV
df = pd.read_csv("file.csv")

# 2. Open CSV from URL (use `requests` + `io.StringIO` if custom headers/auth are needed)
df = pd.read_csv("[https://example.com/data.csv](https://example.com/data.csv)")

# 3. Custom separator & manual column names (e.g., TSV with no header)
df = pd.read_csv("file.tsv", sep="\t", names=["col1", "col2"])

# 4. Set an existing column as the row index
df = pd.read_csv("file.csv", index_col="enrollee_id")

# 5. Promote a specific row to column headers (0-indexed)
df = pd.read_csv("file.csv", header=1)

# 6. Load only selected columns
df = pd.read_csv("file.csv", usecols=["col1", "col2"])

# 7. Convert single-column DataFrame to Series (Pandas 2.x replacement for squeeze=True)
s = pd.read_csv("file.csv", usecols=["col1"]).squeeze("columns")

# 8. Skip specific 0-indexed rows (including header if 0 is listed) & limit row count
df = pd.read_csv("file.csv", skiprows=[1, 2], nrows=100)

# 9. Handle non-UTF-8 character encodings
df = pd.read_csv("file.csv", encoding="latin-1")

# 10. Skip malformed rows (Pandas 2.x replacement for error_bad_lines=False)
df = pd.read_csv("file.csv", on_bad_lines="skip")

# 11. Override column dtypes (use "Int64" instead of int if the column contains NaNs)
df = pd.read_csv("file.csv", dtype={"target": "Int64"})

# 12. Parse date strings directly into datetime objects
df = pd.read_csv("file.csv", parse_dates=["date"])

# 13. Apply a custom transformation function during loading
df = pd.read_csv("file.csv", converters={"team1": rename_func})

# 14. Treat custom placeholders as NaN
df = pd.read_csv("file.csv", na_values=["-", "N/A", "Unknown"])

# 15. Stream huge datasets in chunks (Out-of-Core loading)
chunks = pd.read_csv("huge_file.csv", chunksize=5000)
for chunk in chunks:
    pass
```

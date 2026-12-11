# 2295A - Keys and Lockers

 | [Codeforces Problem](https://codeforces.com/problemset/problem/2295/A)

---

## Problem Description

Problem statement synced from Codeforces.

---

## 🧠 Logic & Approach Breakdown

### 💡 Approach & Intuition

**Detected Pattern:** `Dynamic Programming (Optimal Substructure)`

Breaks the problem into overlapping subproblems and memoizes solutions in an array or variables, avoiding redundant re-computations.

#### 🚫 Why Not Brute Force?
Naive recursion explores all branching decision trees in exponential O(2ⁿ) time.

Memoization caches subproblem results so each unique state is computed exactly once in polynomial O(n) time.

### 📊 Visual Execution Flowchart

```mermaid
flowchart TD
    A[Start: Read constraints] --> B[Initialize DP table / Base Cases]
    B --> C[Loop through states 1 to n]
    C --> D[Compute dp[i] from previous dp subproblems]
    D --> E[Store optimal subproblem answer]
    E --> F{Reached target state?}
    F -- No --> C
    F -- Yes --> G[Return final dp result]
```

---

### 🔧 Initializations & Purpose

| Variable / Structure | Purpose | Why Chosen / How It Works |
| :--- | :--- | :--- |
| `dp table / memo variables` | Stores the computed optimal answer for subproblems up to index i. | Direct array index access gives O(1) state transitions. |

---

#### ⭐️ Key Points
- **Optimal substructure: overall answer is constructed from optimal sub-answers.**
- **Overlapping subproblems are computed only once.**
- **Transitions: dp[i] = f(dp[i-1], dp[i-2], ...).**

---

### 🧪 Step-by-Step Visual Dry Run

**Sample Input:** `nums = [-2, 1, -3, 4, -1, 2, 1, -5, 4]`

Computing optimal sub-solution at each step using Kadane's / DP recurrence.

#### Step 1:
```text
nums = [ -2,  1, -3,  4, -1,  2,  1, -5,  4 ]
          ↑
```
- **State:** `max_ending_here = -2, max_so_far = -2`
- **Action:** Base case initialized with first element.

#### Step 2:
```text
nums = [ -2,  1, -3,  4, -1,  2,  1, -5,  4 ]
              ↑
```
- **State:** `max_ending_here = max(1, -2 + 1) = 1, max_so_far = 1`
- **Action:** Start new subarray at 1 since -2 + 1 is worse than 1 alone.

🎉 **Result:** `6`

---

### 📋 Step-by-Step Algorithm (Code Walkthrough)

#### 1. Base Case Initialization
```c++17 (gcc 7-32)
let currentMax = nums[0];
let globalMax = nums[0];
```
Initializes base state with the first element.

> **Why this step comes next:** DP requires well-defined boundary base cases before recurrence begins.

#### 2. State Transition Recurrence
```c++17 (gcc 7-32)
currentMax = Math.max(nums[i], currentMax + nums[i]);
globalMax = Math.max(globalMax, currentMax);
```
Decides whether to extend previous subarray or start fresh from current element.

> **Why this step comes next:** Each state builds directly on the optimal solution of the preceding state.

---

### 🛡️ Edge Cases Handled

- **All negative numbers:** Returns the maximum single negative number rather than 0.
- **Single element array:** Returns that element directly from base case.

---

### ⏱️ Complexity Analysis
- **Time Complexity:** `O(n)` — Transitions are computed in constant O(1) time per element across n elements.
- **Space Complexity:** `O(1) or O(n)` — Space-optimized variables use O(1) auxiliary space.

---

### 📝 Summary
Dynamic programming reduces exponential recursive complexity to clean linear execution by reusing subproblem states.


---
*Synced automatically by [CodeCrus](https://github.com)*

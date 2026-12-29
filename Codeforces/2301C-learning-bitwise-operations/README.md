# 2301C - Learning Bitwise Operations

 | [Codeforces Problem](https://codeforces.com/problemset/problem/2301/C)

---

## Problem Description

Problem statement synced from Codeforces.

---

## 🧠 Logic & Approach Breakdown

### 💡 Approach & Intuition

**Detected Pattern:** `Sliding Window Technique`

Maintains a contiguous window `[left, right]` that expands by moving `right` and shrinks by advancing `left` when constraints are violated, guaranteeing linear inspection of all valid subarrays.

#### 🚫 Why Not Brute Force?
Generate all subarrays by testing all start and end index combinations O(n²), and check the condition inside in O(n), taking O(n³).

Sliding window ensures both `left` and `right` pointers move strictly forward, visiting each element at most twice and achieving O(n) runtime.

### 📊 Visual Execution Flowchart

```mermaid
flowchart TD
    A[Start: Initialize left=0, state] --> B[Expand right pointer across array]
    B --> C[Add nums[right] to current window state]
    C --> D{Is window constraint violated?}
    D -- Yes --> E[Remove nums[left] from state & left++]
    E --> D
    D -- No --> F[Update max/min answer]
    F --> G{More elements?}
    G -- Yes --> B
    G -- No --> H[Return optimal answer]
```

---

### 🔧 Initializations & Purpose

| Variable / Structure | Purpose | Why Chosen / How It Works |
| :--- | :--- | :--- |
| `left = 0` | Defines the start boundary of the active sliding window. | Tracks the shrinking window without re-evaluating processed prefixes. |
| `windowState / maxLen = 0` | Maintains current frequencies or running sum within the active window boundaries. | Provides immediate O(1) validity checking for current window configurations. |

---

#### ⭐️ Key Points
- **Both `left` and `right` pointers move strictly from left to right.**
- **Expand `right` greedily; shrink `left` lazily when constraint is broken.**
- **Total operations bounded by 2n, ensuring linear O(n) time.**

---

### 🧪 Step-by-Step Visual Dry Run

**Sample Input:** `nums = [1, 2, 3, 1, 2, 3], k = 3`

Expanding right to capture valid subarrays and shrinking left upon constraint breaches.

#### Step 1:
```text
[ 1,  2,  3,  1,  2,  3 ]
  L
  R
```
- **State:** `left = 0, right = 0, window = [1]`
- **Action:** Expand window. Constraint valid. Update best answer.

#### Step 2:
```text
[ 1,  2,  3,  1,  2,  3 ]
  L
      R
```
- **State:** `left = 0, right = 1, window = [1, 2]`
- **Action:** Expand window with next element. Constraint remains valid.

#### Step 3:
```text
[ 1,  2,  3,  1,  2,  3 ]
      L
          R
```
- **State:** `left = 1, right = 3, window adjusted`
- **Action:** Constraint violated; advance left to restore valid state.

🎉 **Result:** `Optimal length calculated`

---

### 📋 Step-by-Step Algorithm (Code Walkthrough)

#### 1. Window Boundaries & State Setup
```c++17 (gcc 7-32)
let left = 0;
let maxLen = 0;
```
Initializes the left boundary at 0 and sets up tracking variables for the optimal result.

> **Why this step comes next:** Must define the starting window parameters before entering the expansion loop.

#### 2. Window Expansion Loop
```c++17 (gcc 7-32)
for (let right = 0; right < n; right++)
```
Iterates the right boundary across the sequence, incrementally incorporating new elements.

> **Why this step comes next:** Right boundary advances to probe longer valid subarrays.

#### 3. Constraint Validation & Shrink
```c++17 (gcc 7-32)
while (conditionViolated) {
    remove(nums[left]);
    left++;
}
```
When the window becomes invalid, shrinks the left boundary until the invariant is restored.

> **Why this step comes next:** We cannot record an invalid window; shrinking ensures correctness.

#### 4. Result Update
```c++17 (gcc 7-32)
maxLen = Math.max(maxLen, right - left + 1);
```
Computes the length of the currently valid window and updates the maximum answer.

> **Why this step comes next:** Executed only after the window is guaranteed to be in a valid state.

---

### 🛡️ Edge Cases Handled

- **Empty or 1-element input:** Handled gracefully as loop runs 0 or 1 time.
- **Entire array satisfies constraint:** Right pointer reaches end without left moving, returning full array length.
- **No valid window satisfies constraint:** Returns initial default 0 without out-of-bounds error.

---

### ⏱️ Complexity Analysis
- **Time Complexity:** `O(n)` — Each element is entered by `right` once and left by `left` at most once, performing at most 2n operations.
- **Space Complexity:** `O(k) or O(1)` — Space required by the window state table or constant auxiliary pointers.

---

### 📝 Summary
The sliding window approach converts an otherwise quadratic search into an optimal linear-time scan by reusing computed state across overlapping subarrays.


---
*Synced automatically by [CodeCrus](https://github.com)*

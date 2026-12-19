# DP 02: Pick or Leave (Take or Leave), Part 2: LIS (Longest Increasing Subsequence)

Lecture notes + C++ code.

> Part 1 was Knapsack: for every item we **pick it or leave it**. 
> LIS uses the **same pattern**, but the "capacity" is replaced by "the last picked element".


My LeetCode solutions (the same two approaches, in contest style):

- approach 1: [`leetcod-300.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-300.cpp)
- approach 2: [`leetcod-300-another-v.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-300-another-v.cpp)

---

## 1. Recall some definitions

| Term                             | Meaning                                                                            | Example on `[15, 2, 7, 4, 6, 9]`                       |
| -------------------------------- | ---------------------------------------------------------------------------------- | ------------------------------------------------------ |
| **Sequence**                     | an ordered list of numbers, e.g. stored in an array                                | the array itself                                       |
| **Sub-array**                    | a **consecutive** block inside the array                                           | `[2, 7, 4]` ✅, `[15, 7]` ❌ (not consecutive)           |
| **Sub-sequence**                 | derived by **deleting some or no elements** without changing the order of the rest | `[2, 4, 9]` ✅, `[15, 7]` ✅, `[4, 2]` ❌ (order changed) |
| **Increasing** (in this context) | `A[i] < A[i+1]`, i.e. **strictly** increasing                                      | `[2, 4, 6, 9]` ✅, `[2, 4, 4]` ❌ (equal)                |

- Every sub-array is a sub-sequence, but **not** the other way around.
- How many of each? A sequence of `N` elements has `N(N+1)/2` sub-arrays, but **`2^N` sub-sequences** (each element is kept or deleted), and that `2^N` is the reason brute force is so slow here.

---

## 2. The LIS problem

> Given a sequence of `N` integers, find the **length** of an increasing sub-sequence that is **as long as possible**.

- Constraints: `N` in `[1, 1000]` and the values in `[-10^8, 10^8]`.
- A classical DP problem with some real-life applications.
- It is a **maximization** problem: among all the increasing sub-sequences we look for the maximum length.

**Example:** `[15, 2, 7, 4, 6, 9]` → the answer is **4**, for `[2, 4, 6, 9]`.

(LeetCode 300 sample: `[10, 9, 2, 5, 3, 7, 101, 18]` → **4**, e.g. `[2, 3, 7, 101]`. Several different sub-sequences can have the same best length. Here we only return the length.)

### Heuristics fail

If you try a simple rule, we can find a counterexample:

|Heuristic|Counterexample|Result|
|---|---|---|
|Walk left to right and take **every number bigger than the last taken**|`[1, 100, 2, 3, 4]`|takes `1, 100` ⇒ **2**, but the answer is `1, 2, 3, 4` ⇒ **4**|
|Start from the **smallest** element|`[3, 4, 5, 1, 2]`|from `1`: `1, 2` ⇒ **2**, but `3, 4, 5` ⇒ **3**|

A choice that looks good now can block better choices later. We need to **consider all the choices** (and reuse the repeated work, that's DP).

---

## 3. Knapsack vs LIS

This problem has a lot of similarities with knapsack. Can you list them?

|Similarity|Knapsack|LIS|
|---|---|---|
|For every item|**pick it or leave it**|**pick it or leave it**|
|Goal|maximize the total value|maximize the number of picked elements|
|A picked item must satisfy a rule|`weight <= remaining capacity`|`a[idx] > the last picked element`: the sub-sequence must remain increasing|
|The input → output relation is just a **mask** (a subset)|`2^N` subsets|`2^N` sub-sequences to brute-force|
|The state must remember **what was picked before** (as much as it affects the future)|the **remaining capacity**|the **last picked element**|
|Base case|`idx == N` ⇒ `0`|`idx == N` ⇒ `0`|

**What is really important: we can apply the pick-or-leave pattern.**

The main difference: in knapsack the "history" is **one number that sums up** (the remaining weight). In LIS the history that matters is **which element was picked last**, so the second parameter is an **index** (it can have `N` different values).

---

## 4. Applying the pick-or-leave pattern

### A first attempt that is NOT enough

Assume `array[]` is a global array: `array[] = {15, 2, 7, 4, 6, 9}`.

Can we define `LIS(index)`, which returns the length of the LIS of the sub-array `[index, N-1]`?

**No. This recursive indexing is insufficient!** The answer of a call also depends on **what we picked before** it. Example with `LIS(3)` (the sub-array `[4, 6, 9]`):

- if the last picked element is **`2`** ⇒ we can still use `4, 6, 9` ⇒ the answer is **3**;
- if the last picked element is **`7`** ⇒ `4` and `6` are now forbidden, only `9` works ⇒ the answer is **1**.

The same call, `LIS(3)`, needs two different answers. **We need the historical choices.**

> ✅ **Fix:** add the **last picked element** to the state ⇒ **`LIS(idx, prev_idx)`**.

Now we are done with the function signature. The second challenge is to **work out the possible choices**. We follow the knapsack problem: apply the pick-or-leave pattern.

### Why the **index** of the last picked element, not its value?

1. The values go up to `10^8` in absolute value: we can't use a value as an array index in the memo table. (Using a value would need coordinate compression.)
2. The future depends **only on the last picked element**, not on the earlier ones. One index is enough to know `a[prev_idx]`.

We need a way to say "nothing picked yet". I use `prev_idx = -1` (in the memo table the column is `prev_idx + 1`).

### The definition (the key sentence)

```
LIS(idx, prev_idx) = the length of the longest increasing subsequence
                     we can still build from the elements in [idx, N-1],
                     given that the LAST picked element is at index prev_idx
                     (prev_idx = -1: nothing picked yet).
```

The full answer is `LIS(0, -1)`.

### The choices (recurrence) and the base case

```
LIS(idx, prev) = max(  LIS(idx + 1, prev),                 // 1. Leave it
                       1 + LIS(idx + 1, idx) )             // 2. Pick it, only if prev == -1 or a[idx] > a[prev]
LIS(N, prev)   = 0                                          // base case: no elements left
```


Code: (without memoization)
```cpp
int LIS(int idx, int prev, const vi& a) {
    if(idx == (int) a.size())
        return 0;

    // 1. Leave it
    int leave {LIS(idx + 1, prev, a)};

    // 2. Pick it (only if the subsequence stays strictly increasing)
    int pick {};
    if(prev == -1 || a[idx] > a[prev])
        pick = 1 + LIS(idx + 1, idx, a);

    return max(leave, pick);
}
// answer: LIS(0, -1, a)
```

- **Time `O(2^N)`**: each element doubles the number of paths. **Memory `O(N)`**: the recursion depth.

---

## 5. Logical thinking: state answers

Remember the **high-level tracing**: answer the states logically, without opening the recursion. On `a = [15, 2, 7, 4, 6, 9]` (indices `0..5`):

| Query            | Logical answer                                                                          |
| ---------------- | --------------------------------------------------------------------------------------- |
| `LIS(1, prev=0)` | the last picked is `15`, and nothing after it is bigger ⇒ **0**                         |
| `LIS(3, prev=1)` | last picked `2`; the rest `[4, 6, 9]` is already increasing and bigger than `2` ⇒ **3** |
| `LIS(3, prev=2)` | last picked `7`; from `[4, 6, 9]` only `9` is bigger ⇒ **1**                            |
| `LIS(4, prev=3)` | last picked `4`; the rest `[6, 9]` ⇒ **2**                                              |
| `LIS(0, -1)`     | nothing picked: the best is `2, 4, 6, 9` ⇒ **4**                                        |

(All of these were checked by running the code.)

---

## 6. Memoization

Code: - approach 1: [`leetcod-300.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-300.cpp). It is the same function with a table:

```cpp
int INF;

// Time: O(n^2)
// Memory: O(n^2) extra space for memorize matrix and O(n) max depth of stack calls = total O(N^2).
int LIS(int cur_idx, int prev_taken_idx, const vector<int>& nums, vector<vector<int>>& mem) {
	if(cur_idx == (int) nums.size())
		 return 0;

	// cur_idx not the first one, 
	// and we calculated its value with this prev before?
	if(prev_taken_idx != INF && mem[cur_idx][prev_taken_idx] != -1)
		return mem[cur_idx][prev_taken_idx];

	// Take or Leave algo.
	// 1. Leave it:
	int ch1 {LIS(cur_idx + 1, prev_taken_idx, nums, mem)};
	
	// 2. Take if can!
	int ch2 {};
	if(prev_taken_idx == INF || nums[cur_idx] > nums[prev_taken_idx])
		ch2 = 1 + LIS(cur_idx + 1, cur_idx, nums, mem);
	
	return mem[cur_idx][prev_taken_idx] = max(ch1, ch2);
}

```

### Where is the overlap?

Take `a = [1, 2, 3]`. The red nodes are the **same state** `(2, prev=1)`, reached by 2 different histories: "pick `2` directly" and "pick `1` then `2`". The earlier history is different, but the **future is identical**, and that is exactly why the state needs only `(idx, prev)`:

```mermaid
graph TD
    R["(0, none)"] -->|leave| A["(1, none)"]
    R -->|"pick 1"| B["(1, prev=0)"]
    A -->|leave| C["(2, none)"]
    A -->|"pick 2"| D["(2, prev=1)"]
    B -->|leave| E["(2, prev=0)"]
    B -->|"pick 2"| F["(2, prev=1)"]

    classDef same fill:#ffd6d6,stroke:#d33,color:#000;
    class D,F same;
```
### Complexity

> **time = (number of states) × (cost of the body of one call)**

| Part                    | Complexity             | Why                                                           |
| ----------------------- | ---------------------- | ------------------------------------------------------------- |
| States                  | `O(N²)`                | `idx` has `N` values, `prev` has `N + 1` values (`-1 .. N-1`) |
| Body                    | `O(1)`                 | 2 sub-calls (memoized), one comparison, one `max`             |
| **Time**                | **`O(N · N) = O(N²)`** |                                                               |
| Memory: table           | `O(N²)`                | `N × (N + 1)` ints (for `N = 1000` that is about 4 MB)        |
| Memory: recursion depth | `O(N)`                 | `idx` increases by one per call                               |

---

## 7. The second approach: "the LIS that starts at `idx`"

The problem has **two ways to code it**. The second one defines the function differently:

```
LIS(idx) = the length of the longest increasing subsequence that STARTS at idx
           (a[idx] is picked for sure)
```

Because `a[idx]` is **picked for sure**, `prev` is no longer needed: it is just `idx`. The state shrinks to **one** parameter.

Then, instead of "pick or leave" on the _next_ element, we **brute-force the next picked element**: try every `j > idx` with `a[j] > a[idx]` and take the best.

```
LIS(idx) = 1 + max( LIS(j) )   for every j > idx with a[j] > a[idx]       (the max of nothing is 0)
answer   = max( LIS(i) )       for every start i
```

Code: - approach 2: [`leetcod-300-another-v.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-300-another-v.cpp)

### Comparison

||Approach 1: `LIS(idx, prev)`|Approach 2: `LIS(idx)`|
|---|---|---|
|Idea|pick or leave the **current** element|try every **next** element|
|State|`(idx, prev)`: `N²` states|`idx`: **`N`** states|
|Body|`O(1)`|a loop: **`O(N)`**|
|**Time**|`O(N²)`|`O(N²)`: `N` states × `O(N)`|
|**Memory**|`O(N²)`|**`O(N)`** + `O(N)` stack|
|Answer|one call: `LIS(0, -1)`|a loop over all the start points|

Both are `O(N²)` in time. Approach 2 has **fewer states but a heavier body**, and that is why its memory is `O(N)`.

> 💡 Approach 2 is the pattern of **enumerating the choices** (try all the valid next steps), which is the next lesson in this series. It's good to see now that the same problem can be modeled by both patterns.

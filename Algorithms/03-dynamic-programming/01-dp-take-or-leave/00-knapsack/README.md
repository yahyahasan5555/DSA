# DP 02: Pick or Leave (Take or Leave), Part 1: Knapsack

Lecture notes + C++ code.

> **Pick or Leave** is the DP pattern where, for **every item**, we choose between 2 options: **take it** or **leave it**. Part 1 is the knapsack problem. Part 2 is LIS (next README).

## Files

| File                                                                                                                                                                           | What it shows                               | Time         | Memory       |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------- | ------------ | ------------ |
| [`00-knapsack-recursion.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/00-knapsack-recursion.cpp)     | brute force: try every Take / Leave choice  | `O(2^N)`     | `O(N)` stack |
| [`01-knapsack-bitmask.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/01-knapsack-bitmask.cpp)         | brute force with bit masks (small `N` only) | `O(2^N · N)` | `O(1)`       |
| [`02-knapsack-memoization.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/02-knapsack-memoization.cpp) | **DP, top-down**                            | `O(N·W)`     | `O(N·W)`     |
| [`03-knapsack-tabulation-2d.cpp`](https://claude.ai/chat/03-knapsack-tabulation-2d.cpp)                                                                                        | **DP, bottom-up**                           | `O(N·W)`     | `O(N·W)`     |
| [`04-knapsack-tabulation-1d.cpp`](https://claude.ai/chat/04-knapsack-tabulation-1d.cpp)                                                                                        | bottom-up with one row                      | `O(N·W)`     | **`O(W)`**   |
| [`05-knapsack-unbounded.cpp`](https://claude.ai/chat/05-knapsack-unbounded.cpp)                                                                                                | 🎁 bonus: items can be reused               | `O(N·W)`     | `O(W)`       |

---

## 1. The knapsack problem

- A thief gets into a home. His knapsack can only hold **15 kg**.
- There are several items in the home. Each item has a **weight** and a **value** in dollars.
- The thief wants to collect items such that:
    - their **total weight is `<= 15 kg`**, and
    - their **total benefit (sum of the values) is the maximum**.

We will use this example (capacity `12`, so the same shape with smaller numbers):

|Item|0|1|2|3|4|
|---|---|---|---|---|---|
|weight|10|4|20|5|7|
|value|10|15|3|1|4|

Best choice: items **1 and 4** → weight `4 + 7 = 11 <= 12`, value `15 + 4 =` **`19`**.

### Which knapsack is this?

| Version                        | Rule                               | Solution                                  |
| ------------------------------ | ---------------------------------- | ----------------------------------------- |
| **0/1 knapsack** (this lesson) | each item is taken **0 or 1** time | DP                                        |
| **Fractional knapsack**        | you may take **part** of an item   | **Greedy** (sort by value/weight), not DP |

### Why not greedy?

A tempting idea for the 0/1 version: take the items with the **best value per kg** first. It fails. Capacity `50`, items `(weight, value)`: `(10, 60)`, `(20, 100)`, `(30, 120)`:

- Ratios: `6`, `5`, `4`. Greedy takes the first two: weight `30`, value **`160`**. The third doesn't fit.
- The optimum is items 2 and 3: weight `50`, value **`220`**.

Greedy can't undo a choice. We need to **consider all the choices**, and DP does that efficiently.

---

## 2. Brute force: try everything (recursion)

For **every item** we have 2 choices, so we **brute-force all the choices** with recursion:

1. **Leave** it.
2. **Take** it (only if it fits in the remaining capacity).

Then keep the **maximum**.

Code: [`00-knapsack-recursion.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/00-knapsack-recursion.cpp)

```cpp
int knapsack(int idx, int left_weight, int cur_value, const vi& w, const vi& v) {
    if(idx == (int) w.size())       // no more items
        return cur_value;

    // 1. Leave it
    int leave {knapsack(idx + 1, left_weight, cur_value, w, v)};

    // 2. Take it (only if it fits)
    int take {};
    if(w[idx] <= left_weight)
        take = knapsack(idx + 1, left_weight - w[idx], cur_value + v[idx], w, v);

    return max(leave, take);
}
```

- Every item doubles the number of paths ⇒ **`O(2^N)` time**, **`O(N)` memory** (recursion depth).
- That is fine for `N <= ~25`. For `N = 40` it is over a **trillion** paths.

### Brute force with bit masks

If `N` is small (say `<= 25`), we can also use a **complete search** without recursion: every number `mask` from `0` to `2^N − 1` is a **subset**. If bit `i` is on ⇒ take item `i`, otherwise leave it.

Code: [`01-knapsack-bitmask.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/01-knapsack-bitmask.cpp)

```cpp
for(ll mask {}; mask < (1LL << n); ++mask) {
    ll weights {}, values {};

    for(int i {}; i < n; ++i)
        if((mask >> i) & 1)            // bit is on => take it
            weights += w[i], values += v[i];

    if(weights <= limit)
        best = max(best, values);
}
```

- **Time:** `O(2^N · N)` (each of the `2^N` subsets is checked in `O(N)`). **Memory:** `O(1)`.
- It tries all the **subsets** (combinations), **not permutations**: the order of the items doesn't matter.

---

## 3. From brute force to DP

- Recursion brute-forces all the choices. The key advantage of DP is **reusing many of the answers we already computed**.
- How do we reduce the exponential time of this brute force with DP?

There are **three key steps**:

| Step  | Difficulty  | What                                                                 |
| ----- | ----------- | -------------------------------------------------------------------- |
| **1** | challenging | the **arguments of the function and its definition** (the **state**) |
| **2** | challenging | the **recursive choices** from the given state                       |
| **3** | easy        | the **base case(s)**                                                 |

- Step 1 examples: `fib(n)` ⇒ a DP function with a state of **1 variable**. `dp(n, m, k)` ⇒ a state of **3 variables**.
- Step 2: in Fibonacci we have 2 recursive sub-calls. In general it needs **brute force on the choices + logical thinking about the sub-calls' answers**.

How do we apply it to knapsack?

### A first attempt that is NOT enough

Assume `W`, `V` and `L` are global. Can we define `knapsack(index)`?

> `knapsack(index)` returns the **maximum profit** for the items in the range `[index, N-1]`, respecting the capacity `L`. So the full answer is `knapsack(0)`, which calls the sub-problems `knapsack(1)`, `knapsack(2)`, ...
> 
> 💡 **Tip:** always think about the **state ↔ sub-state relationship**.

**No. We cannot apply it** Take a call like `knapsack(3)`. Our choices there are **affected by the items we already selected** (to keep the total weight `<= L`). For example, if `L = 12` and we took item `0` (weight `10`), only **2 kg** remain. But `knapsack(3)` can't know that: the same call `knapsack(3)` would be reached with 12 kg left (nothing taken) and with 2 kg left (item 0 taken), and the answers are different.

**The recurrence arguments are insufficient!** What change solves this?

> ✅ **Add the remaining capacity to the state:** `knapsack(index, remaining_weight)`.

**Definition (this is the most important sentence of the lesson):**

```
knapsack(idx, left_weight) = the MAXIMUM value we can collect
                             from the items in [idx, N-1]
                             when the remaining capacity is left_weight.
```

The full answer is `knapsack(0, L)`. The **base case**: `idx == N` ⇒ no items ⇒ value `0`.

**The recurrence (the choices):**

```
knapsack(idx, left) = max(  knapsack(idx + 1, left),                          // Leave it
                            v[idx] + knapsack(idx + 1, left - w[idx]) )       // Take it, only if w[idx] <= left
```

### Important: parameters vs the returned value

Compare with the brute-force code above. It carried `cur_value` **as a parameter** (the value collected so far travels **down**). The DP version doesn't: each call **returns** the best value for its own sub-problem (the value travels **up**).

||Value as a **parameter** (`00-...`)|Value as the **return** (`02-...`)|
|---|---|---|
|State|`(idx, left_weight, cur_value)`|`(idx, left_weight)`|
|Number of states|up to `N · W · (sum of values)`: **huge**, nothing repeats|`N · (W + 1)`|
|Memoization|useless|✅ works|

**Rule of thumb:** keep the state as **small** as possible. Only put in the state what the **future choices** depend on (the index and the remaining capacity). What was already collected doesn't affect the future choices, so it should be the **return value**, not a parameter.

---

## 4. Logical thinking: state answers

Recall the **high-level tracing** of recursion from the intro. One thing that makes building and tracing recursive code easier is to **work at the high level as much as you can**:

- Be able to **answer the queries of different states logically, not recursively**.
- It also helps you **verify the correctness** of your function definition.
- It helps you **trace DP functions written by others very quickly**:
    - you only need to define the **function's purpose**,
    - then check that the sub-calls build a **proper problem ↔ sub-problem** relation.
---

## 5. Memoization (top-down)

Code: [`02-knapsack-memoization.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/02-knapsack-memoization.cpp)

```cpp
vvi memo; // memo[idx][left_weight], -1 means "not computed yet"

int knapsack(int idx, int left_weight, const vi& w, const vi& v) {
    if(idx == (int) w.size())            // no items left
        return 0;

    int& res {memo[idx][left_weight]};
    if(res != -1)
        return res;

    // 1. Leave it
    int leave {knapsack(idx + 1, left_weight, w, v)};

    // 2. Take it (only if it fits)
    int take {};
    if(w[idx] <= left_weight)
        take = v[idx] + knapsack(idx + 1, left_weight - w[idx], w, v);

    return res = max(leave, take);
}
```

- The table has `N` rows (indices) and `limit + 1` columns (remaining weight `0 .. limit`).
- `-1` is a good "not computed" marker because every answer is `>= 0`.

### Where is the overlap?

Different sequences of choices can arrive at the **same state**. Example: 3 items, each of weight 1, capacity 2. Each node is `(idx, left)`. The two red nodes are **the same sub-problem** reached by two different paths ("take A, leave B" and "leave A, take B"):

```mermaid
graph TD
    R["(0, 2)"] -->|leave| L1["(1, 2)"]
    R -->|take| T1["(1, 1)"]
    L1 -->|leave| LL["(2, 2)"]
    L1 -->|take| LT["(2, 1)"]
    T1 -->|leave| TL["(2, 1)"]
    T1 -->|take| TT["(2, 0)"]

    classDef same fill:#ffd6d6,stroke:#d33,color:#000;
    class LT,TL same;
```

Everything below `(2, 1)` is computed **once** with memoization, instead of twice. With many items the saving is enormous.

---

## 6. Complexity

> In DP: **time = (complexity of the arguments, i.e. the number of states) × (complexity of the body of one call)**

### Why is the number of states `O(N·W)`?

The state is `(idx, left_weight)`:

- `idx` takes values `0 .. N-1` (plus `N` for the base case) ⇒ about **`N`** different values.
- `left_weight` takes values `0 .. W` ⇒ **`W + 1`** different values.
- Each **pair** is a different state and is computed **at most once** (the second time it is a table lookup).
- So the number of states is at most `N × (W + 1) = O(N·W)`. We don't need to count the states that are really reachable: this upper bound is the table size.

The **body** of one call does a constant amount of work (2 sub-calls counted as `O(1)` because they are memoized, one `max`, one comparison) ⇒ `O(1)`.

**Total time: `O(N·W) × O(1) = O(N·W)`.**

### Memory

|Part|Complexity|
|---|---|
|The memo table `N × (W + 1)`|**`O(N·W)`**|
|Max recursion depth (one call per index)|**`O(N)`**|

The recursion depth is `O(N)` because each call moves `idx` up by 1, so at most `N` calls are active at once. It doesn't depend on `W`.

**How can we optimize the memory to `O(W)`?** 💡 Hint: look at the recurrence again. The values of row `idx` are computed **only from row `idx + 1`**, never from rows further away. So we don't need to keep all the rows, only one or two. 

---

## 10. The SPOJ problem

[SPOJ KNAPSACK](https://www.spoj.com/problems/KNAPSACK/) is exactly the 0/1 knapsack:

- **Input:** `S N` (capacity and number of items), then `N` lines of `size value`.
- **Output:** the maximum total value.
- **Constraints:** `1 <= S <= 2000`, `1 <= N <= 2000`.


My accepted solution: [`spoj-knapsack.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/misc/spoj-knapsack.cpp). It is the memoization above, and [`02-knapsack-memoization.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/01-dp-take-or-leave/00-knapsack/02-knapsack-memoization.cpp).

With the maximum input (`2000 × 2000`) the table has `2000 × 2001 ≈ 4 million` ints (about 16 MB) and the recursion depth is at most `2000`, both fine. On random maximum-size input the 3 DP versions ran in under 0.1 s here.

> If the values were big, use `long long` for the table and the result (the sums can pass the `int` range).

---

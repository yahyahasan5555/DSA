# DP 01: Introduction (Fibonacci → Dynamic Programming)

Lecture notes + C++ code.

> 📌 **Convention used everywhere in this lesson:** `Fib(0) = Fib(1) = 1`. So our `Fib(n)` is the usual math `F(n+1)` (`F(0)=0, F(1)=1`). Example: our `Fib(80) = 37889062373143906` is the usual `F(81)`.
---

## 1. Fibonacci sequence

How can we add more terms to the sequence `1 1 2 3 5 8 ...`?

- The next value is the **sum of the previous two terms**: `5 + 8 = 13`, then `8 + 13 = 21`, then `13 + 21 = 34`, and so on.
- Mathematically:

```
Fib(n) = Fib(n-1) + Fib(n-2)
```

- We call this a **recurrence**.
- Recursion always needs a **base case**. Since we depend on the previous **TWO** terms, we need **TWO** base cases: `Fib(0) = Fib(1) = 1`.

Code: [`00-fib-recursive.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/00-dp-intro/00-fib-recursive.cpp)

```cpp
ll fib(int n) {
    if(n <= 1) // includes the 2 base cases
        return 1;

    return fib(n - 1) + fib(n - 2);
}
```

> ⚠️ **Overflow:** with `int` the answer stops fitting at `Fib(46) = 2971215073` (the biggest that fits is `Fib(45) = 1836311903`). With `long long` the biggest is `Fib(91) = 7540113804746346429`. Use `ll` for the return type.

---

## 2. Recursion high-level tracing

There are 2 ways to trace a recursion:

|Way|Notes|
|---|---|
|**Complete tracing** (draw the whole call tree)|very slow, but useful for beginners|
|**High-level tracing**|what you should eventually do. Very fast|

Steps of the high-level tracing:

1. **Verify the base cases.**
2. Be able to determine the **expected answer** of `f(some parameters)`, e.g. logically.
3. Trace **EVERY line of code ONLY ONCE**.
4. Whenever you reach a recursive sub-call, **replace it with its expected answer** (don't trace inside it).

**Example:** trace `fib(4)`.

1. Base cases: `fib(0) = fib(1) = 1` ✔️
2. We expect `fib(3) = 3` and `fib(2) = 2` (from the sequence `1 1 2 3 5`).
3. The only line that runs is `return fib(3) + fib(2)`. Replace the calls by their answers: `3 + 2 = 5` ✔️, which is the expected `fib(4)`.

We didn't open any sub-call. That is the whole idea: **trust the recursion**, check only the current level.

---

## 3. What is the problem with Fib(80)?

We verified that `fib(n)` is **correct**, but `fib(80)` takes **forever** (about 2 years, see the estimate below). 

### Root cause analysis (RCA)

- **Root cause analysis** is the process of discovering the **root causes** of problems in order to find the right solutions.
- Strong RCA is one of the key skills of senior engineers: don't patch the symptom (a faster machine, a faster language), find **why** it is slow.
- Let's draw the complete call tree for `fib(5)` to get insights. The **same color** = the **same** sub-problem:

```mermaid
graph TD
    A5["fib(5)"] --> A4["fib(4)"]
    A5 --> A3a["fib(3)"]
    A4 --> A3b["fib(3)"]
    A4 --> A2a["fib(2)"]
    A3b --> A2b["fib(2)"]
    A3b --> A1a["fib(1)"]
    A2b --> A1b["fib(1)"]
    A2b --> A0a["fib(0)"]
    A2a --> A1c["fib(1)"]
    A2a --> A0b["fib(0)"]
    A3a --> A2c["fib(2)"]
    A3a --> A1d["fib(1)"]
    A2c --> A1e["fib(1)"]
    A2c --> A0c["fib(0)"]

    classDef three fill:#ffd6d6,stroke:#d33,color:#000;
    classDef two fill:#d6e8ff,stroke:#36c,color:#000;
    class A3a,A3b three;
    class A2a,A2b,A2c two;
```

`fib(3)` is computed **2 times** and `fib(2)` **3 times**, each time from scratch.

### Sub-calls repetition

For a bigger tree, `fib(6)` (measured with [`01-fib-count-recomputations.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/00-dp-intro/01-fib-count-recomputations.cpp)):

|Sub-call|Times it is called|
|---|---|
|`fib(6)`, `fib(5)`|1|
|`fib(4)`|**2**|
|`fib(3)`|**3**|
|`fib(2)`|**5**|
|`fib(1)`|8|
|`fib(0)`|5|

- The counts `1, 1, 2, 3, 5, 8` are **Fibonacci numbers themselves**. In general, for `k >= 1`, `fib(k)` is called `Fib(n - k)` times while computing `fib(n)`.
- **Recalculation is definitely a bad thing**, and it indicates inefficiency.

### Experiment: how many times is `Fib(10)` recomputed for `Fib(40)`?

```cpp
int cnt {};
ll fib(int n) {
    if(n <= 1)
        return 1;

    cnt += (n == 10);
    return fib(n - 1) + fib(n - 2);
}

// fib(40); cout << cnt;     // 1346269
```

Output: **`1346269`** times (it equals `Fib(30)`, matching the rule above). We compute the **same small problem more than a million times**.

The file [`01-fib-count-recomputations.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/00-dp-intro/01-fib-count-recomputations.cpp)

### How many nodes are in the recursion tree?

- A **quick upper bound** is `O(2^n)`: imagine a full binary tree where each node has 2 children. 
- For `Fib(50)` that bound is `2^50 = 1,125,899,906,842,624`.
- The **real** number of calls is `2 * Fib(n) - 1`. It grows like `1.618^n` (the golden ratio `φ`), which is smaller than `2^n` but still **exponential**:

|n|`2^n` (bound)|real calls `2·Fib(n) − 1`|
|---|---|---|
|10|1,024|177|
|40|1,099,511,627,776|331,160,281|
|50|1,125,899,906,842,624|40,730,022,147|

### The fix

> Suggest a simple idea to get rid of the root cause.

We need to **avoid recalculation**. We can **store the results of the sub-calls and reuse them**.

---

## 4. Memoization (top-down)

Code: [`02-fib-memoization.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/00-dp-intro/02-fib-memoization.cpp)

```cpp
constexpr int MAX {90};   // max input 'n'
ll memo[MAX + 1];         // -1 means "not computed yet"

ll fib(int n) {
    if(n <= 1)            // includes the 2 base cases
        return 1;

    ll& res {memo[n]};    // a reference to the cell
    if(res != -1)         // already computed
        return res;

    return res = fib(n - 1) + fib(n - 2);
}

int main() {
    memset(memo, -1, sizeof(memo));

    cout << fib(8)  << '\n';  // 34
    cout << fib(1)  << '\n';  // 1
    cout << fib(20) << '\n';  // 10946
    cout << fib(80) << '\n';  // 37889062373143906
    cout << fib(80) << '\n';  // same, answered directly from the table
}
```

Now `fib(80)` is instant, because the time is only **`O(N)`**. ✅

### Notes about this code

- **`ll& res {memo[n]}`** is a reference to the cell, so we write the lookup, the check and the store with a single index expression.
- The table must be **initialized to a value that can't be a real answer**. Here every answer is `>= 1`, so both `-1` and `0` work.
- **Why `memset(..., -1, ...)`?** (the question in the notes)
    - `memset` sets **bytes**. Writing `0xFF` in all 8 bytes of a `long long` gives exactly `-1`. So `memset` only works for **`0` and `-1`**. `memset(memo, 1, ...)` would give `0x0101010101010101`, not `1`.
    - Is it **faster** than `fill`? Not really: for `0` / `-1` the compiler usually turns `fill` into a `memset` anyway. The real differences are that `fill` is **type-safe**, works with **any value**, and with `memset` you can pass a wrong size by mistake. Both are `O(size)`. Use `fill` unless you need the C-style call.
- The second `fib(80)` doesn't compute anything: it is a table lookup, `O(1)`.

---

## 5. Top-down vs bottom-up

- Recursion is a **top-down** approach: we start from the main problem `Fib(n)` and recurse on the sub-problems `Fib(n-1)` and `Fib(n-2)`.
- Logically, there should be a **bottom-up** approach by reversing the direction: start from the **bottom (base cases)** and **build up**.
- **Why bottom-up?** Recursion has several issues, such as the **stack depth limit** (a deep recursion can crash; e.g. `fib_memo(1000000)` would need a million nested calls).

### Tabulation (bottom-up)

Code: [`03-fib-tabulation.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/00-dp-intro/03-fib-tabulation.cpp)

```cpp
vector<ll> fib_table(int n) {
    vector<ll> table(max(n + 1, 2));
    table[0] = table[1] = 1;                  // the base cases

    for(int i {2}; i <= n; ++i)
        table[i] = table[i - 1] + table[i - 2];

    table.resize(n + 1);
    return table;
}
```

Output (first and last lines):

```
Fib of 0 = 1
Fib of 1 = 1
Fib of 2 = 2
Fib of 3 = 3
...
Fib of 79 = 23416728348467685
Fib of 80 = 37889062373143906
```

Build order: `arr[0] = 1`, `arr[1] = 1`, `arr[2] = arr[0] + arr[1] = 2`, `arr[3] = arr[2] + arr[1] = 3`, and so on. Again **O(N)** memory for `N + 1` values.

---

## 6. Bottom-up improvement: `O(1)` memory

- Both previous approaches (memoization and tabulation) are **`O(N)` time and `O(N)` memory**.
- There is an interesting property of bottom-up approaches: **sometimes we can find ways to reduce the memory**.
- **Observe:** `Fib(i)` only depends on the **last 2 values**. So there is no need to keep the whole table.

Code: [`04-fib-tabulation-o1-memory.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/03-dynamic-programming/00-dp-intro/04-fib-tabulation-o1-memory.cpp)

```cpp
ll fib(int n) {
    if(n < 0)
        throw invalid_argument("n should be at least 0");

    if(n <= 1)
        return 1;

    ll prev2 {1}, prev1 {1}, cur {};
    for(int i {2}; i <= n; ++i) {
        cur = prev1 + prev2;
        prev2 = prev1;      // slide the window
        prev1 = cur;
    }

    return cur;
}
```

Start with `a = 1, b = 1`, then iterate `N` times: **`O(N)` time and `O(1)` memory**.

**Why can't we do this with memoization?** The recursion goes from the top, so we don't know which values will not be needed again. In the bottom-up order we know exactly when a value is dead: after it has been used for the next two states.

### Summary of the 3 approaches

||Plain recursion|Memoization|Tabulation|Tabulation `O(1)`|
|---|---|---|---|---|
|Direction|top-down|**top-down**|**bottom-up**|bottom-up|
|Time|`O(1.618^n)`|`O(n)`|`O(n)`|`O(n)`|
|Memory|`O(n)` stack|`O(n)` table + `O(n)` stack|`O(n)`|**`O(1)`**|
|Stack overflow risk|yes|yes|**no**|**no**|

> Congrats! 🎉 You just learned what **Dynamic Programming** is. The three codes that work in `O(N)` time are all DP.

---

## 7. Dynamic Programming (DP)

Applying DP on a problem means we have:

1. **A recursive problem**: hence sub-problems.
    - e.g. `Fib(40)` and its 2 major sub-problems `Fib(39)` and `Fib(38)`.
    - Usually, **you have to formulate it yourself** as a recursive problem. This is the hard part.
2. **An overlap in the sub-problems** (sub-problem recomputation).
    - The tree of `Fib(40)` repeats calculating `Fib(10)` **1,346,269** times.
3. **The total number of states can be saved in memory.**
    - `Fib(40)` only needs an array of **41** cells.

If the sub-problems overlap, the **states form a DAG**, not a tree. Here are the states of `Fib(5)` (each state is drawn **once**, so only 6 nodes instead of 15 calls):

```mermaid
graph LR
    5["5"] --> 4["4"]
    5 --> 3["3"]
    4 --> 3
    4 --> 2["2"]
    3 --> 2
    3 --> 1["1"]
    2 --> 1
    2 --> 0["0"]
```

DP = **compute each node of this graph once**, in an order where the dependencies come first.

### Where do we use DP? (context)

- **Optimization problems:** minimize or maximize some function `F`.
- **Counting:** the number of ways to do something.
- **Sequence terms** such as the Fibonacci recurrence.

---

## 8. Implementing DP: memoization vs tabulation

There are 2 ways. **The common key: build the sub-problems and store them in some array / hash table.**

||**Memoization** (NOT _Memorization_)|**Tabulation**|
|---|---|---|
|Direction|**top-down**: write the code recursively, from `F(n)` to the sub-problems|**bottom-up**: start from the sub-problems to build the higher problems|
|Fib example|`Fib(40)` computes `Fib(39)` and `Fib(38)`|start with `arr[0] = arr[1] = 1`, then `arr[2] = arr[0] + arr[1] = 2`, `arr[3] = arr[2] + arr[1] = 3`, ...|
|Pros|**easier and more logical** (the focus of the course); computes only the states that are really needed|avoids the recursion problems; better **locality of reference**|
|Cons|the classical recursion problems: **1) auxiliary space 2) stack depth limit**|you must find a valid order of the states (the dependencies first)|
|Memory|`O(n)` table|`O(n)` table, but in some cases **analysis can reduce the memory a lot** (as in `O(1)` Fib)|

> **Locality of reference:** a loop that fills an array from left to right touches **neighbouring memory**, which the CPU cache loves. Recursion jumps around and adds the cost of function calls.

**Tabulation memory improvement:** we only depend on the last 2 values. Start with `a = 1, b = 1`, iterate `N` times ⇒ `O(1)` memory and `O(N)` time.

---

## 9. Complexity of DP

The calculation of DP complexity is usually **systematic**.

### Memory

- Memory complexity = the **size of the table you reserve**.
- With memoization, there is also the **auxiliary space** (the recursion stack). It is less than the table size, so we usually **ignore it** in the calculations.
- In Fibonacci: **`O(n)`** memory.

### Time: a rule of thumb that usually works

```
Time = (number of different states / arguments) × (cost of the body of ONE call)
```

- Any recursive call inside the body is counted as `O(1)` (it is memoized: either a lookup, or computed once and counted in its own state).
- **In Fibonacci:**
    - the arguments are up to `O(N)` different values
    - the body, ignoring the recursive calls, is `O(1)`
    - total `O(N * 1) = O(N)`

### Example

Imagine a memoized function `f(n, m)` with 2 integers, whose body does `log(m)` iterations, and in each iteration makes some recursive calls.

|Part|Complexity|
|---|---|
|Memory|`O(n·m)` for a 2D table `arr[n][m]`|
|Number of states (arguments)|`O(n·m)`|
|Body of a single call|`O(log m)`|
|**Total time**|**`O(n · m · log m)`**|

**Why take this approach for the time complexity?** Drawing the call tree of a DP function is hopeless (it is exponential before memoization). Counting **states × work per state** is simple. It will make more sense when we meet more complex tabulation examples.

---

## 10. Non-candidate DP cases

DP needs **overlapping** sub-problems. Think of the recursive calls as one of:

|Kind of calls|Example|DP useful?|
|---|---|---|
|**Single** call|factorial, binary search, `3n+1`|❌ nothing can repeat|
|**Disjoint** (separate) sub-problems|height of a binary tree|❌ every sub-problem is solved once|
|**Overlapping**|Fibonacci|✅|

- **Tail recursion** (like factorial, binary search, `3n+1`) is a **single** recursive call. With a single call we can't have repeated sub-calls, so memoizing it is useless.
- **Height of a binary tree:** usually, **we don't use DP with trees**. There are several branches in the recursive calls, but **no repeated sub-problems** (each subtree is visited once).
- **DFS on big graphs:** usually **no**.
    - Because of cycles, we need an array to mark the nodes as **visited**.
    - **DP is not used with cyclic problems**: DP needs the states to form a DAG (a state must not depend on itself, even indirectly), as in the Fibonacci state graph above.
    - If you tried it, the _visited_ array would have to be part of the memoized **state**, which is usually **HUGE** for memory.
    - This is a tricky part. We may revisit it later.
    - There are advanced exceptions you may meet in competitive programming.

---
## 11. That's all, seriously! 😄
---

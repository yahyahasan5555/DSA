# Graph Theory 03: Topological Sort

Lecture notes + C++ code + homework.

| File                                                                                                                                            | What it has                                                                |
| ----------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| [`00-kahn-algorithm.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/03-topological-sort/00-kahn-algorithm.cpp) | Kahn's algorithm (BFS on in-degrees)                                       |
|                                                                                                                                                 |                                                                            |
| Homework table(below).                                                                                                                          | LeetCode solutions (in my [PS repo](https://github.com/yahyahasan5555/PS)) |
|                                                                                                                                                 |                                                                            |

---

## 1. Course prerequisites graph

- Prerequisites are represented as a **Directed Acyclic Graph (DAG)**: each **node is a course**, and the **edges are the dependencies** between courses.
- `A -> B` means course **B needs A** (take `A` first).
- Clearly, **we can't have cycles**: if `A` needs `B` and `B` needs `A`, we can never start either of them.

```mermaid
graph LR
    0((0)) --> 3((3))
    1((1)) --> 2((2))
    3 --> 4((4))
    2 --> 4
    4 --> 5((5))
```

We will use this graph in the examples below.

---

## 2. Topological ordering

- Simply, an order of the courses that **satisfies every edge**.
- Formally: an ordering of the vertices such that for **every directed edge `(u, v)`**, `u` comes **before** `v`.
- It exists **if and only if** the graph is a **DAG**.
- It is usually **not unique**. For the graph above, all of these are valid:

```
0 1 3 2 4 5
0 1 2 3 4 5
1 2 0 3 4 5
```

**Goal:** given a DAG, list one valid ordering of the nodes. There are 2 algorithms, both `O(V + E)`:

|Algorithm|Idea|
|---|---|
|**Kahn's algorithm**|based on the node's **in-degree** (number of incoming edges)|
|**DFS algorithm**|based on a simple observation about when DFS calls **finish**|

---

## 3. Kahn's algorithm

### The idea

Can you find a single node that is **certain to be first** in a valid output?

Yes: a node with **in-degree 0**. It has no prerequisites.

### Correctness

**Claim:** a (non-empty) DAG has at least one vertex with **in-degree 0** and at least one vertex with **out-degree 0**.

**Proof:** suppose every vertex has an incoming edge. Start anywhere and keep walking **backwards** along incoming edges. We never get stuck, and there are only `V` vertices, so some vertex must repeat. That is a **cycle**, a contradiction. (For out-degree 0, walk **forwards**.)

So:

1. We can always find a node with in-degree 0.
2. Output it and **remove** it.
3. The remaining sub-graph is **still a DAG** (removing nodes can't create a cycle).
4. Repeat until the graph is empty.

This simple and logical algorithm is a **greedy** algorithm (we will study greedy later):

- We have a problem.
- We apply an operation that **reduces it to a sub-problem of the same type** (still a DAG).
- We repeat the process. In a graph of `N` nodes, after `N` operations nothing is left.

### Removing a node efficiently

> **Important algorithmic lesson:** the same idea can be implemented in several ways. Don't be mechanical!

- Literally removing a node needs **re-indexing** a whole new graph.
- We could use a **visited array** to mark the removed nodes. It is not very useful here, but we will use this trick later.
- All we really need is the **in-degrees**: removing a node just means **decreasing the in-degree of its neighbours**.

### The algorithm (queue)

1. Compute the **in-degree** of every node.
2. Create a **`ready`** queue and add all the nodes with in-degree `0`.
3. While the queue is not empty:
    - **Pop** a node. All its prerequisites are satisfied, so add it to the ordering.
    - For each neighbour, **remove the edge**: decrease its in-degree by `1`.
    - If the neighbour's in-degree becomes `0`, it is **ready**: push it.
4. If the ordering has fewer than `N` nodes, there is a **cycle**.

### Code

Code: [`00-kahn-algorithm.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/03-topological-sort/00-kahn-algorithm.cpp)

```cpp
using Graph = vector<vector<int>>;

// Kahn's algorithm:
// returns a topological ordering, or an empty vector if there is a cycle.
vector<int> topological_sort(const Graph& graph) { // O(V + E)
    int sz {(int) graph.size()};

    // compute in-degrees
    vector<int> in_degree(sz);
    for(const auto& vec: graph)
        for(int node: vec)
            ++in_degree[node];

    // add the current nodes with in-degree 0 (start points)
    queue<int> ready;
    for(int node {}; node < sz; ++node)
        if(!in_degree[node])
            ready.push(node);

    vector<int> ordering; // result.
    while(!ready.empty()) {
        int cur {ready.front()};
        ready.pop();

        ordering.push_back(cur);
        for(int neighbor: graph[cur])
            if(!--in_degree[neighbor]) // all its prerequisites are done
                ready.push(neighbor);
    }

    // the result must contain all the nodes,
    // otherwise there is a cycle.
    if((int) ordering.size() != sz)
        ordering.clear(); // or throw an error

    return ordering;
}
```

### Trace on the example graph

Start: in-degrees of nodes `0..5` are `[0, 0, 1, 1, 2, 1]`, so `ready = [0, 1]`.

|Pop|Updated in-degrees|Queue after|Ordering|
|---|---|---|---|
|0|node 3: 1 → 0|1, 3|0|
|1|node 2: 1 → 0|3, 2|0 1|
|3|node 4: 2 → 1|2|0 1 3|
|2|node 4: 1 → 0|4|0 1 3 2|
|4|node 5: 1 → 0|5|0 1 3 2 4|
|5||(empty)|0 1 3 2 4 5|

---

## 4. Disconnected graphs and cycles

**Does the algorithm handle a disconnected DAG?** Clearly yes. Every component is itself a DAG, so the initial queue has **at least one node with in-degree 0 from each component**.

**What about cycles?**

- In a cycle like `1 -> 2 -> 3 -> 4 -> 1`, every node has in-degree **> 0** because of the cycle itself.
- None of them is ever pushed, and neither is any node **reachable from the cycle**.
- So at some point the algorithm **runs out of nodes** to add.

**How can we know there is a cycle?** (both checks are equivalent)

- Some in-degree values are still **> 0** at the end, or
- the ordering **doesn't have `N` nodes**.

---

## 5. Complexity of Kahn's algorithm

|Part|Time|Why|
|---|---|---|
|Compute the in-degrees|O(V + E)|iterates over the whole graph|
|Fill the initial queue|O(V)|iterates over the nodes|
|`while` loop|runs at most V times|each node is pushed **at most once**|
|Inner `for` loop|O(E) **in total**|aggregated over all the nodes (as in DFS / BFS)|
|**Total**|**O(V + E)**|with an adjacency list|

**Auxiliary space: O(V)** for the in-degree array, the queue (at most `V` nodes) and the result.

---

## 6. DFS algorithm (modified DFS)

Make a minor change to the DFS: **add a single line** that prints the node **just before the call ends**.

```
DFS(node):
    mark node as visited
    for each child of node:
        if child is not visited:
            DFS(child)
    print node            <- the only new line
```

What is the relationship between this output and topological order?

> **Theory:** in a **DAG**, this DFS (started from **every unvisited node**) prints the nodes in a **reversed topological order**. Reverse the output to get a valid ordering.

### Informal correctness: rooted tree

A rooted tree is a simple structure: **no cycles**, and DFS from the root uses **all the edges**.

```mermaid
graph TD
    0((0)) --> 1((1))
    0 --> 2((2))
    1 --> 4((4))
    1 --> 3((3))
    4 --> 7((7))
    2 --> 6((6))
    2 --> 5((5))
```

- For `Topological(0)` we can see **2 independent sub-problems**:
    - `Topological(1)` ⇒ `1 4 7 3`
    - `Topological(2)` ⇒ `2 6 5`
- Both sub-problems **depend on `0`**, so `0` must come first: `0`, then `1 4 7 3`, then `2 6 5`.
- The DFS builds exactly these sub-solutions.

**What is the recursion definition?** `DFS(i)` prints a **reversed** topological order of the (not yet printed) part reachable from `i`:

1. Call `DFS(child)` for each child. This prints the children's sub-solutions.
2. Then print `i`. It is printed **after** everything that depends on it, so after reversing it comes **before** them.

On this tree (children visited in the order drawn):

```
DFS output: 7 4 3 1 6 5 2 0
Reversed:   0 2 5 6 1 3 4 7      <- valid
```

### Informal correctness: DAG

In a DAG things are a bit more complicated, because the **same node can be reached from several paths**. The visited array makes sure it is processed only once. The rule still holds:

For every edge `u -> v`, **`v` finishes before `u`**. When `DFS(u)` looks at `v`:

|State of `v`|What happens|
|---|---|
|not visited|`DFS(v)` is called inside `DFS(u)`, so `v` finishes first|
|visited and **finished**|`v` was already printed, before `u`|
|visited and **still active**|that is a back edge, so a cycle. **Impossible in a DAG**|

So `v` is always printed before `u`, and after reversing, `u` comes before `v`. ✅

### LeetCode 210: Course Schedule II (DFS solution)

[Problem](https://leetcode.com/problems/course-schedule-ii/) · Code: [`leetcod-210.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-210.cpp)

`prerequisites[i] = [a, b]` means `b` must be taken before `a`, so the edge is `b -> a`. The DFS also **detects cycles**.

```cpp
using vi = vector<int>;
using Graph = vector<vi>;

void add_directed_edge(Graph& graph, int from, int to) {
    graph[from].push_back(to);
}

// Topological sort using DFS
class Solution {
private:
    // returns true in case there are cycles:
    bool dfs(int node, Graph& graph, vi& res_order, vi& start_time, vi& end_time, int& time) {
        start_time[node] = time++;

        for(int neighbor: graph[node]) {
            if(start_time[neighbor] == -1) {
                if(dfs(neighbor, graph, res_order, start_time, end_time, time))
                    return true; // my neighbor detected a cycle!
            } else if(end_time[neighbor] == -1) {
                // my neighbor started but still didn't finish, so this is a back edge:
                return true;
            }
        }

        res_order.push_back(node);
        end_time[node] = time++;
        return false; // no cycles
    }
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        Graph graph(numCourses);

        // build the graph:
        for(auto& vec: prerequisites)
            add_directed_edge(graph, vec[1], vec[0]);

        vi start_time(numCourses, -1), end_time(numCourses, -1), result;
        int time {1};
        for(int node {}; node < numCourses; ++node)
            if(start_time[node] == -1)
                if(dfs(node, graph, result, start_time, end_time, time))
                    return {};

        reverse(result.begin(), result.end()); // DFS gives the reversed order, so reverse it back.
        return result;
    }
};
```

**Time:** `O(V + E)` · **Auxiliary space:** `O(V)` (plus the `O(V + E)` graph we build).

---

## 7. Which ordering? Cycle detection

### Which ordering do we get?

- There can be **many** valid orderings.
- Each algorithm outputs **one of them**. It is not random: it depends on the order of the nodes and of the adjacency lists.
- In Kahn's algorithm, replacing the queue with a **min priority queue** gives the **lexicographically smallest** ordering. It costs `O(E + V log V)`.

```cpp
priority_queue<int, vector<int>, greater<int>> ready; // instead of queue<int>
int cur {ready.top()};                                // instead of ready.front()
```

Code: [`00-lexicographical-order.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/03-topological-sort/homework/00-lexicographical-order.cpp). On the example graph: queue gives `0 1 3 2 4 5`, priority queue gives `0 1 2 3 4 5`.

- We can also list **all** the possible orderings using **backtracking**: try **every** node that currently has in-degree 0, recurse, then undo the choice. There can be up to `V!` orderings, so this is only for small graphs.

```
all_orderings():
    if ordering has V nodes: print it, return
    for each unused node with in_degree 0:
        choose it (mark used, append, decrease its neighbours' in-degree)
        all_orderings()
        undo the choice
```

### Cycle detection

|Graph|How|
|---|---|
|**Undirected**|DFS / BFS with a visited array: reaching a visited node **other than through the edge we came from** means a cycle (a **back edge**)|
|**Directed**, Kahn|the ordering has **fewer than `N`** nodes|
|**Directed**, DFS|find a **back edge**|

With DFS on a directed graph, an edge to a **visited** node has **3 cases**: **forward**, **cross** and **back** edges. Only a **back edge** means a cycle: it points to a node that is still **active in the call stack**.

- Use `start_time[]` / `end_time[]` (or a `finished[]` flag): **visited but not finished = active**.
- Details: [DFS README, directed edge classification](https://github.com/yahyahasan5555/DSA/tree/main/Algorithms/02-graph-theory/01-dfs#directed-edge-classification).

---

## 8. Level-by-level topological sort

This is a **multi-source BFS on a directed graph**: all the nodes with in-degree 0 are the sources, and we process the queue **one level at a time**.

```
level = 0
while ready is not empty:
    repeat size(ready) times:          // exactly the current level
        pop a node, decrease its neighbours' in-degree, push the new zeros
    level++
```

- On the example graph the levels are `{0, 1}`, `{3, 2}`, `{4}`, `{5}`: **4 levels**.
- A node's level is the length of the **longest path** that ends at it, so **number of levels = number of nodes on the longest path** of the DAG.
- Courses in the same level don't depend on each other, so they can be taken **in the same semester** (LeetCode 1136).

### Minimum height trees

In a **tree** (undirected), we want the nodes that, when chosen as the **root**, give the **minimum height**.

- It is directly connected to the **tree diameter**: these roots are the **middle** of the longest path.
- Shrink the tree **level by level from its leaves** (degree = 1), like the level-by-level topological sort. We end at the **center**.
- There are always **1 or 2** centers: 1 if the diameter has an **even** number of edges, 2 if **odd**.

```mermaid
graph LR
    0((0)) --- 3((3))
    1((1)) --- 3
    2((2)) --- 3
    3 --- 4((4))
    4 --- 5((5))
```

Remove the leaves `0, 1, 2, 5`. Only `3` and `4` remain: they are the answer.

[LeetCode 310 - Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/) · Code: [`leetcod-310.cpp`](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-310.cpp)

```cpp
using vi = vector<int>;
using vvi = vector<vi>;
using Graph = vector<vi>;

void add_undirected_edge(Graph& graph, int from, int to) {
    graph[from].push_back(to);
    graph[to].push_back(from);
}

class Solution {
public:
    vi findMinHeightTrees(int n, vvi& edges) {
        if(n == 1)
            return {0}; // special case.

        Graph graph(n);
        vi in_degree(n); // undirected, so this is just the degree

        // implement the graph and increment nodes' in-degree
        for(auto& vec: edges)
            add_undirected_edge(graph, vec[0], vec[1]),
            ++in_degree[vec[0]],
            ++in_degree[vec[1]];

        queue<int> q;
        // add the leaves only (leaf has in-degree = 1)
        for(int node {}; node < n; ++node)
            if(in_degree[node] == 1)
                q.push(node);

        int cnt_roots {n}; // initially all the nodes can be valid roots, then will decrement level-by-level:
        while(cnt_roots > 2) {
            int level_sz {(int) q.size()};
            // remove the leaves from cnt_roots because they cannot be valid roots:
            cnt_roots -= level_sz;

            while(level_sz--) { // level-by-level
                int cur {q.front()}; q.pop();

                for(int neighbor: graph[cur])
                    if(--in_degree[neighbor] == 1) // became a leaf after removing its link with 'cur'? add it
                        q.push(neighbor);
            }
        }

        // now the answer size can be either 1 or 2 nodes only
        // (1 if the diameter has an even number of edges, 2 if odd)
        vi res;
        while(!q.empty())
            res.push_back(q.front()),
            q.pop();

        return res;
    }
};
```

**Time and space:** `O(V)` (a tree has `V - 1` edges).

---

## 9. Problems / Homework

|#|Problem|Idea|Solution|
|---|---|---|---|
|1|Lexicographically smallest ordering|Kahn with a **min priority queue**|[00-lexicographical-order.cpp](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/03-topological-sort/homework/00-lexicographical-order.cpp)|
|2|[LeetCode 210 - Course Schedule II](https://leetcode.com/problems/course-schedule-ii/)|DFS post-order, then reverse; back edge = cycle|[leetcod-210.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-210.cpp)|
|3|[LeetCode 1136 - Parallel Courses](https://leetcode.com/problems/parallel-courses/)|level-by-level Kahn: the answer is the number of levels|[leetcod-1136.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-1136.cpp)|
|4|[LeetCode 444 - Sequence Reconstruction](https://leetcode.com/problems/sequence-reconstruction/)|the ordering is **unique** iff the queue never has more than 1 node|[leetcod-444.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-444.cpp)|
|5|[LeetCode 310 - Minimum Height Trees](https://leetcode.com/problems/minimum-height-trees/)|peel the leaves level by level until 1 or 2 nodes remain|[leetcod-310.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-310.cpp)|
|6|[LeetCode 329 - Longest Increasing Path in a Matrix](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/)|the grid is an implicit DAG (smaller → larger): count the levels|[leetcod-329.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-329.cpp)|
|7|[LeetCode 2050 - Parallel Courses III](https://leetcode.com/problems/parallel-courses-iii/)|`finish[v] = time[v] + max(finish[u])` in topological order|[leetcod-2050.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-2050.cpp)|

---

## Summary

- A **topological ordering** puts `u` before `v` for every edge `u -> v`. It exists **iff** the graph is a **DAG**.
- **Kahn:** repeatedly take a node with **in-degree 0**. `O(V + E)` time, `O(V)` auxiliary space. Fewer than `N` nodes in the result means a **cycle**.
- **DFS:** add each node when its call **finishes**, then **reverse**. A **back edge** means a cycle.
- **Min priority queue** ⇒ lexicographically smallest order. **Backtracking** ⇒ all orders.
- **Level-by-level** Kahn ⇒ longest path in a DAG. **Peeling leaves** ⇒ the center of a tree.
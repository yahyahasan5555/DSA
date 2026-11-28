# Graph Theory 02: BFS (Breadth-First Search)

Lecture notes + C++ code + homework.

| File                                                                                                                             | What it has                                   |
| -------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------- |
| [`00-bfs-v1.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/02-bfs/00-bfs-v1.cpp)               | BFS v1: one queue, the levels are mixed in it |
| [`01-bfs-v2-levels.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/02-bfs/01-bfs-v2-levels.cpp) | BFS v2: processes the graph level by level    |

---

## 1. Graph traversal

Given a graph of `N` nodes, we want to **visit the nodes**. There are 2 main traversal algorithms: **DFS** and **BFS**.

**Applications in graph theory:** reachability, finding connected components, detecting cycles in an undirected graph, bipartite test.  
**Real life:** anything that involves traversing a graph: web crawling, garbage collection, social networks, ...

---

## 2. What is BFS?

Similar to DFS, BFS is a traversal algorithm for (un)directed graphs.

- **DFS** explores a direction **as deeply as possible**.
- **BFS** explores **level by level**.

### What is the level of a node?

> The **level** of a node = the **shortest path (SP)** from the starting node to it, measured in the **number of edges**.

Example graph, BFS from node `0`:

```mermaid
graph TD
    0((0)) --- 1((1))
    0 --- 2((2))
    1 --- 3((3))
    2 --- 3
    3 --- 4((4))
    2 --- 5((5))
    4 --- 5
```

|Level|Nodes|Meaning|
|---|---|---|
|0|`0`|the start|
|1|`1, 2`|1 edge from the start|
|2|`3, 5`|2 edges from the start|
|3|`4`|3 edges from the start|

BFS discovers the nodes in exactly this order: all of level 0, then all of level 1, then level 2, ...

### The algorithm

```
BFS(start):
    len[all nodes] = INF          // INF = "not visited yet"
    len[start] = 0;  push start into the queue
    while the queue is not empty:
        cur = pop the front
        for each neighbour of cur:
            if len[neighbour] == INF:          // never visited
                len[neighbour] = len[cur] + 1  // one level deeper
                push neighbour into the queue
```

- The **queue** (FIFO) is what makes it level by level: older nodes (the upper levels) are processed first.
- The **`len` array** does two jobs: it is the **visited array** (`INF` = not visited) and it stores the **shortest path** to each node.
- `len[node]` stays `INF` if the node is **not reachable** from the start.

---

## 3. The two versions

### V1: one queue

Code: [`00-bfs-v1.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/02-bfs/00-bfs-v1.cpp)

```cpp
vector<int> bfs(const Graph& graph, int start) {
    vector<int> len(graph.size(), OO);
    queue<int> q;

    q.push(start);
    len[start] = 0; // start node always at level 0

    while(!q.empty()) {
        int cur {q.front()};
        q.pop();

        for(int neighbor: graph[cur]) {
            if(len[neighbor] == OO) { // Never visited
                q.push(neighbor);
                len[neighbor] = len[cur] + 1;
            }
        }
    }
    return len;
}
```

### V2: level by level

Code: [`01-bfs-v2-levels.cpp`](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/02-bfs/01-bfs-v2-levels.cpp)

Before processing a level, `sz = q.size()` is the **exact number of nodes in that level**. We pop exactly `sz` nodes, and everything they add is the next level.

```cpp
int levels {};
int sz {1};                       // the number of nodes in the current level

while(!q.empty()) {
    while(sz--) {                 // process exactly this level
        int cur {q.front()};
        q.pop();
        // ... same inner loop as V1 ...
    }
    sz = (int) q.size();          // now the queue has exactly the next level
    ++levels;
}
```

> `while(sz--)` ends with `sz = -1`, but it is reset by `sz = q.size()` right after the loop, so it is fine.

Output on the example graph (the file prints each level):

```
Level 0: 0
Level 1: 1 2
Level 2: 3 5
Level 3: 4
```

### V1 vs V2

||V1|V2|
|---|---|---|
|Idea|one loop, one queue|an outer loop per level + an inner loop|
|The queue holds|the remaining nodes of the **current level** and some nodes of the **next level**|**exactly one level**: the whole level, before (and after) processing it|
|Best for|most problems|when you need to **know the level** while processing (count levels, stop at a level, print level by level)|

Both give the same `len` array.

---

## 4. BFS properties

- Each node has **3 statuses** (white, gray, black in CLRS):

|Status|Meaning|
|---|---|
|**White**|not visited so far|
|**Gray**|visited, but **still in the queue**|
|**Black**|visited **and processed** (popped). At this moment its `len` is the **shortest path**|

- The queue always has **unique nodes**, because we only add non-visited nodes (each node enters at most once).
- Queue content:
    - **V1:** either the nodes of the current level (fully or partially), or the remaining nodes of the current level plus some nodes of the next level.
    - **V2:** the whole level only, before/after processing a level.
- **Edge property.** Assume an edge `(u, v)` and `level(u) = 5`:
    - If `v` is **just visited from `u`**, then `level(v) = level(u) + 1 = 6`.
    - If `v` is **already visited**, then `level(v) <= level(u) + 1`: it is on the **same level or a lower level, or exactly one level deeper**.
    - In all cases: **`level(v) <= level(u) + 1`** (a node can never be 2 or more levels deeper than its neighbour).

> Example of "already visited, one level deeper": in the graph above, node `3` is discovered from node `1` (level 2). Later, when node `2` (level 1) is processed, `3` is already visited and `level(3) = 2 = level(2) + 1`.

---

## 5. Shortest paths

As BFS adds the nodes level by level, the **BFS tree** (each node and the node that discovered it) represents the **shortest paths** from the start node to every other node.

To **print** a path, store the **parent** of each node (the node that discovered it), then walk back from the target:

```cpp
vector<int> bfs(const Graph& graph, int start, vector<int>& parent) {
    vector<int> len(graph.size(), OO);
    parent.assign(graph.size(), -1);                 // -1 = no parent (the start, or not reachable)
    queue<int> q;

    q.push(start);
    len[start] = 0;

    while(!q.empty()) {
        int cur {q.front()};
        q.pop();

        for(int neighbor: graph[cur]) {
            if(len[neighbor] == OO) {
                q.push(neighbor);
                len[neighbor] = len[cur] + 1;
                parent[neighbor] = cur;              // cur discovered neighbor
            }
        }
    }
    return len;
}

vector<int> get_path(const vector<int>& parent, int target) {
    vector<int> path;
    for(int cur {target}; cur != -1; cur = parent[cur])
        path.push_back(cur);                         // target -> ... -> start
    reverse(path.begin(), path.end());               // start -> ... -> target
    return path;
}
```

Call `get_path` only if `len[target] != OO` (the target is reachable).

> BFS gives the shortest path **in the number of edges**, so it works for **unweighted** graphs (every edge costs 1). For weighted graphs we need another algorithm (Dijkstra).

---

## 6. Complexity

### Time: O(V + E)

- We only add **non-visited** nodes to the queue, so every node is pushed once: **O(V)** in total.
- For each node we scan its neighbours, so all the neighbour scans together cost **O(E)**.
- Total **O(V + E)** (with an adjacency list). Same logic as DFS.

### Memory: O(V)

The memory comes from 2 places, and **both are O(V)**:

|Part|Size|Why|
|---|---|---|
|the `len` array (visited + shortest path)|**V**|one value per node|
|the **queue**|up to **V** in the worst case|each node enters at most once, and the queue holds a whole level (or two) at a time|



**What if there is no visited array / result vector?** (for example in a **rooted tree**, where it is enough to skip the parent, so there is nothing else to remember.) The `len`/visited array is gone, but the **queue is still there**. Its size is the **width of the tree** (the largest level), so in the worst case it is still **O(V)**. I measured the maximum queue size for `V = 100,000`:

|Tree|Max queue size|Why|
|---|---|---|
|**Star** (one root, all the others are its children)|**99,999**|one huge level|
|**Complete binary tree**|**50,000**|the last level has half of the nodes|
|**Chain** (a path)|**1**|every level has one node|

So the queue's memory is the **maximum level width**, which is `O(V)` in the worst case (a chain is the best case for BFS, but it is the **worst case for DFS**, whose stack is as deep as the tree). For a general graph (with cycles) you **can't remove** the visited array: BFS would loop forever.

---

## 7. Correctness (informal)

Proving V2 is easier, because the levels are clearly built in order.

- We start with the root at `len[root] = 0`.
- The root is the first node popped, and its `M` neighbours are added with `len = 1`.
    - Clearly, no other node can have a shortest path of 1.
    - Now the queue has **exactly `M` nodes** of level 1.
- As we pop from the queue `M` times, the nodes of the current level are removed completely.
- As we add the neighbours of the nodes of level 1, **all the nodes of level 2** are now in the queue, and so on.
- If a node is visited before, then we already know a **shorter (or equal) path** for it, so we don't update it.

---

## 8. BFS vs DFS

Like DFS, BFS traverses a graph, so it solves the same traversal problems (e.g. connected components). **Contrary to DFS, BFS finds the shortest paths in unweighted graphs** (DFS doesn't guarantee that).

||DFS|BFS|
|---|---|---|
|Code|a few lines of recursive code|a bit longer, **iterative** with a queue|
|Avoiding cycles|a **visited array** (not needed for trees)|the **`len` array** (also gives the shortest path)|
|Uses|the **built-in call stack** (small): it can overflow on deep graphs. We can write an iterative version with our own stack|a **queue**|
|Time|O(E + V)|O(E + V)|
|Memory|O(V)|O(V)|
|Shortest path (unweighted)|**no**|**yes**|
|Weak point|very deep graphs (stack)|wide / dense graphs (the queue gets big)|

> **In a DAG** there are no cycles, so there is no infinite loop, but a node may still be reached twice (`1 -> 2 -> 3` and `1 -> 4 -> 3`). Without a visited array, node `3` would be processed twice, so the visited array still saves work.

### DFS or BFS?

This is a hard question and an area of debate. We need to know the graph's properties: **size, density, ...**

- In **large dense graphs**, both may have big computational problems.
- In BFS, **if the target exists at a reasonable depth**, use it.
- In a **dense, wide** graph, BFS keeps adding a lot of nodes: **memory concern**.
- **Be careful about DFS**: it can exhaust the built-in stack. We may use **IDDFS** to limit the depth.
- DFS might be more suitable for a **general graph search**.
- DFS is more friendly to use in a **distributed environment**.

---

## 9. Homework

### Problem 1 (not on LeetCode)

|#|Problem|Solution|
|---|---|---|
|1|Print path|[00-print-path.cpp](https://github.com/yahyahasan5555/DSA/blob/main/Algorithms/02-graph-theory/02-bfs/homework/00-print-path.cpp)|

### Problem 2 (LeetCode)

| #   | Problem                                                                                                                     | Idea                                                                                     | Solution                                                                                                   |
| --- | --------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------- |
| 2.1 | [LeetCode 261 - Graph Valid Tree](https://leetcode.com/problems/graph-valid-tree/) (premium)                                | a tree = connected + `N - 1` edges: BFS from node 0 and check that every node is visited | [leetcod-261.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-261.cpp)   |
| 2.2 | [LeetCode 1730 - Shortest Path to Get Food](https://leetcode.com/problems/shortest-path-to-get-food/) (premium)             | BFS on a grid from the start to the nearest food cell                                    | [leetcod-1730.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-1730.cpp) |
| 2.3 | [LeetCode 1306 - Jump Game III](https://leetcode.com/problems/jump-game-iii/)                                               | indices are nodes, `i + arr[i]` and `i - arr[i]` are edges: BFS until a `0` is reached   | [leetcod-1306.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-1306.cpp) |
| 2.4 | [LeetCode 752 - Open the Lock](https://leetcode.com/problems/open-the-lock/)                                                | each 4-digit state is a node, one wheel turn is an edge (skip the deadends)              | [leetcod-752.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-752.cpp)   |
| 2.5 | [LeetCode 2059 - Minimum Operations to Convert Number](https://leetcode.com/problems/minimum-operations-to-convert-number/) | each number is a node, each allowed operation is an edge                                 | [leetcod-2059.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-2059.cpp) |
| 2.6 | [LeetCode 286 - Walls and Gates](https://leetcode.com/problems/walls-and-gates/) (premium)                                  | **multi-source BFS**: start from all the gates together                                  | [leetcod-286.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-286.cpp)   |
| 2.7 | [LeetCode 417 - Pacific Atlantic Water Flow](https://leetcode.com/problems/pacific-atlantic-water-flow/)                    | BFS backwards from each ocean's border cells                                             | [leetcod-417.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-417.cpp)   |
| 2.8 | [LeetCode 1215 - Stepping Numbers](https://leetcode.com/problems/stepping-numbers/) (premium)                               | build the numbers digit by digit with a queue (an implicit graph)                        | [leetcod-1215.cpp](https://github.com/yahyahasan5555/PS/blob/main/online-judges/leetcode/leetcod-1215.cpp) |

---

## Summary

- **BFS** explores **level by level** using a **queue**. The **level** of a node = its **shortest path in edges** from the start.
- The **`len` array** is the visited array **and** the shortest-path array. `INF` means not reachable.
- **V1:** one queue. **V2:** processes each level separately (`sz = q.size()`).
- Colours: **white** (not visited), **gray** (in the queue), **black** (processed).
- For every edge `(u, v)`: **`level(v) <= level(u) + 1`**.
- To print a path, store the **parent** of each node and walk back from the target.
- **Time O(V + E)**, **memory O(V)** (the queue + the `len` array). The queue alone is the width of the widest level: `O(V)` worst case.
- BFS gives shortest paths only for **unweighted** graphs. DFS doesn't.
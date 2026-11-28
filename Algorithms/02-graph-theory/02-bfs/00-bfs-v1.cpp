#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef vector<vector<int>> Graph;
constexpr int OO = 1e9; // INF

void add_undirected_edge(Graph& graph, int from, int to) {
    graph[from].push_back(to);
    graph[to].push_back(from);
}

// V1: one queue, the levels are mixed in it (the current level and the beginning of the next one).
// len[node] == OO means that the node is not reachable from the start node.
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

int main() {
    int nodes, edges; cin >> nodes >> edges;

    Graph graph(nodes);
    for(int e {}; e < edges; ++e) {
        int from, to; cin >> from >> to;
        add_undirected_edge(graph, from, to);
    }

    int start; cin >> start;
    vector<int> len {bfs(graph, start)};

    for(int node {}; node < nodes; ++node) {
        cout << "Shortest path from " << start << " to " << node << ": ";
        if(len[node] == OO)
            cout << "not reachable\n";
        else
            cout << len[node] << " edges\n";
    }
    return 0;
}

/*
Complexity: time O(V + E), memory O(V).

sh-5.3$ g++ 00-bfs-v1.cpp -o a.out
sh-5.3$ ./a.out
7 7
0 1
0 2
1 3
2 3
3 4
4 5
2 5
0

Shortest path from 0 to 0: 0 edges
Shortest path from 0 to 1: 1 edges
Shortest path from 0 to 2: 1 edges
Shortest path from 0 to 3: 2 edges
Shortest path from 0 to 4: 3 edges
Shortest path from 0 to 5: 2 edges
Shortest path from 0 to 6: not reachable
*/
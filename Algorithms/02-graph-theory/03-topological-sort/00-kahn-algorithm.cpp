#include <iostream>
#include <vector>
#include <queue>

using namespace std;
using Graph = vector<vector<int>>;

void add_directed_edge(Graph& graph, int from, int to) {
	graph[from].push_back(to);
}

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

// Input: cases, then for each case: nodes edges, then 'edges' lines of: from to
void test_case() {
	int nodes, edges;
	cin >> nodes >> edges;

	Graph graph(nodes);
	for(int e {}; e < edges; ++e) {
		int from, to;
		cin >> from >> to;
		add_directed_edge(graph, from, to);
	}

	vector<int> ordering {topological_sort(graph)};

	if(ordering.empty() && nodes > 0)
		cout << "There is a cycle\n";
	else {
		for(int node: ordering)
			cout << node << ' ';
		cout << '\n';
	}
}

int main() {
	int cases;
	cin >> cases;
	while(cases--)
		test_case();

	return 0;
}

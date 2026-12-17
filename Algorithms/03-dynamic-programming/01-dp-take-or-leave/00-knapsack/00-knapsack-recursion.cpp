#include <iostream>
#include <vector>

using namespace std;
using vi = vector<int>;

// Brute force: Take or Leave every item, then keep the maximum.
// Time: O(2^N)   Memory: O(N) recursion stack.
int knapsack(int idx, int left_weight, int cur_value, const vi& w, const vi& v) {
    if(idx == (int) w.size()) // no more items: everything collected is the answer of this path
        return cur_value;

    // 1. Leave it
    int leave {knapsack(idx + 1, left_weight, cur_value, w, v)};

    // 2. Take it (only if it fits)
    int take {};
    if(w[idx] <= left_weight)
        take = knapsack(idx + 1, left_weight - w[idx], cur_value + v[idx], w, v);

    return max(leave, take);
}

int main() {
    int limit, n;
    cin >> limit >> n;

    vi w(n), v(n);
    for(int i {}; i < n; ++i)
        cin >> w[i] >> v[i];

    cout << knapsack(0, limit, 0, w, v) << '\n';
    return 0;
}

#include <iostream>
#include <vector>

using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;

// knapsack(idx, left_weight) =
//     the MAXIMUM value we can collect from the items in the range [idx, N-1]
//     when the remaining capacity is left_weight.
//
// State: (idx, left_weight)  =>  N * (limit + 1) states, O(1) work for each.
// Time: O(N * limit)   Memory: O(N * limit) table + O(N) recursion stack

vvi memo; // memo[idx][left_weight], -1 means "not computed yet"

int knapsack(int idx, int left_weight, const vi& w, const vi& v) {
    if(idx == (int) w.size()) // no items left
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int limit, n;
    cin >> limit >> n;

    memo.assign(n, vi(limit + 1, -1));

    vi w(n), v(n);
    for(int i {}; i < n; ++i)
        cin >> w[i] >> v[i];

    cout << knapsack(0, limit, w, v) << '\n'; 
    return 0;
}


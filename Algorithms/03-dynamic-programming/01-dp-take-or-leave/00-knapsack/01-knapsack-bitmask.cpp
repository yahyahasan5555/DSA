#include <iostream>
#include <vector>

using namespace std;
using ll = long long;
using vi = vector<int>;

// Complete search with bit masks: every number from 0 to 2^N - 1 is one subset
// (bit i is on => take item i, off => leave it).
// Only for a small N (N <= ~25).
// Time: O(2^N * N)   Memory: O(1)
ll knapsack(int limit, const vi& w, const vi& v) {
    int n {(int) w.size()};
    ll best {};

    for(ll mask {}; mask < (1LL << n); ++mask) {
        ll weights {}, values {};

        for(int i {}; i < n; ++i)
            if((mask >> i) & 1) // bit is on => take it
                weights += w[i], values += v[i];

        if(weights <= limit)
            best = max(best, values);
    }

    return best;
}

int main() {
    int limit, n;
    cin >> limit >> n;

    vi w(n), v(n);
    for(int i {}; i < n; ++i)
        cin >> w[i] >> v[i];

    cout << knapsack(limit, w, v) << '\n';
    return 0;
}

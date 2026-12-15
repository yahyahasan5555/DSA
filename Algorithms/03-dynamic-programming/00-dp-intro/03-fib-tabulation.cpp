#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

// Bottom-up: start from the base cases and build the table.
// Time: O(n), Memory: O(n), no recursion at all.
vector<ll> fib_table(int n) {
    vector<ll> table(max(n + 1, 2));
    table[0] = table[1] = 1; // the base cases

    for(int i {2}; i <= n; ++i)
        table[i] = table[i - 1] + table[i - 2];

    table.resize(n + 1); // in case n = 0, or 1
    return table;
}

int main() {
    int n {80};
    vector<ll> table {fib_table(n)};

    for(int i {}; i <= n; ++i)
        cout << "Fib of " << i << " = " << table[i] << '\n';


    return 0;
}

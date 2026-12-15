#include <iostream>
#include <cstring>

using namespace std;
using ll = long long;

constexpr int MAX {90}; // max input 'n'.

ll memo[MAX + 1]; // -1 means "not computed yet"

// Time: O(n)   (n states, O(1) work for each)
// Memory: O(n) (table) + O(n) recursion stack
ll fib(int n) {
    if(n <= 1) // includes the 2 base cases
        return 1;

    ll& res {memo[n]}; // a reference to the cell
    if(res != -1)      // already computed
        return res;

    return res = fib(n - 1) + fib(n - 2);
}

int main() {
    // memset works byte by byte, so it can only build 0 or -1 (all bits 1) correctly.
    memset(memo, -1, sizeof(memo));
    // fill(memo, memo + MAX + 1, -1);   // works for any value

    cout << fib(8) << '\n';  // 34
    cout << fib(1) << '\n';  // 1
    cout << fib(20) << '\n'; // 10946
    cout << fib(80) << '\n'; // 37889062373143906
    cout << fib(80) << '\n'; // 37889062373143906 (answered from the table directly)

    return 0;
}

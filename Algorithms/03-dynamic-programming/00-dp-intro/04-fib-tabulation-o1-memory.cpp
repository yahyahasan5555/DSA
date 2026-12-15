#include <iostream>
#include <stdexcept>

using namespace std;
using ll = long long;

// We only depend on the last 2 values, so keep only them.
// Time: O(n), Memory: O(1)
ll fib(int n) {
    if(n < 0)
        throw invalid_argument("n should be at least 0");

    if(n <= 1)
        return 1;

    ll prev2 {1}, prev1 {1}, cur {};
    for(int i {2}; i <= n; ++i) {
        cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }

    return cur;
}

int main() {
    for(int n : {1, 2, 3, 4, 6, 55, 77})
        cout << "fib(" << n << ") = " << fib(n) << '\n';

    // fib(91) = 7540113804746346429 is the largest that fits in long long.
    // fib(92) overflows.
    return 0;
}

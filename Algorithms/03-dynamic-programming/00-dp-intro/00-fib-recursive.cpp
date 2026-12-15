#include <iostream>

using namespace std;
using ll = long long;

// Here: Fib(0) = Fib(1) = 1   (so Fib(n) is the usual F(n+1))
// Time: O(2^n), Memory: O(n) call stack
ll fib(int n) {
    if(n <= 1) // includes the 2 base cases
        return 1;

    return fib(n - 1) + fib(n - 2);
}

int main() {
    for(int n : {0, 1, 2, 3, 4, 5, 6, 8, 20, 30})
        cout << "fib(" << n << ") = " << fib(n) << '\n';

    // fib(80) would take forever here.
    return 0;
}

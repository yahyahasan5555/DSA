#include <iostream>

using namespace std;
using ll = long long;

int cnt {};
int fib(int n) {
	if(n <= 1) // includes 2 base-cases
		return 1;
	
       cnt += (n == 10);
	return fib(n - 1) + fib(n - 2);
}

void testCase(void) {
       // std::cout << fib(8) << endl;      
       // std::cout << fib(1) << endl;      
       // std::cout << fib(20) << endl;      
       // std::cout << fib(80) << endl;      

       fib(40);
       cout << cnt << endl;
}
// Output: 1346269
// And actually that's a very huge number of recomputations.

int main() {
	testCase();
	return 0;
}

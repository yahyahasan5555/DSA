#include<bits/stdc++.h>

#define Fast                ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
#define print(v)            for(auto& x: v) cout << x << ' '; cout << endl;
#define read(v)             for(auto& x: v) cin >> x;
#define sz(v)               ((int)((v).size()))
#define all(v)              ((v).begin()), ((v).end())
#define pb                  push_back

//    /\_/\
//   (= ._.)
//   / >  \>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;

bool subset_sum_helper(int idx, int sum, const vi& vals, const int target, vvi& mem) {
       if(idx == (int) vals.size())
              return sum == target;

       if(sum == target)
              return true;

       int& ret {mem[idx][sum]};
       if(ret != -1)     
              return ret;

       // Leave it:
      if(subset_sum_helper(idx + 1, sum, vals, target, mem))
              return ret = true;

       // take it if you can:
       if(vals[idx] + sum <= target)
              return ret = subset_sum_helper(idx + 1, sum + vals[idx], vals, target, mem);

       return ret = false;
}

// Time: O(NM) --> where N = |vals|, and M = max target
// Space: O(NM)
bool subset_sum(const vi& vals, int target) {
       vvi memoize(vals.size(), vi(target + 1, -1));

       return subset_sum_helper(0, 0, vals, target, memoize);
}

void testCase(void) {
       vi vec {3, 12, 4, 12, 5, 2};
       cout << subset_sum(vec, 9) << endl; // T

       vi vec2 {3, 40, 4, 12, 5, 2};
       cout << subset_sum(vec2, 30) << endl; // F
}

signed main() {
       #ifndef ONLINE_JUDGE
              freopen("in.txt", "r", stdin);
       #endif
       Fast

       testCase();
       return 0;
}
#include<bits/stdc++.h>

using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;

/*
       This is the first approach: for each number to decide itself which partition will be in.
       Time: O(K^N)
*/

vi vals;
vi partitions;
vvi partitions_vals;

int k;
int partition_capacity;

bool try_partition(int idx) {
       if(idx == (int) vals.size())
              return true; // if all the values were added, we must have a solution

       for(int part {}; part < (int) partitions.size(); ++part) {
              if(partitions[part] + vals[idx] > partition_capacity)
                     continue;
              
              partitions[part] += vals[idx];
              partitions_vals[part].push_back(vals[idx]);
              
              if(try_partition(idx + 1))
                     return true; // fast return, before undo.

              partitions_vals[part].pop_back();
              partitions[part] -= vals[idx];
       }

       return false;
}

// partition k-subsets with equal sums
void partition_k_subsets(const vi& nums, int parts) {
       cout << "***************************************************************\n";
       int sum {accumulate(nums.begin(), nums.end(), 0)};
       if(sum % parts || (int) nums.size() < parts) {
              cout << "IMPOSSIBLE\n";
              return;
       }

       vals = nums;
       k = parts;
       partition_capacity = sum / k;
       partitions.assign(k, 0);
       partitions_vals.assign(k, vector<int>());

       if(try_partition(0)) {
              for(int part {}; part < k; ++part) {
                     cout << "Partition #" << part + 1 << ": ";
                     for(int val: partitions_vals[part]) cout << val << ' ';
                     cout << endl;
              }
       } else 
              cout << "IMPOSSIBLE" << endl;
}

void test_case(void) {
       partition_k_subsets( { 10 }, 2);
	partition_k_subsets( { 6 }, 1);
	partition_k_subsets( { 5, 5 }, 2);
}

signed main() {
       ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

       test_case();
       cout << "BYE"  << endl;

       return 0;
}


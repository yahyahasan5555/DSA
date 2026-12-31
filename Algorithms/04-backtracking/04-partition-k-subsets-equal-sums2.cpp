#include<bits/stdc++.h>

using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;

/*
       This is the second approach: for each partition, choose its nmbers.
       'fill one partition at a time and move on when cur_sum reaches capacity'
       
       Time: O(K * 2^N)
*/

vi vals;
vvi partitions_vals;
vector<bool> vis;

int k;
int partition_capacity;

bool try_partition(int part_idx, int val_idx, int cur_sum) {
       if(part_idx == k)
              return true;
       
       if(cur_sum == partition_capacity)
              return try_partition(part_idx + 1, 0, 0);
       
       if(val_idx == (int) vals.size())
              return false;


       // 1. take it if u can:
       if(!vis[val_idx] && cur_sum + vals[val_idx] <= partition_capacity) {
              cur_sum += vals[val_idx];
              partitions_vals[part_idx].push_back(vals[val_idx]);
              vis[val_idx] = true;

              if(try_partition(part_idx, val_idx + 1, cur_sum))
                     return true;

              vis[val_idx] = false;
              partitions_vals[part_idx].pop_back();
              cur_sum -= vals[val_idx];
       }

       // 2. Leave:
       return try_partition(part_idx, val_idx + 1, cur_sum);
}

// partition k-subsets with equal sums
void partition_k_subsets(const vi& nums, int parts) {
       cout << "*************************************\n";
       int sum {accumulate(nums.begin(), nums.end(), 0)};
       if(sum % parts || (int) nums.size() < parts) {
              cout << "IMPOSSIBLE1\n";
              return;
       }

       vals = nums;
       vis = vector<bool>(nums.size());
       k = parts;
       partition_capacity = sum / k;
       partitions_vals.assign(k, vector<int>());

       if(try_partition(0, 0, 0)) {
              for(int part {}; part < k; ++part) {
                     cout << "Partition #" << part + 1 << ": ";
                     for(int val: partitions_vals[part]) cout << val << ' ';
                     cout << endl;
              }
       } else 
              cout << "IMPOSSIBLE2" << endl;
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


#include<bits/stdc++.h>

using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;

// Rat In Maze - Count Paths:
const int MAX {100};
char maze[MAX][MAX];

int rows, cols;
int total_paths;

const int dr[] {1, -1, 0, 0};
const int dc[] {0, 0, 1, -1};

bool is_valid(int r, int c) {
       return r >= 0 && r < rows &&
              c >= 0 && c < cols &&
              maze[r][c] == '.';
}

void cnt_paths(int r = 0, int c = 0) {
       if(r == rows - 1 && c == cols - 1) {
              ++total_paths;
              return;
       }

       for(int d {}; d < 4; ++d) {
              int new_r {r + dr[d]}, new_c {c + dc[d]};
              
              if(!is_valid(new_r, new_c))
                     continue;

              maze[new_r][new_c] = 'x'; // mark it as visited (blocked)
              cnt_paths(new_r, new_c);
              maze[new_r][new_c] = '.'; // undo
       }
}

void test_case(void) {
       cin >> rows >> cols;
       for(int row {}; row < rows; ++row)
              for(int col {}; col < cols; ++col)
                     cin >> maze[row][col];
              
       total_paths = 0;
       maze[0][0] = 'x'; // mark as visited

       cnt_paths();

       cout << total_paths << endl;

}

signed main() {
       ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

       cout << "BYE"  << endl;
       test_case();

       return 0;
}

/*

5 7
.......
.xxxxx.
...x...
.x....x
..x.x..

output:
4
BYE

*/

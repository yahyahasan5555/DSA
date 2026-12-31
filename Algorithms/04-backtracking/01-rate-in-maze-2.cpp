#include<bits/stdc++.h>

using namespace std;
using vi = vector<int>;
using vvi = vector<vi>;

// Rat In Maze 2 - Counting Shortest Valid Paths ONLY :
const int INF {(int) 1e8};
const int MAX {100};

char maze[MAX][MAX];
int rows, cols;

int shortest_path_steps {INF};
int total_steps {}; // total steps for the shortest path.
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
              // 1. found a path less than current shortest path - Update:
              if(total_steps < shortest_path_steps)
                     shortest_path_steps = total_steps,
                     total_paths = 1;
              // 2. equal to the shortest - Increment
              else if(total_steps == shortest_path_steps)
                     ++total_paths;

              // 3. greater steps, so Ignore.
              return;
       }

       for(int d {}; d < 4; ++d) {
              int new_r {r + dr[d]}, new_c {c + dc[d]};
              
              if(!is_valid(new_r, new_c))
                     continue;

              maze[new_r][new_c] = 'x'; // mark it as visited (blocked)
              total_steps += 1;

              cnt_paths(new_r, new_c);
              
              // undo
              total_steps -= 1;
              maze[new_r][new_c] = '.'; 
       }
}

void test_case(void) {
       cin >> rows >> cols;
       for(int row {}; row < rows; ++row)
              for(int col {}; col < cols; ++col)
                     cin >> maze[row][col];
              
       maze[0][0] = 'x'; // mark as visited

       cnt_paths();

       cout << total_paths << endl;

}

signed main() {
       ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

       test_case();
       cout << "BYE"  << endl;

       return 0;
}


class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        vector<vector<int>> dist(m, vector<int>(n, -1));
        queue<pair<int,int>> q;

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.push({i, j});
                }
            }
        }

        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, 1, 0, -1};

        while(!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for(int k = 0; k < 4; k++) {
                int nr = r + dr[k];
                int nc = c + dc[k];

                if(nr >= 0 && nr < m && nc >= 0 && nc < n
                   && dist[nr][nc] == -1) {

                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr, nc});
                }
            }
        }

        return dist;
    }
};


/*
========================================================
LEETCODE 542 — 01 MATRIX
PATTERN: MULTI-SOURCE BFS
========================================================

PROBLEM:
- For every cell, find the shortest distance to the nearest 0.
- Movement is allowed only in 4 directions: up, right, down, left.

THOUGHT PROCESS / INTUITION:
- We need the shortest distance to a 0.
- Initial thought:
      For every 1, start a BFS and search for the nearest 0.
- Problem with this:
      We would run BFS repeatedly for many cells and revisit
      the same cells again and again → unnecessary work.

- Reverse the thinking:
      Instead of starting from every 1 and searching for 0,
      start from all 0s and expand towards the 1s.

- Why can we do this?
      Every 0 already has distance 0.
      So put ALL 0s into the queue initially.

- Now imagine all 0s spreading simultaneously:
      distance 0 → distance 1 → distance 2 → distance 3 ...

- BFS explores level by level.
  Therefore, when a cell is reached for the FIRST time,
  it must have been reached using the shortest possible path
  from any 0.

KEY IDEA:
      Multiple starting points + shortest distance
                    ↓
            MULTI-SOURCE BFS

APPROACH:
1. Create a dist matrix initialized with -1.
      -1 means the cell has not been visited yet.

2. Traverse the matrix:
      - If mat[i][j] == 0:
            dist[i][j] = 0
            push {i,j} into queue.

3. Run normal BFS.

4. For each current cell, check its 4 neighbors.

5. If a neighbor:
      - is inside the matrix
      - has not been visited (dist == -1)

   then:
      dist[neighbor] = dist[current] + 1
      push neighbor into queue.

6. Continue until queue becomes empty.
   dist contains the answer.

IMPORTANT CODE CONCEPTS / DOUBTS:
- vector<vector<int>> dist(m, vector<int>(n, -1))
      → creates m rows and n columns, all initialized to -1.
      → m = mat.size() = number of rows
      → n = mat[0].size() = number of columns

- auto [r,c] = q.front()
      → extracts row and column from the queue's pair.
      → equivalent to:
            r = q.front().first
            c = q.front().second

- dr[] and dc[]
      → used to move in 4 directions.
            (-1,0) → up
            (0,1)  → right
            (1,0)  → down
            (0,-1) → left

- nr = r + dr[k], nc = c + dc[k]
      → gives coordinates of the neighboring cell.

- dist[nr][nc] == -1
      → neighbor has not been visited yet.
      → prevents revisiting the same cell.

- dist[nr][nc] = dist[r][c] + 1
      → moving from current cell to neighbor costs 1 step.

WHY FIRST VISIT = SHORTEST DISTANCE?
- All 0s enter the queue at the same time.
- BFS processes cells level by level.
- So cells at distance 1 are processed before distance 2,
  distance 2 before distance 3, etc.
- Therefore the first time we reach a cell, we reached it
  from the closest possible 0.

EXAMPLE:
      0 0 0
      0 1 0
      1 1 1

BFS starts from ALL zeros:

      0 0 0
      0 1 0
      1 2 1

KEY TAKEAWAY:
      Don't think:
      "For every 1, find the nearest 0."

      Think:
      "Start from all 0s and let BFS find every 1's
       shortest distance."

TIME:  O(m*n)
SPACE: O(m*n)

REVISION TRIGGER:
If a problem asks for the shortest distance from every cell
to the nearest one of MULTIPLE starting points,
think → MULTI-SOURCE BFS.
========================================================
*/
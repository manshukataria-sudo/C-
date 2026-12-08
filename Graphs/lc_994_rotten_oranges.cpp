#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/rotting-oranges/
 * TC = O(n * m)
 * SC = O(m * n)
 */
class Solution {
   public:
    int orangesRotting(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        queue<pair<int, int>> q;
        int fresh = 0;

        for (int i = 0; i < rows; i++) {  // put all the rotten oranges in queue
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                }

                if (grid[i][j] == 1) {
                    fresh++;
                }
            }
        }

        int ans = 0;

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        // doing the multisource bfs

        while (q.size() && fresh) {
            int n = q.size();

            // all rotten oranges simultaneously rottening the fresh oranges
            for (int i = 0; i < n; i++) {
                int row = q.front().first;
                int col = q.front().second;

                q.pop();

                for (int j = 0; j < 4; j++) {
                    int nR = row + pR[j];
                    int nC = col + pC[j];

                    if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && grid[nR][nC] == 1) {
                        grid[nR][nC] = 2;
                        q.push({nR, nC});
                        fresh--;  // decrease the count of fresh oranges;
                    }
                }
            }
            ans++;
        }
        return fresh == 0 ? ans : -1;  // if any fresh orange remains return -1
    }
};
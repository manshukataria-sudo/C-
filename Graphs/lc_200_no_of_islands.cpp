#include <iostream>
#include <queue>
#include <vector>

/**
 * https://leetcode.com/problems/number-of-islands/
 * TC = O()
 * SC = O()
 */
using namespace std;
class Solution {
   public:
    void bfs(vector<vector<char>>& grid, int sR, int sC) {
        int rows = grid.size();

        int cols = grid[0].size();

        queue<pair<int, int>> q;

        q.push({sR, sC});

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        grid[sR][sC] = 'v';

        while (q.size()) {
            int cR = q.front().first;
            int cC = q.front().second;
            q.pop();

            for (int i = 0; i < 4; i++) {
                int nR = pR[i] + cR;
                int nC = pC[i] + cC;

                if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && grid[nR][nC] == '1') {
                    grid[nR][nC] = 'v';
                    q.push({nR, nC});
                }
            }
        }
    }

    int numIslands(vector<vector<char>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        int ans = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == '1') {
                    ans += 1;
                    bfs(grid, i, j);
                }
            }
        }

        return ans;
    }
};
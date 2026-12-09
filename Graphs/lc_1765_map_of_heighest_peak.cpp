#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/map-of-highest-peak/description/
 * TC = O(m * n)
 * SC = O(m * n)
 */
class Solution {
   public:
    vector<vector<int>> highestPeak(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        queue<pair<int, int>> q;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1) {
                    q.push({i, j});
                    visited[i][j] = true;
                }
            }
        }

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        int level = 0;

        while (q.size()) {
            int n = q.size();

            for (int i = 0; i < n; i++) {
                int row = q.front().first;
                int col = q.front().second;

                grid[row][col] = level;

                q.pop();

                for (int j = 0; j < 4; j++) {
                    int nR = pR[j] + row;
                    int nC = pC[j] + col;

                    if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && !visited[nR][nC]) {
                        q.push({nR, nC});
                        visited[nR][nC] = true;
                    }
                }
            }

            level += 1;
        }

        return grid;
    }
};
#include <iostream>
#include <vector>

using namespace std;

/**
 * https://leetcode.com/problems/number-of-enclaves/description/
 * TC = O(m * n)
 * Sc = O(m * n)
 */
class Solution {
   public:
    void dfs(int row, int col, vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        grid[row][col] = 2;  // changing the value in grid to not to count it as one

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int nR = pR[i] + row;
            int nC = pC[i] + col;

            if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && grid[nR][nC] == 1) {
                dfs(nR, nC, grid);
            }
        }
    }
    int numEnclaves(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        for (int i = 0; i < rows; i++) {  // mark the boundry one's

            // first column
            if (grid[i][0] == 1) {
                dfs(i, 0, grid);
            }
            // last column
            if (grid[i][cols - 1] == 1) {
                dfs(i, cols - 1, grid);
            }
        }

        for (int i = 0; i < cols; i++) {
            // first row
            if (grid[0][i] == 1) {
                dfs(0, i, grid);
            }
            // last row
            if (grid[rows - 1][i] == 1) {
                dfs(rows - 1, i, grid);
            }
        }

        int count = 0;

        for (int i = 0; i < rows; i++) {  // count the no. of ones
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1) {
                    count++;
                }
            }
        }

        return count;
    }
};
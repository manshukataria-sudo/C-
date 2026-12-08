#include <iostream>
#include <vector>

using namespace std;

/**
 * https://leetcode.com/problems/flood-fill/description/
 *TC = O(m * n)
 *SC = O(m * n)
 */
class Solution {
   public:
    void dfs(int sR, int sC, int col, vector<vector<int>>& grid, int org) {
        int rows = grid.size();
        int cols = grid[0].size();

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        grid[sR][sC] = col;

        for (int i = 0; i < 4; i++) {
            int nR = pR[i] + sR;
            int nC = pC[i] + sC;

            if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && grid[nR][nC] != col &&
                grid[nR][nC] == org) {
                dfs(nR, nC, col, grid, org);
            }
        }
    }
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int rows = image.size();
        int cols = image[0].size();

        vector<vector<int>> grid = image;
        dfs(sr, sc, color, grid, image[sr][sc]);
        return grid;
    }
};
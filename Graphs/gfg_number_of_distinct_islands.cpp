#include <iostream>
#include <vector>
#include <set>
using namespace std;


/** 
 * https://www.geeksforgeeks.org/problems/number-of-distinct-islands/1
 * 
 * TC = O(m * n)
 * SC = O(m * n)
  */
class Solution {
   public:
    void dfs(int sR, int sC, vector<pair<int, int>>& shape, vector<vector<bool>>& visited,
             vector<vector<char>>& grid, int bR, int bC) {
        int rows = grid.size();
        int cols = grid[0].size();

        visited[sR][sC] = true;
        shape.push_back({sR - bR, sC - bC});

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int nR = pR[i] + sR;
            int nC = pC[i] + sC;

            if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && !visited[nR][nC] &&
                grid[nR][nC] == 'L') {
                dfs(nR, nC, shape, visited, grid, bR, bC);
            }
        }
    }
    int distinctIslands(vector<vector<char>>& grid) {
        // code here
        int rows = grid.size();
        int cols = grid[0].size();

        set<vector<pair<int, int>>> dist;  // for storing the distinct shapes

        vector<vector<bool>> visited(rows, vector<bool>(cols, 0));

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 'L' && !visited[i][j]) {
                    vector<pair<int, int>> shape;  // using the concept of base row and base column

                    dfs(i, j, shape, visited, grid, i, j);

                    dist.insert(shape);
                }
            }
        }

        return dist.size();
    }
};
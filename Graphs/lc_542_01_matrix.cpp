#include <iostream>
#include <vector>
#include <queue>
using namespace std;
/** 
 * https://leetcode.com/problems/01-matrix/description/
 * TC = O()
  */
class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int rows = mat.size();
        int cols = mat[0].size();

        queue<pair<int, int>> q;

        vector<vector<bool>> visited(rows, vector<bool> (cols, false));

        for(int i = 0; i < rows ; i++){     // insert all zeroes in queue
            for(int j = 0; j < cols; j++){
                if(mat[i][j] == 0){
                    q.push({i, j});
                    visited[i][j] = true;
                }
            }
        }

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        while(q.size()){    // multisource BFS
                            // let zeroes reach their nearest ones level wise

            int n = q.size();

            for(int i = 0; i < n; i++){

                int row = q.front().first;
                int col = q.front().second;

                q.pop();
                for(int j = 0; j < 4; j++){

                    int nR = pR[j] + row;
                    int nC = pC[j] + col;

                    if(nR >= 0 && nR < rows && nC >= 0 && nC < cols && !visited[nR][nC] && mat[nR][nC] != 0){
                        visited[nR][nC] = true;
                        mat[nR][nC] = mat[row][col] + 1;
                        q.push({nR, nC});
                    }
                }
            }
        }

        return mat;
    }
};
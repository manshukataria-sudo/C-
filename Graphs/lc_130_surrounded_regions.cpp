#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/**
 *
 * https://leetcode.com/problems/surrounded-regions/description/
 * TC = O(m * n)
 * SC = O(m * n)
 */

/* DFS
 */
class Solution {
   public:
    void dfs(vector<vector<char>>& board, int sR, int sC) {
        int rows = board.size();
        int cols = board[0].size();

        board[sR][sC] = 'V';

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++) {
            int nR = sR + pR[i];
            int nC = sC + pC[i];
            if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && board[nR][nC] == 'O') {
                dfs(board, nR, nC);
            }
        }
    }
    void solve(vector<vector<char>>& board) {
        int rows = board.size();
        int cols = board[0].size();
        for (int i = 0; i < cols; i++) {
            if (board[0][i] == 'O') {
                dfs(board, 0, i);
            }
            if (board[rows - 1][i] == 'O') {
                dfs(board, rows - 1, i);
            }
        }
        for (int i = 1; i < rows - 1; i++) {
            if (board[i][0] == 'O') {
                dfs(board, i, 0);
            }
            if (board[i][cols - 1] == 'O') {
                dfs(board, i, cols - 1);
            }
        }
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == 'V') {
                    board[i][j] = 'O';
                } else if (board[i][j] == 'O') {
                    board[i][j] = 'X';
                }
            }
        }
    }
};

// BFS
class Solution {
   public:
    void bfs(int sR, int sC, vector<vector<char>>& board) {
        int rows = board.size();
        int cols = board[0].size();

        queue<pair<int, int>> q;
        q.push({sR, sC});
        board[sR][sC] = 'Y';

        int pR[] = {-1, 1, 0, 0};
        int pC[] = {0, 0, -1, 1};

        while (q.size()) {  // mark the boundry 'O's with some other character

            int row = q.front().first;
            int col = q.front().second;
            q.pop();

            for (int i = 0; i < 4; i++) {
                int nR = pR[i] + row;
                int nC = pC[i] + col;

                if (nR >= 0 && nR < rows && nC >= 0 && nC < cols && board[nR][nC] == 'O') {
                    board[nR][nC] = 'Y';
                    q.push({nR, nC});
                }
            }
        }
    }
    void solve(vector<vector<char>>& board) {
        // start the DFS/BFS from boundry 'O's and mark them for not converting
        // them

        int rows = board.size();
        int cols = board[0].size();

        for (int i = 0; i < cols; i++) {  // traversing boundary
            if (board[0][i] == 'O') {
                bfs(0, i, board);
            }
            if (board[rows - 1][i] == 'O') {
                bfs(rows - 1, i, board);
            }
        }

        for (int i = 0; i < rows; i++) {
            if (board[i][0] == 'O') {
                bfs(i, 0, board);
            }

            if (board[i][cols - 1] == 'O') {
                bfs(i, cols - 1, board);
            }
        }

        for (int i = 0; i < rows; i++) {  // mark the final changes
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == 'Y') {  // Make it a boundry 'O'
                    board[i][j] = 'O';
                } else if (board[i][j] == 'O') {  // capture this 'O', as it's enclosed
                    board[i][j] = 'X';
                }
            }
        }
    }
};
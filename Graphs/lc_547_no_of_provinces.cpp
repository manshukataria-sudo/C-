#include <iostream>
#include <vector>

using namespace std;

/**
 * https://leetcode.com/problems/number-of-provinces/
 * TC = O(n^2)
 * SC = O(n)
 * Using DSU
 */
class Solution {
   public:
    void dfs(vector<vector<int>>& matrix, int vertex, vector<bool>& visited) {
        int n = matrix.size();
        for (int i = 0; i < n; i++) {
            if (!visited[i] && matrix[vertex][i] == 1) {
                visited[i] = true;
                dfs(matrix, i, visited);
            }
        }
    }
    int findCircleNum(vector<vector<int>>& matrix) {
        int vertices = matrix.size();
        vector<bool> visited(vertices, false);

        int count = 0;
        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                dfs(matrix, i, visited);
                count++;
            }
        }
        return count;
    }
};
#include <iostream>
#include <vector>

using namespace std;

/**
 * https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1
 * TC = O(n^3)
 * SC = O(n^2)
 */
class Solution {
   public:
    int matrixMultiplication(vector<int>& arr) {
        // code here
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));

        for (int i = n - 3; i >= 0; i--) {
            for (int j = i + 2; j < n; j++) {
                int ans = 1e9;
                for (int k = i + 1; k <= j - 1; k++) {
                    ans = min(ans, dp[i][k] + dp[k][j] + arr[i] * arr[k] * arr[j]);
                }
                dp[i][j] = ans;
            }
        }

        return dp[0][n - 1];
    }
};
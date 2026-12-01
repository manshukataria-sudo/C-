#include <iostream>
#include <vector>

using namespace std;

/**
 *
 * https://www.geeksforgeeks.org/problems/matrix-chain-multiplication0303/1
 * TC = O(n^3)
 * SC = O(n^2)
 */
class Solution {
   public:
    int f(vector<int>& arr, int start, int end, vector<vector<int>>& dp) {
        if (end - start == 1) {
            return 0;
        }

        if (dp[start][end] != -1) {
            return dp[start][end];
        }

        int ans = 1e9;

        for (int i = start + 1; i < end; i++) {
            int left = f(arr, start, i, dp);
            int right = f(arr, i, end, dp);

            ans = min(ans, (arr[start] * arr[i] * arr[end]) + left + right);
        }

        return dp[start][end] = ans;
    }
    int matrixMultiplication(vector<int>& arr) {
        // code here
        int n = arr.size();

        vector<vector<int>> dp(n, vector<int>(n, -1));
        return f(arr, 0, n - 1, dp);
    }
};
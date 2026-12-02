#include <iostream>
#include <vector>

using namespace std;

/**
 * https://www.geeksforgeeks.org/problems/boolean-parenthesization5610/1
 * TC = O(n^3)
 * SC = O(n^2)
 */
class Solution {
   public:
    vector<int> f(int i, int j, string& s, vector<vector<vector<int>>>& dp) {

        if (i == j) {
            if (s[i] == 'T') {
                return {1, 0};
            }
            return {0, 1};
        }

        if (dp[i][j][0] != -1) {
            return dp[i][j];
        }

        vector<int> ans(2);

        for (int k = i; k <= j; k++) {
            if (s[k] == 'T' || s[k] == 'F') {
                continue;
            }

            vector<int> left = f(i, k - 1, s, dp);
            vector<int> right = f(k + 1, j, s, dp);

            if (s[k] == '&') {
                ans[0] += (left[0] * right[0]);
                ans[1] += (left[0] * right[1] + right[0] * left[1] + left[1] * right[1]);
            } 
            else if (s[k] == '|') {
                ans[0] += (left[0] * right[1] + right[0] * left[1] + left[0] * right[0]);
                ans[1] += (left[1] * right[1]);
            } 
            else if (s[k] == '^') {
                ans[0] += (left[0] * right[1] + right[0] * left[1]);
                ans[1] += (left[0] * right[0] + left[1] * right[1]);
            }
        }

        return dp[i][j] = ans;
    }
    int countWays(string& s) {
        // code here
        int n = s.size();

        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(2, -1)));
        
        return f(0, n - 1, s, dp)[0];
    }
};
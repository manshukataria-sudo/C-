#include <iostream>
#include <vector>

using namespace std;

/**
 * https://leetcode.com/problems/burst-balloons/description/
 * TC = O(n^3)
 * SC = O(n^2)
 */
class Solution {
   public:
    int f(int i, int j, vector<int>& nums, vector<vector<int>>& dp) {
        if (i > j) {
            return 0;
        }

        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int ans = -1;

        for (int k = i; k <= j; k++) {
            int cost = nums[k];

            (i > 0) ? cost *= nums[i - 1] : cost *= 1;
            (j < nums.size() - 1) ? cost *= nums[j + 1] : cost *= 1;

            ans = max(ans, cost + f(i, k - 1, nums, dp) + f(k + 1, j, nums, dp));
        }

        return dp[i][j] = ans;
    }
    int maxCoins(vector<int>& nums) {
        int n = nums.size();

        vector<vector<int>> dp(n, vector<int>(n, -1));

        return f(0, n - 1, nums, dp);
    }
};
#include <iostream>
#include <vector>

using namespace std;
/**
 * https://leetcode.com/problems/number-of-longest-increasing-subsequence/description/
 * TC = O(n^2)
 * SC = O(n)
 */
class Solution {
   public:
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size();

        vector<int> dp(n, 1);
        vector<int> count(n, 1);
        count[0] = 1;

        int max_len = 1;
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    if (dp[j] + 1 == dp[i]) {
                        count[i] += count[j];
                    } else if (dp[j] + 1 > dp[i]) {
                        dp[i] = dp[j] + 1;
                        count[i] = count[j];
                    }
                }
            }
            max_len = max(max_len, dp[i]);
        }

        int sum = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] == max_len) {
                sum += count[i];
            }
        }
        return sum;
    }
};
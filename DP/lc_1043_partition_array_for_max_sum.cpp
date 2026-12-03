#include <climits>
#include <iostream>
#include <vector>
using namespace std;
/**
 * TC = O(n^2)
 * SC = O(n)
 * https://leetcode.com/problems/partition-array-for-maximum-sum/
 *
 */
class Solution {
   public:
    int f(int i, int j, int size, vector<int>& arr, vector<int>& dp) {
        if (i > j) {
            return 0;
        }

        if (dp[i] != -1) {
            return dp[i];
        }

        int max_ele = INT_MIN;
        int ans = -1;

        for (int k = i; k < i + size && k <= j; k++) {
            max_ele = max(max_ele, arr[k]);
            ans = max(ans, max_ele * (k - i + 1) + f(k + 1, j, size, arr, dp));
        }

        return dp[i] = ans;
    }
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();

        vector<int> dp(n, -1);
        return f(0, n - 1, k, arr, dp);
    }
};
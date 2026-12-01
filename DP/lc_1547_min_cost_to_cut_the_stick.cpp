#include <algorithm>
#include <iostream>
#include <vector>
/**
 * https://leetcode.com/problems/minimum-cost-to-cut-a-stick/description/
 * TC = O(n^3)
 * SC = O(n^2)
 * */

using namespace std;
class Solution {
   public:
    int f(int start, int end, vector<int>& cuts, int sS, int eS, vector<vector<int>>& dp) {
        if (start > end) {
            return 0;
        }

        if (dp[start][end] != -1) {
            return dp[start][end];
        }

        int ans = 1e9;

        for (int i = start; i <= end; i++) {
            ans = min(
                ans, f(start, i - 1, cuts, sS, cuts[i], dp) + f(i + 1, end, cuts, cuts[i], eS, dp));
        }

        return dp[start][end] = ans + eS - sS;
    }
    int minCost(int n, vector<int>& cuts) {
        int end = cuts.size() - 1;

        sort(cuts.begin(), cuts.end());

        vector<vector<int>> dp(end + 1, vector<int>(end + 1, -1));

        return f(0, end, cuts, 0, n, dp);
    }
};
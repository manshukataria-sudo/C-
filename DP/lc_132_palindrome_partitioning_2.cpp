#include <climits>
#include <iostream>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/palindrome-partitioning-ii/
 * TC = O(n^3)
 * SC = O(n^2)
 */

class Solution {
   public:
    bool isPalin(int i, int j, string& s) {
        while (i <= j) {
            if (s[i] != s[j]) {
                return false;
            }
            i++;
            j--;
        }
        return true;
    }
    int f(int i, int j, string& s, vector<vector<int>>& dp) {
        if (i >= j) {
            return 0;
        }

        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int cuts = 2001;
        int ans = INT_MAX;
        for (int k = i; k <= j; k++) {
            if (isPalin(i, k, s)) {
                ans = f(k + 1, j, s, dp) + 1;
                if (k == j) {
                    ans -= 1;
                }
            }

            cuts = min(cuts, ans);
        }

        return dp[i][j] = cuts;
    }
    int minCut(string s) {
        int n = s.size();

        vector<vector<int>> dp(n, vector<int>(n, -1));
        return f(0, n - 1, s, dp);
    }
};
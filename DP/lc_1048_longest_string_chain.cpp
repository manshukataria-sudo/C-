#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

/**
 * TC = O(N^2 * l)
 * SC = O(N)
 * https://leetcode.com/problems/longest-string-chain/
 */
 class Solution {
   public:
    bool can_added(string& a, string& b) {
        int m = a.size();
        int n = b.size();
        if (m - n != 1) {
            return 0;
        }
        int i = 0, j = 0;
        bool flag = true;
        while (i < m && j < n) {
            if (a[i] == b[j]) {
                i++;
                j++;
            } else if (flag) {
                flag = false;
                i++;
            } else {
                return 0;
            }
        }
        return 1;
    }
    int longestStrChain(vector<string>& words) {
        int n = words.size();

        sort(words.begin(), words.end(), [](string& a, string& b) { return a.size() < b.size(); });
        vector<int> dp(n, 1);
        int ans = 1;
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (can_added(words[i], words[j])) {
                    if (dp[i] < dp[j] + 1) {
                        dp[i] = dp[j] + 1;
                        ans = max(ans, dp[i]);
                    }
                }
            }
        }
        return ans;
    }
};
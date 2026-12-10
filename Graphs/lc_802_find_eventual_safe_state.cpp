#include <iostream>
#include <vector>

using namespace std;
/**
 * https://leetcode.com/problems/find-eventual-safe-states/description/
 * Detecting cycle using the DFS
 * TC = O(V + 2E)
 * SC = O(V)
 */
class Solution {
   public:
    bool dfs(int src, vector<bool>& visited, vector<vector<int>>& graph, vector<int>& dp) {
        if (dp[src] != -1) {
            return dp[src];
        }

        if (visited[src] == true) {
            return dp[src] = false;
        }

        visited[src] = true;
        bool ans = true;

        for (auto node : graph[src]) {
            ans = ans && dfs(node, visited, graph, dp);
            if (!ans) {
                return dp[src] = false;
            }
        }

        return dp[src] = ans;
    }
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();

        vector<int> dp(n, -1);  // stores if state calculated or not safe or safe

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (dp[i] == -1) {  // state not calculated, calculate it
                vector<bool> visited(n, 0);
                dfs(i, visited, graph, dp);
            }

            if (dp[i] == 1) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};
#include <iostream>
#include <vector>

using namespace std;

/**
 *https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
 *
 * 
 */
class Solution {
   public:
    bool dfs(pair<int, int> src, vector<vector<int>>& adj, vector<bool>& visited) {
        int curr_node = src.first;
        int parent = src.second;

        visited[curr_node] = true;

        bool ans = false;

        for (auto node : adj[curr_node]) {
            if (visited[node] && node != parent) {  // if node is visited and not the
                                                    // current node's parent
                return true;                        // cycle detected
            }

            if (!visited[node]) {
                ans = ans || dfs({node, curr_node}, adj, visited);
            }
            if (ans) {  // if cycle is detected just return true, no need of further
                        // DFS
                return ans;
            }
        }

        return ans;
    }
    bool isCycle(vector<vector<int>>& adj) {
        // Code here
        int n = adj.size();

        vector<bool> visited(n, 0);

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                if (dfs({i, -1}, adj, visited)) {  // starting dfs from every disconnected component
                    return true;
                }
            }
        }

        return false;
    }
};
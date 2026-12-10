#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1
 * TC = O(V + E)
 * SC = O(V)
 */
class Solution {
   public:
    bool dfs(int src, vector<vector<int>>& adj, vector<bool>& visited, vector<bool>& pathVis) {
        visited[src] = true;
        pathVis[src] = true;

        for (auto& node : adj[src]) {
            if (visited[node] && pathVis[node]) {  // node is already visited and also path visited
                return true;                       // cycle detected
            } else if (!visited[node]) {
                if (dfs(node, adj, visited, pathVis)) {  // if not visited just start the DFS
                    return true;
                }
            }
        }

        pathVis[src] = false;  // unmark in path visited array while returning false

        return false;
    }
    bool isCyclic(vector<vector<int>>& adj) {
        // code here
        int n = adj.size();

        // create the visited array
        vector<bool> visited(n, 0);

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {  // start the dfs for not visited source

                vector<bool> pathVis(n, 0);  // path visited array
                if (dfs(i, adj, visited, pathVis)) {
                    return true;
                }
            }
        }

        return false;
    }
};
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

/**
 * https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
 * TC = O(V + 2E)
 * SC = O(V)
 */
class Solution {
   public:
    bool cycle(vector<vector<int>>& adj, int src, vector<bool>& visited) {
        queue<pair<int, int>> q;  // <node, parent>
        q.push({src, -1});
        visited[src] = 1;

        while (q.size()) {
            int node = q.front().first;
            int parent = q.front().second;

            q.pop();

            int neigh = adj[node].size();

            for (int i = 0; i < neigh; i++) {
                // node is already visited and not current node's parent
                // Hence!! Cycle Detected
                if (visited[adj[node][i]] && adj[node][i] != parent) {
                    return 1;
                }

                if (!visited[adj[node][i]]) {
                    visited[adj[node][i]] = 1;
                    q.push({adj[node][i], node});
                }
            }
        }

        return 0;
    }

    bool isCycle(vector<vector<int>>& adj) {
        // Code here
        int n = adj.size();

        vector<bool> visited(n, 0);

        for (int i = 0; i < n; i++) {  // starting BFS for every connected component
            if (!visited[i]) {         // if not visited
                if (cycle(adj, i, visited)) {
                    return 1;
                }
            }
        }

        return false;
    }
};
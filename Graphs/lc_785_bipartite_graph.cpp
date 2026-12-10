#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/is-graph-bipartite/description/
 * TC = O(V + 2E)
 * SC = O(V)
 */
class Solution {
   public:
    bool bfs(int src, vector<vector<int>>& graph, vector<int>& color) {
        queue<int> q;  // node and parent of node
        q.push(src);
        color[src] = 0;  // color the node zero with 0 color

        while (q.size()) {
            int node = q.front();
            q.pop();

            int col = !color[node];  // take opposite color of previous color

            for (auto adj : graph[node]) {
                if (color[adj] != -1 && color[adj] != col) {
                    return false;
                }
                if (color[adj] == -1) {
                    color[adj] = col;  // color the current node
                    q.push(adj);
                }
            }
        }

        return true;
    }
    bool isBipartite(vector<vector<int>>& graph) {
        // color the graph with two different colors such that no two nodes have
        // same color

        int n = graph.size();

        vector<int> color(n, -1);  // color of every node, uncoloured first

        for (int i = 0; i < n; i++) {  // checking for every connected component
            if (color[i] == -1) {
                if (!bfs(i, graph, color)) {
                    return false;
                }
            }
        }
        return true;
    }
};

// Using the DFS

class Solution {
   public:
    /* Using the DFS */
    bool dfs(int src, vector<vector<int>>& graph, vector<int>& color, int curr) {
        color[src] = curr;

        for (auto adj : graph[src]) {
            if (color[adj] == -1) {
                if (!dfs(adj, graph, color, !curr)) {
                    return false;
                }
            } else if (color[adj] == curr) {
                return false;
            }
        }

        return true;
    }
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);

        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                if (!dfs(i, graph, color, 0)) {
                    return false;
                }
            }
        }

        return true;
    }
};
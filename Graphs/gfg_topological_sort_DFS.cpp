#include <iostream>
#include <stack>
#include <vector>
using namespace std;

/**
 * https://www.geeksforgeeks.org/problems/topological-sort/1
 * TC = O(V + E)
 * SC = O(V)
 */
class Solution {
   public:
    void dfs(stack<int>& st, int src, vector<vector<int>>& adj, vector<bool>& visited) {
        visited[src] = true;

        for (auto node : adj[src]) {
            if (!visited[node]) {
                dfs(st, node, adj, visited);  // start DFS from every unvisited node
            }
        }

        st.push(src);  // if DFS is complete of node, store the node in stack
    }
    vector<int> topoSort(vector<vector<int>>& adj) {
        // code here
        int n = adj.size();

        stack<int> st;  // topo order is saved in stack

        vector<bool> visited(n, 0);

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(st, i, adj, visited);
            }
        }

        vector<int> topo(st.size());

        int i = 0;
        while (st.size()) {
            topo[i++] = st.top();
            st.pop();
        }

        return topo;
    }
};
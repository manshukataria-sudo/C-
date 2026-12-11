#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/**
 * https://www.geeksforgeeks.org/problems/topological-sort/1
 * TC = O(V + E)
 * SC = O(V)
 */
class Solution {
   public:
    vector<int> topoSort(vector<vector<int>>& adj) {
        // code here
        // Using the Kahn's algorithm BFS
        int n = adj.size();

        vector<int> indegree(n, 0);  // represents the no. of incoming edges on node

        for (int i = 0; i < n; i++) {
            for (auto node : adj[i]) {
                indegree[node]++;
            }
        }

        queue<int> q;
        for (int i = 0; i < n; i++) {  // if any indegree is 0 push in queue for BFS
            if (!indegree[i]) {
                q.push(i);
            }
        }

        vector<int> topo;  // for storing the topo sort order

        while (q.size()) {
            int node = q.front();
            q.pop();

            topo.push_back(node);  // all dependents of node are finished

            for (auto ele : adj[node]) {

                if (indegree[ele] > 0) {  // for every adjacent node reduce the indegree

                    indegree[ele]--;
                    
                    if (indegree[ele] == 0) {  // if indegree becoms 0, push in queue
                        q.push(ele);
                    }
                }
            }
        }

        return topo;
    }
};
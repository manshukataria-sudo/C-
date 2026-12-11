#include <iostream>
#include <queue>
#include <vector>

/**
 * https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1
 * TC = O(V + E)
 * SC = O(V)
 */

using namespace std;
class Solution {
   public:
    bool isCyclic(vector<vector<int>>& adj) {
        // code here
        int n = adj.size();

        // Using the BFS (Kahn's Algorithm)

        vector<int> indegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (auto ele : adj[i]) {
                indegree[ele]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);  // to start the BFS push node of indegree 0
            }
        }

        if (!q.size()) {  // no element have indegree 0. Hence, cycle detected
            return true;
        }

        int cnt = 0;  // for counting the elements in topo sort array

        while (q.size()) {
            int node = q.front();
            q.pop();
            cnt++;

            for (auto ele :
                 adj[node]) {  // reduce indegree by 1 of every node adjacent to current node
                indegree[ele]--;

                if (indegree[ele] == 0) {
                    q.push(ele);
                }
            }
        }

        return cnt != n;  // if no. of nodes in topo sort are not same as no. of nodes in graph
                          // Hence, cycle is present!!
    }
};
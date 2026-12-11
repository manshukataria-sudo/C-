#include <iostream>
#include <vector>
#include <queue>
using namespace std;
/** 
 * https://leetcode.com/problems/course-schedule-ii/
 * TC = O(V + E)
 * SC = O(V)
*/
class Solution {
public:
    vector<int> findOrder(int n, vector<vector<int>>& edges) {
        
        vector<vector<int>> graph(n);       // creating the adjacency list

        int total_edges = edges.size();

        vector<int> indegree(n, 0);

        for(int i = 0; i < total_edges; i++){
            graph[edges[i][1]].push_back(edges[i][0]);
            indegree[edges[i][0]]++;        // creating an indegree array
        }

        queue<int> q;

        for(int i = 0; i < n; i++){     // for Kahn's algo push the node in queue for BFS
            if(indegree[i] == 0){
                q.push(i);
            }
        }

        vector<int> topo;          // store order if possible, to return

        while(q.size()){
            int node = q.front();
            q.pop();
            topo.push_back(node);

            for(auto ele : graph[node]){
                indegree[ele]--;

                if(indegree[ele] == 0){
                    q.push(ele);
                }
            }

        }
        
        vector<int> arr;
        return (topo.size() == n) ? topo : arr;     
        // schedule is possible if size of topo array is same as no. of nodes else return 
        // empty array
    }
};
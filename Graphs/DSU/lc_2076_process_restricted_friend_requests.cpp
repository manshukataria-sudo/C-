#include <iostream>
#include <vector>

using namespace std;

/**
 * https://leetcode.com/problems/process-restricted-friend-requests/?envType=daily-question&envId=2026-11-29
 * TC = O(restrict * req * ackerman_func)
 * SC = O(N)
 * */
class Solution {
   public:
    int find(int a, vector<int>& parent) { return (a == parent[a]) ? a : find(parent[a], parent); }
    void Union(vector<int>& parent, vector<int>& rank, int a, int b) {
        a = find(a, parent);
        b = find(b, parent);

        if (a == b) {
            return;
        }

        if (rank[a] <= rank[b]) {
            parent[a] = b;
            rank[b]++;
        } else {
            parent[b] = a;
            rank[a]++;
        }
    }
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& request) {
        vector<int> parent(n);
        vector<int> rank(n, 0);
        vector<bool> result;

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        for (auto& req : request) {
            int x = req[0];
            int y = req[1];

            int rootX = find(x, parent);
            int rootY = find(y, parent);

            bool canBeFriends = true;

            if (rootX != rootY) {
                for (auto& res : restrictions) {
                    int u = res[0];
                    int v = res[1];

                    int rootU = find(u, parent);
                    int rootV = find(v, parent);

                    if ((rootU == rootX && rootV == rootY) || (rootU == rootY && rootV == rootX)) {
                        canBeFriends = false;
                        break;
                    }
                }
            }

            if (canBeFriends) {
                Union(parent, rank, x, y);
            }
            result.push_back(canBeFriends);
        }
        return result;
    }
};
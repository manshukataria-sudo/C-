#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

/**
 * https://leetcode.com/problems/smallest-string-with-swaps/description/
 * TC = O(N) * o(klogk)
 * SC = O(n)
 */
using namespace std;
class Solution {
   public:
    int find(int a, vector<int>& parent) {
        return parent[a] = (a == parent[a]) ? a : find(parent[a], parent);
    }
    void Union(int a, int b, vector<int>& parent, vector<int>& rank) {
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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        vector<int> parent(n);
        vector<int> rank(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        for (auto& p : pairs) {
            Union(p[0], p[1], parent, rank);
        }

        unordered_map<int, vector<int>> map;

        for (int i = 0; i < n; i++) {
            int par = find(parent[i], parent);
            map[par].push_back(i);
        }

        for (auto& [root, indices] : map) {
            int size = indices.size();

            string str = "";

            for (int i = 0; i < size; i++) {
                str += s[indices[i]];
            }

            sort(str.begin(), str.end());

            for (int i = 0; i < size; i++) {
                s[indices[i]] = str[i];
            }
        }

        return s;
    }
};
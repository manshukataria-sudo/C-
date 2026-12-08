#include <iostream>
#include <queue>
#include <vector>
using namespace std;

/**
 * Using BFS to count the distinct no. of nodes as it will be equal to the no. of distinct no. of
 * Substrings possible
 * https://www.geeksforgeeks.org/problems/count-of-distinct-substrings/1
 *
 * TC = O(n^2)
 * SC = O(n^2)
 */

/* class TrieNode {
   public:
    vector<TrieNode*> children;

    TrieNode() { children.resize(26, 0); }
};
class Solution {
   public:
    int bfs(TrieNode* root) {
        queue<TrieNode*> q;

        q.push(root);

        int count = 0;

        while (q.size()) {
            TrieNode* temp = q.front();
            q.pop();

            count++;

            for (int i = 0; i < 26; i++) {
                if (temp->children[i]) {
                    q.push(temp->children[i]);
                }
            }
        }

        return count;
    }
    void insert(TrieNode* root, string& s, int i, int j) {
        for (int k = i; k <= j; k++) {
            if (!root->children[s[k] - 'a']) {
                root->children[s[k] - 'a'] = new TrieNode();
            }

            root = root->children[s[k] - 'a'];
        }
    }
    int countSubs(string& s) {
        // code here
        int n = s.size();

        TrieNode* root = new TrieNode();

        for (int i = 0; i < n; i++) {
            insert(root, s, i, n - 1);
        }

        return bfs(root) - 1;
    }
}; */

/**
 * Best approach Counting the no. of nodes while creating them no need of BFS
 */

class TrieNode {
   public:
    vector<TrieNode*> children;

    TrieNode() { children.resize(26, 0); }
};
class Solution {
   public:
    int insert(TrieNode* root, string& s, int i, int j) {
        int count = 0;
        for (int k = i; k <= j; k++) {
            if (!root->children[s[k] - 'a']) {
                root->children[s[k] - 'a'] = new TrieNode();
                count++;
            }

            root = root->children[s[k] - 'a'];
        }

        return count;
    }
    int countSubs(string& s) {
        // code here
        int n = s.size();

        TrieNode* root = new TrieNode();

        int count = 0;
        for (int i = 0; i < n; i++) {
            count += insert(root, s, i, n - 1);
        }

        return count;
    }
};
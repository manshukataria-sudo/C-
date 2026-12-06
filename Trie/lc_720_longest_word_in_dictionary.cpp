#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

/**
 *
 * https://leetcode.com/problems/longest-word-in-dictionary/description/
 */
class TrieNode {
   public:
    char data;
    bool terminal;
    vector<TrieNode*> children;

    TrieNode(char data) {
        this->data = data;
        terminal = false;
        children.resize(26, 0);
    }
};
class Solution {
   public:
    void insert(TrieNode* root, string& word) {
        int n = word.size();

        for (int i = 0; i < n; i++) {
            if (!root->children[word[i] - 'a']) {
                root->children[word[i] - 'a'] = new TrieNode(word[i]);
            }

            root = root->children[word[i] - 'a'];
        }
        root->terminal = true;
    }

    string compare(TrieNode* root, string& word) {
        int n = word.size();

        for (int i = 0; i < n; i++) {
            if (!root->children[word[i] - 'a']) {
                return "";
            } else {
                root = root->children[word[i] - 'a'];
                if (!root->terminal) {
                    return "";
                }
            }
        }

        return word;
    }
    string longestWord(vector<string>& words) {
        sort(words.begin(), words.end(), [](string& a, string& b) { return a.size() < b.size(); });

        TrieNode* root = new TrieNode('\0');
        insert(root, words[0]);

        string ans = (words[0].size() == 1) ? words[0] : "";

        int n = words.size();

        for (int i = 1; i < n; i++) {
            insert(root, words[i]);
            string temp = compare(root, words[i]);
            if (temp.size() > ans.size()) {
                ans = temp;
            } else if (temp.size() == ans.size()) {
                if (ans > temp) {
                    ans = temp;
                }
            }
        }

        return ans;
    }
};
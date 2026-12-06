#include <iostream>
#include <vector>

using namespace std;

// Trie Node Structure:
class TrieNode {
   public:
    TrieNode* children[26];
    bool isEndOfWord;
    TrieNode() {
        for (int i = 0; i < 26; ++i) {
            children[i] = nullptr;
        }
        isEndOfWord = false;
    }
};
class Solution {
   public:
    void deleteKey(TrieNode* root, const string& key) {
        // code here
        TrieNode* temp = root;

        int n = key.size();

        bool flag = false;

        for (int i = 0; i < n; i++) {
            if (temp->children[key[i] - 'a']) {
                temp = temp->children[key[i] - 'a'];
            } else {
                flag = true;
                break;
            }
        }

        if (temp->isEndOfWord && !flag) {
            temp->isEndOfWord = false;
        }
    }
};

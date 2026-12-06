#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

/**
 *
 * https://leetcode.com/problems/implement-trie-prefix-tree/
 */
class TrieNode {
   public:
    char data;
    bool terminal;
    unordered_map<char, TrieNode*> children;

    TrieNode(char data) {
        this->data = data;
        terminal = false;
    }
};
class Trie {
   public:
    TrieNode* root;
    Trie() { root = new TrieNode('\0'); }

    void insert(string word) {
        TrieNode* temp = root;
        int n = word.size();

        for (int i = 0; i < n; i++) {
            if (!temp->children.count(word[i])) {
                TrieNode* newNode = new TrieNode(word[i]);
                temp->children[word[i]] = newNode;

                if (i == n - 1) {
                    newNode->terminal = true;
                }
            }
            temp = temp->children[word[i]];
            if (i == n - 1) {
                temp->terminal = true;
            }
        }
    }

    bool search(string word) {
        TrieNode* temp = root;
        int n = word.size();

        for (int i = 0; i < n; i++) {
            if (!temp->children.count(word[i])) {
                return false;
            } else {
                temp = temp->children[word[i]];
                if (i == n - 1 && !temp->terminal) {
                    return false;
                }
            }
        }

        return true;
    }

    bool startsWith(string prefix) {
        int n = prefix.size();

        TrieNode* temp = root;
        for (int i = 0; i < n; i++) {
            if (!temp->children.count(prefix[i])) {
                return false;
            }
            temp = temp->children[prefix[i]];
        }

        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
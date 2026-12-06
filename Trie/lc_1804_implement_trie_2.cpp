#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class TrieNode {
   public:
    char data;
    bool terminal;
    int words_end;
    int words_start;
    unordered_map<char, TrieNode*> children;

    TrieNode(char data) {
        this->data = data;
        this->terminal = false;
        this->words_end = words_start = 0;
    }

    void make_terminal() {
        this->terminal = true;
        this->words_end += 1;
    }
};
class Trie {
   public:
    TrieNode* root;
    Trie() { root = new TrieNode('\0'); }

    void insert(string word) {
        int n = word.size();

        TrieNode* temp = root;
        for (int i = 0; i < n; i++) {
            if (!temp->children.count(word[i])) {
                TrieNode* newNode = new TrieNode(word[i]);
                temp->children[word[i]] = newNode;
            }
            temp = temp->children[word[i]];
            temp->words_start += 1;
        }

        temp->make_terminal();
    }

    int countWordsEqualTo(string word) {
        int n = word.size();

        TrieNode* temp = root;

        for (int i = 0; i < n; i++) {
            if (!temp->children.count(word[i])) {
                return 0;
            }

            temp = temp->children[word[i]];
        }

        return (temp->terminal) ? temp->words_end : 0;
    }

    int countWordsStartingWith(string prefix) {
        int n = prefix.size();

        TrieNode* temp = root;

        for (int i = 0; i < n; i++) {
            if (!temp->children.count(prefix[i])) {
                return 0;
            }
            temp = temp->children[prefix[i]];
        }

        return temp->words_start;
    }

    void erase(string word) {
        int n = word.size();

        TrieNode* temp = root;
        for (int i = 0; i < n; i++) {
            if (!temp->children[word[i]]) {
                return;
            }
            temp = temp->children[word[i]];
            temp->words_start -= 1;
        }

        temp->words_end -= 1;

        if (temp->words_end == 0) {
            temp->terminal = false;
        }
    }
};
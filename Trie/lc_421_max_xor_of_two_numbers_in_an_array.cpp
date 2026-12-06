#include <iostream>
#include <vector>

using namespace std;

/**
 * TC = O(n)
 * SC = O(n)
 * https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/
 */
class TrieNode {
   public:
    TrieNode* left;
    TrieNode* right;

    TrieNode() {
        this->left = NULL;   // representing 0
        this->right = NULL;  // representing 1
    }
};
class Trie {
   public:
    TrieNode* root;
    Trie() { root = new TrieNode(); }
    void insert_num(int num) {
        TrieNode* temp = root;
        for (int i = 31; i >= 0; i--) {
            // getting the bits from right side of num
            bool bit = (num >> i) & 1;

            if (bit == 0) {
                if (!temp->left) {
                    temp->left = new TrieNode();
                }
                temp = temp->left;
            } else {
                if (!temp->right) {
                    temp->right = new TrieNode();
                }
                temp = temp->right;
            }
        }
    }

    int compare(int num) {  // returns the Max XOR value with Insert Values in Trie

        TrieNode* temp = root;

        int n = 0;
        for (int i = 31; i >= 0; i--) {
            // getting the bits from right side of num
            bool bit = (num >> i) & 1;

            if (bit == 0) {
                if (temp->right) {
                    temp = temp->right;
                    n = (n << 1) + 1;
                } else {
                    temp = temp->left;
                    n = (n << 1);
                }
            } else {
                if (temp->left) {
                    temp = temp->left;
                    n = (n << 1) + 1;
                } else {
                    temp = temp->right;
                    n = (n << 1);
                }
            }
        }

        this->insert_num(num);  // after getting the max XOR insert back the number in Trie
        return n;
    }
};
class Solution {
   public:
    int findMaximumXOR(vector<int>& nums) {
        int n = nums.size();
        Trie* head = new Trie();

        head->insert_num(nums[0]);

        int ans = 0;

        // calculate XOR from each value
        for (int i = 1; i < n; i++) {
            ans = max(ans, head->compare(nums[i]));
        }
        return ans;
    }
};
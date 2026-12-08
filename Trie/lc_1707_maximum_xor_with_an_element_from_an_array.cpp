#include <iostream>
#include <vector>
#include <algorithm>


/**   
 * https://leetcode.com/problems/maximum-xor-with-an-element-from-array/description/
*/
using namespace std;
class TrieNode {
   public:
    TrieNode* left;
    TrieNode* right;

    TrieNode() {
        this->left = NULL;
        this->right = NULL;
    }
};
class Solution {
   public:
    void insert(TrieNode* root, int num) {
        for (int i = 31; i >= 0; i--) {
            bool bit = (num >> i) & 1;

            if (bit == 0) {
                if (!root->left) {
                    root->left = new TrieNode();
                }
                root = root->left;
            } else {
                if (!root->right) {
                    root->right = new TrieNode();
                }
                root = root->right;
            }
        }
    }

    int maxXor(TrieNode* root, int num) {
        int ans = 0;

        for (int i = 31; i >= 0; i--) {
            bool bit = (num >> i) & 1;

            if (bit == 0) {
                if (root->right) {
                    ans = (ans << 1) + 1;
                    root = root->right;
                } else {
                    ans = (ans << 1);
                    root = root->left;
                }
            } else {
                if (root->left) {
                    ans = (ans << 1) + 1;
                    root = root->left;
                } else {
                    ans = ans << 1;
                    root = root->right;
                }
            }
        }

        return ans;
    }
    vector<int> maximizeXor(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();

        int q = queries.size();

        vector<vector<int>> arr(q, vector<int>(3));

        for (int i = 0; i < q; i++) {
            arr[i][0] = queries[i][0];
            arr[i][1] = queries[i][1];
            arr[i][2] = i;
        }

        sort(arr.begin(), arr.end(), [](vector<int>& a, vector<int>& b) { return a[1] < b[1]; });

        sort(nums.begin(), nums.end());

        vector<int> result(q);

        TrieNode* root = new TrieNode();

        int i = 0, j = 0;

        while (i < n && j < q) {
            if (nums[i] <= arr[j][1]) {
                insert(root, nums[i++]);
            } else {
                if (i == 0) {
                    result[arr[j][2]] = -1;
                    j++;
                } else {
                    result[arr[j][2]] = maxXor(root, arr[j][0]);
                    j++;
                }
            }
        }

        while (j < q) {
            result[arr[j][2]] = maxXor(root, arr[j][0]);
            j++;
        }

        return result;
    }
};
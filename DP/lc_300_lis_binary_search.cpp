#include <iostream>
#include <vector>

using namespace std;

/**
 * https://leetcode.com/problems/longest-increasing-subsequence/
 * TC = O(nlogn)
 * SC = O(n)
 */
class Solution {
   public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> result;
        result.push_back(nums[0]);

        for (int i = 1; i < n; i++) {
            if (result.back() < nums[i]) {
                result.push_back(nums[i]);
            } else {
                // calculating the lower_bound
                auto it = lower_bound(result.begin(), result.end(), nums[i]);
                *it = nums[i];
            }
        }
        return result.size();
    }
};
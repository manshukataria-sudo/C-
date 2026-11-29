#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/largest-divisible-subset/
 * TC = O(N^2)
 * SC = O(N)
 * It is based upon common pattern of LIS, which is also used to print the LIS
 * ## IMPORTANT
 */

class Solution {
   public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());

        vector<int> lis(n, 1);
        vector<int> prev(n, -1);
        int idx = 0;

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] % nums[j] == 0) {
                    if (lis[j] + 1 > lis[i]) {
                        lis[i] = lis[j] + 1;
                        prev[i] = j;
                        if (lis[i] > lis[idx]) {
                            idx = i;
                        }
                    }
                }
            }
        }
        vector<int> result;

        while (idx != -1) {
            result.push_back(nums[idx]);
            idx = prev[idx];
        }
        return result;
    }
};
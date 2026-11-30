#include <iostream>
#include <vector>

using namespace std;

//  https://leetcode.com/problems/minimum-number-of-removals-to-make-mountain-array/description/
/**
 *
 * TC = O(n^ 2)
 * SC = O(n)
 * It is the pattern of finding the longest Mountain array using the printing LIS pattern.
 * Then remove the longest mountain array from the given array and get the minimum no. of elements
 * to remove to make it mountain array.
 */
class Solution {
   public:
    int minimumMountainRemovals(vector<int>& arr) {
        int n = arr.size();

        int ans = 0;

        vector<int> dp1(n, 1);
        vector<int> dp2(n, 1);

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (arr[j] < arr[i] && dp1[j] + 1 > dp1[i]) {
                    dp1[i] = dp1[j] + 1;
                }
            }
        }

        for (int i = n - 2; i >= 0; i--) {
            for (int j = n - 1; j > i; j--) {
                if (arr[j] < arr[i] && dp2[j] + 1 > dp2[i]) {
                    dp2[i] = dp2[j] + 1;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            if (dp1[i] > 1 && dp2[i] > 1) {
                ans = max(ans, dp1[i] + dp2[i]);
            }
        }

        cout << ans << "\n";
        return n - ans + 1;
    }
};
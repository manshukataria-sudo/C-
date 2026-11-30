#include <iostream>
#include <vector>

using namespace std;

/**
 * TC = O(N)
 * SC = O(N)
 */
class Solution {
   public:
    int longestMountain(vector<int>& arr) {
        int n = arr.size();

        vector<int> dp1(n, 1);
        vector<int> dp2(n, 1);

        int ans = 0;

        for (int i = 1; i < n; i++) {
            int j = i - 1;
            if (arr[j] < arr[i] && dp1[j] + 1 > dp1[i]) {
                dp1[i] = dp1[j] + 1;
            }

            if (arr[n - j - 1] < arr[n - i - 1] && dp2[n - j - 1] + 1 > dp2[n - i - 1]) {
                dp2[n - i - 1] = dp2[n - j - 1] + 1;
            }
        }

        for (int i = 0; i < n; i++) {
            if (dp1[i] > 1 && dp2[i] > 1) {
                ans = max(ans, dp1[i] + dp2[i]);
            }
        }

        return (ans - 1 < 3) ? 0 : ans - 1;
    }
};
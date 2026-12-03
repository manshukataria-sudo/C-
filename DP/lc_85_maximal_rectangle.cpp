#include <iostream>
#include <stack>
#include <vector>
using namespace std;
/**
 * https://leetcode.com/problems/maximal-rectangle/
 * TC = O(rows * 3 * cols)
 * SC = O(cols)
 *
 */
class Solution {
   public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();

        vector<int> dp(cols);

        int max_area = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (matrix[i][j] == '1') {
                    dp[j]++;
                } else {
                    dp[j] = 0;
                }
            }

            stack<int> st;
            for (int k = 0; k < cols; k++) {
                while (st.size() && dp[k] < dp[st.top()]) {
                    int idx = st.top();
                    st.pop();
                    int psI = (st.size()) ? st.top() : -1;

                    max_area = max(max_area, dp[idx] * (k - psI - 1));
                }
                st.push(k);
            }

            while (st.size()) {
                int idx = st.top();
                st.pop();
                int psI = (st.size()) ? st.top() : -1;

                max_area = max(max_area, dp[idx] * (cols - psI - 1));
            }
        }

        return max_area;
    }
};
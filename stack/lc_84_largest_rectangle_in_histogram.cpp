#include <iostream>
#include <stack>
#include <vector>

using namespace std;
/**
 * https://leetcode.com/problems/largest-rectangle-in-histogram/description/
 * TC = O(N)
 * SC = O(N)
 */
class Solution {
   public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();

        stack<int> st;
        int max_area = 0;
        for (int i = 0; i < n; i++) {
            while (st.size() && heights[i] < heights[st.top()]) {
                int idx = st.top();
                st.pop();
                int psI = (st.size()) ? st.top() : -1;

                max_area = max(max_area, heights[idx] * (i - psI - 1));
            }
            st.push(i);
        }
        while (st.size()) {
            int idx = st.top();
            st.pop();
            int psI = (st.size()) ? st.top() : -1;
            max_area = max(max_area, heights[idx] * (n - psI - 1));
        }

        return max_area;
    }
};
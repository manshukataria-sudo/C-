#include <algorithm>
#include <iostream>
#include <vector>

/**
 * https://leetcode.com/problems/sort-characters-by-frequency/
 * TC = O(n)
 * SC = O(62)
 */

using namespace std;
class Solution {
   public:
    string frequencySort(string s) {
        int n = s.size();

        vector<vector<int>> freq(62, vector<int>(2));

        for (int i = 0; i < 62; i++) {
            freq[i][0] = i;
            freq[i][1] = 0;
        }

        for (int i = 0; i < n; i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') {
                freq[s[i] - 39][1]++;
            } else if (s[i] >= 'a' && s[i] <= 'z') {
                freq[s[i] - 'a'][1]++;
            } else {
                freq[s[i] + 4][1]++;
            }
        }

        sort(freq.begin(), freq.end(), [](vector<int>& a, vector<int>& b) { return a[1] > b[1]; });

        int curr = 0;
        for (int i = 0; i < 62; i++) {
            if (!freq[i][1]) {
                break;
            }

            int count = freq[i][1];
            char ch;
            if (freq[i][0] <= 25) {
                ch = freq[i][0] + 'a';
            } else if (freq[i][0] >= 52) {
                ch = freq[i][0] - 4;
            } else {
                ch = freq[i][0] + 39;
            }
            while (count) {
                s[curr++] = ch;
                count--;
            }
        }

        return s;
    }
};
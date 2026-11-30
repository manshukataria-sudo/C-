#include <iostream>
#include <vector>

using namespace std;

/**
 * TC = O (n)
 * SC = O (1)
 */
class Solution {
   public:
    bool validMountainArray(vector<int>& arr) {
        int n = arr.size();
        if (n < 3) {
            return 0;
        }
        int i = 1;
        while (i < n && arr[i] > arr[i - 1]) {
            i++;
        }

        if (i == n || i == 1 || arr[i] == arr[i - 1]) {
            return 0;
        }

        while (i + 1 < n && arr[i] > arr[i + 1]) {
            i++;
        }

        if (i == n - 1 && arr[i] < arr[i - 1]) {
            return 1;
        }

        return 0;
    }
};
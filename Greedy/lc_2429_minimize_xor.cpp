#include <iostream>
#include <vector>

using namespace std;

/**
 * TC = O(32)
 * SC = O(1)
 * https://leetcode.com/problems/minimize-xor/description/
 */
class Solution {
   public:
    int countBits(int num) {
        int count = 0;
        while (num) {
            count++;
            num = num & (num - 1);
        }
        return count;
    }
    int minimizeXor(int num1, int num2) {
        int bits1 = countBits(num1);
        int bits2 = countBits(num2);

        if (bits1 == bits2) {
            return num1;
        } else if (bits2 > bits1) {
            int count = bits2;
            int ans = 0;

            for (int i = 31; i >= 0; i--) {
                bool bit = (num1 >> i) & 1;
                if (bit == 1) {
                    ans = ans + (1 << i);
                    count--;
                }
            }

            for (int i = 0; i <= 31 && count; i++) {
                bool bit = (ans >> i) & 1;

                if (bit == 0) {
                    ans += (1 << i);
                    count--;
                }
            }

            return ans;
        }

        int count = bits2;
        int ans = 0;
        for (int i = 31; i >= 0 && count; i--) {
            bool bit = (num1 >> i) & 1;
            if (bit == 1) {
                ans = ans + (1 << i);
                count--;
            }
        }
        return ans;
    }
};
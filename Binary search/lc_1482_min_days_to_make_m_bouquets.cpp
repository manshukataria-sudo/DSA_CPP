#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/description/
 * TC = O(n log n)
 * SC = O(1)
  */
class Solution {
public:
    bool f(int mid, vector<int>& bloomDay, int m, int k) {

        int curr_flowers = 0, i = 0, n = bloomDay.size();

        while (i < n) {

            int adj = 0;
            while (i < n && bloomDay[i] <= mid) {
                adj += 1;
                i += 1;
            }

            curr_flowers += (adj / k);
            i += 1;
        }

        return (curr_flowers >= m) ? true : false;
    }
    int minDays(vector<int>& bloomDay, int m, int k) {

        if ((long long)m * (long long)k > bloomDay.size()) { // if there are not enough flowers
            return -1;
        }

        int lo = 1, hi = bloomDay[0], mid;

        for (auto& ele : bloomDay) {        // finding the min days in the range of Days
            hi = max(ele, hi);
        }

        int ans;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;

            if (f(mid, bloomDay, m, k)) {
                ans = mid;

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
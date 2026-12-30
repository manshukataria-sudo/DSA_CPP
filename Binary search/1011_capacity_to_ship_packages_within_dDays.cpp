#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/description/
 * TC = O(N * log N)
 * SC = O(1)
  */
class Solution {
public:
    bool canPass(int mid, vector<int>& weights, int days) {
        if (mid == 0) {
            return 0;
        }

        int n = weights.size();
        int curr_days = 0;
        int i = 0;

        while (i < n) {     // finding the no. of days with current capacity

            int cap = 0;

            while (i < n && (cap + weights[i]) <= mid) {        // maximize the current days' capacity
                cap += weights[i];
                i++;
            }

            curr_days += 1;
        }

        return (curr_days <= days && i == n) ? true : false;
    }
    int shipWithinDays(vector<int>& weights, int days) {

        int hi = 0, lo = 1, mid;        // defining the search space for binary search

        for (auto& ele : weights) {
            hi += ele;
            lo = max(ele, lo);
        }

        int ans;

        while (lo <= hi) {

            mid = lo + (hi - lo) / 2;

            if (canPass(mid, weights, days)) {
                ans = mid;                      // minimum value will be stored in the ans
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
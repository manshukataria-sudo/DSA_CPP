#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/minimum-speed-to-arrive-on-time/
 * TC = O(n log n)
 * SC = O(1)
  */
class Solution {
public:
    bool f(vector<int>& dist, int mid, double hour) {

        int curr_hour = 0;
        int n = dist.size();

        for (int i = 0; i < n - 1; i++) {

            curr_hour += (dist[i] / mid);

            if (dist[i] % mid != 0) {
                curr_hour += 1;
            }
        }

        double total = (double)curr_hour + (dist[n - 1] * 1.00 / mid); 

        return total - hour <= 0 ? true : false;
    }
    int minSpeedOnTime(vector<int>& dist, double hour) {
        int n = dist.size();
        if (hour <= n - 1) {
            return -1;
        }

        int lo = 1, hi = 1e7, mid;

        int ans;
        while (lo <= hi) {

            mid = lo + (hi - lo) / 2;

            if (f(dist, mid, hour)) {
                ans = mid;

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
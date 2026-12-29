#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/minimum-time-to-complete-trips/
 * TC = O(N * log N)
 * SC = O(1)
  */
class Solution {
public:
    long long f(long long mid, vector<int>& time) {
        if (mid == 0) {
            return 0;
        }

        long long trips = 0;

        for (auto& ele : time) {            // no. of trips can be completed in mid time
            trips += (mid / ele);
        }

        return trips;
    }
    long long minimumTime(vector<int>& time, int totalTrips) {

        long long hi = time[0];
        long long lo;

        for (auto& ele : time) {
            if (ele < hi) {
                hi = ele;
            }
        }

        lo = 1;

        hi *= totalTrips;           // using the binary search for finding the optimum answer
        long long mid;

        while (lo <= hi) {      // it's kind of brute force finding answer by trying, elements from search space

            mid = lo + (hi - lo) / 2;

            long long countTrips = f(mid, time);

            if (countTrips >= totalTrips) {

                if (f(mid - 1, time) < totalTrips) {
                    return mid;
                }

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return 0;
    }
};
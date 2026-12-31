#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

/** 
 * https://leetcode.com/problems/magnetic-force-between-two-balls/description/
 * TC = O(n log n)
 * SC = O(1)
  */
class Solution {
public:
    bool f(int mid, int balls, vector<int>& position) {

        int prevPos = position[0];
        int curr_balls = 1;

        for (auto& ele : position) {
            if (ele - prevPos >= mid) {
                curr_balls += 1;
                prevPos = ele;
            }
        }

        return curr_balls >= balls ? true : false;
    }
    int maxDistance(vector<int>& position, int m) {

        sort(position.begin(), position.end()); 
                                                // getting position in increasing order

        int lo = 1, hi = 0, mid;

        int minPos = INT_MAX, maxPos = -1;

        for (auto& ele : position) {
            minPos = min(minPos, ele);
            maxPos = max(maxPos, ele);
        }

        hi = maxPos - minPos; // maximum force possible

        int ans;
        while (lo <= hi) {

            mid = lo + (hi - lo) / 2;

            if (f(mid, m, position)) {
                ans = mid;

                lo = mid + 1; // we have to maximize the force, leave all the
                              // lower values
            } else {
                hi = mid - 1;
            }
        }

        return ans;
    }
};
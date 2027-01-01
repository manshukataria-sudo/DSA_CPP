#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/house-robber-iv/description/
 * TC = O(N log N)
 * SC = O(1)
  */
class Solution {
public:
    bool f(int mid, vector<int>& nums, int k) {
        
        int count = 0;
        int n = nums.size();
        int prev = -2;
        
        for (int i = 0; i < n; ++i) {       // count the no. of houses, from which "mid" amount can be stolen

            if(nums[i] <= mid && i - prev >= 2){
                count += 1;
                prev = i;
            }
        }

        return (count >= k) ? true : false;
    }
    int minCapability(vector<int>& nums, int k) {

        int lo = 1e9, hi = nums[0], mid;

        for (auto& ele : nums) {        // binary search on answer
            hi = max(ele, hi);
            lo = min(ele, lo);
        }

        int ans;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;

            if (f(mid, nums, k)) {      // check if current mid is possible
                ans = mid;

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
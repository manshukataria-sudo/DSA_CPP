#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/minimum-limit-of-balls-in-a-bag/description/
 * TC = O(n log n)
 * SC = O(1)
  */
class Solution {
public:
    bool f(vector<int>& nums, int mid, int ops) {
        long long curr = 0;

        for (auto& ele : nums) {
            if(ele > mid){
                
                curr += (ele/mid);

                if(ele % mid == 0){
                    curr -= 1;
                }
            }
        }

        return (curr <= ops) ? true : false;
    }
    int minimumSize(vector<int>& nums, int maxOperations) {

        int lo = 1, hi = nums[0], mid;

        for (auto& ele : nums) {        // finding range for binary search
            hi = max(ele, hi);
        }

        int ans;
        while (lo <= hi) {

            mid = lo + (hi - lo) / 2;

            if (f(nums, mid, maxOperations)) {      // finding the minimum answer
                ans = mid;

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
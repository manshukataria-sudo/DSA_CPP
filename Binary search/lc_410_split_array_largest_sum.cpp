#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/split-array-largest-sum/
 * TC = O(n logn)
 * SC = O(1)
  */
class Solution {
public:
    bool f(vector<int>& nums, int k, int mid){

        int i = 0, n = nums.size();

        int partitions = 0;

        while(i < n){

            int curr_sum = 0;

            while(i < n && curr_sum + nums[i] <= mid){
                curr_sum += nums[i];
                i += 1;
            }

            partitions += 1;

            if(partitions > k){
                return false;
            }
        }

        return (partitions <= k) ? true : false;
    }
    int splitArray(vector<int>& nums, int k) {

        int lo = 0, hi = 0, mid;

        for (auto& ele : nums) {
            hi += ele;
        }

        int ans;

        while(lo <= hi){

            mid = lo + (hi - lo)/2;

            if(f(nums, k, mid)){
                ans = mid;

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
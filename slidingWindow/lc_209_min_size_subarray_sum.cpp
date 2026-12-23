#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/minimum-size-subarray-sum/\
 * TC = O(N)
 * SC = O(1)
  */
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {

        int n = nums.size();

        int length = 1e9;

        int i = 0, j = 0, sum = 0;

        while(i < n){

            sum += nums[i];

            while(sum >= target){

                length = min(length, i - j + 1);
                sum -= nums[j];
                j++;

            }

            i++;
            
        }

        return length == 1e9 ? 0 : length; 
    }
};
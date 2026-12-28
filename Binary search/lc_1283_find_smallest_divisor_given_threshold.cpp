#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/find-the-smallest-divisor-given-a-threshold/
 * TC = O(max_ele * log n)
 * SC = O(1)
  */
class Solution {
public:
    bool f(vector<int>& nums, int threshold, int num){
        if(num == 0){
            return false;
        }

        int sum = 0;

        for(auto &ele : nums){

            sum += (ele/num);

            if(ele % num != 0){         // increment if not the perfect multiple, to get greatest interger
                sum += 1;
            }
        }

        return (sum <= threshold) ? true : false; 
    }
    int smallestDivisor(vector<int>& nums, int threshold) {

        int max_ele = nums[0];

        for(auto &ele : nums){
            max_ele = max(max_ele, ele);
        }

        int lo = 1;
        int hi = max_ele;
        int mid;

        while(lo <= hi){        // using the binary search in max_element and 1 to find divisor

            mid = lo + (hi - lo)/2;

            if(f(nums, threshold, mid)){

                if(!f(nums, threshold, mid - 1)){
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
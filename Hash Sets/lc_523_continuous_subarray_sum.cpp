#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;
/** 
 * https://leetcode.com/problems/continuous-subarray-sum/description/
 * TC = O(N)
 * SC = O(N)
*/
class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        
        if(k == 1 && n >= 2){
            return true;
        }

        unordered_map<int, int> map;        // < remainder, prefixSum >

        int sum = 0;

        for(int i = 0; i < n; i++){         // if remainder of prefixSum/k of two elements is same
                                            // it means multiple of k is added in first prefixSum
            sum += nums[i];
            
            if((map.count(sum % k) && i - map[sum % k] >= 2) || (sum % k == 0 && i > 0)){
                return true;
            }

            if(!map.count(sum % k)){        // if remainder is already stored, no need to store
                map[sum % k] = i;           // later index
            }

        }

        return false;

    }
};
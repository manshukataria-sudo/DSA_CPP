#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

/**
 * https://leetcode.com/problems/subarray-sum-equals-k/
 * TC = O(N)
 * SC = O(N)
 */
class Solution {
   public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size();

        unordered_map<int, int> preSum;  // storing the frequency of sums in map

        int count = 0;
        int sum = 0;  // it's the sum till current element

        for (int i = 0; i < n; i++) {
            sum += nums[i];

            if (preSum.count(sum - k)) {
                count += preSum[sum - k];
            }

            if (sum == k) {
                count++;
            }

            preSum[sum] += 1;
        }

        return count;
    }
};
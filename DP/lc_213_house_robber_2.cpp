#include <iostream>
#include <vector>

using namespace std;
/** 
 * TC = O(N)
 * SC = O(N)
 * https://leetcode.com/problems/house-robber-ii/
  */
class Solution {
public:
    int rob(vector<int>& nums) {
        
        int n = nums.size();

        if(n == 1){
            return nums[0];     // base case when there is only one house
        }

        vector<vector<int>> dp(2, vector<int>(n));

        dp[0][0] = nums[0];
        dp[1][0] = 0;
        dp[0][1] = max(nums[0], nums[1]);
        dp[1][1] = nums[1];

        for(int i = 2; i < n; i++){

            dp[0][i] = max(dp[0][i - 1], nums[i] + dp[0][i - 2]); // 1st house is allowed
            dp[1][i] = max(dp[1][i - 1], nums[i] + dp[1][i - 2]); // 1st house is not allowed

        }

        return max(dp[0][n - 2], dp[1][n - 1]);

    }
};
#include <iostream>
#include <stack>
#include <vector>

/** 
 * https://leetcode.com/problems/daily-temperatures/
 * TC = O(N)
 * SC = O(N)
 */
using namespace std;
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& nums) {
        
        int n = nums.size();

        stack<pair<int, int>> st;

        vector<int> ans(n);

        for(int i = n - 1; i >= 0; i--){

            int days = 1;

            while(st.size() && st.top().first <= nums[i]){
                days += st.top().second;
                st.pop();
            }

            days = st.size() ? ans[i] = days : ans[i] = 0;

            st.push({nums[i], days});

        }

        return ans;
    }
};
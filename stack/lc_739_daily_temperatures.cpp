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


/** 
 * TC = O(N)
 * SC = O(1)
*/
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& nums) {
        
        int n = nums.size();

        vector<int> ans(n);

        vector<int> future(71, 1e8);

        for(int i = n - 1; i >= 0; i--){

            int temp = nums[i];
            int idx = 1e8;

            for(int j = temp - 29; j <= 70; j++){   
                idx = min(idx, future[j]);          // finding future latest indics
            }

            (idx == 1e8) ? ans[i] = 0 : ans[i] = idx - i;

            future[temp - 30] = i;

        }

        return ans;
    }
};
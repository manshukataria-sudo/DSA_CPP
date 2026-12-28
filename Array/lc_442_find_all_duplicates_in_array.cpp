#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/find-all-duplicates-in-an-array/
 * TC = O(N)
 * SC = O(N)
  */
class Solution {
public:
    vector<int> findDuplicates(vector<int>& nums) {
        
        int n = nums.size();

        vector<bool> visited(n + 1, false);

        vector<int> ans;

        for(auto &ele : nums){
            if(visited[ele]){
                ans.push_back(ele);
            } else {
                visited[ele] = true;
            }
        }

        return ans;

    }
};
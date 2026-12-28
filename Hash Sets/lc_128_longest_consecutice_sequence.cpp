#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;
/** 
 * https://leetcode.com/problems/longest-consecutive-sequence/
 * TC = O(N)
 * SC = O(N)
  */
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        
        int n = nums.size();

        unordered_set<int> st;

        for(auto num : nums){
            st.insert(num);         // created set of unique elements
        }

        int max_length = 0;

        for(auto &num : st){

            if(!st.count(num - 1)){      // if num - 1 is not present, it can start a sequence

                int curr_length = 1;
                int ele = num + 1;

                while(st.count(ele) > 0){

                    ele += 1;                   // increase the seq. length, and find next element 
                    curr_length += 1;
                }
                
                max_length = max(max_length, curr_length);
            }

        }

        return max_length;
    }
};
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

/** 
 * https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string-ii/
 * TC = O(N)
 * SC = O(N)
  */
class Solution {
public:
    string removeDuplicates(string s, int k) {
        
        int n = s.length();

        stack<pair<char, int>> st;      // storing the character with frequency
        
        int i = 0;

        while(i < n){

            if(st.size() && st.top().first == s[i]){

                st.top().second += 1;

                if(st.top().second == k){       // pop the same elements if frequency has reached k
                    st.pop();
                }
            }
            else {
                st.push({s[i], 1});
            }
            
            i++;
        }


        string ans = "";
        while(st.size()){

            char ch = st.top().first;
            int count = st.top().second;

            while(count--){     // build the answer string
                ans += ch;
            }

            st.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
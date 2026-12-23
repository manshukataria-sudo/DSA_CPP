#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

/** 
 * https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/
 * TC = O(N)
 * SC = O(N)
*/

class Solution {
public:
    string removeDuplicates(string s) {
        
        int n = s.length();

        int i = 0;

        stack<char> st;
        string ans = "";

        while(i < n){

            if(!st.size() || st.top() != s[i]){
                st.push(s[i]);
            } else {
                while(st.size() && st.top() == s[i]){
                    st.pop();
                }
            }
            i++;
        }

        while(st.size()){
            ans += st.top();
            st.pop();
        }

        reverse(ans.begin(), ans.end());
        
        return ans;
    }
};
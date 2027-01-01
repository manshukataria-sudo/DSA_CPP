#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/maximum-number-of-removable-characters/
 * TC = O(n log n)
 * SC = O(n)
  */
class Solution {
public:
    bool f(int mid, string& s, string& p, vector<int>& removable){

        vector<bool> removed(s.size(), false);

        for(int i = 0; i < mid; i++){
            removed[removable[i]] = true;       // mark the first "mid" indices as removed
        }

        int i = 0, j = 0;
        int m = s.size(), n = p.size();

        while(i < m && j < n){              // check if p is still subsequence of s, after removing characters

            if(removed[i]){
                i += 1;
            } else if (s[i] == p[j]){
                i += 1;
                j += 1;
            } else {
                i += 1;
            }
        }

        return (j == n) ? true : false;         // if all chars of p are found in s, it's subsequence, return true
    }
    int maximumRemovals(string s, string p, vector<int>& removable) {
        
        int lo = 0, hi = removable.size(), mid;

        int ans;

        while(lo <= hi){
            mid = lo + (hi - lo)/2;

            if(f(mid, s, p, removable)){
                ans = mid;

                lo = mid + 1;               // we have to remove as much chars as possible
            } else {
                hi = mid - 1;
            }
        }

        return ans;
    }
};
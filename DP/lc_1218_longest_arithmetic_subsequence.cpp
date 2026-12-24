#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

/** 
 * https://leetcode.com/problems/longest-arithmetic-subsequence-of-given-difference/description/
 * TC = O(N)
 * SC = O(N)
  */
class Solution {
public:
    int longestSubsequence(vector<int>& arr, int difference) {
        
        int n = arr.size();

        unordered_map<int, int> mp;     // element -> length

        int lis = 1;

        for(int i = 0; i < n; i++){

            if(mp.count(arr[i] - difference)){      // find if any previous element exists with difference

                mp[arr[i]] = mp[arr[i] - difference] + 1;

                lis = max(lis, mp[arr[i]]);

            } else {

                mp[arr[i]] = 1;
            }

        }

        return lis;
    }
};
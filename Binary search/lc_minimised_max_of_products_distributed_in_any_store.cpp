#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/minimized-maximum-of-products-distributed-to-any-store/
 * TC = O(n log n)
 * SC = O(1)
  */
class Solution {
public:
    bool f(int mid, vector<int>& quant, int n){
        if(mid == 0){
            return 0;
        }
        int curr_shops = 0;

        for(auto &ele : quant){
            curr_shops += (ele / mid);              // no. of shops to current product can be distributed

            if(ele % mid != 0){
                curr_shops += 1;
            }
        }

        return (curr_shops <= n) ? true : false;
    }
    int minimizedMaximum(int n, vector<int>& quant) {
        
        int lo = 0, hi = quant[0], mid;

        for(auto &ele : quant){
            hi = max(ele, hi);
        }

        int ans;

        while(lo <= hi){

            mid = lo + (hi - lo)/2;

            if(f(mid, quant, n)){
                ans = mid;

                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        return ans;
    }
};
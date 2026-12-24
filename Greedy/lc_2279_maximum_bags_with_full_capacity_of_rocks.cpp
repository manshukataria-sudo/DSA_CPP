#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
/** 
 * https://leetcode.com/problems/maximum-bags-with-full-capacity-of-rocks/
 * TC = O(n * log n)
 * SC = O(n)
  */
class Solution {
public:
    int maximumBags(vector<int>& capacity, vector<int>& rocks, int additionalRocks) {
        
        int n = rocks.size();

        vector<int> info(n);

        for(int i = 0; i < n; i++){
            info[i] = capacity[i] - rocks[i];
        }

        sort(info.begin(), info.end());     // sort the requirement array for min requirements first

        int i = 0; 
        int count = 0;

        while(i < n && additionalRocks > 0){

            if(additionalRocks >= info[i]){

                count += 1;
                additionalRocks -= info[i];

            } else {
                break;
            }

            i++;
        }

        return count;
    }
};
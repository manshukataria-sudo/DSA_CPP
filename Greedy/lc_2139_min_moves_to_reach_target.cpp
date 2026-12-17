#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/minimum-moves-to-reach-target-score/description/
 * TC = O(target)
  */
class Solution {
public:
    int minMoves(int target, int maxDoubles) {

        int ans = 0;        

        while (target != 1) {           // just traverse the reverse react target to 1

            if (target % 2 == 0 && maxDoubles) {    // reduce max if possible

                target /= 2;

                ans++;

                maxDoubles--;

            } else {

                if(maxDoubles == 0){
                    return ans + target - 1;
                }

                target -= 1;
                ans++;
            }
        }
        return ans;
    }
};
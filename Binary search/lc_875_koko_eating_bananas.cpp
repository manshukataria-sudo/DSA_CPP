#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/koko-eating-bananas/
 * TC = O(Nlog(maxPile))
 * SC = O(1)
  */
class Solution {
public:
    bool canEat(int k, vector<int>& piles, int h){
        if(k == 0){
            return 0;
        }

        int curr = 0;

        for(auto & ele : piles){

            curr += (ele / k);

            if(ele % k != 0){
                curr += 1;
            }

            if(curr > h){
                return false;
            }
        }

        return true;

    }
    int minEatingSpeed(vector<int>& piles, int h) {
        
        int n = piles.size();

        int max_pile = piles[0];

        for(auto &ele : piles){
            max_pile = max(ele, max_pile);      // max_speed can be the max size of pile
        }

        int low = 1; 
        int high = max_pile;
        int mid;

        while(low <= high){

            mid = low + (high - low)/2;

            if(canEat(mid, piles, h)){

                if(!canEat(mid - 1, piles, h)){     // check if it's the lowest possible speed to eat
                    return mid;
                } else {
                    high = mid - 1;
                }
            }
            else{
                low = mid + 1;
            }
        }

        return 0;
    }
};
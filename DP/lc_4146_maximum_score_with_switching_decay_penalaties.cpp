#include <iostream>
#include <vector>
#include <climits>
using namespace std;

/** 
 * 
 * https://leetcode.com/problems/maximum-score-with-switching-and-decay-penalties-i/description/
 * Using the 3D Dp
*/
class Solution {
public:
    long long f(vector<vector<vector<long long>>>& dp, int step, int state, int k,  vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay){
        
        if(step == events.size()){
            return 0;
        }

        if(state != -1 && dp[step][state][k] != -1){
            return dp[step][state][k];
        }

        long long score = LONG_MIN;


        for(int i = 0; i < 3; i++){

            if(i == state){

                long long newScore = events[step][i] - (decay[i] * k) + f(dp, step + 1, i, k + 1, events, transitionCost, decay);

                score = max(score, newScore);
            } else {

                long long newScore = events[step][i] + f(dp, step + 1, i, 1, events, transitionCost, decay);

                if(step > 0){
                    newScore -= transitionCost[state][i];
                }

                score = max(score, newScore);

            }

        }
        

        return state == -1 ? score : dp[step][state][k] = score;

    }

    long long maxScore(vector<vector<int>>& events, vector<vector<int>>& transitionCost, vector<int>& decay) {
        
        int n = events.size();

        vector<vector<vector<long long>>> dp(n, vector<vector<long long>>(3, vector<long long>(n, -1)));

        return f(dp, 0, -1, 0, events, transitionCost, decay);

    }
};
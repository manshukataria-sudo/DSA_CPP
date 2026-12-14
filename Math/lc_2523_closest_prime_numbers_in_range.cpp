#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/closest-prime-numbers-in-range/description/
 * 
*/
class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        
        vector<bool> isPrime(right + 1, true);

        isPrime[0] = isPrime[1] = false;

        for(int i = 2; i * i <= right; i++){

            if(isPrime[i]){
                
                for(int j = 2; i * j <= right; j++){

                    isPrime[i * j] = false;

                }
            }
        }

        vector<int> ans = {1, 10000000};

        int i = left + 1, j = left;

        while(i <= right){

            if(isPrime[i]){

                if(isPrime[j]){

                    if(i - j < ans[1] - ans[0]){

                        ans[0] = j;
                        ans[1] = i;
                    }
                } 
                
                j = i;

            }
            i++;
        }

        if(ans[1] == 1e7){
            ans[0] = ans[1] = -1;
        }

        return ans;

    }
};
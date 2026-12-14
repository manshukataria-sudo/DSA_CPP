#include <iostream>
#include <vector>
#include <climits>
using namespace std;

/** 
 * https://leetcode.com/problems/longest-subsequence-with-prime-differences-ii/description/
 * TC = O(n * n) + O(max_ele * log log max_ele)
 * SC = O(n) + O(max_ele)
  */
class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {

        int n = nums.size();

        int max_ele = INT_MIN;

        for(int i = 0; i < n; i++){

            max_ele = max(max_ele, nums[i]);        // find the max element from array, for isPrime array

        }

        // mark the primes using sieve of eratosthenses

        vector<bool> isPrime(max_ele + 1, true);

        isPrime[0] = isPrime[1] = false;        // mark 0 and 1 as non-primes

        for(int i = 2; i * i <= max_ele; i++){

            if(isPrime[i]){

                for(int j = 2; i * j <= max_ele; j++){
                    isPrime[i * j] = false;     // mark the multiples of primes as non primes

                }

            }

        }

        vector<int> dp(n, 1);
        int ans = 1;

        for(int i = 1; i < n; i++){
            for(int j = 0; j < i; j++){

                if(dp[j] + 1 > dp[i] && isPrime[abs(nums[j] - nums[i])]){   // common LIS pattern
                    dp[i] = dp[j] + 1;
                    ans = max(dp[i], ans);

                }
            }
        }

        return ans;
    }
};
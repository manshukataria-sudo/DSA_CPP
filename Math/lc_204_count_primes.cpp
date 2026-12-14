#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/count-primes/description/
 * TC = O(n * log log n)
 * SC = O(n)
  */
class Solution {
public:
    int countPrimes(int n) {
        // using the sieve of eratosthenes

        vector<bool>arr(n + 1, true);       // true represents i is prime else not prime

        arr[0] = arr[1] = false;

        for(int i = 2; i * i <= n; i++){

            if(arr[i] == true){     // mark the multiples of prime as no primes
                                    // which are in range
                for(int j = 2; i * j <= n; j++){

                    arr[i * j] = false;
                }

            }
        }


        // count the primes less than n;
        int count = 0;

        for(int i = 2; i < n; i++){

            if(arr[i] == true){
                count++;
                
            }
        }

        return count;
    }
};
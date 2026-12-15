#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/find-prime-numbers-in-a-range4718/1
 * TC = O(r * log log r)
 * SC = O(r)
*/
class Solution {
  public:
    vector<int> primeRange(int l, int r) {
        // code here
        vector<bool> isPrime(r + 1, true);
        
        isPrime[0] = isPrime[1] = false;
        
        for(int i = 2; i * i <= r; i++){
            
            if(isPrime[i]){
                
                for(int j = 2; i * j <= r; j++){        // using the sieve of Eratosthenese
                    isPrime[i * j] = false;
                }
                
            }
            
        }
        
        vector<int> primes;
        
        for(int i = l; i <= r; i++){
            if(isPrime[i]){
                primes.push_back(i);
            }
        }
        
        return primes;
    }
};
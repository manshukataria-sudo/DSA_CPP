#include <iostream>
#include <vector>

using namespace std;
class Solution{
    public:
        vector<int> primesInRange(vector<vector<int>>& queries){
            //your code goes here

            vector<bool> isPrime(1e5 + 1, true);        // sieve of eratosthenes

            isPrime[0] = isPrime[1] = false;

            for(int i = 2; i * i <= 1e5; i++){

                if(isPrime[i]){


                    for(int j = 2; i * j <= 1e5; j++){
                        isPrime[i * j] = false;
                    }

                }

            }


            // create a freq array for saving the no. of primes till ith index

            vector<int> freq(1e5 + 1, 0);

            for(int i = 1; i <= 1e5; i++){

                if(isPrime[i]){
                    
                    freq[i] = freq[i - 1] + 1;
                } else {

                    freq[i] = freq[i - 1];
                }
            }


            vector<int> ans(queries.size());

            for(int i = 0; i < queries.size(); i++){

                ans[i] = freq[queries[i][1]] - freq[queries[i][0] - 1];
                

            }


            return ans;

        }
};
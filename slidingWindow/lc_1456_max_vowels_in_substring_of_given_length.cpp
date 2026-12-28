#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/maximum-number-of-vowels-in-a-substring-of-given-length/description/
 * TC = O(N)
  */
class Solution {
public:
    inline bool isVowel(char &ch){
        return (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') ? true : false;
    }
    int maxVowels(string s, int k) {
        
        int n = s.length();

        int curr_vowels = 0;

        for(int i = 0; i < k; i++){
            if(isVowel(s[i])){
                curr_vowels += 1;
            }
        }

        int max_vowels = 0;

        for(int i = 0; i <= n - k ; i++){       // maintaining a window of size k, and counting vowels in it

            max_vowels = max(max_vowels, curr_vowels);

            if(isVowel(s[i])){
                curr_vowels -= 1;
            }

            if(i + k < n && isVowel(s[i + k])){
                curr_vowels += 1;
            }
        }

        return max_vowels;
    }
};
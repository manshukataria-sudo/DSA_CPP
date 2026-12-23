#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/find-all-anagrams-in-a-string/description/
 * TC = 0(N)
 * SC = O(1)
  */
class Solution {
public:
  bool anagram(vector<int>& freqPat, vector<int>& freqTxt){
      
      for(int i = 0; i < 26; i++){
          
          if(freqPat[i] != freqTxt[i]){
              
              return false;
              
          }
          
      }
      
      return true;
  }
    vector<int> findAnagrams(string txt, string pat) {
        int patSize = pat.size();
        
        int txtSize = txt.size();

        if(patSize > txtSize){
            return {};
        }
        
        vector<int> freqPat(26, 0);     // count of freq of every character in pattern
        
        vector<int> freqTxt(26, 0);
        
        for(int i = 0; i < patSize; i++){
            
            freqPat[pat[i] - 'a']++;
            
            freqTxt[txt[i] - 'a']++;
            
        }
        
        vector<int> ans;
        
        for(int i = 0; i < txtSize - patSize + 1; i++){
            
            if(anagram(freqPat, freqTxt)){
                ans.push_back(i);
            }
            
            if(i + patSize < txtSize){          // decrease the freq by 1 of current character
                                                // increase the freq of next character by one
                freqTxt[txt[i] - 'a'] -= 1;
                
                freqTxt[txt[i + patSize] - 'a'] += 1;
            }
        }
        
        return ans;
    }
};
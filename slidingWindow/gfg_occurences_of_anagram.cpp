#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://www.geeksforgeeks.org/problems/count-occurences-of-anagrams5839/1
 * TC = O(N)
 * SC = O(1)
  */
class Solution {
  private:
  bool anagram(vector<int>& freqPat, vector<int>& freqTxt){
      
      for(int i = 0; i < 26; i++){
          
          if(freqPat[i] != freqTxt[i]){
              
              return false;
              
          }
          
      }
      
      return true;
  }
  public:
    int search(string &pat, string &txt) {
        // code here
        
        int patSize = pat.size();
        
        int txtSize = txt.size();
        
        vector<int> freqPat(26, 0);     // count of freq of every character in pattern
        
        vector<int> freqTxt(26, 0);
        
        for(int i = 0; i < patSize; i++){
            
            freqPat[pat[i] - 'a']++;
            
            freqTxt[txt[i] - 'a']++;
            
        }
        
        int count = 0;
        
        for(int i = 0; i < txtSize - patSize + 1; i++){
            
            if(anagram(freqPat, freqTxt)){
                count += 1;
            }
            
            if(i + patSize < txtSize){          // decrease the freq by 1 of current character
                                                // increase the freq of next character by one
                freqTxt[txt[i] - 'a'] -= 1;
                
                freqTxt[txt[i + patSize] - 'a'] += 1;
            }
        }
        
        return count;
    }
};
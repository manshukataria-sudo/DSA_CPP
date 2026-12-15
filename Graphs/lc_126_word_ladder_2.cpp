#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

/** 
 * https://leetcode.com/problems/word-ladder-ii/
 * Gives MLE on leetcode, but accepted on GFG
 * 
*/
class Solution {
public:

    vector<vector<string>> findLadders(string &beginWord, string &endWord, vector<string>& wordList) {
        
        unordered_set<string> words(wordList.begin(), wordList.end());

        if(!words.count(endWord)){
            return {};
        }

        words.erase(beginWord);

        queue<vector<string>> q;
        q.push({beginWord});

        vector<string> toRemove;

        while(q.size()){

            int n = q.size();

            for(int i = 0; i < n; i++){
                string helper = q.front().back();

                if(helper == endWord){
                    vector<vector<string>> ans;

                    while(q.size()){
                        if(q.front().back() == endWord){
                            ans.push_back(q.front());
                        }

                        q.pop();
                    }

                    return ans;

                }

                for(int j = 0; j < helper.size(); j++){

                    char org = helper[j];

                    for(char ch = 'a'; ch <= 'z'; ch++){
                        helper[j] = ch;

                        if(words.count(helper)){
                            q.push(q.front());
                            q.back().push_back(helper);
                            toRemove.push_back(helper);
                        }

                    }

                    helper[j] = org;

                }

                q.pop();
                
            }

            for(string &s : toRemove){
                words.erase(s);
            }

            toRemove.clear();

        }

        return {};
    }
};
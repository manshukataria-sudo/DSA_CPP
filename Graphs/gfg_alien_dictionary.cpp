#include <iostream>
#include <vector>
#include <queue>
using namespace std;


/**
 *  https://www.geeksforgeeks.org/problems/alien-dictionary/1
 * TC = O(E + V)
 * SC = O(V)
*/
class Solution {
  public:
    string findOrder(vector<string> &words) {
        // code here
        
        int n = words.size();
        int i = 1;
        
        vector<vector<int>> graph(26);      // creating graph of character
        
        while(i < n){
            if(words[i][0] != words[i-1][0]){       // if two words have different first char just mark the edge
                graph[words[i - 1][0] - 'a'].push_back(words[i][0] - 'a');
            }
            
            else {
                
                int pt1 = 0, pt2 = 0;
                
                string word_1 = words[i - 1];
                string word_2 = words[i];
                
                
                // skip all the same characters of two words and mark the edge in graph of different ones
                while(pt1 < word_1.size() && pt2 < word_2.size() && word_1[pt1] == word_2[pt2]){
                    pt1++; 
                    pt2++;
                }
                
                if(pt1 < word_1.size() && pt2 < word_2.size()){
                    graph[words[i-1][pt1] - 'a'].push_back(words[i][pt2] - 'a');
                }
                
            }
            
            i++;
        }
        
        vector<bool> present(26, 0);        // mark the chars that are present in graph to add them to topo string
        
        for(int i = 0; i < n; i++){
            for(auto ch : words[i]){
                present[ch - 'a'] = 1;
            }
        }
        
        vector<int> indegree(26, 0);
        
        for(int i = 0; i < 26; i++){
            for(auto ele : graph[i]){
                indegree[ele]++;        // indegree of characters
            }
        }
        
        
        queue<int> q;
        
        for(int i = 0; i < 26; i++){
            if(indegree[i] == 0){
                q.push(i);
            }
        }
        
        string topo = "";
        while(q.size()){
            int node = q.front();
            q.pop();
            
            if(present[node]){      // add the char in topo array iff it's present in words
                topo += (node + 'a');
            }
            
            for(auto ele : graph[node]){
                indegree[ele]--;
                
                if(indegree[ele] == 0){
                    q.push(ele);
                }
                
            }
        }
        
        for(int i = 0; i < 26; i++){    // if any char have indegree > 0, DAG is present & Hence order not possible
            if(indegree[i] != 0){
                return "";
            }
        }
        
        
        return topo;        // else just return the topo string
        
        
    }
};
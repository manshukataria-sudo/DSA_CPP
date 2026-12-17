#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/** 
 * 
 * https://www.geeksforgeeks.org/problems/minimum-multiplications-to-reach-end/1
 * 
  */
class Solution {
  public:
    int minSteps(vector<int>& arr, int start, int end) {
        // code here
        
        if(start == end){
            return 0;
        }
        
        queue<int> q;
        
        q.push(start);
        
        int level = 0;
        
        int m = arr.size();
        
        vector<bool> visited(1000, false);      // for reducing the repetitions and TLE
        
        visited[start] = true;
        
        while(q.size()){        // using the BFS
            
            int n = q.size();
            
            for(int i = 0; i < n; i++){     // level wise traversal
                
                int node = q.front();
            
                q.pop();
                
                
                for(int j = 0; j < m; j++){
                    
                    int current = (node * arr[j]) % 1000;
                    
                    
                    if(current == end){
                        return level + 1;       // just return the level at which target is achieved
                    }
                    
                    if(!visited[current]){
                            
                        q.push(current);
                        
                        visited[current] = true;
                        
                    }
                    
                }
                
            }
            
            level++;
            
        }
        
        
        return -1;
    }
};
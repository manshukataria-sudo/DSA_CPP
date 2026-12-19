#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/distance-from-the-source-bellman-ford-algorithm/1
 * TC = O(V * E)                
 * SC = O(V)                    Do depends on Implementation
*/
class Solution {
  public:
    vector<int> bellmanFord(int n, vector<vector<int>>& edges, int src) {
        // Code here
        
        int m = edges.size();       // bellaman ford
        
        vector<int> minDist(n, 1e8);            // storing the shortest distance
        
        minDist[src] = 0;
        
        for(int i = 1; i <= n; i++){
            
            
            for(auto &edge : edges){
            
                int start = edge[0];
                
                int end = edge[1];
                
                int cost = edge[2];
                
                if(minDist[end] > cost + minDist[start] && minDist[start] != 1e8){
                    
                    if(i == n){         // if at nth time edge is relaxed (-)ve cycle detected
                        return {-1};
                    }
                    
                    minDist[end] = cost + minDist[start];
                    
                }
                
            }
            
        }
        
        return minDist;
        
    }
    
    
};

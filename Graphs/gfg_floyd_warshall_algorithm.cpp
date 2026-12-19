#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://www.geeksforgeeks.org/problems/implementing-floyd-warshall2042/1
 * TC = O(V³)
 * SC = O(V²)
*/
class Solution {
  public:
    void floydWarshall(vector<vector<int>> &dist) {
        // Code here
        // Floyd Warshall Algorithm
        int n = dist.size();
        
        for(int k = 0; k < n; k++){         // via vertex k serach for the shortest path
        
            for(int i = 0; i < n; i++){
                
                for(int j = 0; j < n; j++){
                    
                    if(dist[i][k] != 1e8 && dist[k][j] != 1e8 &&dist[i][k] + dist[k][j] < dist[i][j]){      // if edge can be relaxed relax it
                        
                        dist[i][j] = dist[i][k] + dist[k][j];                       // relaxing the edge
                        
                    }
                }
            }
        }
    }
};
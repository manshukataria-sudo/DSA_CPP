#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://www.geeksforgeeks.org/problems/number-of-islands/1
 * 
  */
class Solution {
  public:
    int find(int x, vector<int>& parent){
        
        return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);
    }
    bool Union(int x, int y, vector<int> & parent, vector<int>& rank){
        
        
        x = find(x, parent);
        
        y = find(y, parent);
        
        if(x == y){
            return false;       // cannot be connected already connected
        }
        
        if(rank[x] < rank[y]){
            
            parent[x] = y;
        }
        
        else if (rank[x] > rank[y]){
            
            parent[y] = x;
        }
        
        else {
            
            parent[x] = y;
            
            rank[y] += 1;
        }
        
        return true;            // connected
        
    }
    
    vector<int> numOfIslands(int n, int m, vector<vector<int>> &operators) {
        // code here
        
        int rows = n;
        
        int cols = m;
        
        vector<vector<bool>> sea(rows, vector<bool>(cols, 0));
        
        vector<int> parent(m * n);
        
        for(int i = 0; i < m * n; i++){
            
            parent[i] = i;
            
        }
        
        vector<int> rank(m * n, 0);
        
        vector<int> ans;
        
        int dR[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};
        
        int count = 0;
        
        for(auto &edge: operators){
            
            int x = edge[0];
            
            int y = edge[1];
            
            if(!sea[x][y]){         // if the node is already visited, skip it
                
                sea[x][y] = 1;
            
                count += 1;         // first consider it as an isolated island, count will increase
                
                for(int i = 0; i < 4; i++){
                    
                    int nR = dR[i] + x;
                    int nC = dC[i] + y;
                    
                    
                    if(nR >= 0 && nR < rows && nC >= 0 && nC < cols && sea[nR][nC] == 1){
                        
                        
                        // representing parent's index in terms of 
                        // row no. and col no.
                        // index = current_row * Total_columns + current_col
                        
                      if(Union(x * cols + y, nR * cols + nC, parent, rank)){        // if Union is successfull count will decrease
                          
                          count -= 1;
                          
                      }
                        
                    }
                    
                }
                
            }
            
            ans.push_back(count);       // storing count in ans array
            
        }
        
        return ans;
    }
};
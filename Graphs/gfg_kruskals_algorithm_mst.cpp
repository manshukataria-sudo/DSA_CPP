#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/** 
 * 
 * https://www.geeksforgeeks.org/problems/minimum-spanning-tree-kruskals-algorithm/1
 * 
  */
class Solution {
  public:
  
  int find(int x, vector<int> & parent){
      
      // if element is parent of itself, return it
      // otherwise find the parent and save for path compression
      
      return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);
      
  }
  
  bool Union(int x, int y, vector<int> &parent, vector<int> &rank){
      
      x = find(x, parent);
      
      y = find(y, parent);
      
      if(x == y){       // x & y belong to same component, edge cannot be added, cycle will form
          return false;
      }
      
      
      if(rank[x] > rank[y]){
          
          parent[y] = x;
      } 
      
      else if (rank[y] > rank[x]){
          
          parent[x] = y;
      }
      
      else {
          
          parent[x] = y;
          
          rank[y] += 1;
      }
      
      return true;          // edge added to MST
      
      
  }
    int kruskalsMST(int V, vector<vector<int>> &edges) {
        // code here
        
        // sort the edges on the basis of weight (increasing order)
        
        sort(edges.begin(), edges.end(), [](vector<int>& a, vector<int>& b){
            return a[2] < b[2];
        });
        
        // now to find if a edge is forming cycle we need DSU
        
        int nodes = V;
        
        vector<int> parent(nodes);
        
        for(int i = 0; i < nodes; i++){
            
            parent[i] = i;
            
        }
        
        vector<int> rank(nodes, 0);
        
        int weight = 0;
        
        for(auto &edge : edges){
            
            if(Union(edge[0], edge[1], parent, rank)){
                
                weight += edge[2];      // edge is added so weight is added to total_weight of MST
                
            }
            
        }
        
        
        return weight;
    }
};
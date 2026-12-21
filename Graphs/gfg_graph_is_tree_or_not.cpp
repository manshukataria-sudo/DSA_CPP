#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/is-it-a-tree/1
*/
class Solution {
  public:
  int find(int x, vector<int>& parent){

          return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);

      }
      bool Union(int x, int y, vector<int>& parent, vector<int>& rank){

          x = find(x, parent);
          y = find(y, parent);

          if(x == y){

              return true;            // already an edge exists, so this can be removed
          }

          if(rank[x] < rank[y]){

              parent[x] = y;
          }

          else if (rank[x] > rank[y]){

              parent[y] = x;
          }

          else {

              parent[x] = y;

              rank[y]+=1;
          }

          return false;
          
      }
    bool isTree(int V, vector<vector<int>> &edges) {
        // code here
        
        if(edges.size() != V-1){
            return false;
        }
        
        int n = V;

        vector<int> parent(n);

        for(int i = 0; i < n; i++){
            parent[i] = i;
        }

        vector<int> rank(n, 0);


        for(auto &edge : edges){

            if(Union(edge[0], edge[1], parent, rank)){

                return false;
                
            }
        }

        return true;
    }
};
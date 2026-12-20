#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/number-of-operations-to-make-network-connected/description/
 * 
  */
class Solution {
public:
    int find(int x, vector<int>& parent){

        return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);
    }
    // union by rank
    bool Union(int x, int y, vector<int>& parent, vector<int>& rank){

        x = find(x, parent);

        y = find(y, parent);

        if(x == y){     // x and y are already connected this wire can be removed

            return true;
        }

        if(rank[x] < rank[y]){

            parent[x] = y;
        }

        else if (rank[x] > rank[y]){

            parent[y] = x;

        }

        else {
            parent[x] = y;

            rank[y]++;
        }

        return false;
    }
    int makeConnected(int n, vector<vector<int>>& connections) {
        
        vector<int> parent(n);

        for(int i = 0; i < n; i++){
            parent[i] = i;
        }

        vector<int> rank(n, 0);

        int wires = 0;

        for(auto &edge : connections){

            if(Union(edge[0], edge[1], parent, rank)){

                wires += 1;     // remove the wire from already connected computers

            }

        }

        int self_parent = 0;

        for(int i = 0; i < n; i++){
            if(parent[i] == i){
                self_parent += 1;       // node parent of itself forms a connected component
            }
        }

        // check if we have enough wires to connect all components,
        // if we have just return the (min wires) we need property of a tree

        return (wires >= self_parent - 1 ) ? self_parent - 1 : -1;
    }
};
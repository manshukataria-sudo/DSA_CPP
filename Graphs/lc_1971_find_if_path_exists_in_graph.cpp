#include <iostream>
#include <vector>

using namespace std;
class Solution {
public:
    int find(int x, vector<int>& parent){

        return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);
    }
    void Union(int x, int y, vector<int>& parent, vector<int>& rank){

        x = find(x, parent);
        y = find(y, parent);

        if(x == y){
            return;
        }

        if(rank[x] < rank[y]){

            parent[x] = y;
        }

        else if (rank[x] > rank[y]){
            parent[y] = x;
        }

        else{
            parent[x] = y;
            rank[y]++;
        }
    }
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        
        vector<int> parent(n);

        for(int i = 0; i < n; i++){

            parent[i] = i;
        }

        vector<int> rank(n, 0);

        for(auto &edge : edges){

            Union(edge[0], edge[1], parent, rank);
        }

        return find(source, parent) == find(destination, parent);
    }
};
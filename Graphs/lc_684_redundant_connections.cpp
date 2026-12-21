#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/redundant-connection/description/
 * 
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
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {

        int n = edges.size();

        vector<int> parent(n + 1);

        for(int i = 0; i <= n; i++){
            parent[i] = i;
        }

        vector<int> rank(edges.size() + 1, 0);

        vector<int> ans(2);
        
        for(auto &edge : edges){

            if(Union(edge[0], edge[1], parent, rank)){

                ans[0] = edge[0];

                ans[1] = edge[1];
            }
        }

        return ans;
    }
};
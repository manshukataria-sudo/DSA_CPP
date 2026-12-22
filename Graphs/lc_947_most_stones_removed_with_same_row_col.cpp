#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/most-stones-removed-with-same-row-or-column/description/
 * TC = O(m * n)
  */
class Solution {
public:
    int find(int x, vector<int>& parent){

        return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);
    }

    void Union(int x, int y, vector<int>& parent, vector<int> &rank){
        x = find(x, parent);
        y = find(y, parent);

        if(x == y){
            return;
        }

        if(rank[x] < rank[y]){
            parent[x] = y;
        } else if (rank[x] > rank[y]){
            parent[y] = x;
        } else{
            parent[x] = y;
            rank[y] += 1;
        }

    }
    int removeStones(vector<vector<int>>& stones) {
        

        int rows = 0, cols = 0;

        for(auto &stone : stones){      // finding the number of rows and columns of grid
            rows = max(rows, stone[0]);
            cols = max(cols, stone[1]);
        }

        rows += 1;
        cols += 1;

        vector<int> parent(rows + cols);

        for(int i = 0; i < rows + cols; i++){
            parent[i] = i;
        }

        vector<int> rank(rows + cols, 0);

        int total_stones = 0;

        for(auto &stone : stones){      // Do Union of every row and col
        
            Union(stone[0], stone[1] + rows, parent, rank);
            total_stones += 1;
            
        }

        int components = 0;

        for(int i = 0; i < rows + cols; i++){       // finding the no. of connected components

            if(parent[i] == i && rank[i] > 0){
                components += 1;
            }
        }


        return total_stones - components;

    }
};
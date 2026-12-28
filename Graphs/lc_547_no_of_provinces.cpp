#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

/**
 * https://leetcode.com/problems/number-of-provinces/
 * TC = O(n^2)
 * SC = O(n)
 * Using BFS
 */
class Solution {
   public:
    void dfs(vector<vector<int>>& matrix, int vertex, vector<bool>& visited) {
        int n = matrix.size();
        for (int i = 0; i < n; i++) {
            if (!visited[i] && matrix[vertex][i] == 1) {
                visited[i] = true;
                dfs(matrix, i, visited);
            }
        }
    }
    int findCircleNum(vector<vector<int>>& matrix) {
        int vertices = matrix.size();
        vector<bool> visited(vertices, false);

        int count = 0;
        for (int i = 0; i < vertices; i++) {
            if (!visited[i]) {
                dfs(matrix, i, visited);
                count++;
            }
        }
        return count;
    }
};


/** 
* Using the DSU
*/

class Solution {
public:
    int find(int x, vector<int>& parent){

        return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);
    }

    void Union(int x, int y, vector<int>& parent, vector<int> & rank){

        x = find(x, parent);

        y = find(y, parent);

        if(x == y) {
            return;
        }

        if(rank[x] > rank[y]) {

            parent[y] = x;
        } 
        else if (rank[x] < rank[y]){

            parent[x] = y;
        }
        else {

            parent[x] = y;

            rank[y] += 1;
        }
    }
    int findCircleNum(vector<vector<int>>& isConnected) {
        

        int n = isConnected.size();     // no. of nodes

        vector<int> parent(n);

        for(int i = 0; i < n; i++){

            parent[i] = i;

        }

        vector<int> rank(n, 0);

        for(int i = 0; i < n; i++){

            for(int j = 0; j < n; j++){


                if(isConnected[i][j] == 1){     // if there is an edge just do Union

                    Union(i, j, parent, rank);

                }

            }
        }

        // at the end count the no. of unique parents from vector parent

        int ans = 0;

        for(int i = 0; i < n; i++){

            if(parent[i] == i){             // getting the parent Nodes
                
                ans += 1;
            }
        }

        return ans;

    }
};
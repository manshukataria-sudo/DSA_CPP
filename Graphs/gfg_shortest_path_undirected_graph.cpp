#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/shortest-path-in-undirected-graph-having-unit-distance/1
 * TC = O(V + 2E)
 * SC = O(V)
  */
class Solution {
  public:
    int shortestPath(vector<vector<int>> &graph, int src, int dest) {
        
        int n = graph.size();
        vector<int> visited(n, 0);      // once node visited, it will be the shortest distance
        
        vector<int> minCost(n, INT_MAX);    
        
        minCost[src] = 0;
        
        queue<int> q;
        q.push(src);
        visited[src] = 1;
        
        while(q.size()){
            int node = q.front();
            q.pop();
            
            for(auto adj : graph[node]){
                if(!visited[adj]){      // if node visited once, shortest distance is calculated
                    q.push(adj);        // no need to calculate again as weight is 1 of every edge
                    
                    visited[adj] = true;
                    minCost[adj] = 1 + minCost[node];
                    
                    
                }
            }
        }
        
        
        for(int i = 0; i < n; i++){
            if(minCost[i] == INT_MAX){
                minCost[i] = -1;
            }
        }
        
        return minCost[dest];
        
    }
};

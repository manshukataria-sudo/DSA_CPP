#include <iostream>
#include <vector>
#include <stack>
#include <climits>
using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/shortest-path-in-directed-acyclic-graph/1
 * TC = O(V + E)
 * SC = O(V + E)
  */
class Solution {
  public:
    void dfs(vector<bool>& visited, stack<int>& topo, vector<vector<pair<int, int>> >& graph, int src){
        
        visited[src] = true;
        
        for(auto node : graph[src]){
            if(!visited[node.first]){
                dfs(visited, topo, graph, node.first);
            }
        }
        
        
        topo.push(src);
    }
    vector<int> shortestPath(int n, vector<vector<int>>& edges) {
        
        int src = 0; 
        
        vector<vector<pair<int, int>> > graph(n);   //  pair<node, cost>
        
        for(auto &edge : edges){
            graph[edge[0]].push_back({edge[1], edge[2]});   // created graph
        }
        
        vector<int> minCost(n, INT_MAX);        // cost to reach every node from zero is inf
        
        minCost[src] = 0;         // min cost from node 0 to 0 is zero
        
        // find the topo order and then relax the edges, as its best for DAG's
        // with Gauranteed TC = O(V + E)
        
        stack<int> topo;
        
        vector<bool> visited(n, 0);
        
        for(int i = 0; i < n; i++){
            if(!visited[i]){            // if node not visited, just find the Topo order in stack
                dfs(visited, topo, graph, i);
            }
        }
        
        // TC = O(V + E)
        while(topo.size()){
            
            int node = topo.top();        // relax the edges in topo order
            topo.pop();
            
            for(auto adj : graph[node]){
                
                if(minCost[node] != INT_MAX && minCost[node] + adj.second < minCost[adj.first]){
                    minCost[adj.first] = minCost[node] + adj.second;
                }
            }
        }
        
        
        for(int i = 0; i< n; i++){
            if(minCost[i] == INT_MAX){
                minCost[i] = -1;
            }
        }
        return minCost;
    }
};

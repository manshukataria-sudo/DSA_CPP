#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/minimum-spanning-tree/1
 * TC = O(E * logE)
*/
class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &graph) {
        // code here
        
        int n = graph.size();     // no. of nodes
        
        vector<int> parent(n, -1);      // parent of every node is -1 for now
        
        vector<bool> visited(n, false);      // visited array for, not rewriting the min edge
        
        int minWeight = 0;
        
        
        // minHeap for < weight, toNode, fromNode >
        
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq; 
        
        pq.push({0, 0, -1});        // starting from 0 node with 0 cost and -1 as parent
        
        while(pq.size()){
            
            int weight = pq.top()[0];
            int node = pq.top()[1];
            int parentNode = pq.top()[2];
            
            
            pq.pop();
            
            if(visited[node]){
                
                continue;           // node already reached with minimum Weight, hence skip it
                
            }
            
            minWeight += weight;                // add the min weight edge to it
            
            visited[node] = true;           // mark visited
            
            parent[node] = parentNode;          // mark it's parent
            
            
            for(auto &adj : graph[node]){
                
                int adjNode = adj[0];
                
                int edgeWeight = adj[1];
                
                if(!visited[adjNode]){      // if not visited just push into the minHeap
                    
                    pq.push({edgeWeight, adjNode, node});
                    
                }
                
            }
            
        }
        
        
        return minWeight;
        
    }
};
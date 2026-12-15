#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

/** 
 * https://www.geeksforgeeks.org/problems/implementing-dijkstra-set-1-adjacency-matrix/1
 * Using the Min Heap (Priority Queue)
 * TC = O((E + V) logV)
*/
class Solution {
  public:
    vector<int> dijkstra(vector<vector<vector<int>>> &graph, int src) {
        // Code here
        int n = graph.size();
        
        // using the priority queue (min heap)  => min Heap of <distance, node>
        priority_queue< pair<int, int>, vector<pair<int, int> >, greater<pair<int, int>> > minHeap;
        
        vector<int> minCost(n, INT_MAX);        // for storing the min distance from src
        
        minCost[src] = 0;
        
        minHeap.push({0, src});
        
        while(minHeap.size()){
            
            int dist = minHeap.top().first;         // getting the nearest node
            int node = minHeap.top().second;
            
            minHeap.pop();
            
            // Skip stale entries in the priority queue
            // important step, as it optimizes it a lot
            if(dist > minCost[node]) continue;              // node is already minimized, skip it
            
            for(auto &adj : graph[node]){
                
                int adjNode = adj[0];           // adjacent node to the current node
                
                int edgeWeight = adj[1];        // edge weight in current node and adjacent node
                
                
                if(dist + edgeWeight < minCost[adjNode]){        // visit every adjacent node & check if edge can be relaxed
                    minCost[adjNode] = dist + edgeWeight;
                    
                    minHeap.push({dist + edgeWeight, adjNode});      // if edge relaxed to a node, push that {dist , adj node} in Min Heap
                }
                
                
            }
            
        }
        
        return minCost;
    }
};
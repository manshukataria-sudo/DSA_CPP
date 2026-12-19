#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

/** 
 * https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/
 * TC = O(V * E log V)
  */
class Solution {
public:
      void dijkstra(vector<int>& minCost, vector<vector<vector<int>>>& graph, int src){     // Dijkstra's Algorithm
      
      minCost[src] = 0;
      
      priority_queue<pair<int, int>, vector<pair<int, int>>, greater< pair<int, int>> > pq;
      
      pq.push({0, src});
      
      
      while(pq.size()){
          
          int cost = pq.top().first;
          int node = pq.top().second;
          
          pq.pop();
          
          if(cost > minCost[node]) continue;
          
          
          for(auto &adj : graph[node]){
              
              int adjNode = adj[0];
              int edgeWeight = adj[1];
              
              if(edgeWeight + cost < minCost[adjNode]){
                  
                  
                  minCost[adjNode] = edgeWeight + cost;
                  
                  pq.push({edgeWeight + cost, adjNode});
              }
          }
      }
}
    int findTheCity(int n, vector<vector<int>>& edges, int dis) {
        
        int m = edges.size();
        
        vector<vector<vector<int>>> graph(n);
        
        for(int i = 0; i < m; i++){     // creating the unidrected graph, using the edges
            graph[edges[i][0]].push_back({edges[i][1], edges[i][2]});
            graph[edges[i][1]].push_back({edges[i][0], edges[i][2]});
        }
        
        
        
        vector<vector<int>> dp(n, vector<int>(n, 1e9));
        
        
        for(int i = 0; i < n; i++){
            dijkstra(dp[i], graph, i);      // using Dijkstra's algorithm on every node and finding the shortest
                                            // distance from every node to every node
        }
        
        
        int city = -1;
        int inRange = INT_MAX; 
        
        for(int i = 0; i < n; i++){         // city with min cities in Range
            
            int helper = 0;
            for(int j = 0; j < n; j++){
                
                if(dp[i][j] <= dis){
                    helper ++;
                }
            }
            
            if(inRange >= helper){
                inRange = helper;
                city = i;
            }
            
        }
        
        
        return city;
        
    }
};


/**
 * Using the FLoyd Warshall algorithm
 */

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int dis) {
        
        int m = edges.size();

        // Using the Floyd Warshall algorithm

        vector<vector<int>> dp(n, vector<int> (n, 1e9));

        for(int i = 0; i < n; i++){
            dp[i][i] = 0;               // minPath to node itself is 0
        }

        for(int i = 0; i < m; i++){

            dp[edges[i][0]][edges[i][1]] = edges[i][2];     // adding distance in adj matrix, as Floyd warshall works on directed graph
            dp[edges[i][1]][edges[i][0]] = edges[i][2];     
        }

        for(int via = 0; via < n; via++){

            for(int i = 0; i < n; i++){

                for(int j = 0; j < n; j++){

                    // traversal via and check if distance can be reduced
                    
                    if(i!= via && j != via && dp[i][via] != 1e9 && dp[via][j] != 1e9 && dp[i][via] + dp[via][j] < dp[i][j]){
                        dp[i][j] = dp[i][via] + dp[via][j];
                    }
                }
            }
        }
        
        int city = -1;
        int inRange = INT_MAX; 
        
        for(int i = 0; i < n; i++){         // city with min cities in Range
            
            int helper = 0;
            for(int j = 0; j < n; j++){
                
                if(dp[i][j] <= dis){
                    helper ++;
                }

            }
            
            if(inRange >= helper){
                inRange = helper;
                city = i;
            }
            
        }
        
        
        return city;
        
    }
};
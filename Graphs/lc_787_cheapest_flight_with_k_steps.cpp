#include <iostream>
#include <vector>
#include <queue>

using namespace std;

/** 
 * https://leetcode.com/problems/cheapest-flights-within-k-stops/
 * TC = O(V * E)
 * 
*/
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        
        int edges = flights.size();

        vector<vector<vector<int>>> graph(n);

        for(int i = 0; i < edges; i++){     // building the directed graph with cost
            graph[flights[i][0]].push_back({flights[i][1], flights[i][2]});
        }

        vector<int> minCost(n, 1e9);
        minCost[src] = 0;

        queue< vector<int> > pq;

        pq.push({0, src});

        int stops = k;

        while(!pq.empty() && stops > -1){     // using the normal BFS, but with only maximum steps allowed

            int level = pq.size();

            for(int i = 0; i < level ; i++){

                int cost = pq.front()[0];
                int node = pq.front()[1];

                pq.pop();

                for(auto &adj : graph[node]){
        
                    int adjNode = adj[0];
                    int edgeWeight = adj[1];

                    if(edgeWeight + cost < minCost[adjNode]){

                        minCost[adjNode] = edgeWeight + cost;
                        
                        pq.push({edgeWeight + cost, adjNode});

                    }

                }
                
            }

            stops--;

        }

        return minCost[dst] == 1e9 ? -1 : minCost[dst];
    }
};
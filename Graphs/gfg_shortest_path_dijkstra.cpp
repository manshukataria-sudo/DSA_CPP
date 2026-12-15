#include <iostream>
#include <vector>
#include <climits>
#include <queue>
#include <algorithm>
using namespace std;

/** 
 * It's the same os dijkstra's algo, we just have to save from where i came from in path array
*/
class Solution {
  public:
    vector<int> shortestPath(int n, vector<vector<int>> &edges, int src, int dest) {
        // Code here
        
        int m = edges.size();
        
        vector<vector<vector<int>>> graph(n + 1);
        
        for(int i = 0; i < m; i++){
            graph[edges[i][0]].push_back({edges[i][1], edges[i][2]});
            graph[edges[i][1]].push_back({edges[i][0], edges[i][2]});
        }
        
        vector<long long> minCost(n + 1, LONG_MAX);
        
        minCost[src] = 0;
        
        priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
        
        pq.push({0, src});
        
        vector<int> path(n + 1);
        
        path[src] = -1;
        
        while(pq.size()){
            
            int cost = pq.top().first;
            
            int node = pq.top().second;
            
            pq.pop();
            
            
            if(minCost[node] < cost) continue;
            
            
            for(auto & adj : graph[node]){
                
                
                int adjNode = adj[0];

                int edgeWeight = adj[1];

                if(minCost[adjNode] > cost + edgeWeight){

                    minCost[adjNode] = cost + edgeWeight;

                    pq.push({cost + edgeWeight, adjNode});
                    
                    path[adjNode] = node;

                }
                
            }
            
        }
        
        if(minCost[dest] == LONG_MAX){
            return {-1};
        }
        
        vector<int> ans;
        
        int i = dest;
        
        while(i != -1){
            
            ans.push_back(i);
            
            i = path[i];
            
        }
        
        reverse(ans.begin(), ans.end());
        
        return ans;
        
    }
};
int main() {
    
    int n;
    
    
 cout<<'\n';
    return 0;
}
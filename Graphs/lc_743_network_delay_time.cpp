#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

/** 
 * https://leetcode.com/problems/network-delay-time/description/
 * TC = O((E + V) logV)
 * 
 * 
*/
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        vector<vector<vector<int>>> graph(n + 1);           // n = no. of nodes
        // 0 -> [[node, weight], [node, weight], ...]
        // 1 -> [[node, weight], [node, weight], ...]

        int edges = times.size();

        for(int i = 0; i < edges; i++){         // building the adjacency list
            graph[times[i][0]].push_back({times[i][1], times[i][2]});
        }

        vector<int> minTime(n + 1, 1e9);        // time to reach other node be infinity

        minTime[k] = 0;

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > minHeap;

        minHeap.push({0, k});       // store the source node in Min Heap

        while(minHeap.size()){

            int time = minHeap.top().first;
            int node = minHeap.top().second;

            minHeap.pop();

            if(time > minTime[node]){       // skip the node of min Heap if it's time is already minimum
                continue;
            }

            for(auto & adj : graph[node]){

                int adjNode = adj[0];

                int edgeWeight = adj[1];

                // relaxing the edge if possible

                if(minTime[adjNode] > time + edgeWeight){

                    minTime[adjNode] = time + edgeWeight;

                    minHeap.push({time + edgeWeight, adjNode});

                }

            }

        }

        int ans = -1;

        for(int i = 1; i <= n; i++){
            if(minTime[i] == 1e9){
                return -1;
            }
            ans = max(ans, minTime[i]);
        }

        return ans;

    }
};
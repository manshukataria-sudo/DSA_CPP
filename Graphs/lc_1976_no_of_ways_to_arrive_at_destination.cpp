#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;
/** 
 * 
 * https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/description/
 * Dijkstra's Algorithm, With counting the no. of Valid Paths
*/
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {

        int edges = roads.size();

        vector<vector<vector<int>>> graph(n);

        for(int i = 0; i < edges; i++){             // creating the Graph
            graph[roads[i][0]].push_back({roads[i][1], roads[i][2]});
            graph[roads[i][1]].push_back({roads[i][0], roads[i][2]});
        }

        vector<long long> minDist(n, LONG_MAX);

        minDist[0] = 0;

        vector<int> pathCount(n, 0);

        pathCount[0] = 1;

        priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>> > q;

        q.push({0, 0});

        int mod = (int)(1e9 + 7);

        while(!q.empty()){

            long long cost = q.top().first;
            int node = q.top().second;

            q.pop();

            if(minDist[node] < cost) continue;

            for(auto & adj : graph[node]){

                int adjNode = adj[0];
                long long edgeWeight = adj[1];

                if(cost + edgeWeight < minDist[adjNode]){

                        minDist[adjNode] = cost + edgeWeight;

                        q.push({cost + edgeWeight, adjNode});

                        pathCount[adjNode] = pathCount[node];   // new min distance is found, i.e why remove all previous paths calculated
                }

                else if (cost + edgeWeight == minDist[adjNode]) {

                    pathCount[adjNode] += pathCount[node];          // as no. of paths to reach the adjNode will be sum of 
                                                                    // it's previous pathCount and pathCount of node from which it is coming

                    pathCount[adjNode] %= mod;

                }

            }

        }

        return pathCount[n - 1];

    }
};
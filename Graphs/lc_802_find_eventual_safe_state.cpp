#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
/**
 * https://leetcode.com/problems/find-eventual-safe-states/description/
 * Detecting cycle using the DFS
 * TC = O(V + 2E)
 * SC = O(V)
 */
class Solution {
public:
    bool dfs(vector<vector<int>>& graph, int src, vector<int>& dp, vector<int>& visited){

        if(dp[src] != -1){
            return dp[src];
        }

        if(visited[src]){           // previously visited node, cycle is detected, unsafe node
            return false;
        }

        visited[src] = true;

        bool safe = true;

        for(auto &adj : graph[src]){                        
            safe = safe && dfs(graph, adj, dp, visited);    // if any path leads to failure, current node is unsafe
        }

        dp[src] = safe;

        return (dp[src] == 1) ? true : false;

    }
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        
        int n = graph.size();
        vector<int> dp(n, -1);
        vector<int> visited(n, false);

        for(int i = 0; i < n; i++){
            if(dp[i] == -1){                // just normal DFS, saving the state of nodes in DP array
                dfs(graph, i, dp, visited);
            }
        }

        vector<int> ans;

        for(int i = 0; i < n; i++){
            if(dp[i] == 1){
                ans.push_back(i);
            }
        }

        return ans;
    }
};

/**
 *  
 * Using the BFS Kahn's Algorithm
 * TC = O(V + E)
 */

class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();

        vector<vector<int>> reversed(n);        // reversed graph

        vector<int> indegree(n, 0);
        for(int i = 0; i < n ; i++){

            for(auto ele : graph[i]){
                reversed[ele].push_back(i); // creating the reverse graph
                indegree[i]++;              // outdegree of nodes in original graph
            }

        }

        queue<int> q;

        for(int i = 0; i < n; i++){
            if(indegree[i] == 0){
                q.push(i);
            }
        }

        vector<int> topo;

        while(q.size()){        // Kahn's algorithm
            int node = q.front();
            q.pop();
            topo.push_back(node);

            for(auto ele : reversed[node]){
                indegree[ele]--;

                if(indegree[ele] == 0){
                    q.push(ele);
                }
            }

        }
        sort(topo.begin(), topo.end());     
        return topo;
    }
};
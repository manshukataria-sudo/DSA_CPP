#include <iostream>
#include <vector>

using namespace std;
/** 
 * https://leetcode.com/problems/all-paths-from-source-to-target/
 * TC = O(V + E)
 * SC = O(V)
  */
class Solution {
public:
    void dfs(vector<int>& path, vector<vector<int>> & ans, vector<vector<int>>& graph, int src){
        if(src == graph.size() - 1){        // last node is reached
            ans.push_back(path);
            return;
        }

        for(auto node : graph[src]){
            path.push_back(node);       // BackTracking to next adjacent node
            dfs(path, ans, graph, node);
            path.pop_back();
        }
    }
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        
        vector<int> path = {0};     // path array

        vector<vector<int>> ans;  // container for storing the paths

        dfs(path, ans, graph, 0);       // starting DFS from source 0

        return ans;
    }
};
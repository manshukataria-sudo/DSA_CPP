#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;
class Solution {
public:
    void addEdge(vector<vector<int>>& graph, int src, int dest){        // adding edge in graph
        graph[src].push_back(dest);

        graph[dest].push_back(src);
    }

    bool oneDiff(string& a, string& b){
        int i = 0;

        int n = a.size();
        int count = 0;

        while(i < n){       // checking if diff in strings is only of one char
            if(a[i] != b[i]){
                count++;
                if(count == 2){
                    return 0;
                }
            }
            i++;
        }

        return true;
    }
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        
        int n = wordList.size();

        int nodes = n + 1;

        vector<vector<int>> graph(nodes);

        for(int i = 0; i < n; i++){
            if(oneDiff(beginWord, wordList[i])){
                addEdge(graph, 0, i + 1);
            }
        }

        for(int i = 0; i < n; i++){
            for(int j = i + 1; j < n; j++){

                if(oneDiff(wordList[i], wordList[j])){
                    addEdge(graph,i + 1, j + 1);
                }

            }
        }

        queue<int> q;
        q.push(0);
        vector<bool> visited(nodes, 0);
        visited[0] = 1;
        vector<int> minCost(nodes, INT_MAX);

        minCost[0] = 1;

        while(q.size()){        // Finding the min cost using the BFS
            int node = q.front();
            q.pop();

            for(auto adj : graph[node]){
                if(!visited[adj]){
                    visited[adj] = 1;
                    q.push(adj);
                    minCost[adj] = 1 + minCost[node];
                }
            }
        }

        int index = -1;

        for(int i = 0; i < n; i++){
            if(wordList[i] == endWord){
                index = i;
                break;
            }
        }

        return (index == -1 || minCost[index + 1] == INT_MAX) ? 0 : minCost[index + 1];
    }
};
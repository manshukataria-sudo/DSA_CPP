#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/** 
 * https://leetcode.com/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/
 * 
 * TC = O(E log V) => O(m * n * 4 * log( m * n ))
 * 
*/
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        
        int rows = grid.size();     // Dijkstra's Algorithm

        int cols = grid[0].size();

        vector<vector<int>> minDist(rows , vector<int>(cols, 1e9));

        minDist[0][0] = 0;

        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;  // using the minHeap

        pq.push({0, 0, 0});

        int dR[] = {0, 0, 1, -1};
        int dC[] = {1, -1, 0, 0};

        while(!pq.empty()){

            int cost = pq.top()[0];
            int row = pq.top()[1];
            int col = pq.top()[2];

            pq.pop();


            if(cost > minDist[row][col]) continue;

            for(int i = 0; i < 4; i++){     // visiting all four directions
                
                int nR = dR[i] + row;
                int nC = dC[i] + col;

                if(nR >= 0 && nR < rows && nC >= 0 && nC < cols){

                    int edgeWeight = 1;

                    if(i + 1 == grid[row][col]){
                        edgeWeight = 0;
                    }

                    if(edgeWeight + cost < minDist[nR][nC]){

                        minDist[nR][nC] = edgeWeight + cost;

                        pq.push({edgeWeight + cost, nR, nC});
                    }
                }
            }

        }

        return minDist[rows - 1][cols - 1];
    }
};
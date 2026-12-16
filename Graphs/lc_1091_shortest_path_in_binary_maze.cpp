#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/** 
 * https://leetcode.com/problems/shortest-path-in-binary-matrix/
 * TC = O(N * N)
 * SC = O(N * N)
  */
class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();

        if(grid[0][0] == 1 || grid[n-1][n-1] == 1){         // base case
            return -1;
        }

        vector<vector<int>> minDist(n, vector<int>(n, 1e9));        // storing the minDist

        minDist[0][0] = 1;          // till source min distance is 1

        queue<vector<int>> pq;          // using the queue no need of Priority queue, because all edge weights is 1

        pq.push({1, 0, 0});

        int pR[] = {-1, -1, -1, 1, 0, 0, 1, 1};         // all 8 directions
        int pC[] = {-1, 1, 0, 0, 1, -1, -1, 1};

        while(!pq.empty()){     // doing normal BFS

            int dist = pq.front()[0];
            int row = pq.front()[1];
            int col = pq.front()[2];

            pq.pop();

            if(minDist[row][col] < dist){
                continue;
            }

            for(int i = 0; i < 8; i++){
                int nR = row + pR[i];
                int nC = col + pC[i];
                                            // if current can reduce some node's distance reduce it
                                            
                if(nR >= 0 && nR < n && nC >= 0 && nC < n && grid[nR][nC] == 0 && dist + 1 < minDist[nR][nC]){
                    minDist[nR][nC] = dist + 1;

                    if(nR == n-1 && nC == n-1){
                        return minDist[nR][nC];
                    }
                    
                    pq.push({dist + 1, nR, nC});
                }
            }

        }

        return minDist[n-1][n-1] == 1e9 ? -1 : minDist[n-1][n-1];
    }
};
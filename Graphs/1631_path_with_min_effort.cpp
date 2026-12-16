#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/** 
 * https://leetcode.com/problems/path-with-minimum-effort/description/
 * 
 * TC = O(m * n * 4 * log(m * n) )
  */
class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {

        int m = heights.size();
        int n = heights[0].size();

        // using the pq as weight of edges vary

        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

        vector<vector<int>> minEffort(m, vector<int>(n, 1e7));      

        minEffort[0][0] = 0;

        pq.push({0, 0, 0});

        int dR[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1}; 

        while(!pq.empty()){     // Using the Dijkstra, (BFS)

            int diff = pq.top()[0];
            int row = pq.top()[1];
            int col = pq.top()[2];

            pq.pop();

            if(minEffort[row][col] < diff) continue;

            if(row == m-1 && col == n-1){       // once a node is popped from pq it's shortest distance is finalized

                return minEffort[row][col];

            }

            for(int i = 0; i < 4; i++){

                int nR = dR[i] + row;
                int nC = dC[i] + col;
                                                                                // max effort till current node
                if(nR >= 0 && nR < m && nC >= 0 && nC < n && minEffort[nR][nC] > max(diff, abs(heights[nR][nC] - heights[row][col]))){

                    minEffort [nR][nC] = max(diff, abs(heights[nR][nC] - heights[row][col]));

                    pq.push({minEffort[nR][nC], nR, nC});
                }
            }

        }

        return minEffort[m-1][n-1];
    }
};
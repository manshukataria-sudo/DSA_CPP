#include <iostream>
#include <vector>
#include <queue>
using namespace std;
/** 
 * https://leetcode.com/problems/minimum-steps-to-target-cell/
 * 
  */
class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
        
        int rows = grid.size();
        int cols = grid[0].size();

        queue<pair<int, int>> q;

        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        for(int i = 0; i < cols; i++){          // push the starting nodes for multisource BFS

            if(grid[0][i] & 1){
                q.push({0, i});
                visited[0][i] = true;
            }
            if(grid[rows - 1][i] & 4){
                q.push({rows - 1, i});
                visited[rows -1][i] = true;
            }

        }

        for(int i = 0; i < rows; i++){

            if(grid[i][0] & 8){
                q.push({i, 0});
                visited[i][0] = true;
            }

            if(grid[i][cols - 1] & 2){
                q.push({i, cols - 1});
                visited[i][cols - 1] = true;
            }

        }

        int level = 1;


        int dR[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};

        while(q.size()){

            int n = q.size();

            for(int i = 0; i < n; i++){         // counting level fro returning the min Distance

                int row = q.front().first;
                int col = q.front().second;

                q.pop();

                if(row == target[0] && col == target[1]){
                    return level;
                }

                for(int j = 0; j < 4; j++){             // up -> down -> left -> right

                    int nR = row + dR[j];

                    int nC = col + dC[j];

                    if(nR >= 0 && nR < rows && nC >= 0 && nC < cols && !visited[nR][nC]){

                        if(j == 0 && (grid[row][col] & 1)){     // current box should have opening to move in jth direction
                            q.push({nR, nC});
                            visited[nR][nC] = true;
                        }

                        if(j == 1 && (grid[row][col] & 4)){
                            q.push({nR, nC});
                            visited[nR][nC] = true;
                        }
                        
                        if(j == 2 && (grid[row][col] & 8)){
                            q.push({nR, nC});
                            visited[nR][nC] = true;
                            
                        }

                        if(j == 3 && (grid[row][col] & 2)){
                            q.push({nR, nC});
                            visited[nR][nC] = true;
                            
                        }
                    }
                }
            }

            level += 1;
        }

        return -1;

    }
};
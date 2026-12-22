#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;
/**
 * This is Brute Fore. Finding the Largest island with cell if it's zero
 * https://leetcode.com/problems/making-a-large-island/
 *   
 */
class Solution {
public:
    int bfs(int sR, int sC, vector<vector<int>>& grid){

        int n = grid.size();

        vector<vector<bool>> visited(n, vector<bool>(n, false));

        visited[sR][sC] = true;

        queue<vector<int>> q;
        q.push({sR, sC});

        int island = 0;

        int dR[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};

        while(q.size()){

            int row = q.front()[0];
            int col = q.front()[1];

            q.pop();

            island += 1;

            for(int i = 0; i < 4; i++){

                int nR = dR[i] + row;
                int nC = dC[i] + col;

                if(nR >= 0 && nR < n && nC >= 0 && nC < n && grid[nR][nC] == 1 && !visited[nR][nC]){

                    visited[nR][nC] = true;

                    q.push({nR, nC});

                }
            }
            
        }

        return island;
    }

    int largestIsland(vector<vector<int>>& grid) {
        
        // super brute force
        int n = grid.size();

        int max_area = 0;

        for(int i = 0; i < n; i++){

            for(int j = 0; j < n; j++){

                if(grid[i][j] == 0 ){

                    grid[i][j] = 1;  // if current row and col is zero making it one and finding what largest island it can form


                    max_area = max(max_area, bfs(i, j, grid));  // using the BFS traversal for finding the current largest island

                    grid[i][j] = 0;

                }
            }
        }

        return (max_area == 0) ? n * n : max_area;

    }
};

/** 
 * Optimal approac using the Set and Unique ID's 
  */


class Solution {
public:
    int dfs(vector<vector<int>>& grid, vector<vector<bool>>& visited, int row, int col, int id){

        int n = grid.size();

        visited[row][col] = true;
        grid[row][col] = id;

        int size = 1;

        int dR[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};

        for(int x = 0; x < 4; x++){

            int nR = dR[x] + row;
            int nC = dC[x] + col;

            if(nR >= 0 && nR < n && nC >= 0 && nC < n && grid[nR][nC] == 1 && !visited[nR][nC]){

                size += dfs(grid, visited, nR, nC, id);
            }
        }

        cout<<size <<" ";

        return size;

    }
    int largestIsland(vector<vector<int>>& grid) {
        
        int n = grid.size();

        int id = 2;

        unordered_map<int, int> map;

        vector<vector<bool>> visited(n, vector<bool>(n, false));

        for(int i = 0; i < n; i++){

            for(int j = 0; j < n; j++){

                if(grid[i][j] == 1){

                    int size = dfs(grid, visited, i, j, id);

                    map[id++] = size;
                }
            }
        }

        int max_area = 0;

        int dR[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};

        unordered_set<int> st;

        for(int i = 0; i < n; i++){

            for(int j = 0; j < n; j++){

                if(grid[i][j] == 0){

                    int new_area = 1;

                    st.clear();

                    for(int x = 0; x < 4; x++){

                        int nR = dR[x] + i;
                        int nC = dC[x] + j;

                        if(nR >= 0 && nR < n && nC >= 0 && nC < n && grid[nR][nC] != 0 && !st.count(grid[nR][nC])){

                            new_area += map[grid[nR][nC]];
                            st.insert(grid[nR][nC]);

                        }
                    }

                    max_area = max(new_area, max_area);
                }
            }
        }

        return max_area == 0 ? n * n : max_area;

    }
};
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/** 
 * https://leetcode.com/problems/minimum-operations-to-convert-number/description/
 * 
*/
class Solution {
public:
    int minimumOperations(vector<int>& nums, int start, int goal) {

        if(start == goal){
            return 0;
        }

        int n = nums.size();

        queue<int> q;
        q.push({start});

        int level = 0;

        vector<int> visited(1001, false);

        visited[start] = true;

        while(q.size()){        // using the BFS traversal

            int m = q.size();

            for(int i = 0; i < m; i++){     // level wise BFS

                int node = q.front();

                q.pop();

                for(int j = 0; j < n; j++){     // perform every operation on every element

                    int candidates[] = {node + nums[j], node - nums[j], node ^ nums[j]};
                    
                    for(auto ele : candidates){

                        if(ele == goal){
                            return level + 1;
                        }

                        if(ele <= 1000 && ele >= 0 && !visited[ele]){       // conditions to push to queue

                            q.push(ele);

                            visited[ele] = true;

                        }

                    }

                }

            }

            level ++;
            
        }

        return -1;
    }
};
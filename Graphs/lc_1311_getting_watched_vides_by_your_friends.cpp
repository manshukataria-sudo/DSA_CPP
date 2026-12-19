#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;
/** 
 * https://leetcode.com/problems/get-watched-videos-by-your-friends/description/
 * 
  */

class Solution {
public:
    vector<string> watchedVideosByFriends(vector<vector<string>>& watchedVideos, vector<vector<int>>& friends, int id, int level) {
        

        queue<int> q;
        q.push(id);

        int k = 0;

        vector<bool> visited(friends.size(), false);
        visited[id] = true;

        while(q.size() && k < level){   // doing BFS at required level

            int n = q.size();

            for(int i = 0; i < n; i++){

                int node = q.front();

                q.pop();

                for(auto &adj : friends[node]){

                    if(!visited[adj]){

                        q.push(adj);
                        visited[adj] = true;

                    }

                }

            }

            k++;
        }

        unordered_map<string, int> mp;  

        while(q.size()){        // at the kth level all nodes are friends of id
            
            int node = q.front();

            q.pop();

            for(auto &videos : watchedVideos[node]){

                mp[videos]++;       // counting frequency of videos

            }
        }

        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int , string>> > pq;

        for(auto &ele : mp){
            pq.push({ele.second, ele.first});

        }

        vector<string> ans;

        while(pq.size()){                   // building answer
            ans.push_back(pq.top().second);
            pq.pop();
        }

        return ans;
    }
};
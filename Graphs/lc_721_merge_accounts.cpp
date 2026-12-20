#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

/** 
 * 
 * https://leetcode.com/problems/accounts-merge/description/
 * 
  */
class Solution {
public:
    int find(int x, vector<int>& parent){

        return parent[x] = (x == parent[x]) ? x : find(parent[x], parent);

    }
    void Union(int x, int y, vector<int>& parent, vector<int>& rank){

        x = find(x, parent);

        y = find(y, parent);

        if(x == y){
            return;
        }

        if(rank[x] < rank[y]){

            parent[x] = y;

        }

        else if (rank[x] > rank[y]){

            parent[y] = x;
        }

        else {
            parent[x] = y;

            rank[y]++;
        }

    }
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        
        int n = accounts.size();

        vector<int> parent(n);
        vector<int> rank(n, 0);

        for(int i = 0; i < n; i++){
            parent[i]= i;

        }

        unordered_map<string, int> mp;

        for(int i = 0; i < n; i++){

            for(int j = 1; j < accounts[i].size(); j++){

                if(!mp.count(accounts[i][j])){

                    mp[accounts[i][j]] = i;

                }

                else {

                    Union(mp[accounts[i][j]], i, parent, rank);
                }
            }
        }

        unordered_map<int, vector<string>> map;

        for(auto &[account, holder] : mp){

            int x = find(holder, parent);

            map[x].push_back(account);
        }

        vector<vector<string>> ans;

        for(auto &[idx, currAccounts] : map){

            sort(currAccounts.begin(), currAccounts.end());

            vector<string> temp;

            temp.push_back(accounts[idx][0]);


            for(auto &acc : currAccounts){

                temp.push_back(acc);

            }

            ans.push_back(temp);
        }

        return ans;

    }
};
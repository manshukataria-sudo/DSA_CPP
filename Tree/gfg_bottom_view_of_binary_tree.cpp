#include <iostream>
#include <vector>
#include <queue>
#include <map>
using namespace std;

// Definition for Node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

/** 
 * TC = O(Nodes) + O(width * log width)
 * SC = O(Nodes)
 * https://www.geeksforgeeks.org/problems/bottom-view-of-binary-tree/1
  */
class Solution {
  public:
    vector<int> bottomView(Node *root) {
        // code here
        
        queue<pair<Node*, int>> q;
        
        q.push({root, 0});
        
        map<int, int> mp;           // using map for getting sorted distances, from low to high
        
        while(q.size()){
            
            int n = q.size();
            
            for(int i = 0; i < n; i++){
                
                Node* node = q.front().first;
                int dist = q.front().second;
                
                q.pop();
                
                mp[dist] = node -> data;            // updating the horizontal distance node
                
                if(node -> left){
                    
                    q.push({node -> left, dist - 1});
                }
                
                if(node -> right){
                    
                    q.push({node -> right, dist + 1});
                }
            }
        }
        
        vector<int>ans;
        
        for(auto &ele : mp){
            ans.push_back(ele.second);
        }
        
        return ans;
    }
};
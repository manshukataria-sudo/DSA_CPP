#include <iostream>
#include <vector>
#include <queue>
using namespace std;
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

 /**
  * TC = O(V)
  * SC = O(V)
  * https://leetcode.com/problems/find-bottom-left-tree-value/description/
  */
class Solution {
public:
    int findBottomLeftValue(TreeNode* root) {
        
        queue<TreeNode*> q;

        q.push(root);

        int ans;

        while(q.size()){        // using the BFS technique

            int n = q.size();

            for(int i = 0; i < n; i++){

                TreeNode* node = q.front();

                q.pop();

                if(i == 0){
                    ans = node -> val;      // if level's first element, it can be answer
                }

                if(node -> left){
                    q.push(node -> left);
                }
                if(node -> right){
                    q.push(node -> right);
                }
            }

        }

        return ans;

        
    }
};
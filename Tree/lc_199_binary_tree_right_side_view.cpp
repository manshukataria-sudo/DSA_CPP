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
  * https://leetcode.com/problems/binary-tree-right-side-view/description/
  * 
  * TC = O(Nodes)
  * SC = O(Nodes)
   */
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        if(!root){
            return {};
        }
        
        queue<TreeNode*> q;         // level Order traversal
        q.push(root);

        vector<int> rightView;          // storing the rightSide view

        while(q.size()){

            int n = q.size();           // every level's first element from right is ans

            for(int i = 0; i < n; i++){

                TreeNode* node = q.front();
                q.pop();

                if(i == 0){                
                    rightView.push_back(node -> val);
                }

                if(node -> right){
                    q.push(node -> right);      // inserting the elements in reverse level
                }

                if(node -> left){
                    q.push(node -> left);
                }

            }
        }

        return rightView;
    }
};
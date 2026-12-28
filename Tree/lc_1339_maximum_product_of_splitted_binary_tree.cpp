#include <iostream>
#include <vector>

using namespace std;

/** 
 * https://leetcode.com/problems/maximum-product-of-splitted-binary-tree/description/
 * TC = O(Nodes)
 * SC = O(Height)
  */
// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

class Solution {
   public:
    int sumElements(TreeNode* root) {
        if (!root) {
            return 0;
        }
        return root->val + sumElements(root->left) + sumElements(root->right);
    }
    int f(TreeNode* root, int& total_sum, long long& ans) {
        if (!root) {
            return 0;
        }

        // find the sum till current node
        int sum = f(root->left, total_sum, ans) + root->val + f(root->right, total_sum, ans);

        if ((total_sum - sum) * sum >
            ans) {  // break the current branch and check if product can be maximised
            ans = (total_sum - sum) * sum;
        }

        return sum;
    }
    int maxProduct(TreeNode* root) {
        int sum = sumElements(root);  // calculating the total sum of the nodes

        long long ans = 0;

        f(root, sum, ans);

        return ans % ((int)1e9 + 7);
    }
};
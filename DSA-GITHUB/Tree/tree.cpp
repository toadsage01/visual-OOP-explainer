#include<iostream>
using namespace std;

class TreeNode {
    public:
    int data;
    TreeNode* left = NULL;
    TreeNode* right = NULL;

    TreeNode(int val) {
        data = val;
        left = NULL;
        right = NULL;
    }
};

void deleteANode(TreeNode* &root, int& val) {
    if(root == NULL) return;
    if(root->data == val) {
        // If no child exists
        if(root->left == NULL && root->right == NULL) {
            delete root;
            root = NULL;
            return;
        }
        // If one child exists
        else if(root->left != NULL && root->right == NULL) {
            delete root;
            root = root->left;
            return;
        }
        else if(root->left == NULL && root->right != NULL) {
            delete root;
            root = root->right;
            return;
        }
        // If both child exists
        else {
            inorderSuccessor(root->right);
        }
    }
    deleteANode(root->left, val);
    deleteANode(root->right, val);
}

TreeNode* inorderSuccessor(TreeNode* root) {
    if(root == NULL) return NULL;
    TreeNode* temp = root->left;
    int tempVar;
    if(tempVar > root->data) {
        tempVar = root->data;
    }
    return root;
}

// void deleteNodeWithSubT(TreeNode* &root, int val) {
//     if(root == NULL) return;
//     if(val == root->data) {
//         delete(root);
//         root = NULL;
//         return;
//     }
//     deleteNodeWithSubT(root->left, val);
//     deleteNodeWithSubT(root->right, val);
    
// }

// int countNodes(TreeNode* &root) {
//     if(root == NULL) return 0;
//     int lc = countNodes(root->left);
//     int rc = countNodes(root->right);
//     return lc + rc + 1;
// }

// void preorder(TreeNode* root) {
//     if(root == NULL) return;
//     cout << root -> data << " ";
//     preorder(root->left);
//     preorder(root->right);
// }

void inorder(TreeNode* root) {
    if(root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// void postorder(TreeNode* root) {
//     if(root == NULL) return;
//     postorder(root->left);
//     postorder(root->right);
//     cout << root -> data << " ";
// }

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->left->left->left = new TreeNode(6);
    root->left->left->right = new TreeNode(7);
    root->right->left = new TreeNode(8);
    root->right->right = new TreeNode(9);

    /* Delete a single Node and update with right successor */
    int val = 3;
    cout << "Before deleting a node: ";
    inorder(root); cout << endl;

    deleteANode(root, val);
    cout << "After deleting a node: ";
    inorder(root); cout << endl;
    

    /* Delete a node with its subtree
    cout << "Before deleting a node: ";
    preorder(root);
    cout << endl;
    deleteNodeWithSubT(root, 3);
    cout << "After deleting a node: ";
    preorder(root);
    cout << endl;
    */

    /* Counting number of nodes 
    int count = countNodes(root);
    cout << "Total no. of nodes in this tree : " << count;cd
    */

    /* Nested New calls
    TreeNode* root = new TreeNode(1, 
                new TreeNode(2,
                    new TreeNode(22,
                        new TreeNode(2222),
                        new TreeNode(22222)
                    ), 
                    new TreeNode(222)
                ),
                new TreeNode(3,
                    new TreeNode(33),
                    new TreeNode(333)
                )
            );
    */
    // cout << "PreOrder: "; 
    // preorder(root);
    // cout << endl;

    // cout << "InOrder: "; 
    // inorder(root);
    // cout << endl;

    // cout << "PostOrder: "; 
    // postorder(root);
    // cout << endl;
}
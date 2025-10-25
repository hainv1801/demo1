#include <iostream>
#include <unordered_map>
#include <queue>
using namespace std;

// Definition of a Tree Node
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// Function to find the index of a value in the inorder array
int findIndex(int inorder[], int start, int end, int value) {
    for (int i = start; i <= end; i++) {
        if (inorder[i] == value) return i;
    }
    return -1;
}

// Function to build the binary tree from inorder and level-order traversals
TreeNode* buildTree(int inorder[], int levelOrder[], int N) {
    if (N == 0) return nullptr;

    unordered_map<int, bool> visited;
    queue<TreeNode*> q;
    TreeNode* root = new TreeNode(levelOrder[0]);
    q.push(root);
    visited[levelOrder[0]] = true;

    for (int i = 1; i < N; i++) {
        TreeNode* parent = q.front();
        q.pop();

        int index = findIndex(inorder, 0, N - 1, parent->val);

        // Find left child
        if (index > 0 && !visited[inorder[index - 1]]) {
            parent->left = new TreeNode(inorder[index - 1]);
            q.push(parent->left);
            visited[inorder[index - 1]] = true;
        }

        // Find right child
        if (index < N - 1 && !visited[inorder[index + 1]]) {
            parent->right = new TreeNode(inorder[index + 1]);
            q.push(parent->right);
            visited[inorder[index + 1]] = true;
        }
    }
    return root;
}

// Function to perform postorder traversal
void postorderTraversal(TreeNode* root) {
    if (!root) return;
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    cout << root->val << " ";
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        int inorder[N], levelOrder[N];

        for (int i = 0; i < N; i++) cin >> inorder[i];
        for (int i = 0; i < N; i++) cin >> levelOrder[i];

        TreeNode* root = buildTree(inorder, levelOrder, N);
        postorderTraversal(root);
        cout << endl;
    }
    return 0;
}

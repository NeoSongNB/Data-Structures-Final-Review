#include <iostream>

using namespace std;

// 定义二叉树节点
struct Node {
    char data;
    Node* left;
    Node* right;
    Node(char c) : data(c), left(NULL), right(NULL) {}
};

// 根据含空子树的先序序列递归建树
Node* createTree(const char* s, int& idx) {
    char ch = s[idx++];
    if (ch == '#' || ch == '\0') {
        return NULL;
    }
    Node* root = new Node(ch);
    root->left = createTree(s, idx);
    root->right = createTree(s, idx);
    return root;
}

// 镜面反转：递归交换所有结点的左右孩子
void mirrorTree(Node* root) {
    if (root == NULL) {
        return;
    }
    // 手动交换左右子树指针，不使用 std::swap
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirrorTree(root->left);
    mirrorTree(root->right);
}

// 先序遍历
void preOrder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preOrder(root->left);
    preOrder(root->right);
}

// 中序遍历
void inOrder(Node* root) {
    if (root == NULL) return;
    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}

// 后序遍历
void postOrder(Node* root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    cout << root->data << " ";
}

// 层序遍历（使用数组模拟队列，不使用 STL queue）
void levelOrder(Node* root) {
    if (root == NULL) return;
    Node* q[1005]; // 根据题目规模可适当调大
    int head = 0, tail = 0;

    q[tail++] = root;
    while (head < tail) {
        Node* cur = q[head++];
        cout << cur->data << " ";
        if (cur->left != NULL) {
            q[tail++] = cur->left;
        }
        if (cur->right != NULL) {
            q[tail++] = cur->right;
        }
    }
}


int main() {
    int t;
    if (!(cin >> t)) return 0;

    char s[2005];
    while (t--) {
        cin >> s;
        int idx = 0;
        Node* root = createTree(s, idx);

        if (root == NULL) {
            // 空树输出四个 NULL（无尾随空格）
            cout << "NULL\nNULL\nNULL\nNULL\n";
        } else {
            mirrorTree(root);

            preOrder(root);
            cout << "\n";

            inOrder(root);
            cout << "\n";

            postOrder(root);
            cout << "\n";

            levelOrder(root);
            cout << "\n";
        }
    }
    return 0;
}
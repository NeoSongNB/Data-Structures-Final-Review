#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    char data;
    Node* left;
    Node* right;
    Node* parent;
    Node(char d) : data(d), left(nullptr), right(nullptr), parent(nullptr){}
};

void levelOrder(Node* root)
{
    if(root == nullptr)
        return;
    queue<Node*> q;
    q.push(root);
    while(!q.empty())
    {
        Node* cur = q.front();
        q.pop();
        cout << cur->data << " ";
        if(cur->left)
            q.push(cur->left);
        if(cur->right)
            q.push(cur->right);
    }
}
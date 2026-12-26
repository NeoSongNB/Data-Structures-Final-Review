#include <iostream>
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
          
   Node* cur[1000];
   Node* nxt[1000];
   int cnt = 1;
   cur[0] = root;
   while(cnt != 0)
   {
        int k = 0;
        for(int i = 0;i < cnt;i++)
        {
            Node* p = cur[i];
            cout << p->data << " ";
            if(p->left)
                nxt[k++] = p->left;
            if(p->right)
                nxt[k++] = p->right;
        }
        for(int i = 0;i < k;i++)
        {
            cur[i] = nxt[i];
        }
        cnt = k;
   }   
}
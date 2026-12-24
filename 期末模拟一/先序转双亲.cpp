#include <iostream>
#include <string> 
#include <vector>
#include <queue>
using namespace std;

struct Node
{
	char data;
	int id;
	Node* left = nullptr;
	Node* right = nullptr;
	Node* parent = nullptr;
};

Node* build(string& s, int& i)
{
	if (i >= s.size())
		return nullptr;
	char c = s[i++];
	if (c == '#')
		return nullptr;

	Node* p = new Node;
	p->data = c;
	p->left = build(s, i);
	p->right = build(s, i);
	if (p->left)
		p->left->parent = p;
	if (p->right)
		p->right->parent = p;
	return p;
}

int main()
{
	int t;
	cin >> t;
	while (t--)
	{
        // 输入先序遍历结果
		string s;
		cin >> s;
        // 根据先序遍历建树（同时记录每个节点的parent）
		int i = 0;
		Node* root = build(s, i);

		vector<Node*> order;
		queue<Node*> q;
		if (root != nullptr)
			q.push(root);
        // 记录每个节点的id：层序遍历，从上到下，从左到右
		while (!q.empty())
		{
			Node* cur = q.front();
			q.pop();
			cur->id = (int)order.size();
			order.push_back(cur);
			if (cur->left)
				q.push(cur->left);
			if (cur->right)
				q.push(cur->right);
		}
        // 输出层序遍历结果
		for (int i = 0; i < (int)order.size(); i++)
		{
			if (i)
				cout << " ";
			cout << order[i]->data;
		}
		cout << endl;
		for (int i = 0; i < (int)order.size(); i++)
		{
			if (i)
				cout << " ";
			cout << (order[i]->parent != nullptr ? order[i]->parent->id : -1);
		}
		cout << endl;
	}
	return 0;
}
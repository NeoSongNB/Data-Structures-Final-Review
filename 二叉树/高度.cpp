#include <iostream>
#include <string>
using namespace std;

int ans = 0;
struct Node
{
	char data;
	Node* left;
	Node* right;
};

Node* build(string& s, int& i)
{
	// 新增越界判断
	if (i >= s.size())
		return nullptr;

	char c = s[i++];
	if (c == '0')
		return nullptr;
	Node* p = new Node;
	p->data = c;
	p->left = build(s, i);
	p->right = build(s, i);
	return p;
}
void dfs(Node* root, int depth)
{
	if (root == nullptr)
		return;
	ans = max(ans, depth);
	dfs(root->left, depth + 1);
	dfs(root->right, depth + 1);
}
int main()
{
	int t;
	cin >> t;
	while (t--)
	{
		ans = 0;
		string s;
		cin >> s;
		int i = 0;
		Node* root = build(s, i);
		dfs(root, 1);
		cout << ans << endl;
	}
	return 0;
}

// 法二
int height(Node* p)
{
    if(p == nullptr)
        return 0;
    return max(height(p->left), height(p->right)) + 1;
}
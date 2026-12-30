#include <iostream>
using namespace std;
struct ListNode
{
	int data;
	ListNode* next;
	ListNode(int x, ListNode* nxt) : data(x), next(nxt){}
	ListNode(int x) : data(x), next(nullptr){}
};

void print(ListNode* p)
{
	while (p)
	{
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}
int main()
{
	int n, pos, x;
	cin >> n;
	ListNode* dummy = new ListNode(0);
	ListNode* tail = dummy;

	// 创建链表
	for (int i = 0; i < n; i++)
	{
		cin >> x;
		tail->next = new ListNode(x);
		tail = tail->next;
	}

	print(dummy->next);

	// 插入 删除 查找
	for (int op = 1; op <= 6; op++)
	{
		// 位置
		cin >> pos;
		// 只有插入才需要新数据
		if (op <= 2)
			cin >> x;

		// 寻找前驱结点pre
		ListNode* pre = dummy;
		for (int i = 0; i < pos - 1 && pre; i++)  // 注意pre的位置！！！！
		{
			pre = pre->next;
		}

		// 判断是否合法
		if (pos < 1 || !pre || (op > 2 && !pre->next))
		{
			cout << "error" << endl;
			continue;
		}

		// 插入
		if (op <= 2)
		{
			pre->next = new ListNode(x, pre->next);
		}

		// 删除
		else if (op <= 4)
		{
			ListNode* cur = pre->next;
			pre->next = cur->next;
			delete cur;
		}

		// 查找
		else
		{
			cout << pre->next->data << endl;
			continue;
		}
		print(dummy->next);
	}
	return 0;

}
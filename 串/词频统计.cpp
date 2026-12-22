#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <cctype>
#include <utility>
#include <algorithm>
using namespace std;

bool cmp(pair<string, int>& a, pair<string, int>& b)
{
	if (a.second != b.second)
		return a.second > b.second;
	
	return a.first < b.first;		// 字典序排列
}
int main()
{
	map<string, int> mp;	// 统计单词（key）出现次数（value）
	string word;
	char c;

	// 单词统计：逐字符读取 当遇到分隔符就统计
	while (cin.get(c) && c != '#')
	{
		if (isalnum((unsigned char)c) || c == '_')
		{
			if (word.size() < 15)
				word += tolower((unsigned char)c);
		}
		else
		{
			if (!word.empty())      // 不加这个，空字符串""也会被当成单词统计的
			{
				mp[word]++;
				word.clear();
			}
		}
	}
	// 防止最后一个字符没被统计
	if (!word.empty())
		mp[word]++;

	vector<pair<string, int>> v(mp.begin(), mp.end());		// 把map塞进vector中
	sort(v.begin(), v.end(),cmp);

	// 不同的单词总数
	int n = v.size();
	cout << n << endl;

	// 前10%的单词
	for (int i = 0; i < n / 10; i++)
	{
		cout << v[i].second << ":" << v[i].first << endl;
	}

	return 0;
}
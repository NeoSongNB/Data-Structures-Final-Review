#include <iostream>
#include <vector>
#include <string>
using namespace std;

// p：模式串，m：模式串长度
// next：记录失配后模式串指针应回退的位置
vector<int> getNext(string p)
{
    int m = p.size();
    vector<int> next(m, 0);

    for(int i = 1, j = 0; i < m; i++)
    {
        while(j > 0 && p[i] != p[j])
            j = next[j - 1];

        if(p[i] == p[j])
            j++;

        next[i] = j;
    }
    return next;
}

// s：主串，p：模式串
// i、j：主串和模式串的当前下标
int kmp(string s, string p)
{
    if(p.empty())
        return 0;

    vector<int> next = getNext(p);

    for(int i = 0, j = 0; i < s.size(); i++)
    {
        while(j > 0 && s[i] != p[j])
            j = next[j - 1];

        if(s[i] == p[j])
            j++;

        if(j == p.size())
            return i - j + 1; // 匹配起始下标
    }

    return -1;
}
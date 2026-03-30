#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int Stefanie = 197807;
const int mod = 1e9 + 7;

struct node
{
	ll l, r;
	node(ll l, ll r) : l(l), r(r) {}
	bool operator<(const node &other) const
	{
		return l < other.l;
	}
};

set <node> s; // 维护两两不相交的区间 
ll T;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin >> T;
	
	while (T--)
	{
		char ch;
		cin >> ch;
		
		if (ch == 'B') printf("%lld\n", s.size());
		else
		{
			ll l, r;
			cin >> l >> r;
			if (s.empty())
			{
				s.insert(node(l, r));
				printf("0\n");
				continue;
			}
			
			auto ed = s.upper_bound(node(r, r)); // 第一个左端点大于r的区间 
			auto it = s.lower_bound(node(l, l)); // 第一个左端点大于等于l的区间 
			auto st = s.end();
			
			if (it != s.begin()) // 检查上一个区间右端点是否大于等于l（要删） 
			{
				auto pre = prev(it);
				if (pre->r >= l) st = pre;
			} 
			if (st == s.end() && it != s.end() && it->l <= r) // 检查当前区间左端点是否小于等于r（要删） 
			{
				st = it;
			}
			
			if (st == s.end())
			{
				printf("0\n");
				s.insert(node(l, r));
			}
			else
			{
				ll ans = 0;
				for (auto iter = st; iter != ed; ++iter) ans++;
				printf("%lld\n", ans);
				s.erase(st, ed);
				s.insert(node(l, r));
			}
		}
	}
	return 0;
}

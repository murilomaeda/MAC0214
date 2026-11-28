#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;

#define int long long

int opt[MAXN];

int calc(int N)
{
	if(opt[N] != 0) return opt[N];
	if(N <= 1) return 0;

	if(N%2 == 1)
	{
		return opt[N] = ((N - 1) + 2*calc(N/2));
	}
	else
	{
		return opt[N] = ((N - 1) + calc(N/2 - 1) + calc(N/2));
	}
}

int cur2;
void build(vector<int>& ordem, int l, int r)
{
	if(cur2 == 0) return;
	if(l == r) 
	{
		ordem[cur2] = l;
		cur2--;
		return;
	}

	if(r == l + 1)
	{
		ordem[cur2] = l;
		ordem[cur2-1] = r;
		cur2 -= 2;
		return;
	}

	int tam = r - l + 1;
	if(tam%2 == 1)
	{
		int m = (l + r)/2; 
		ordem[cur2] = m;
		cur2--;
		build(ordem,l,m-1);
		build(ordem,m+1,r);
	}
	else
	{ 
		int m = (l + r + 1)/2;

		ordem[cur2] = m;
		cur2--;
		build(ordem,l,m-1);
		build(ordem,m+1,r);
	}
}
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,C; cin >> N >> C;

	int qtBloco = N - C+ 1;
	int tam = C/qtBloco;
	int qt2 = C%qtBloco;
	int qt1 = qtBloco - qt2;


	cout << qt1*calc(tam) + qt2*calc(tam + 1) << "\n";

	cur2 = tam;
	vector<int> v1(tam + 1); build(v1,1,cur2);
	cur2 = tam + 1;
	vector<int> v2(tam + 2); build(v2,1,cur2);

	int ini = 0;
	for(int i = 1; i <= qt1; i++)
	{
		for(int j = 1; j <= tam; j++)
		{
			cout << v1[j] + ini << " ";
		}
		ini += tam + 1;
	}

	for(int i = 1; i <= qt2; i++)
	{
		for(int j = 1; j <= tam + 1; j++)
		{
			cout << v2[j] + ini << " ";
		}
		ini += tam + 2;
	}

	cout << "\n";

}
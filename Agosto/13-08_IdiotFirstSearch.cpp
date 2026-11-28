#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 3e5 + 10;
const int MOD = 1e9 + 7;

int grafo[MAXN][2];
int dp[MAXN], resp[MAXN];

void dfs(int v, int p)
{
	dp[v] = 1;
	for(int i = 0; i < 2; i ++)
	{
		int viz = grafo[v][i];
		if(viz == p or viz == -1 or viz == 0) continue;
		dfs(viz,v);

		dp[v] += dp[viz] + 1;
		dp[v] %= MOD;
	}
}

void calc(int v, int p)
{
	resp[v] = resp[p] + dp[v];
	resp[v] %= MOD;
	for(int i = 0; i < 2; i ++)
	{
		int viz = grafo[v][i];
		if(viz == p or viz == -1 or viz == 0) continue;
		calc(viz,v);
	}
}

void solve()
{
	int N; cin >> N;

	grafo[0][0] = 1;
	for(int i = 1; i <= N; i++)
	{
		int l,r; cin >> l >> r;

		if(l == r and l == 0) grafo[i][0] = grafo[i][1] = -1;
		grafo[i][0] = l;
		grafo[i][1] = r;
	}

	dfs(1,0);
	calc(0,0);

	// for(int i = 0; i <= N; i++)
	// 	cerr << dp[i] << "||\n";

	for(int i = 1; i <= N; i++)
	{
		cout << resp[i] << " ";
	}
	cout << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
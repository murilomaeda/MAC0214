#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;

const int MAXN = 2e5 + 10;

int fat[MAXN];

int exp(int a, int b)
{
	if(b == 0) return 1;

	if(b%2 == 0)
	{
		int aux = exp(a,b/2);
		return (aux*aux)%MOD;
	}
	else
		return (a*exp(a,b-1))%MOD;
}

int inv(int a)
{
	return exp(a,MOD - 2);
}

int choose(int n, int k)
{
	if(n < k) return 0;
	return (((fat[n]*inv(fat[n - k]))%MOD)*inv(fat[k]))%MOD;
}

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N + 1);

	int ones = 0;
	for(int i = 1; i <= N; i++)
	{
		int aux; cin >> aux;
		if(aux) ones++;
	}

	int resp = 0;
	for(int x = (K + 1)/2; x <= K and x <= ones; x++)
	{
		resp += (choose(ones,x)*choose(N - ones, K - x))%MOD;
		resp %= MOD;
	}

	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T; cin >> T;

	fat[0] = 1;
	for(int i = 1; i < MAXN; i++)
		fat[i] = (fat[i - 1]*i)%MOD;

	while(T--)
		solve();
}
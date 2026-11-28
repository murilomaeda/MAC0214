#include<bits/stdc++.h>
#define int long long
using namespace std;
void solve()
{
	int N; cin >> N;

	vector<int> v(N + 1);

	int sneg = 0, spos = 0;
	int sum = 0;
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		if(v[i] < 0) sneg += abs(v[i]);
	}

	int resp = 0;
	resp = max(resp,sneg);
	for(int i = 1; i <= N; i++)
	{
		if(v[i] > 0) spos += v[i];
		else sneg -= abs(v[i]);
		resp = max(resp,sneg + spos);
	}

	cout << resp << "\n";
}
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
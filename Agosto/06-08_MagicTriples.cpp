#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e6 + 10;
vector<int> cnt(MAXN);
void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		cnt[v[i]]++;
	}

	int resp = 0;
	for(int i = 1; i <= N; i++)
	{
		cnt[v[i]]--;
		for(int j = 1; j <= sqrt(v[i]) + 1 and v[i]*j < MAXN; j++)
		{
			if(j*j > v[i]) break;
			if(v[i]%j == 0)
			{
				int d1 = j, d2 = v[i]/j;
				if(d1 != d2)
				{
					if(d1 == 1)
						resp += cnt[v[i]/d1]*(cnt[v[i]*d1] - 1);
					else 
						resp += cnt[v[i]/d1]*cnt[v[i]*d1];

					if(v[i]*d2 < MAXN)
						resp += cnt[v[i]/d2]*cnt[v[i]*d2];
				}
				else
				{
					if(d1 == 1)
						resp += cnt[v[i]/d1]*(cnt[v[i]*d1] - 1);
					else
						resp += cnt[v[i]/d1]*cnt[v[i]*d1];
				}
			}
		}
		cnt[v[i]]++;
	}

	for(int i = 1; i <= N; i++)
		cnt[v[i]]--;

	cout << resp << "\n";
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<int> v(N + 1);

	for(int i = 1; i <= N; i++)
		cin >> v[i];

	bool opt = false;
	for(int i = 1; i < N - 1; i++)
	{
		if(v[i] == v[i + 1])
		{
			if(v[i + 2] != v[i])
			{
				if(i + 3 <= N and v[i + 3] == v[i + 2])
				{
					swap(v[i + 1],v[i+2]);
					opt = true;
					break;
				}
			}
		}
	}

	bool nopt = false;
	for(int i = 1; i < N - 1; i++)
	{
		if(opt) break;
		if(v[i] == v[i + 1])
		{
			if(v[i + 2] != v[i])
			{
				if(i + 3 > N or v[i + 3] != v[i])
				{
					swap(v[i + 1],v[i+2]);
					nopt = true;
					break;
				}
			}
		}
	}

	for(int i = 2; i < N; i++)
	{
		if(opt or nopt) break;
		if(v[i] == v[i + 1])
		{
			if(v[i - 1] != v[i])
			{
				if(i - 2 < 1 or v[i - 2] != v[i])
				{
					swap(v[i - 1],v[i]);
					break;
				}
			}
		}
	}

	int resp = N;
	int cur = v[1];
	int cnt = 1;
	for(int i = 2; i <= N; i++)
	{
		if(v[i] != cur)
		{
			resp -= cnt - 1;
			cur = v[i];
			cnt = 1;
		}
		else
			cnt++;
	}
	resp -= cnt - 1;

	cout << resp << "\n";
}
int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
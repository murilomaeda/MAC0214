#include<bits/stdc++.h>
#define int long long
using namespace std;

int block(int id, int N)
{
	if(id%N == 0) return (id/N);
	return id/N + 1;
}

void solve()
{
	int N,Q; cin >> N >> Q;

	vector<int> v(N + 1);
	vector<int> psum(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		psum[i] = psum[i - 1] + v[i];
	}

	for(int i = 1; i <= Q; i++)
	{
		int l,r; cin >> l >> r;
		int lb = block(l,N), rb = block(r,N);

		int resp = 0;
		if(lb == rb)
		{
			int ini = (lb - 1)*N + 1;
			int fn = ini + N - lb;
			if(l <= fn)
			{
				if(r <= fn)
					resp = psum[lb + r - ini] - psum[lb + l - ini - 1];
				else
					resp = (psum[N] - psum[lb + l - ini - 1]) + psum[(lb + r - ini)%N];
			}
			else
			{
				resp = psum[(lb + r - ini)%N] - psum[(lb + l - ini)%N - 1];
			}
		}
		else
		{
			resp += psum[N]*(rb - lb - 1);

			int iniL = (lb - 1)*N + 1;
			int fnL = iniL + N - lb;

			int iniR = (rb - 1)*N + 1;
			int fnR = iniR + N - rb;

			if(l <= fnL)
				resp += psum[lb - 1] + psum[N] - psum[lb + l - iniL - 1];
			else
				resp += psum[lb - 1] - psum[(lb + l - iniL)%N - 1];

			if(r <= fnR)
				resp += psum[rb + r - iniR] - psum[rb - 1];
			else
				resp += psum[N] - psum[rb - 1] + psum[(rb + r - iniR)%N];
		}

		cout << resp << "\n";
	}


}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 10;

int nxt(int id, int x, int m)
{
	return id + (x - id%m + m)%m;
}

int ant(int id, int x, int m)
{
	return id - (id%m - x + m)%m;
}

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N,Q; cin >> N >> Q;
	vector<int> v(N + 1);
	int sq = 200;

	for(int i = 1; i <= N; i++)
		cin >> v[i];

	vector<vector<vector<long long>>> mat(sq);

	for(int i = 1; i < sq; i++)
	{
		mat[i] = vector<vector<long long>>(i);
		for(int j = 0; j < i; j++)
		{
			if(j == 0) mat[i][j].push_back(0);
			for(int k = j; k <= N; k += i)
			{
				if(k == 0) continue;
				mat[i][j].push_back(v[k]);
			}
		}
	}

	for(int i = 1; i < sq; i++)
	{
		for(int j = 0; j < i; j++)
		{
			for(int k = 1; k < mat[i][j].size(); k++)
			{
				mat[i][j][k] += mat[i][j][k - 1];
			}
		}
	}


	while(Q--)
	{
		int l,r,x,m; cin >> l >> r >> x >> m;

		long long resp = 0;
		if(m >= sq)
		{
			l = nxt(l,x,m);
			for(int i = l; i <= r; i+=m)
				resp += v[i];
		}
		else
		{
			l = nxt(l,x,m); 
			r = ant(r,x,m);
			long long prim = 0;
			if((l/m) != 0) prim = mat[m][x][l/m - 1];
			if(l > r) resp = 0;
			else resp = mat[m][x][r/m] - prim; 
		}
		cout << resp << "\n";
	}
}
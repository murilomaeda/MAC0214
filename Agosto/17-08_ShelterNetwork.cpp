#include<bits/stdc++.h>
#define int long long
using namespace std;
#define ll long long

// Centroid decomposition
//
// decomp(0, k) computa numero de caminhos com 'k' arestas
// Mudar depois do comentario
//
// O(n log(n))

const int MAX = 2e5 + 10;

int N,Q;

vector<int> g[MAX];
int sz[MAX], rem[MAX];
ll queries[11],resp[11];

void dfs(vector<int>& path, int i, int l=-1, int d=0) {
	if(g[i].size() == 1) path.push_back(d);
	for (int j : g[i]) if (j != l and !rem[j]) dfs(path, j, i, d+1);
}

int dfs_sz(int i, int l=-1) {
	sz[i] = 1;
	for (int j : g[i]) if (j != l and !rem[j]) sz[i] += dfs_sz(j, i);
	return sz[i];
}

int centroid(int i, int l, int size) {
	for (int j : g[i]) if (j != l and !rem[j] and sz[j] > size / 2)
		return centroid(j, i, size);
	return i;
}

void decomp(int i) {
	int c = centroid(i, i, dfs_sz(i));
	rem[c] = 1;

	// gasta O(n) aqui - dfs sem ir pros caras removidos
	vector<int> cnt(sz[i]);
	if(g[c].size() == 1) cnt[0] = 1;
	for (int j : g[c]) if (!rem[j]) {
		vector<int> path;
		dfs(path, j);

		for(int t = 1; t <= Q; t++)
		{	
			int k = queries[t];
			for (int d : path) if (0 <= k-d-1 and k-d-1 < sz[i])
			{
				resp[t] += cnt[k-d-1];
			}
		}

		for (int d : path) cnt[d+1]++;
	}
	
	for (int j : g[c]) if (!rem[j]) decomp(j);
	rem[c] = 0;
}


int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	cin >> N >> Q;

	for(int i = 1; i < N; i++)
	{
		int a,b; cin >> a >> b;
		g[a].push_back(b);
		g[b].push_back(a);
	}

	for(int i = 1; i <= Q; i++)
	{
		cin >> queries[i];
	}

	decomp(1);

	for(int i = 1; i <= Q; i++)
		cout << resp[i] << "\n";
}
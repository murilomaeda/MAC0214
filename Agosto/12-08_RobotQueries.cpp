#include<bits/stdc++.h>
using namespace std;

pair<int,int> convert(char c)
{
	if(c == 'U') return {0,1};
	if(c == 'D') return {0,-1};
	if(c == 'L') return {-1,0};
	if(c == 'R') return {1,0};
}

pair<int,int> crev(char c)
{
	pair<int,int> aux = convert(c);
	return {aux.first*-1,aux.second*-1};
}

pair<int,int> add(pair<int,int> a, pair<int,int> b)
{
	return {a.first + b.first,a.second + b.second};
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);
	int N,Q; cin >> N >> Q;
	map<pair<int,int>,vector<int>> pos;
	map<pair<int,int>,vector<int>> delta;
	vector<pair<int,int>> rev(N + 2);
	vector<pair<int,int>> norm(N + 2);


	string s; cin >> s;

	pair<int,int> cur = {0,0};

	pos[{0,0}].push_back(0);
	norm[0] = {0,0};
	for(int i = 0; i < s.size(); i++)
	{
		cur = add(cur,convert(s[i]));
		pos[cur].push_back(i+1);
		norm[i + 1] = cur;
	}

	cur = {0,0};
	for(int i = s.size() - 1; i >= 0; i--)
	{
		cur = add(cur,convert(s[i]));
		rev[i+1] = cur;
		delta[cur].push_back(i);
	}

	for(auto [u,v] : delta)
	{
		reverse(delta[u].begin(),delta[u].end());
	}

	// 0 (1) 1 (2) 2 (3) 3 (4) 4 (5) 5

	//mudança l - r
	//afeta pontos l - (r - 1)
	//Busco se o que eu to tá em [0,l - 1] ou [r,N]; 
	//Se não tá nesses, busco se ele é um dos pontos em [l,(r-1)].
	//Pra acontecer isso, temos ver se [x - l-1x, y - l-1y] é um delta válido e nesse intervalo
	//Pra isso eu procuro[x - l-1x + rev[r +1].x, y - l-1y + rev[r+1].y]
	for(int i = 1; i <= Q; i++)
	{
		int x,y,l,r; cin >> x >> y >> l >> r;
		pair<int,int> pt = {x,y};
		int id = lower_bound(pos[pt].begin(), pos[pt].end(),l) - pos[pt].begin();
		if(id > 0) cout << "YES\n";
		else
		{
			int id2 = lower_bound(pos[pt].begin(), pos[pt].end(),r) - pos[pt].begin();
			if(id2 < pos[pt].size()) cout << "YES\n";
			else
			{
				pair<int,int> target = {x - norm[l-1].first + rev[r + 1].first,y - norm[l - 1].second + rev[r+1].second};
				int id3 = lower_bound(delta[target].begin(),delta[target].end(),l) - delta[target].begin();
				if(id3 < delta[target].size() and delta[target][id3] <= r) cout << "YES\n";
				else cout << "NO\n";
			}
		}
	}

}
#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N; cin >> N;

	vector<array<int,3>> ev;
	vector<int> sub(N + 1);
	for(int i = 1; i <= N; i++)
	{
		int a,b; cin >> a >> b;
		ev.push_back({a,0,i});
		ev.push_back({b,1,i});
	}

	sort(ev.begin(),ev.end());
	int resp = 0;
	int cnt = 0;
	int open = 0;
	for(auto [id,type,i] : ev)
	{
		if(type == 0)
		{
			sub[i] = open;
			open++;
		}
		if(type == 1) 
		{
			open--;
			resp += sub[i];
			cerr << id << " " << cnt << " " << sub[i] << " " << open << "||\n";	
			cnt++;
		}
	}
	cout << resp << "\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
#include<bits/stdc++.h>
using namespace std;

void solve()
{
	int N,K; cin >> N >> K;

	vector<int> v(N);
	vector<int> mon(N), monrev(N);
	map<int,int> marc;
	for(int i = 0; i < N; i++)
	{
		cin >> v[i];
		if(i != 0) mon[i] = max(mon[i - 1],v[i]);
		else mon[i] = v[i];
		marc[v[i]] = 1;
	}

	for(int i = N - 1; i >= 0; i--)
	{
		if(N - i - 1 == 0) monrev[0] = v[N - 1];
		else  monrev[N - i - 1] = max(monrev[N - i - 2],v[i]);
	}

	// for(int i = 0; i < N; i++)
	// 	cerr << monrev[i] << " ";
	// cerr << "\n";




	for(int i = 1; i <= K; i++)
	{
		int id1 = lower_bound(mon.begin(),mon.end(),i) - mon.begin();
		int id2 = lower_bound(monrev.begin(),monrev.end(),i) - monrev.begin();
		id2 = N - id2 - 1;
		if(id1 >= N or !marc[i]) cout << "0 ";
		else cout << 2*(id2 - id1 + 1) << " ";
		// cerr << id1 << " " << id2 << "||\n";
	}
	cout << "\n";	

}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
#include<bits/stdc++.h>
using namespace std;

int count(vector<pair<int,int>>&a,vector<pair<int,int>>&b)
{
	int cnt = 0;

	for(int i = 1; i < a.size(); i++)
	{
		if(a[i].first > b[i].first) cnt++;
	}
	
	return cnt;
}

void solve()
{
	int N,x; cin >> N >> x;
	vector<pair<int,int>> a(N+1),b(N+1);
	for(int i = 1; i <= N; i++)
	{
		cin >> a[i].first;
		a[i].second = i;
	}

	for(int i = 1; i <= N; i++)
	{
		cin >> b[i].first;
		b[i].second = i;
	}

	sort(a.begin(),a.end());
	sort(b.begin(),b.end());

	vector<pair<int,int>> rb;
	rb.push_back({0,0});
	for(int i = x + 1; i <= N; i++)
	{
		rb.push_back(b[i]);
	}

	for(int i = 1; i <= x; i++)
		rb.push_back(b[i]);

	if(count(a,rb) == x)
	{
		cout << "YES\n";
		vector<int> resp(N + 1);

		for(int i = 1; i <= N; i++)
			resp[a[i].second] = rb[i].first;

		for(int i = 1; i <= N; i++)
			cout << resp[i] << " ";
		cout << "\n";
	}
	else
		cout << "NO\n";
}

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
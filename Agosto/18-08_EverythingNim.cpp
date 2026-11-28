#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);
	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
	}

	sort(v.begin(),v.end());
	v.erase(unique(v.begin(),v.end()),v.end());

	int win = -1;
	for(int i = 1; i < v.size(); i++)
	{
		if(v[i] - v[i - 1] > 1)
		{
			win = i%2;
			break;
		}
	}

	if(win == -1)
	{
		win = (v.size() - 1)%2;
	}

	if(win == 1) cout << "Alice\n";
	else cout << "Bob\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}

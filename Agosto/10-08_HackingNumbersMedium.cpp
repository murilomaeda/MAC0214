#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e18;

bool add(int x)
{
	cout << "add " << x << endl;
	bool resp; cin >> resp;
	return resp;
}

bool mul(int x)
{
	cout << "mul " << x << endl;
	bool resp; cin >> resp;
	return resp;
}

bool div(int x)
{
	cout << "div " << x << endl;
	bool resp; cin >> resp;
	return resp;
}

bool digit()
{
	cout << "digit" << endl;
	bool resp; cin >> resp;
	return resp;
}

void solve()
{
	int N; cin >> N;

	mul(9);
	digit();
	digit();
	add(N - 9);

	cout << "!" << endl;
	cout.flush();
 
	int x; cin >> x;
	return;

}

int32_t main()
{
	// cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	while(T--)
		solve();
}
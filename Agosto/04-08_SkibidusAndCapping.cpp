#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;
int divi[MAXN];
void crivo ( int lim ) {
	for ( int i = 1; i <= lim ; i ++) divi [ i ] = 1;
	for ( int i = 2; i <= lim ; i ++) if ( divi [ i ] == 1)
	for ( int j = i ; j <= lim ; j += i ) divi [ j ] = i ;
}

void fact ( vector <int>& v , int n ) {
	if( n != divi [ n ]) fact (v , n / divi [ n ]) ;
	v.push_back ( divi [ n ]) ;
}


void solve()
{
	int N; cin >> N;
	vector<int> v(N + 1);
	map<int,int> marc;
	map<int,int> fat;
	for(int i = 1; i <= N; i++)
		cin >> v[i];
	int resp = 0;
	int primes = 0;
	for(int i = 1; i <= N; i++)
	{
		vector<int> div;
		fact(div,v[i]);

		if(div.size() > 2) continue;
		if(div.size() == 1)
		{
			resp += primes - marc[v[i]] + fat[v[i]];
			// cerr << v[i] << " " << primes + fat[v[i]] << "||\n";
			primes++;
		}
		else
		{
			resp++; //Ele com ele mesmo
			resp += marc[v[i]] + marc[div[0]];
			if(div[0] != div[1]) resp += marc[div[1]];
			fat[div[0]]++;
			if(div[0] != div[1]) fat[div[1]]++;

			// cerr << v[i] << " " << marc[v[i]] + marc[div[0]] + ((div[0] != div[1]) ? marc[div[1]] : 0) << "||\n";
		}
		marc[v[i]]++;
	}

	cout << resp << "\n";
}
int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int T; cin >> T;

	crivo(200001);

	while(T--)
		solve();
}
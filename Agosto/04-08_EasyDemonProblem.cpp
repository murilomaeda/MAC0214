#include<bits/stdc++.h>
using namespace std;
#define int long long

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int N,M,Q; cin >> N >> M >> Q;
	vector<int> v(N + 1), w(M + 1);
	map<int,int> marca, marcb;
	int sa = 0, sb = 0;



	for(int i = 1; i <= N; i++)
	{
		cin >> v[i];
		sa += v[i];
		marca[v[i]]++;
	}
	for(int i = 1; i <= M; i++)
	{
		cin >> w[i];
		sb += w[i];
		marcb[w[i]]++;
	}

	for(int j = 1; j <= Q; j++)
	{
		int x; cin >> x;
		bool dah = false;
		for(int i = 1; i <= sqrt(abs(x)) + 1; i++)
		{
			if(abs(x)%i != 0) continue;
			if(x >= 0)
			{
				if((marca[sa - i] and marcb[sb - (abs(x)/i)]) or (marcb[sb - i] and marca[sa - (abs(x)/i)])) dah = true;
				if((marca[sa + i] and marcb[sb + (abs(x)/i)]) or (marcb[sb + i] and marca[sa + (abs(x)/i)])) dah = true;
			}
			else
			{
				// cerr << "op1: " << i << " " << sa - i << " " << sb + (abs(x)/i) << " || " << sa + (abs(x)/i) << " " << sb - i << "\n";
				// cerr << "op2: " << i << " " << sa + i << " " << sb - (abs(x)/i) << " || " << sa - (abs(x)/i) << " " << sb + i << "\n";
				if((marca[sa - i] and marcb[sb + (abs(x)/i)]) or (marcb[sb - i] and marca[sa + (abs(x)/i)])) dah = true;
				if((marca[sa + i] and marcb[sb - (abs(x)/i)]) or (marcb[sb + i] and marca[sa - (abs(x)/i)])) dah = true;
			}
		}
		if(dah) cout << "YES\n";
		else cout << "NO\n";
	}


}
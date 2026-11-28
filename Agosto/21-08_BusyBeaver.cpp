#include<bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e18 + 10;
 
void solve()
{
    int N,x; cin >> N >> x;

    //Cur guarda até onde a gente já construiu;
    vector<int> cur(N + 1);
   	vector<vector<int>> a(N + 1), b(N + 1);
   	vector<vector<array<int,4>>> prox(N + 1);
    for(int i = 1; i <= N; i++)
    {
    	int m; cin >> m;
    	a[i] = vector<int>(m + 1);
    	b[i] = vector<int>(m + 1);

    	prox[i] = vector<array<int,4>>(m + 2);

    	for(int j = 1; j <= m; j++)
    		cin >> a[i][j];

    	for(int j = 1; j <= m; j++)
    		cin >> b[i][j];

    	int nec = 0;
    	int saldo = 0;
    	int ini = 1;
    	for(int j = 1; j <= m; j++)
    	{
    		nec = max(nec,a[i][j] - saldo);
    		saldo += b[i][j] - a[i][j];
			if(saldo >= 0) 
    		{
    			prox[i][ini] = {nec,saldo,i,j};
    			nec = 0;
    			saldo = 0;
    			ini = j + 1;
    		}
            else
            {
                prox[i][j] = {INF,0,i,INF};
            }
    	}

        prox[i][ini] = {INF,0,i,INF};
        prox[i][m + 1] = {INF,0,i,INF};
    }

    set<array<int,4>> s;

    for(int i = 1; i <= N; i++)
    {
    	s.insert(prox[i][1]);
    }

    while(!s.empty())
    {
        if(x > 1e15) break;
        auto [nec, saldo, i, j] = *s.begin(); s.erase(s.begin());

        if(x < nec) break;

        x += saldo;
        cur[i] = j;
        if(j + 1 < prox[i].size() and prox[i][j + 1][0] != INF) s.insert(prox[i][j + 1]);
    }

    pair<int,int> resp = {0,-(N + 1)};
    for(int i = 1; i <= N; i++)
    {
        int mon = x;
        int alt = cur[i];
        for(int j = cur[i] + 1; j < a[i].size(); j++)
        {
            if(mon >= a[i][j]) 
            {
                mon -= a[i][j];
                mon += b[i][j];
                alt++;
            }
            else
                break;
        }

        resp = max(make_pair(alt,-i),resp);
    }

    cout << resp.first << " " << -resp.second << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}

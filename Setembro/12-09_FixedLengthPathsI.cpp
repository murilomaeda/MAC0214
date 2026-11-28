#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int sub[MAXN], removed[MAXN], prof[MAXN];
vector<int> update;
int resp = 0LL, n ,k;
void dfs(int v, int p)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        dfs(viz,v);
        sub[v] += sub[viz];
    }
}

int FindCentroid(int v, int p, int sz)
{
    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        if(sub[viz] > sz/2) return FindCentroid(viz,v,sz);
    }
    return v;
}

void calcProf(int v, int p, int pr)
{
    if(pr <= k)
    {
        resp += prof[k - pr];
        update.push_back(pr);
    }

    for(int viz : grafo[v])
    {
        if(viz == p || removed[viz]) continue;

        calcProf(viz,v,pr + 1);
    }

}

void Decompose(int v)
{
    dfs(v,v);
    int Centroid = FindCentroid(v,v,sub[v]);

    removed[Centroid] = 1;
    prof[0]++;
    for(int viz : grafo[Centroid])
    {
        if(removed[viz]) continue;
        calcProf(viz,Centroid,1);
        for(int cur : update)
            prof[cur]++;
        update.clear();
    }

    // cerr << v << " " << Centroid << " " << resp <<  "||\n";
    for(int i = 0; i <= sub[v]; i++)
        prof[i] = 0;

    for(int viz : grafo[Centroid]) if(!removed[viz])
        Decompose(viz);
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> k;

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    Decompose(1);
    cout << resp;
}

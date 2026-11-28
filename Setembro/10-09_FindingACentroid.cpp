#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int sub[MAXN];

void dfs(int v)
{
    sub[v] = 1;
    for(int viz : grafo[v])
    {
        if(sub[viz] != 0) continue;

        dfs(viz);

        sub[v] += sub[viz];
    }
}

int FindCentroid(int v, int anc, int sz)
{
    for(int viz : grafo[v])
    {
        if(viz == anc) continue;

        if(sub[viz] > sz/2) return FindCentroid(viz,v,sz);
    }
    return v;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n-1; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1);

    cout << FindCentroid(1,1,n);
}

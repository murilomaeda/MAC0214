#include<bits/stdc++.h>
#pragma GCC optimize("O3")
#define int long long
using namespace std;
const int MAXN = 2e5+10;
int sub[MAXN];
vector<int> grafo[MAXN];
bool removed[MAXN];
int f[MAXN];
int n,k1,k2;
int ans = 0;
void dfs(int node, int anc)
{
    sub[node] = 1;
    for(auto viz: grafo[node])
    {
        if(viz == anc)
            continue;
        if(removed[viz])
            continue;
        dfs(viz, node);
        sub[node] += sub[viz];
    }
}
int FindCentroid(int node, int anc, int size)
{
    for(auto viz: grafo[node])
    {
        if(viz == anc)
            continue;
        if(removed[viz])
            continue;
        if(sub[viz] > size/2)
            return FindCentroid(viz,node,size);
    }
    return node;
}
void update(int id, int val)
{
    id++;
    while(id < MAXN)
    {
        f[id] += val;
        id += id&-id;
    }
}
int query(int p, int q)
{
    q++;
    int sumP = 0, sumQ = 0;
    while(p > 0)
    {
        sumP += f[p];
        p -= p&-p;
    }
    while(q > 0)
    {
        sumQ += f[q];
        q -= q&-q;
    }
    return (sumQ - sumP);
}
void dfsProf(int node, int anc, int dist, int type)
{
    if(type == 1)
        ans += query(k1-dist,k2-dist);
    if(type ==2)
        update(dist,1);
    if(type == 3)
        update(dist,-1);
    for(auto viz: grafo[node])
    {
        if(viz == anc)
            continue;
        if(removed[viz])
            continue;
        dfsProf(viz,node,dist+1,type);
    }
}
void Decompose(int node)
{
    dfs(node,node);
    update(0,1);
    int Centroid = FindCentroid(node,node,sub[node]);
    for(auto viz: grafo[Centroid])
    {
        if(!removed[viz])
        {
            dfsProf(viz,Centroid,1,1);
            dfsProf(viz,Centroid,1,2);
        }
    }
    dfsProf(Centroid,Centroid,0,3);
    removed[Centroid] = true;
    for(auto viz: grafo[Centroid])
    {
        if(!removed[viz])
            Decompose(viz);
    }
}
main()
{
    scanf("%lld %lld %lld",&n,&k1,&k2);
    for(int i = 0; i < (n-1); i++)
    {
        int a,b;
        scanf("%lld %lld",&a,&b);
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }
    Decompose(1);
    printf("%lld",ans);
}
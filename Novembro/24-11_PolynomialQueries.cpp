#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;
int v[MAXN];
 
struct node
{
    //lz1 := multiplicador
    //lz3 := lazy da correção
    int idSum, sum, lz1, lz2;
 
    node operator+(node outro)
    {
        node resp;
        resp.idSum = idSum + outro.idSum;
        resp.sum = sum + outro.sum;
        resp.lz1 = 0;
        resp.lz2 = 0;
        return resp;
    }
};
 
node seg[MAXN*4];
 
void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos].idSum = ini;
        seg[pos].sum = v[ini];
        seg[pos].lz1 = 0;
        seg[pos].lz2 = 0;
        return;
    }
 
    int m = (ini + fim)>>1;
    int e = pos*2, d = pos*2 + 1;
 
    build(e,ini,m);
    build(d,m+1,fim);
 
    seg[pos] = seg[e] + seg[d];
}
 
void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz1 == 0 && seg[pos].lz2 == 0) return;
 
    int num1 = seg[pos].lz1;
    int num2 = seg[pos].lz2;
 
    seg[pos].lz1 = 0;
    seg[pos].lz2 = 0;
 
    seg[pos].sum += seg[pos].idSum * num1;
    seg[pos].sum += (fim - ini + 1) * num2;
 
    if(ini == fim) return;
 
    int e = pos*2, d = pos*2 + 1;
 
    seg[e].lz1 += num1;
    seg[e].lz2 += num2;
 
    seg[d].lz1 += num1;
    seg[d].lz2 += num2;
}
 
void update(int pos, int ini, int fim, int p, int q)
{
    refresh(pos, ini, fim);
 
    if(p > fim || q < ini) return;
 
    if(p <= ini && fim <= q)
    {
        seg[pos].lz1 ++;
        seg[pos].lz2 += (1-p);
 
        return;
    }
    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;
 
    update(e,ini,m,p,q);
    update(d,m+1,fim,p,q);
 
    refresh(e,ini,m);
    refresh(d,m+1,fim);
 
    seg[pos] = seg[e] + seg[d];
}
 
int query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos, ini, fim);
 
    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos].sum;
 
    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;
 
    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}
 
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
 
    int n,m; cin >> n >> m;
 
    for(int i = 1; i <= n; i++) cin >> v[i];
 
    build(1,1,n);
 
    cerr << query(1,1,n,42,51) << "||\n";
 
    for(int i = 0; i < m; i++)
    {
        int type; cin >> type;
        int p,q; cin >> p >> q;
 
        if(type == 1) update(1,1,n,p,q);
        else cout << query(1,1,n,p,q) << "\n";
    }
}
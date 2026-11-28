#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5+10;

int seg[MAXN*4];
int v[MAXN];
void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = v[ini];
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    build(e, ini, m);
    build(d,m + 1, fim);

    seg[pos] = seg[e] + seg[d];

}

void update(int pos, int ini, int fim, int p, int q)
{
    if(q < ini || fim < p) return;
    if(ini == fim)
    {
        seg[pos] = (int) sqrt(seg[pos]);
        return;
    }

    if(seg[pos] == fim - ini + 1) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    update(e, ini, m, p, q);
    update(d, m + 1, fim, p, q);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || ini > q) return 0;
    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos * 2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

void solve(int n, int kase)
{

    for(int i = 1; i <= n; i++) cin >> v[i];
    build(1,1,n);
    int m; cin >> m;
    cout << "Case #" << kase << ":\n";
    for(int i = 0; i < m; i++)
    {
        int type, x, y; cin >> type >> x >> y;
        if(y < x) swap(x,y);
        if(!type) update(1,1,n,x,y);
        else cout << query(1,1,n,x,y) << "\n";
    }
    cout << "\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n, cont = 1;
    while(cin >> n) {solve(n,cont); cont++;}
}

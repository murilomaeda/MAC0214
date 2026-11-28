#include<bits/stdc++.h>
#define int long long
using namespace std;
struct node
{
    int sum, lzsum;
};

const int MAXN = 1e5+10;
node seg[MAXN*4];

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lzsum == 0) return;
    int aux = seg[pos].lzsum;
    seg[pos].lzsum = 0;

    seg[pos].sum += (fim - ini + 1)*aux;

    if(ini == fim) return;
    seg[pos*2].lzsum += aux;
    seg[(pos*2) + 1].lzsum += aux;
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
    if(p > fim || q < ini) return;
    if(p <= ini && fim <= q)
    {
        seg[pos].lzsum += val;
        return;
    }
    int m = (ini+fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    update(e,ini,m,p,q,val);
    update(d,m+1,fim,p,q,val);

    refresh(e,ini,m);
    refresh(d,m+1,fim);

    seg[pos].sum = seg[e].sum + seg[d].sum;
}

int query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos, ini, fim);

    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos].sum;

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;
    return query(e,ini, m, p, q) + query(d,m+1,fim,p,q);
}

void solve()
{
    int n,q; cin >> n >> q;
    for(int i = 0; i <= 4*n; i++)
        seg[i].sum = seg[i].lzsum = 0;
    for(int i = 0; i < q; i++)
    {
        int type; cin >> type;
        if(type)
        {
            int p, q; cin >> p >> q;
            cout << query(1,1,n,p,q) << "\n";
        }
        else
        {
            int p, q, val; cin >> p >> q >> val;
            //cerr << val << "|\n";
            update(1,1,n,p,q,val);
        }
        // cerr << query(1,1,n,8,8) << "\n";
    }
}
main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t;
    cin >> t;
    while(t--)
        solve();
}

#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5+10;
struct node
{
    int r0,r1,r2,lz;
    node(int a = 0, int b = 0, int c = 0, int d = 0): r0(a), r1(b), r2(c), lz(d) {}

    node operator+(node outro)
    {
        return node(r0 + outro.r0, r1 + outro.r1, r2 + outro.r2, 0);
    }

    void operator++()
    {
        *this = node(r2,r0,r1,lz - 1);
    }

    void burger()
    {
        cerr << r0 << " " << r1 << " " << r2 << " " << lz << " P\n";
    }
} seg[MAXN*4];


void refresh(int pos, int ini, int fim)
{
    seg[pos].lz %= 3;
    // cerr << pos << " " << ini << " " << fim << " "; seg[pos].burger();
    int e = pos*2, d = (pos*2) + 1;
    if(ini != fim) {seg[e].lz += seg[pos].lz; seg[d].lz += seg[pos].lz;}
    while(seg[pos].lz) {++seg[pos];}
    // cerr << "Final: "; seg[pos].burger();
}

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = node(1,0,0,0);
        return;
    }
    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;
    build(e,ini,m);
    build(d,m+1,fim);
    seg[pos] = seg[d] + seg[e];
}
void update(int pos, int ini, int fim, int p, int q)
{
    refresh(pos, ini, fim);
    if(p > fim || q < ini) return;
    if(p <= ini && fim <= q)
    {
        seg[pos].lz++;
        refresh(pos, ini, fim);
        return;
    }
    int m = (ini + fim)>>1;
    int e = pos*2, d = (pos*2) + 1;
    update(e,ini,m,p,q);
    update(d,m+1,fim,p,q);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos].r0;
    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,q; cin >> n >> q;
    build(1,1,n);
    while(q--)
    {
        int type, a, b; cin >> type >> a >> b;
        a++; b++;
        if(!type) {update(1,1,n,a,b); }
        else cout << query(1,1,n,a,b) << "\n";
    }
}
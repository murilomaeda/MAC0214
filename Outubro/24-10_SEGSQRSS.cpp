#include<bits/stdc++.h>
#define int long long
using namespace std;
struct node
{
    int sum,sum2,lz,lz2;

    node() {sum = 0; sum2 = 0; lz = 1001; lz2 = 1001;}

    node operator+(node outro)
    {
        node resp;
        resp.lz = 1001;
        resp.lz2 = 1001;
        resp.sum = sum + outro.sum;
        resp.sum2 = sum2 + outro.sum2;
        return resp;
    }
};

const int MAXN = 1e5 + 10;
node seg[4*MAXN];
int v[MAXN];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos].lz = 1001;
        seg[pos].lz2 = 1001;
        seg[pos].sum = v[ini];
        seg[pos].sum2 = v[ini]*v[ini];
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];
}

void setRefresh(int pos, int ini, int fim)
{
    int num = seg[pos].lz2; seg[pos].lz2 = 1001;

    seg[pos].sum = (fim - ini + 1)*num;
    seg[pos].sum2 = (fim - ini + 1)*(num*num);

    if(ini == fim) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    seg[e].lz = 1001;
    seg[d].lz = 1001;
    seg[e].lz2 = num;
    seg[d].lz2 = num;
}

void sumRefresh(int pos, int ini, int fim)
{
    int num = seg[pos].lz; seg[pos].lz = 1001;

    seg[pos].sum2 = seg[pos].sum2 + (fim - ini + 1)*(num*num) + (num)*(2*seg[pos].sum);
    seg[pos].sum += (fim - ini + 1)*num;

    if(ini == fim) return;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    if(seg[e].lz == 1001) seg[e].lz = 0;
    if(seg[d].lz == 1001) seg[d].lz = 0;
    seg[e].lz += num;
    seg[d].lz += num;

}

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz == 1001 && seg[pos].lz2 == 1001) return;

    if(seg[pos].lz == 1001 && seg[pos].lz2 != 1001) setRefresh(pos,ini,fim);

    if(seg[pos].lz != 1001 && seg[pos].lz2 == 1001) sumRefresh(pos,ini,fim);

    if(seg[pos].lz != 1001 && seg[pos].lz2 != 1001) {setRefresh(pos,ini,fim); sumRefresh(pos,ini,fim);}
}

void update(int pos, int ini, int fim, int p, int q, int val, int tp)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return;
    if(p <= ini && fim <= q)
    {
        if(tp == 1)
        {
            if(seg[pos].lz == 1001) seg[pos].lz = 0;
            seg[pos].lz += val;
            refresh(pos,ini,fim);
        }
        else
        {
            seg[pos].lz2 = val;
            seg[pos].lz = 1001;
            refresh(pos,ini,fim);
        }
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;
    update(e,ini,m,p,q,val,tp);
    update(d,m+1,fim,p,q,val,tp);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos].sum2;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

void solve(int cs)
{
    int n,q; cin >> n; cin >> q;
    for(int i = 1; i <= n; i++) cin >> v[i];
    build(1,1,n);
    cout << "Case " << cs << ":\n";
    for(int i = 0; i < q; i++)
    {
        int tp,p,q; cin >> tp >> p >> q;

        if(tp == 2) cout << query(1,1,n,p,q) << "\n";
        else if(tp == 1)
        {
            int x; cin >> x;
            update(1,1,n,p,q,x,1);
        }
        else
        {
            int x; cin >> x;
            update(1,1,n,p,q,x,2);
        }
    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    for(int i = 1; i <= t; i++) solve(i);
}
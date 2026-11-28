#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long
using namespace std;

int MAXN = 1e9 + 10;

struct sparse_seg
{
    vector<int> seg,e,d;

    int create()
    {
        seg.push_back(0);
        e.push_back(0);
        d.push_back(0);

        return seg.size() - 1;
    }

    void setup()
    {
        create();
        create();
    }

    int getE(int pos)
    {
        if(e[pos] == 0) {int aux = create(); e[pos] = aux;}
        return e[pos];
    }

    int getD(int pos)
    {
        if(d[pos] == 0) {int aux = create(); d[pos] = aux;}
        return d[pos];
    }

    void update(int pos, int ini, int fim, int id, int val)
    {
        if(id > fim || id < ini) return;

        if(ini == fim)
        {
            seg[pos] = val;
            return;
        }
        int m = (ini + fim) >> 1;
        int e = getE(pos), d = getD(pos);

        update(e,ini,m,id,val);
        update(d,m+1,fim,id,val);

        seg[pos] = seg[e] + seg[d];
    }

    int query(int pos, int ini, int fim, int p, int q)
    {
        if(p > fim || q < ini) return 0;

        if(p <= ini && fim <= q) return seg[pos];

        int m = (ini + fim) >> 1;
        int e = getE(pos), d = getD(pos);

        return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
    }

    int bb(int pos, int ini, int fim, int s)
    {
        if(seg[pos] < s) return INF;
        if(ini == fim) return ini;

        int m = (ini + fim) >> 1;
        int e = getE(pos), d = getD(pos);

        int tmp = bb(e,ini,m,s);
        if(tmp != INF) return tmp;
        // cerr << ini << " " << fim << " " << seg[pos] << " " << s << "||\n";
        return bb(d,m+1,fim,s - seg[e]);
    }
};
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    sparse_seg seg; seg.setup();

    for(int i = 1; i <= N; i++)
    {
        char type; cin >> type;
        int num; cin >> num;
        if(type == 'I') seg.update(1,-MAXN,MAXN,num,1);
        if(type == 'D') seg.update(1,-MAXN,MAXN,num,0);
        if(type == 'K')
        {
            int resp = seg.bb(1,-MAXN,MAXN,num);
            if(resp == INF) cout << "invalid\n";
            else cout << resp << "\n";
        }
        if(type == 'C') cout << seg.query(1,-MAXN,MAXN,-MAXN,num - 1) << "\n";
    }
}

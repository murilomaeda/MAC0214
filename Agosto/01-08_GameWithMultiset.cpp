#include<bits/stdc++.h>
#define int long long
using namespace std;

int marc[100];

void add(int x)
{
    if(x > 40) return;
    if(marc[x] == 0 || marc[x] == 1)
    {
        marc[x]++;
        return;
    }

    if(marc[x] == 2LL)
    {
        marc[x] = 1LL;
        add(x + 1);
    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int q; cin >> q;
    int cnt = 0;
    while(q--)
    {
        int type,x; cin >> type >> x;
        int aux = x;
        if(type == 1)
            add(x);
        else
        {
            cnt++;
            for(int i = 40; i >= 0; i--)
            {
                if(marc[i] == 0) continue;
                if(marc[i] == 1)
                {
                    if(x >= (1LL<<i)) x -= (1LL << i);
                }
                if(marc[i] == 2)
                {
                    if(x >= (1LL<<(i + 1))) x -= (1LL<<(i + 1));
                    else if(x >= (1LL<<i)) x -= (1LL<<i);
                }
            }
            if(x == 0LL)
                cout << "YES\n";
            else
                cout << "NO\n";
        }
    }

}

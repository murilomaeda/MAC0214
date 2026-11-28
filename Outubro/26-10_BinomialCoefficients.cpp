#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 10;

int tot = 1;
int fat[MAXN], finv[MAXN];

int exp(int x, int b)
{
    if(b == 0) return 1;

    if(b%2 == 0) {int aux = exp(x,b/2LL); return (aux*aux)%MOD;}
    return (x*exp(x,b-1LL))%MOD;
}

int inv(int x)
{
    return exp(x,MOD - 2);
}

int mult(int a, int b)
{
    return (a*b)%MOD;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    fat[0] = 1;
    int aux = 1;
    int pref = 1;
    finv[0] = 1;
    for(int i = 1; i < MAXN; i++)
    {
        finv[i] = aux;
        fat[i] = (fat[i - 1]*i)%MOD;
        
        aux *= fat[i];
        aux %= MOD;

        pref = mult(pref,fat[i]);
    }

    tot = inv(pref);

    aux = 1;
    for(int i = MAXN - 1; i >= 0; i--)
    {
        finv[i] *= (aux*tot)%MOD;
        finv[i] %= MOD;

        aux *= fat[i];
        aux %=MOD;
    }
    
    for(int i = 1; i <= N; i++)
    {
        int a,b; cin >> a >> b;
        cout << mult(fat[a],mult(finv[b],finv[a - b])) << "\n";
    }
}
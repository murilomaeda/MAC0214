#include<bits/stdc++.h>
using namespace std;

void solve()
{
    pair<int,int> num = {0,1};
    int N,M,K; cin >> N >> M >> K;

    if(abs(N - M) > K or max(N,M) < K) 
    {
        cout << "-1\n";
        return;
    }

    if(N < M) {swap(num.first,num.second); swap(N,M);}

    for(int i = 0; i < K; i++)
    {
        cout << num.first;
    }
    N -= K;


    for(int i = 0; N > 0 or M > 0; i++)
    {
        if(i%2 == 0 and M > 0) {cout << num.second; M--;}
        else if(i%2 == 1 and N > 0) {cout << num.first; N--;}
    }

    cout << "\n";
    return;
}

int main()
{
    int T; cin >> T;

    while(T--)
        solve();
}
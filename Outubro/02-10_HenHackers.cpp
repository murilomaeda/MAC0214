#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;

char q(string s){
    cout << s << endl;
    char ans;
    cin >> ans;
    return ans;
}

bool ord(char a, char b){
    string s;
    s += a;
    s += b;

    char resp = q(s);

    if(resp == 'Y') return 1;
    return 0;
}

int32_t main(){

    string pode;

    // a
    for(int i=0; i<26; i++){
        char c = 'a'+i;

        char x = q(string(1, c));

        if(x == 'Y'){
            pode += c;
        }
        if(x == 'C'){
            return 0;
        }
    }
    //A
    for(int i=0; i<26; i++){
        char c = 'A'+i;

        char x = q(string(1, c));


        if(x == 'Y'){
            pode += c;
        }
        if(x == 'C'){
            return 0;
        }
    }
    //0
    for(int i=0; i<10; i++){
        char c = '0'+i;

        char x = q(string(1, c));

        if(x == 'Y'){
            pode += c;
        }
        if(x == 'C'){
            return 0;
        }
    }
    
    sort(pode.begin(), pode.end(), ord);
    
    q(pode);

    return 0;
}
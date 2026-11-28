#include<bits/stdc++.h>
using namespace std;


const int INF = 1e9 + 10;
const int MAXN = 1e5 + 10;

int v[MAXN];

//{mínimo, qtd_mínimo}
pair<int,int> seg[MAXN*4];

pair<int,int> merge(pair<int,int> a, pair<int,int> b)
{
	pair<int,int> resp;

	if(a.first == b.first)
	{
		resp.first = a.first;
		resp.second = a.second + b.second;
	}
	else
	{
		resp = min(a,b);
	}
	return resp;
}

//Constrói a seg pra sub-árvore de pos (incluindo pos)
void build(int pos, int ini, int fim)
{
	if(ini == fim)
	{
		seg[pos] = {v[ini],1};
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	build(e,ini,m);
	build(d,m+1,fim);

	seg[pos] = merge(seg[e],seg[d]);
}

//Atualiza v[id] para que v[id] = val;
void update(int pos, int ini, int fim, int id, int val)
{
	if(id < ini or id > fim) return;

	if(ini == fim)
	{
		seg[pos].first = val;
		return;
	}

	int m = (ini + fim)/2;
	int e = pos*2, d = pos*2 + 1;

	update(e,ini,m,id,val);
	update(d,m+1,fim,id,val);

	seg[pos] = merge(seg[e],seg[d]);
}

//retorna o mínimo no intervalo [p,q] intersecção [ini,fim]
// p----q ini----fim
// ini----fim p----q
pair<int,int> query(int pos, int ini, int fim, int p, int q)
{
	if(p > fim or q < ini) return {INF,INF};

	if(p <= ini && fim <= q) return seg[pos];

	int m = (ini + fim)/2; 
	int e = pos*2, d = pos*2 + 1;

	return merge(query(e,ini,m,p,q), query(d,m+1,fim,p,q));
}


int main()
{
	cin.tie(0)->sync_with_stdio(0);
}
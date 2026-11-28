#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXN = 4e5 + 10;
const int INF = 1e18 + 10;

vector<int> friends;
unordered_map<int,int> revF;

vector<int> times;
unordered_map<int,int> revT;

pair<int,int> conv[MAXN];
pair<char,pair<int,int>> resp[MAXN];

int inGrau[MAXN];
int eventos[MAXN];
pair<int,int> tempo[MAXN];
vector<int> grafo[MAXN];
int pessoas[MAXN];

int32_t main()
{
	cin.tie(0)->sync_with_stdio(0);

	int F,N; cin >> F >> N;

	for(int i = 1; i <= N; i++)
	{
		cin >> conv[i].first >> conv[i].second;
		friends.push_back(conv[i].first);
	}

	for(int i = 1; i <= N; i++)
	{
		cin >> resp[i].first;
		if(resp[i].first == 'A')
		{
			cin >> resp[i].second.first >> resp[i].second.second;
			resp[i].second.second += resp[i].second.first;
			times.push_back(resp[i].second.first);
			times.push_back(resp[i].second.second);
		}
		else if(resp[i].first == 'T')
		{
			cin >> resp[i].second.first;
			friends.push_back(resp[i].second.first);
		}
	}

	sort(friends.begin(),friends.end());
	friends.erase(unique(friends.begin(),friends.end()),friends.end());

	sort(times.begin(),times.end());
	times.erase(unique(times.begin(),times.end()),times.end());

	for(int i = 0; i < friends.size(); i++)
	{
		if(revF[friends[i]] == 0)
		{
			revF[friends[i]] = i + 1;
		}
	}

	for(int i = 0; i < times.size(); i++)
	{
		if(revT[times[i]] == 0)
		{
			revT[times[i]] = i + 1;
		}
	}

	for(int i = 1; i <= N; i++)
	{
		conv[i].first = revF[conv[i].first];
		pessoas[conv[i].first] = conv[i].second;

		if(resp[i].first == 'A')
		{
			resp[i].second.first = revT[resp[i].second.first];
			resp[i].second.second = revT[resp[i].second.second];

			tempo[conv[i].first] = resp[i].second;
		}
		else if(resp[i].first == 'T')
		{
			resp[i].second.first = revF[resp[i].second.first];
			grafo[resp[i].second.first].push_back(conv[i].first);
			inGrau[conv[i].first]++;
		}
		else if(resp[i].first == 'D')
		{
			inGrau[conv[i].first] = 1;
		}
	}

	queue<int> q;

	for(int i = 1; i <= friends.size(); i++)
	{
		if(inGrau[i] == 0 and pessoas[i] != 0)
			q.push(i);
	}

	while(!q.empty())
	{
		int cur = q.front(); q.pop();

		eventos[tempo[cur].first] += pessoas[cur];
		eventos[tempo[cur].second] -= pessoas[cur];

		for(int viz : grafo[cur])
		{
			inGrau[viz]--;
			if(inGrau[viz] == 0)
			{
				tempo[viz] = tempo[cur];
				q.push(viz);
			}
		}
	}

	int ans = 0;
	int cur = 0;
	for(int i = 1; i < MAXN; i++)
	{
		cur += eventos[i];
		ans = max(ans,cur);
	}

	cout << ans << "\n";
}
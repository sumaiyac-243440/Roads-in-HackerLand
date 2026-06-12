
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);

        for (int i = 1; i <= n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }
};

vector<vector<pair<int,int>>> adj;
vector<long long> subtree;
vector<long long> cnt;
int n;

void dfs(int u, int p) {

    subtree[u] = 1;

    for (auto &edge : adj[u]) {

        int v = edge.first;
        int w = edge.second;

        if (v == p)
            continue;

        dfs(v, u);

        long long s = subtree[v];

        cnt[w] += s * (n - s);

        subtree[u] += s;
    }
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> n >> m;

    vector<vector<int>> roads(m);

    int maxWeight = 0;

    for (int i = 0; i < m; i++) {

        int u, v, c;
        cin >> u >> v >> c;

        roads[i] = {u, v, c};

        maxWeight = max(maxWeight, c);
    }

    sort(roads.begin(), roads.end(),
         [](const vector<int>& a,
            const vector<int>& b) {
             return a[2] < b[2];
         });

    DSU dsu(n);

    adj.assign(n + 1, vector<pair<int,int>>());

    for (auto &e : roads) {

        int u = e[0];
        int v = e[1];
        int c = e[2];

        if (dsu.unite(u, v)) {

            adj[u].push_back({v, c});
            adj[v].push_back({u, c});
        }
    }

    cnt.assign(maxWeight + 200005, 0);
    subtree.assign(n + 1, 0);

    dfs(1, 0);

    for (int i = 0; i + 1 < (int)cnt.size(); i++) {

        cnt[i + 1] += cnt[i] / 2;
        cnt[i] %= 2;
    }

    int pos = (int)cnt.size() - 1;

    while (pos > 0 && cnt[pos] == 0)
        pos--;

    string answer;

    for (int i = pos; i >= 0; i--)
        answer.push_back(char('0' + cnt[i]));

    cout << answer << '\n';

    return 0;
}

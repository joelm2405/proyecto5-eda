#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdio>
using namespace std;

const int MAXN = 100000 + 5;

int N, M;
vector<int> tree[MAXN];

int tipo[MAXN];
int parentNode[MAXN];
int depthNode[MAXN];
int subtreeSize[MAXN];
int heavyChild[MAXN];
int head[MAXN];
int pos[MAXN];

int currentPos = 0;

// posiciones HLD de cada tipo
vector<int> posicionesPorTipo[MAXN];


// primer dfs: tamanos de subarbol y heavy child
void dfs1(int u, int parent) {
    parentNode[u] = parent;
    subtreeSize[u] = 1;
    heavyChild[u] = -1;

    int maxSubtree = 0;

    for (int v : tree[u]) {
        if (v == parent) {
            continue;
        }

        depthNode[v] = depthNode[u] + 1;
        dfs1(v, u);

        subtreeSize[u] += subtreeSize[v];

        if (subtreeSize[v] > maxSubtree) {
            maxSubtree = subtreeSize[v];
            heavyChild[u] = v;
        }
    }
}


// segundo dfs: arma las cadenas y asigna posiciones
void dfs2(int u, int chainHead) {
    head[u] = chainHead;
    pos[u] = currentPos++;

    posicionesPorTipo[tipo[u]].push_back(pos[u]);

    if (heavyChild[u] != -1) {
        dfs2(heavyChild[u], chainHead);
    }

    for (int v : tree[u]) {
        if (v == parentNode[u]) {
            continue;
        }
        if (v == heavyChild[u]) {
            continue;
        }

        dfs2(v, v);
    }
}


// busca el tipo c dentro de un intervalo de posiciones
bool existeTipoEnIntervalo(int c, int L, int R) {
    if (L > R) {
        swap(L, R);
    }

    vector<int>& vec = posicionesPorTipo[c];

    auto it = lower_bound(vec.begin(), vec.end(), L);

    return it != vec.end() && *it <= R;
}


// consulta sobre el camino u-v
bool query(int u, int v, int c) {
    while (head[u] != head[v]) {
        if (depthNode[head[u]] < depthNode[head[v]]) {
            swap(u, v);
        }

        int L = pos[head[u]];
        int R = pos[u];

        if (existeTipoEnIntervalo(c, L, R)) {
            return true;
        }

        u = parentNode[head[u]];
    }

    if (depthNode[u] > depthNode[v]) {
        swap(u, v);
    }

    int L = pos[u];
    int R = pos[v];

    return existeTipoEnIntervalo(c, L, R);
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("milkvisits.in", "r", stdin);
    freopen("milkvisits.out", "w", stdout);

    cin >> N >> M;

    for (int i = 1; i <= N; i++) {
        cin >> tipo[i];
    }

    for (int i = 0; i < N - 1; i++) {
        int x, y;
        cin >> x >> y;

        tree[x].push_back(y);
        tree[y].push_back(x);
    }

    // HLD
    depthNode[1] = 0;
    dfs1(1, 0);
    dfs2(1, 1);

    string ans;
    ans.reserve(M);

    for (int i = 0; i < M; i++) {
        int A, B, C;
        cin >> A >> B >> C;

        if (query(A, B, C)) {
            ans.push_back('1');
        } else {
            ans.push_back('0');
        }
    }

    cout << ans << '\n';

    return 0;
}

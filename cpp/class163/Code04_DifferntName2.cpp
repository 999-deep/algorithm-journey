// 不同名字数量，C++版
// 一共有n个节点，编号1~n，给定每个节点的名字和父亲节点编号
// 名字是string类型，如果父亲节点编号为0，说明当前节点是某棵树的头节点
// 注意，n个节点组成的是森林结构，可能有若干棵树
// 一共有m条查询，每条查询 x k，含义如下
// 以x为头的子树上，到x距离为k的所有节点中，打印不同名字的数量
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF246E
// 测试链接 : https://codeforces.com/problemset/problem/246/E
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
//
// 移植说明：
// 1）本文件是原 Java 里整段注释掉的 C++ 版本，原样放开，只补了一个 init() 供 tests.cpp 复用
// 2）保留 <bits/stdc++.h> + using namespace std，因为它是作者原文
// 3）注意 depSet 要在 dfs2 之前 resize(n + 1)；sizeOfDeep 里 deep > n 直接返回 0

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;
int n, m;

unordered_map<string, int> nameId;
bool root[MAXN];
int id[MAXN];

int headg[MAXN];
int nextg[MAXN];
int tog[MAXN];
int cntg;

int headq[MAXN];
int nextq[MAXN];
int ansiq[MAXN];
int kq[MAXN];
int cntq;

int fa[MAXN];
int siz[MAXN];
int dep[MAXN];
int son[MAXN];

vector<unordered_set<int>> depSet;
int ans[MAXN];

int getNameId(const string &name) {
    if (nameId.find(name) != nameId.end()) {
        return nameId[name];
    }
    int newId = (int) nameId.size() + 1;
    nameId[name] = newId;
    return newId;
}

void addId(int deep, int x) {
    depSet[deep].insert(x);
}

void removeId(int deep, int x) {
    depSet[deep].erase(x);
}

int sizeOfDeep(int deep) {
    if (deep > n) {
        return 0;
    }
    return (int) depSet[deep].size();
}

void addEdge(int u, int v) {
    nextg[++cntg] = headg[u];
    tog[cntg] = v;
    headg[u] = cntg;
}

void addQuestion(int u, int ansi, int k) {
    nextq[++cntq] = headq[u];
    ansiq[cntq] = ansi;
    kq[cntq] = k;
    headq[u] = cntq;
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    dep[u] = dep[f] + 1;
    for (int e = headg[u]; e > 0; e = nextg[e]) {
        dfs1(tog[e], u);
    }
    for (int e = headg[u], v; e > 0; e = nextg[e]) {
        v = tog[e];
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u) {
    addId(dep[u], id[u]);
    for (int e = headg[u]; e > 0; e = nextg[e]) {
        effect(tog[e]);
    }
}

void cancel(int u) {
    removeId(dep[u], id[u]);
    for (int e = headg[u]; e > 0; e = nextg[e]) {
        cancel(tog[e]);
    }
}

void dfs2(int u, int keep) {
    for (int e = headg[u], v; e > 0; e = nextg[e]) {
        v = tog[e];
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u] != 0) {
        dfs2(son[u], 1);
    }
    addId(dep[u], id[u]);
    for (int e = headg[u], v; e > 0; e = nextg[e]) {
        v = tog[e];
        if (v != son[u]) {
            effect(v);
        }
    }
    for (int i = headq[u]; i > 0; i = nextq[i]) {
        ans[ansiq[i]] = sizeOfDeep(dep[u] + kq[i]);
    }
    if (keep == 0) {
        cancel(u);
    }
}

// 多组复用：把上一组留下的状态清干净
void init() {
    nameId.clear();
    depSet.clear();
    cntg = 0;
    cntq = 0;
    memset(root, 0, sizeof(root));
    memset(id, 0, sizeof(id));
    memset(headg, 0, sizeof(headg));
    memset(nextg, 0, sizeof(nextg));
    memset(tog, 0, sizeof(tog));
    memset(headq, 0, sizeof(headq));
    memset(nextq, 0, sizeof(nextq));
    memset(ansiq, 0, sizeof(ansiq));
    memset(kq, 0, sizeof(kq));
    memset(fa, 0, sizeof(fa));
    memset(siz, 0, sizeof(siz));
    memset(dep, 0, sizeof(dep));
    memset(son, 0, sizeof(son));
    memset(ans, 0, sizeof(ans));
}

#ifndef NO_MAIN

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    init();
    string name;
    int father;
    for (int i = 1; i <= n; i++) {
        cin >> name >> father;
        id[i] = getNameId(name);
        if (father == 0) {
            root[i] = true;
        } else {
            addEdge(father, i);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (root[i]) {
            dfs1(i, 0);
        }
    }
    depSet.resize(n + 1);
    cin >> m;
    for (int i = 1, node, k; i <= m; i++) {
        cin >> node >> k;
        addQuestion(node, i, k);
    }
    for (int i = 1; i <= n; i++) {
        if (root[i]) {
            dfs2(i, 0);
        }
    }
    for (int i = 1; i <= m; i++) {
        cout << ans[i] << "\n";
    }
    return 0;
}

#endif
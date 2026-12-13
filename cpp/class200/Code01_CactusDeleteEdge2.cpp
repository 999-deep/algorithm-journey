// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code01_CactusDeleteEdge2
// 题目：仙人掌删边方案数 · 洛谷 P4129
// 与 Code01_CactusDeleteEdge1 同题同算法，区别是这一份用「递归版 tarjan」
// 和「全局数组」的写法（原 java 的注释里给出的 C++ 参考实现就是它）。
// 答案 = 每个环上「删几条边」的方案数 (边数 + 1) 的乘积；不是仙人掌输出 0。
// 题目链接：https://www.luogu.com.cn/problem/P4129
// 原文件  ：src/class200/Code01_CactusDeleteEdge2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CactusDeleteEdge2.cpp -o Code01_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           递归深度是 O(n)，n = 2*10^4 时在默认栈上勉强够用；
//           要更稳就用 Code01_CactusDeleteEdge1 的迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20001;
const int MAXM = 1000001;
int n, m;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;
int sta[MAXN];
int top;

int edgeCnt[MAXN];
int cntc;

int cycleCnt[MAXN];

// 高精度：十进制字符串
string ans;

void multiply(int x) {
    int carry = 0;
    for (int i = ans.size() - 1; i >= 0; i--) {
        int cur = (ans[i] - '0') * x + carry;
        ans[i] = cur % 10 + '0';
        carry = cur / 10;
    }
    string pre = "";
    while (carry > 0) {
        pre += carry % 10 + '0';
        carry /= 10;
    }
    reverse(pre.begin(), pre.end());
    ans = pre + ans;
}

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

// 仙人掌的 tarjan 骨架：
//   low[v] < dfn[u]  -> 环还没闭合，继续往上压
//   low[v] > dfn[u]  -> 割边（树边不在任何环里），弹掉栈顶
//   low[v] == dfn[u] -> v 这个子树绕回 u，u 是环顶，出栈统计整个环
void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            if (low[v] < dfn[u]) {
                low[u] = min(low[u], low[v]);
                cycleCnt[u]++;
            } else if (low[v] > dfn[u]) {
                top--;
            } else {
                cntc++;
                edgeCnt[cntc] = 1;
                int pop;
                do {
                    pop = sta[top--];
                    edgeCnt[cntc]++;
                } while (pop != v);
            }
        } else if (dfn[v] < dfn[u]) {
            low[u] = min(low[u], dfn[v]);
            cycleCnt[u]++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    cntg = 1;
    for (int i = 1, k, x, y; i <= m; i++) {
        cin >> k >> x;
        for (int j = 2; j <= k; j++) {
            cin >> y;
            addEdge(x, y);
            addEdge(y, x);
            x = y;
        }
    }
    tarjan(1, 0);
    bool check = true;
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0 || cycleCnt[i] >= 2) {
            check = false;
            break;
        }
    }
    if (check) {
        ans = "1";
        for (int i = 1; i <= cntc; i++) {
            multiply(edgeCnt[i] + 1);
        }
        cout << ans << "\n";
    } else {
        cout << 0 << "\n";
    }
    return 0;
}
// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code03_TopoSortStaticLuogu
// 题目：字典序最小的拓扑排序（洛谷 U107394）
//   给 n 个点（1..n）、m 条有向边，返回所有正确拓扑序中字典序最小的那一个（保证有拓扑序）。
// 题目链接：https://www.luogu.com.cn/problem/U107394
// 原文件  ：src/class059/Code03_TopoSortStaticLuogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TopoSortStaticLuogu.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 字典序最小的拓扑排序
// 要求返回所有正确的拓扑排序中 字典序最小 的结果
// 建图请使用链式前向星方式，因为比赛平台用其他建图方式会卡空间
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下所有代码，把主类名改成Main，可以直接通过

// 保留原 Java 类名
struct Code03_TopoSortStaticLuogu {

    static const int MAXN = 100001;

    static const int MAXM = 100001;

    // 建图相关，链式前向星
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static int cnt;

    // 拓扑排序，不用队列，用小根堆，为了得到字典序最小的拓扑排序
    inline static int heap[MAXN];

    inline static int heapSize;

    // 拓扑排序，入度表
    inline static int indegree[MAXN];

    // 收集拓扑排序的结果
    inline static int ans[MAXN];

    inline static int n, m;

    // 清理之前的脏数据
    static void build(int n) {
        cnt = 1;
        heapSize = 0;
        for (int i = 0; i <= n; i++) {
            head[i] = 0;
            indegree[i] = 0;
        }
    }

    // 用链式前向星建图
    static void addEdge(int f, int t) {
        next[cnt] = head[f];
        to[cnt] = t;
        head[f] = cnt++;
    }

    // 小根堆里加入数字
    static void push(int num) {
        int i = heapSize++;
        heap[i] = num;
        // heapInsert的过程
        // 注意 i == 0 时 (i - 1) / 2 在 C++ 里也是 0（向零截断），比较的是自己，循环自然停
        while (heap[i] < heap[(i - 1) / 2]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    // 小根堆里弹出最小值
    static int pop() {
        // 这里的局部变量 ans 遮蔽了同名的静态数组 ans，Java 里也是这么遮蔽的
        int ans = heap[0];
        heap[0] = heap[--heapSize];
        // heapify的过程
        int i = 0;
        int l = 1;
        while (l < heapSize) {
            int best = l + 1 < heapSize && heap[l + 1] < heap[l] ? l + 1 : l;
            best = heap[best] < heap[i] ? best : i;
            if (best == i) {
                break;
            }
            swap(best, i);
            i = best;
            l = i * 2 + 1;
        }
        return ans;
    }

    // 判断小根堆是否为空
    static bool isEmpty() {
        return heapSize == 0;
    }

    // 交换堆上两个位置的数字
    // 原方法名就叫 swap：它和 std::swap 同名，但类作用域优先于命名空间，
    // 类内调用 swap(i, j) 一定解析到这里的成员版本（参数是 int，正好对上）
    static void swap(int i, int j) {
        int tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }

    static void topoSort() {
        for (int i = 1; i <= n; i++) {
            if (indegree[i] == 0) {
                push(i);
            }
        }
        int fill = 0;
        while (!isEmpty()) {
            int cur = pop();
            ans[fill++] = cur;
            // 用链式前向星的方式，遍历cur的相邻节点
            for (int ei = head[cur]; ei != 0; ei = next[ei]) {
                if (--indegree[to[ei]] == 0) {
                    push(to[ei]);
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_TopoSortStaticLuogu;
    while (cin >> C::n) {
        cin >> C::m;
        C::build(C::n);
        for (int i = 0, from, to; i < C::m; i++) {
            cin >> from >> to;
            C::addEdge(from, to);
            C::indegree[to]++;
        }
        C::topoSort();
        for (int i = 0; i < C::n - 1; i++) {
            cout << C::ans[i] << " ";
        }
        cout << C::ans[C::n - 1] << '\n';
    }
    cout.flush();
    return 0;
}
#endif
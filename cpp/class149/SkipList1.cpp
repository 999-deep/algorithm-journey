// ============================================================
// 第 149 集【扩展】有序表专题2-跳表  ·  SkipList1
// 题目：跳表的实现(java版)  ——  洛谷 P3369 普通平衡树
//   支持增加（重复算多个词频）、删除一个、查排名、查第 k 小数、
//   查前驱、查后继，单次调用 O(log n)。
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class149/SkipList1.java
// 编译    ：g++ -std=c++17 -O2 -Wall SkipList1.cpp -o SkipList1
// 说明    ：ACM 模式，提交洛谷时把结构体名改成 Main 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 跳表的实现(java版)
// 实现一种结构，支持如下操作，要求单次调用的时间复杂度O(log n)
// 1，增加x，重复加入算多个词频
// 2，删除x，如果有多个，只删掉一个
// 3，查询x的排名，x的排名为，比x小的数的个数+1
// 4，查询数据中排名为x的数
// 5，查询x的前驱，x的前驱为，小于x的数中最大的数，不存在返回整数最小值
// 6，查询x的后继，x的后继为，大于x的数中最小的数，不存在返回整数最大值
// 所有操作的次数 <= 10^5
// -10^7 <= x <= +10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3369
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// 【C++ 移植说明】
// 1. 原版 MAXN = 100001，但下标 1 被头节点占掉，n = 10^5 次操作全是插入时
//    节点编号会走到 100001，Java 里 key[100001] 已经越界（数组长 100001，
//    合法下标 0..100000）。这里把 MAXN 改成 100005 修掉这个 off-by-one。
// 2. 原版 random() 用 Math.random()，这里换成 xorshift64，速度快且结果可复现，
//    层数分布不变（每层以 1/2 概率往上长，封顶 MAXL）。
struct SkipList1 {

    // 跳表最大层的限制
    static const int MAXL = 20;

    static const int MAXN = 100005;

    // 空间使用计数
    inline static int cnt;

    // 节点的key
    inline static int key[MAXN];

    // 节点key的计数
    inline static int count[MAXN];

    // 节点拥有多少层指针
    inline static int level[MAXN];

    // 节点每一层指针指向哪个节点
    inline static int next[MAXN][MAXL + 1];

    // 节点每一层指针的长度(底层跨过多少数，左开右闭)
    inline static int len[MAXN][MAXL + 1];

    // 伪随机数发生器（替代原版 Math.random()）
    inline static uint64_t seed = 0x9E3779B97F4A7C15ULL;

    static uint64_t nextRand() {
        seed ^= seed << 7;
        seed ^= seed >> 9;
        return seed;
    }

    // 建立跳表
    static void build() {
        cnt = 1;
        key[cnt] = INT_MIN;
        level[cnt] = MAXL;
    }

    // 使用多少空间一律清空
    static void clear() {
        fill(key + 1, key + cnt + 1, 0);
        fill(count + 1, count + cnt + 1, 0);
        fill(level + 1, level + cnt + 1, 0);
        for (int i = 1; i <= cnt; i++) {
            fill(next[i], next[i] + MAXL + 1, 0);
            fill(len[i], len[i] + MAXL + 1, 0);
        }
        cnt = 0;
    }

    // 扔骰子决定节点的层数
    static int random() {
        int ans = 1;
        // 原版是 while(Math.random() < 0.5) ans++; 再 min(ans, MAXL)
        // 这里提前用 MAXL 封顶，效果完全等价
        while (ans < MAXL && (nextRand() & 1) == 0) {
            ans++;
        }
        return ans;
    }

    // 当前在i号节点的h层，返回key为num的节点，空间编号是多少
    static int find(int i, int h, int num) {
        while (next[i][h] != 0 && key[next[i][h]] < num) {
            i = next[i][h];
        }
        if (h == 1) {
            if (next[i][h] != 0 && key[next[i][h]] == num) {
                return next[i][h];
            } else {
                return 0;
            }
        }
        return find(i, h - 1, num);
    }

    // 增加num，重复加入算多个词频
    static void add(int num) {
        if (find(1, MAXL, num) != 0) {
            addCount(1, MAXL, num);
        } else {
            key[++cnt] = num;
            count[cnt] = 1;
            level[cnt] = random();
            addNode(1, MAXL, cnt);
        }
    }

    // 当前在i号节点的h层，num增加一个词频
    static void addCount(int i, int h, int num) {
        while (next[i][h] != 0 && key[next[i][h]] < num) {
            i = next[i][h];
        }
        if (h == 1) {
            count[next[i][h]]++;
        } else {
            addCount(i, h - 1, num);
        }
        len[i][h]++;
    }

    // 当前在i号节点的h层，插入空间编号为j的节点
    // 返回值：从i号节点出发，直到把空间编号为j的节点插入，底层总共有多少数字比key[j]小
    // 返回值很重要，因为上游需要这个信息来改动指针的长度信息
    static int addNode(int i, int h, int j) {
        int rightCnt = 0;
        while (next[i][h] != 0 && key[next[i][h]] < key[j]) {
            rightCnt += len[i][h];
            i = next[i][h];
        }
        if (h == 1) {
            next[j][h] = next[i][h];
            next[i][h] = j;
            len[j][h] = count[next[j][h]];
            len[i][h] = count[next[i][h]];
            return rightCnt;
        } else {
            int downCnt = addNode(i, h - 1, j);
            if (h > level[j]) {
                len[i][h]++;
            } else {
                next[j][h] = next[i][h];
                next[i][h] = j;
                len[j][h] = len[i][h] + 1 - downCnt - count[j];
                len[i][h] = downCnt + count[j];
            }
            return rightCnt + downCnt;
        }
    }

    // 删除x，如果有多个，只删掉一个
    static void remove(int num) {
        int j = find(1, MAXL, num);
        if (j != 0) {
            if (count[j] > 1) {
                removeCount(1, MAXL, num);
            } else {
                removeNode(1, MAXL, j);
            }
        }
    }

    // 当前在i号节点的h层，num减少一个词频
    static void removeCount(int i, int h, int num) {
        while (next[i][h] != 0 && key[next[i][h]] < num) {
            i = next[i][h];
        }
        if (h == 1) {
            count[next[i][h]]--;
        } else {
            removeCount(i, h - 1, num);
        }
        len[i][h]--;
    }

    // 当前在i号节点的h层，删除空间编号为j的节点
    static void removeNode(int i, int h, int j) {
        if (h < 1) {
            return;
        }
        while (next[i][h] != 0 && key[next[i][h]] < key[j]) {
            i = next[i][h];
        }
        if (h > level[j]) {
            len[i][h]--;
        } else {
            next[i][h] = next[j][h];
            len[i][h] += len[j][h] - 1;
        }
        removeNode(i, h - 1, j);
    }

    // 查询num的排名
    static int rank(int num) {
        return small(1, MAXL, num) + 1;
    }

    // 当前在i号节点的h层，查询有多少个数字比num小
    static int small(int i, int h, int num) {
        int rightCnt = 0;
        while (next[i][h] != 0 && key[next[i][h]] < num) {
            rightCnt += len[i][h];
            i = next[i][h];
        }
        if (h == 1) {
            return rightCnt;
        } else {
            return rightCnt + small(i, h - 1, num);
        }
    }

    // 查询排名第x的key是什么
    static int index(int x) {
        return index(1, MAXL, x);
    }

    // 当前在i号节点的h层，查询排名第x的key是什么
    static int index(int i, int h, int x) {
        int c = 0;
        while (next[i][h] != 0 && c + len[i][h] < x) {
            c += len[i][h];
            i = next[i][h];
        }
        if (h == 1) {
            return key[next[i][h]];
        } else {
            return index(i, h - 1, x - c);
        }
    }

    // 查询num的前驱
    static int pre(int num) {
        return pre(1, MAXL, num);
    }

    static int pre(int i, int h, int num) {
        while (next[i][h] != 0 && key[next[i][h]] < num) {
            i = next[i][h];
        }
        if (h == 1) {
            return i == 1 ? INT_MIN : key[i];
        } else {
            return pre(i, h - 1, num);
        }
    }

    // 查询num的后继
    static int post(int num) {
        return post(1, MAXL, num);
    }

    static int post(int i, int h, int num) {
        while (next[i][h] != 0 && key[next[i][h]] < num) {
            i = next[i][h];
        }
        if (h == 1) {
            if (next[i][h] == 0) {
                return INT_MAX;
            }
            if (key[next[i][h]] > num) {
                return key[next[i][h]];
            }
            i = next[i][h];
            if (next[i][h] == 0) {
                return INT_MAX;
            } else {
                return key[next[i][h]];
            }
        } else {
            return post(i, h - 1, num);
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    SkipList1::build();
    int n;
    cin >> n;
    for (int i = 1, op, x; i <= n; i++) {
        cin >> op >> x;
        if (op == 1) {
            SkipList1::add(x);
        } else if (op == 2) {
            SkipList1::remove(x);
        } else if (op == 3) {
            cout << SkipList1::rank(x) << '\n';
        } else if (op == 4) {
            cout << SkipList1::index(x) << '\n';
        } else if (op == 5) {
            cout << SkipList1::pre(x) << '\n';
        } else {
            cout << SkipList1::post(x) << '\n';
        }
    }
    SkipList1::clear();
    return 0;
}
#endif
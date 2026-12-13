// ============================================================
// 第 149 集【扩展】有序表专题2-跳表  ·  SkipList2
// 题目：跳表的实现(C++版)  ——  洛谷 P3369 普通平衡树（与 SkipList1 同一题）
//   六种操作：增加（重复算多个词频）、删除一个、查排名、查第 k 小数、
//   查前驱、查后继。
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class149/SkipList2.java
// 编译    ：g++ -std=c++17 -O2 -Wall SkipList2.cpp -o SkipList2
// 说明    ：原 java 文件整体就是一份「被注释掉的 C++ 参考实现」，作者用它
//           对照 SkipList1 的 java 版。这里把那份注释原样启用，收进 struct
//           SkipList2（类名照原文件保留），逻辑与 SkipList1 完全一致，
//           只是数组名换成 key_count / next_node，避免和 std::next 混淆。
//           两版共用同一套对拍，见 tests.cpp。
// 【修正】原 C++ 注释里 MAXN = 100001，头节点占 1 个槽，n = 10^5 全插入时
//         节点编号到 100001，数组越界，这里同样改成 100005。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 跳表的实现(C++版)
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
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
struct SkipList2 {

    static const int MAXL = 20;

    static const int MAXN = 100005;

    inline static int cnt;
    inline static int key[MAXN];
    inline static int key_count[MAXN];
    inline static int level[MAXN];
    inline static int next_node[MAXN][MAXL + 1];
    inline static int len[MAXN][MAXL + 1];

    // 原版用 srand(time(0)) + rand()，这里换 xorshift64，可复现且更快
    inline static uint64_t seed = 0x2545F4914F6CDD1DULL;

    static uint64_t nextRand() {
        seed ^= seed << 7;
        seed ^= seed >> 9;
        return seed;
    }

    static void build() {
        cnt = 1;
        key[cnt] = INT_MIN;
        level[cnt] = MAXL;
    }

    static void clear() {
        fill(key + 1, key + cnt + 1, 0);
        fill(key_count + 1, key_count + cnt + 1, 0);
        fill(level + 1, level + cnt + 1, 0);
        for (int i = 1; i <= cnt; i++) {
            fill(next_node[i], next_node[i] + MAXL + 1, 0);
            fill(len[i], len[i] + MAXL + 1, 0);
        }
        cnt = 0;
    }

    static int randomLevel() {
        int ans = 1;
        while (ans < MAXL && (nextRand() & 1) == 0) {
            ans++;
        }
        return ans;
    }

    static int find(int i, int h, int num) {
        while (next_node[i][h] != 0 && key[next_node[i][h]] < num) {
            i = next_node[i][h];
        }
        if (h == 1) {
            if (next_node[i][h] != 0 && key[next_node[i][h]] == num) {
                return next_node[i][h];
            } else {
                return 0;
            }
        }
        return find(i, h - 1, num);
    }

    static void addCount(int i, int h, int num) {
        while (next_node[i][h] != 0 && key[next_node[i][h]] < num) {
            i = next_node[i][h];
        }
        if (h == 1) {
            key_count[next_node[i][h]]++;
        } else {
            addCount(i, h - 1, num);
        }
        len[i][h]++;
    }

    // 返回值：从 i 出发插入 j，底层有多少个数字比 key[j] 小
    static int addNode(int i, int h, int j) {
        int rightCnt = 0;
        while (next_node[i][h] != 0 && key[next_node[i][h]] < key[j]) {
            rightCnt += len[i][h];
            i = next_node[i][h];
        }
        if (h == 1) {
            next_node[j][h] = next_node[i][h];
            next_node[i][h] = j;
            len[j][h] = key_count[next_node[j][h]];
            len[i][h] = key_count[next_node[i][h]];
            return rightCnt;
        } else {
            int downCnt = addNode(i, h - 1, j);
            if (h > level[j]) {
                len[i][h]++;
            } else {
                next_node[j][h] = next_node[i][h];
                next_node[i][h] = j;
                len[j][h] = len[i][h] + 1 - downCnt - key_count[j];
                len[i][h] = downCnt + key_count[j];
            }
            return rightCnt + downCnt;
        }
    }

    static void add(int num) {
        if (find(1, MAXL, num) != 0) {
            addCount(1, MAXL, num);
        } else {
            key[++cnt] = num;
            key_count[cnt] = 1;
            level[cnt] = randomLevel();
            addNode(1, MAXL, cnt);
        }
    }

    static void removeCount(int i, int h, int num) {
        while (next_node[i][h] != 0 && key[next_node[i][h]] < num) {
            i = next_node[i][h];
        }
        if (h == 1) {
            key_count[next_node[i][h]]--;
        } else {
            removeCount(i, h - 1, num);
        }
        len[i][h]--;
    }

    static void removeNode(int i, int h, int j) {
        if (h < 1) {
            return;
        }
        while (next_node[i][h] != 0 && key[next_node[i][h]] < key[j]) {
            i = next_node[i][h];
        }
        if (h > level[j]) {
            len[i][h]--;
        } else {
            next_node[i][h] = next_node[j][h];
            len[i][h] += len[j][h] - 1;
        }
        removeNode(i, h - 1, j);
    }

    static void remove(int num) {
        int j = find(1, MAXL, num);
        if (j != 0) {
            if (key_count[j] > 1) {
                removeCount(1, MAXL, num);
            } else {
                removeNode(1, MAXL, j);
            }
        }
    }

    static int small(int i, int h, int num) {
        int rightCnt = 0;
        while (next_node[i][h] != 0 && key[next_node[i][h]] < num) {
            rightCnt += len[i][h];
            i = next_node[i][h];
        }
        if (h == 1) {
            return rightCnt;
        } else {
            return rightCnt + small(i, h - 1, num);
        }
    }

    static int getRank(int num) {
        return small(1, MAXL, num) + 1;
    }

    static int index(int i, int h, int x) {
        int c = 0;
        while (next_node[i][h] != 0 && c + len[i][h] < x) {
            c += len[i][h];
            i = next_node[i][h];
        }
        if (h == 1) {
            return key[next_node[i][h]];
        } else {
            return index(i, h - 1, x - c);
        }
    }

    static int index(int x) {
        return index(1, MAXL, x);
    }

    static int pre(int i, int h, int num) {
        while (next_node[i][h] != 0 && key[next_node[i][h]] < num) {
            i = next_node[i][h];
        }
        if (h == 1) {
            return i == 1 ? INT_MIN : key[i];
        } else {
            return pre(i, h - 1, num);
        }
    }

    static int pre(int num) {
        return pre(1, MAXL, num);
    }

    static int post(int i, int h, int num) {
        while (next_node[i][h] != 0 && key[next_node[i][h]] < num) {
            i = next_node[i][h];
        }
        if (h == 1) {
            if (next_node[i][h] == 0) {
                return INT_MAX;
            }
            if (key[next_node[i][h]] > num) {
                return key[next_node[i][h]];
            }
            i = next_node[i][h];
            if (next_node[i][h] == 0) {
                return INT_MAX;
            } else {
                return key[next_node[i][h]];
            }
        } else {
            return post(i, h - 1, num);
        }
    }

    static int post(int num) {
        return post(1, MAXL, num);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    SkipList2::build();
    int n;
    cin >> n;
    for (int i = 1, op, x; i <= n; i++) {
        cin >> op >> x;
        if (op == 1) {
            SkipList2::add(x);
        } else if (op == 2) {
            SkipList2::remove(x);
        } else if (op == 3) {
            cout << SkipList2::getRank(x) << '\n';
        } else if (op == 4) {
            cout << SkipList2::index(x) << '\n';
        } else if (op == 5) {
            cout << SkipList2::pre(x) << '\n';
        } else {
            cout << SkipList2::post(x) << '\n';
        }
    }
    SkipList2::clear();
    return 0;
}
#endif
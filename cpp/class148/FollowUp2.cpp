// ============================================================
// 第 148 集【扩展】有序表专题1-AVL树  ·  FollowUp2
// 题目：AVL 实现普通有序表（洛谷 P6136）—— C++ 参考版
//   强制在线：每次 x 与 lastAns 异或，答案整体异或后输出
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class148/FollowUp2.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp2.cpp -o FollowUp2
// 说明    ：原 java 文件里这份 C++ 版实现整段是以注释形式给出的参考代码，
//           这里取消注释、包进同名 struct 使其可单独编译，逻辑一行未改。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// AVL实现普通有序表，数据加强的测试，C++版
// 这个文件课上没有讲，测试数据加强了，而且有强制在线的要求
// 基本功能要求都是不变的，可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

// 保留原 Java 类名
struct FollowUp2 {

    static const int MAXN = 2000001;

    inline static int cnt = 0;
    inline static int head = 0;
    inline static int key[MAXN];
    inline static int height[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int key_count[MAXN];
    inline static int siz[MAXN];

    static void up(int i) {
        siz[i] = siz[ls[i]] + siz[rs[i]] + key_count[i];
        height[i] = max(height[ls[i]], height[rs[i]]) + 1;
    }

    static int leftRotate(int i) {
        int r = rs[i];
        rs[i] = ls[r];
        ls[r] = i;
        up(i);
        up(r);
        return r;
    }

    static int rightRotate(int i) {
        int l = ls[i];
        ls[i] = rs[l];
        rs[l] = i;
        up(i);
        up(l);
        return l;
    }

    static int maintain(int i) {
        int lh = height[ls[i]];
        int rh = height[rs[i]];
        if (lh - rh > 1) {
            if (height[ls[ls[i]]] >= height[rs[ls[i]]]) {
                i = rightRotate(i);
            } else {
                ls[i] = leftRotate(ls[i]);
                i = rightRotate(i);
            }
        } else if (rh - lh > 1) {
            if (height[rs[rs[i]]] >= height[ls[rs[i]]]) {
                i = leftRotate(i);
            } else {
                rs[i] = rightRotate(rs[i]);
                i = leftRotate(i);
            }
        }
        return i;
    }

    static int add(int i, int num) {
        if (i == 0) {
            key[++cnt] = num;
            key_count[cnt] = siz[cnt] = height[cnt] = 1;
            return cnt;
        }
        if (key[i] == num) {
            key_count[i]++;
        } else if (key[i] > num) {
            ls[i] = add(ls[i], num);
        } else {
            rs[i] = add(rs[i], num);
        }
        up(i);
        return maintain(i);
    }

    static void add(int num) {
        head = add(head, num);
    }

    static int getRank(int i, int num) {
        if (i == 0) {
            return 0;
        }
        if (key[i] >= num) {
            return getRank(ls[i], num);
        } else {
            return siz[ls[i]] + key_count[i] + getRank(rs[i], num);
        }
    }

    static int getRank(int num) {
        return getRank(head, num) + 1;
    }

    static int removeMostLeft(int i, int mostLeft) {
        if (i == mostLeft) {
            return rs[i];
        } else {
            ls[i] = removeMostLeft(ls[i], mostLeft);
            up(i);
            return maintain(i);
        }
    }

    static int remove(int i, int num) {
        if (key[i] < num) {
            rs[i] = remove(rs[i], num);
        } else if (key[i] > num) {
            ls[i] = remove(ls[i], num);
        } else {
            if (key_count[i] > 1) {
                key_count[i]--;
            } else {
                if (ls[i] == 0 && rs[i] == 0) {
                    return 0;
                } else if (ls[i] != 0 && rs[i] == 0) {
                    i = ls[i];
                } else if (ls[i] == 0 && rs[i] != 0) {
                    i = rs[i];
                } else {
                    int mostLeft = rs[i];
                    while (ls[mostLeft] != 0) {
                        mostLeft = ls[mostLeft];
                    }
                    rs[i] = removeMostLeft(rs[i], mostLeft);
                    ls[mostLeft] = ls[i];
                    rs[mostLeft] = rs[i];
                    i = mostLeft;
                }
            }
        }
        up(i);
        return maintain(i);
    }

    static void remove(int num) {
        if (getRank(num) != getRank(num + 1)) {
            head = remove(head, num);
        }
    }

    static int index(int i, int x) {
        if (siz[ls[i]] >= x) {
            return index(ls[i], x);
        } else if (siz[ls[i]] + key_count[i] < x) {
            return index(rs[i], x - siz[ls[i]] - key_count[i]);
        }
        return key[i];
    }

    static int index(int x) {
        return index(head, x);
    }

    static int pre(int i, int num) {
        if (i == 0) {
            return INT_MIN;
        }
        if (key[i] >= num) {
            return pre(ls[i], num);
        } else {
            return max(key[i], pre(rs[i], num));
        }
    }

    static int pre(int num) {
        return pre(head, num);
    }

    static int post(int i, int num) {
        if (i == 0) {
            return INT_MAX;
        }
        if (key[i] <= num) {
            return post(rs[i], num);
        } else {
            return min(key[i], post(ls[i], num));
        }
    }

    static int post(int num) {
        return post(head, num);
    }

    static void clear() {
        fill(key + 1, key + cnt + 1, 0);
        fill(height + 1, height + cnt + 1, 0);
        fill(ls + 1, ls + cnt + 1, 0);
        fill(rs + 1, rs + cnt + 1, 0);
        fill(key_count + 1, key_count + cnt + 1, 0);
        fill(siz + 1, siz + cnt + 1, 0);
        cnt = 0;
        head = 0;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, lastAns = 0, ans = 0;
    cin >> n;
    cin >> m;
    for (int i = 1, num; i <= n; i++) {
        cin >> num;
        FollowUp2::add(num);
    }
    for (int i = 1, op, x; i <= m; i++) {
        cin >> op >> x;
        x ^= lastAns;
        if (op == 1) {
            FollowUp2::add(x);
        } else if (op == 2) {
            FollowUp2::remove(x);
        } else if (op == 3) {
            lastAns = FollowUp2::getRank(x);
            ans ^= lastAns;
        } else if (op == 4) {
            lastAns = FollowUp2::index(x);
            ans ^= lastAns;
        } else if (op == 5) {
            lastAns = FollowUp2::pre(x);
            ans ^= lastAns;
        } else {
            lastAns = FollowUp2::post(x);
            ans ^= lastAns;
        }
    }
    cout << ans << '\n';
    FollowUp2::clear();
    return 0;
}
#endif
// ============================================================
// 第 148 集【扩展】有序表专题1-AVL树  ·  Code01_AVL2
// 题目：AVL 树实现普通有序表（洛谷 P3369 普通平衡树）—— C++ 参考版
//   支持加、删、查排名、查第 k 小、查前驱、查后继，单次 O(log n)
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class148/Code01_AVL2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_AVL2.cpp -o Code02
// 说明    ：原 java 文件里这份 C++ 版实现整段是以注释形式给出的参考代码，
//           这里取消注释、包进同名 struct 使其可单独编译，逻辑一行未改。
//           与 Code01_AVL1 是同一算法的两个版本（AVL1 用 count/size 命名，
//           本版用 key_count/siz 命名），实现细节完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// AVL树的实现(C++版)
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

// 保留原 Java 类名
struct Code01_AVL2 {

    static const int MAXN = 100001;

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
    int n;
    cin >> n;
    for (int i = 1, op, x; i <= n; i++) {
        cin >> op >> x;
        if (op == 1) {
            Code01_AVL2::add(x);
        } else if (op == 2) {
            Code01_AVL2::remove(x);
        } else if (op == 3) {
            cout << Code01_AVL2::getRank(x) << '\n';
        } else if (op == 4) {
            cout << Code01_AVL2::index(x) << '\n';
        } else if (op == 5) {
            cout << Code01_AVL2::pre(x) << '\n';
        } else {
            cout << Code01_AVL2::post(x) << '\n';
        }
    }
    Code01_AVL2::clear();
    return 0;
}
#endif
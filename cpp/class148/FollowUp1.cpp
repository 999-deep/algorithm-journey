// ============================================================
// 第 148 集【扩展】有序表专题1-AVL树  ·  FollowUp1
// 题目：AVL 实现普通有序表（洛谷 P6136 普通平衡树，数据加强 + 强制在线）
//   前 n 个数先插入，后 m 个操作每次 x 要和 lastAns 异或，答案整体异或输出
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class148/FollowUp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp1.cpp -o FollowUp1
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// AVL实现普通有序表，数据加强的测试，java版
// 这个文件课上没有讲，测试数据加强了，而且有强制在线的要求
// 基本功能要求都是不变的，可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct FollowUp1 {

    static const int MAXN = 2000001;

    inline static int cnt = 0;
    inline static int head = 0;
    inline static int key[MAXN];
    inline static int height[MAXN];
    inline static int left[MAXN];
    inline static int right[MAXN];
    inline static int count[MAXN];
    inline static int size[MAXN];

    static void up(int i) {
        size[i] = size[left[i]] + size[right[i]] + count[i];
        height[i] = max(height[left[i]], height[right[i]]) + 1;
    }

    static int leftRotate(int i) {
        int r = right[i];
        right[i] = left[r];
        left[r] = i;
        up(i);
        up(r);
        return r;
    }

    static int rightRotate(int i) {
        int l = left[i];
        left[i] = right[l];
        right[l] = i;
        up(i);
        up(l);
        return l;
    }

    static int maintain(int i) {
        int lh = height[left[i]];
        int rh = height[right[i]];
        if (lh - rh > 1) {
            if (height[left[left[i]]] >= height[right[left[i]]]) {
                i = rightRotate(i);
            } else {
                left[i] = leftRotate(left[i]);
                i = rightRotate(i);
            }
        } else if (rh - lh > 1) {
            if (height[right[right[i]]] >= height[left[right[i]]]) {
                i = leftRotate(i);
            } else {
                right[i] = rightRotate(right[i]);
                i = leftRotate(i);
            }
        }
        return i;
    }

    static void add(int num) {
        head = add(head, num);
    }

    static int add(int i, int num) {
        if (i == 0) {
            key[++cnt] = num;
            count[cnt] = size[cnt] = height[cnt] = 1;
            return cnt;
        }
        if (key[i] == num) {
            count[i]++;
        } else if (key[i] > num) {
            left[i] = add(left[i], num);
        } else {
            right[i] = add(right[i], num);
        }
        up(i);
        return maintain(i);
    }

    static void remove(int num) {
        if (rank(num) != rank(num + 1)) {
            head = remove(head, num);
        }
    }

    static int remove(int i, int num) {
        if (key[i] < num) {
            right[i] = remove(right[i], num);
        } else if (key[i] > num) {
            left[i] = remove(left[i], num);
        } else {
            if (count[i] > 1) {
                count[i]--;
            } else {
                if (left[i] == 0 && right[i] == 0) {
                    return 0;
                } else if (left[i] != 0 && right[i] == 0) {
                    i = left[i];
                } else if (left[i] == 0 && right[i] != 0) {
                    i = right[i];
                } else {
                    int mostLeft = right[i];
                    while (left[mostLeft] != 0) {
                        mostLeft = left[mostLeft];
                    }
                    right[i] = removeMostLeft(right[i], mostLeft);
                    left[mostLeft] = left[i];
                    right[mostLeft] = right[i];
                    i = mostLeft;
                }
            }
        }
        up(i);
        return maintain(i);
    }

    static int removeMostLeft(int i, int mostLeft) {
        if (i == mostLeft) {
            return right[i];
        } else {
            left[i] = removeMostLeft(left[i], mostLeft);
            up(i);
            return maintain(i);
        }
    }

    static int rank(int num) {
        return small(head, num) + 1;
    }

    static int small(int i, int num) {
        if (i == 0) {
            return 0;
        }
        if (key[i] >= num) {
            return small(left[i], num);
        } else {
            return size[left[i]] + count[i] + small(right[i], num);
        }
    }

    static int index(int x) {
        return index(head, x);
    }

    static int index(int i, int x) {
        if (size[left[i]] >= x) {
            return index(left[i], x);
        } else if (size[left[i]] + count[i] < x) {
            return index(right[i], x - size[left[i]] - count[i]);
        }
        return key[i];
    }

    static int pre(int num) {
        return pre(head, num);
    }

    static int pre(int i, int num) {
        if (i == 0) {
            return INT_MIN;
        }
        if (key[i] >= num) {
            return pre(left[i], num);
        } else {
            return max(key[i], pre(right[i], num));
        }
    }

    static int post(int num) {
        return post(head, num);
    }

    static int post(int i, int num) {
        if (i == 0) {
            return INT_MAX;
        }
        if (key[i] <= num) {
            return post(right[i], num);
        } else {
            return min(key[i], post(left[i], num));
        }
    }

    static void clear() {
        fill(key + 1, key + cnt + 1, 0);
        fill(height + 1, height + cnt + 1, 0);
        fill(left + 1, left + cnt + 1, 0);
        fill(right + 1, right + cnt + 1, 0);
        fill(count + 1, count + cnt + 1, 0);
        fill(size + 1, size + cnt + 1, 0);
        cnt = 0;
        head = 0;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1, num; i <= n; i++) {
        cin >> num;
        FollowUp1::add(num);
    }
    int lastAns = 0;
    int ans = 0;
    for (int i = 1, op, x; i <= m; i++) {
        cin >> op >> x;
        x ^= lastAns;
        if (op == 1) {
            FollowUp1::add(x);
        } else if (op == 2) {
            FollowUp1::remove(x);
        } else if (op == 3) {
            lastAns = FollowUp1::rank(x);
            ans ^= lastAns;
        } else if (op == 4) {
            lastAns = FollowUp1::index(x);
            ans ^= lastAns;
        } else if (op == 5) {
            lastAns = FollowUp1::pre(x);
            ans ^= lastAns;
        } else {
            lastAns = FollowUp1::post(x);
            ans ^= lastAns;
        }
    }
    cout << ans << '\n';
    FollowUp1::clear();
    return 0;
}
#endif
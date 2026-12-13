// ============================================================
// 第 148 集【扩展】有序表专题1-AVL树  ·  Code01_AVL1
// 题目：AVL 树实现普通有序表（洛谷 P3369 普通平衡树）
//   支持加、删、查排名、查第 k 小、查前驱、查后继，单次 O(log n)
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class148/Code01_AVL1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_AVL1.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_AVL1 {

    static const int MAXN = 100001;

    // 空间使用计数
    inline static int cnt = 0;

    // 整棵树的头节点编号
    inline static int head = 0;

    // 节点的key
    inline static int key[MAXN];

    // 子树高度
    inline static int height[MAXN];

    // 左孩子
    inline static int left[MAXN];

    // 右孩子
    inline static int right[MAXN];

    // 节点key的计数
    inline static int count[MAXN];

    // 子树的数字总数
    inline static int size[MAXN];

    // 修正信息
    static void up(int i) {
        size[i] = size[left[i]] + size[right[i]] + count[i];
        height[i] = max(height[left[i]], height[right[i]]) + 1;
    }

    // i节点为头的树左旋，返回左旋后头节点的空间编号
    static int leftRotate(int i) {
        int r = right[i];
        right[i] = left[r];
        left[r] = i;
        up(i);
        up(r);
        return r;
    }

    // i节点为头的树右旋，返回右旋后头节点的空间编号
    static int rightRotate(int i) {
        int l = left[i];
        left[i] = right[l];
        right[l] = i;
        up(i);
        up(l);
        return l;
    }

    // 检查i节点为头的树是否违规
    // 如果命中了某种违规情况，就进行相应调整
    // 返回树的头节点的空间编号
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

    // 增加数字num，重复加入算多个词频
    static void add(int num) {
        head = add(head, num);
    }

    // 当前来到i号节点，num这个数字一定会加入以i为头的树
    // 树结构有可能变化，返回头节点编号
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

    // 删除数字num，如果有多个，只删掉一个
    static void remove(int num) {
        if (rank(num) != rank(num + 1)) {
            head = remove(head, num);
        }
    }

    // 当前来到i号节点，以i为头的树一定会减少1个num
    // 树结构有可能变化，返回头节点编号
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

    // 以i号节点为头的树上，最左节点的编号一定是mostLeft
    // 删掉这个节点，并保证树的平衡性，返回头节点的编号
    static int removeMostLeft(int i, int mostLeft) {
        if (i == mostLeft) {
            return right[i];
        } else {
            left[i] = removeMostLeft(left[i], mostLeft);
            up(i);
            return maintain(i);
        }
    }

    // 查询num的排名，比num小的数字个数+1，就是num的排名
    static int rank(int num) {
        return small(head, num) + 1;
    }

    // 以i为头的树上，比num小的数字有几个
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
    int n;
    cin >> n;
    for (int i = 1, op, x; i <= n; i++) {
        cin >> op >> x;
        if (op == 1) {
            Code01_AVL1::add(x);
        } else if (op == 2) {
            Code01_AVL1::remove(x);
        } else if (op == 3) {
            cout << Code01_AVL1::rank(x) << '\n';
        } else if (op == 4) {
            cout << Code01_AVL1::index(x) << '\n';
        } else if (op == 5) {
            cout << Code01_AVL1::pre(x) << '\n';
        } else {
            cout << Code01_AVL1::post(x) << '\n';
        }
    }
    Code01_AVL1::clear();
    return 0;
}
#endif
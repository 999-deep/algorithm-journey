// ============================================================
// 第 148 集【扩展】有序表专题1-AVL树  ·  Code02_ReconstructionQueue
// 题目：重建队列（LeetCode 406. Queue Reconstruction by Height）
//   每人有 (身高 a, 要求 b)：左边身高 >= 自己的人正好 b 个
//   返回一种满足所有人要求的排列，要求 O(n * log n)
// 题目链接：https://leetcode.cn/problems/queue-reconstruction-by-height/
// 原文件  ：src/class148/Code02_ReconstructionQueue.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ReconstructionQueue.cpp -o Code02
// 提交    ：LeetCode 模式，提交时把 struct 名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 重建队列(做到最优时间复杂度)
// 一共n个人，每个人有(a, b)两个数据，数据a表示该人的身高
// 数据b表示该人的要求，站在自己左边的人中，正好有b个人的身高大于等于自己的身高
// 请你把n个人从左到右进行排列，要求每个人的要求都可以满足
// 返回其中一种排列即可，本题的数据保证一定存在这样的排列
// 题解中的绝大多数方法，时间复杂度O(n平方)，但是时间复杂度能做到O(n * log n)
// 测试链接 : https://leetcode.cn/problems/queue-reconstruction-by-height/
struct Code02_ReconstructionQueue {

    static const int MAXN = 2001;

    inline static int cnt = 0;
    inline static int head = 0;
    inline static int key[MAXN];
    inline static int height[MAXN];
    inline static int left[MAXN];
    inline static int right[MAXN];
    inline static int value[MAXN];
    inline static int size[MAXN];

    static void up(int i) {
        size[i] = size[left[i]] + size[right[i]] + 1;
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

    // 按下标（0 开始的名次）插入，等价于有序表里「第 rank 个位置插入」
    static void add(int num, int index) {
        head = add(head, index, num, index);
    }

    static int add(int i, int rank, int num, int index) {
        if (i == 0) {
            key[++cnt] = num;
            value[cnt] = index;
            size[cnt] = height[cnt] = 1;
            return cnt;
        }
        if (size[left[i]] >= rank) {
            left[i] = add(left[i], rank, num, index);
        } else {
            right[i] = add(right[i], rank - size[left[i]] - 1, num, index);
        }
        up(i);
        return maintain(i);
    }

    static void fill(vector<vector<int>>& ans) {
        fi = 0;
        inOrder(ans, head);
    }

    inline static int fi;

    static void inOrder(vector<vector<int>>& ans, int i) {
        if (i == 0) {
            return;
        }
        inOrder(ans, left[i]);
        ans[fi][0] = key[i];
        ans[fi++][1] = value[i];
        inOrder(ans, right[i]);
    }

    static void clear() {
        std::fill(key + 1, key + cnt + 1, 0);
        std::fill(height + 1, height + cnt + 1, 0);
        std::fill(left + 1, left + cnt + 1, 0);
        std::fill(right + 1, right + cnt + 1, 0);
        std::fill(value + 1, value + cnt + 1, 0);
        std::fill(size + 1, size + cnt + 1, 0);
        cnt = 0;
        head = 0;
    }

    // 提交 LeetCode 时把类名改成 Solution
    static vector<vector<int>> reconstructQueue(vector<vector<int>>& people) {
        sort(people.begin(), people.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? (a[0] > b[0]) : (a[1] < b[1]);
        });
        for (const vector<int>& p : people) {
            add(p[0], p[1]);
        }
        fill(people);
        clear();
        return people;
    }
};
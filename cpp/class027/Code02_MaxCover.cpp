// ============================================================
// 第 027 集【必备】堆结构常见题  ·  Code02_MaxCover
// 题目：最多线段重合问题
//   n 条闭区间 [l, r]，求被最多条线段同时覆盖的点的重合条数。
//   按开始位置排序，扫描时用小根堆装「还没结束的右端点」，
//   堆顶 <= 当前左端点就弹掉（已经结束了），剩下的堆大小就是当前重合数。
// 题目链接：https://www.nowcoder.com/practice/1ae8d0b6bb4e4bcdbf64ec491f63fc37
// 题目链接：https://leetcode.cn/problems/meeting-rooms-ii/
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
// 原文件  ：src/class027/Code02_MaxCover.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MaxCover.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_MaxCover {

    static const int MAXN = 10001;

    // Java 的 int[MAXN][2]；C++ 用 array<int,2> 才能对「整行」排序，
    // 同时保持 line[i][0] / line[i][1] 的写法不变。
    inline static array<int, 2> line[MAXN];

    inline static int n = 0;

    static int compute() {
        // 堆的清空
        size = 0;

        // 线段一共有n条，line[0...n-1][2] : line[i][0] line[i][1], 左闭右闭
        // 所有线段，根据开始位置排序，结束位置无所谓
        // 比较器的用法
        // line [0...n) 排序 : 所有小数组，开始位置谁小谁在前
        sort(line, line + n, [](const array<int, 2>& a, const array<int, 2>& b) {
            return a[0] < b[0];
        });
        int ans = 0;
        for (int i = 0; i < n; i++) {
            // i : line[i][0] line[i][1]
            while (size > 0 && heap[0] <= line[i][0]) {
                pop();
            }
            add(line[i][1]);
            ans = max(ans, size);
        }
        return ans;
    }

    // 小根堆，堆顶0位置
    inline static int heap[MAXN];

    // 堆的大小
    inline static int size = 0;

    static void add(int x) {
        heap[size] = x;
        int i = size++;
        while (heap[i] < heap[(i - 1) / 2]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    static void pop() {
        swap(0, --size);
        int i = 0, l = 1;
        while (l < size) {
            int best = l + 1 < size && heap[l + 1] < heap[l] ? l + 1 : l;
            best = heap[best] < heap[i] ? best : i;
            if (best == i) {
                break;
            }
            swap(i, best);
            i = best;
            l = i * 2 + 1;
        }
    }

    static void swap(int i, int j) {
        int tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }

    // 也找到了leetcode测试链接
    // 测试链接 : https://leetcode.cn/problems/meeting-rooms-ii/
    // 提交如下代码可以直接通过
    static int minMeetingRooms(vector<vector<int>>& meeting) {
        int n = (int)meeting.size();
        sort(meeting.begin(), meeting.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        priority_queue<int, vector<int>, greater<int>> heap;
        int ans = 0;
        for (int i = 0; i < n; i++) {
            while (!heap.empty() && heap.top() <= meeting[i][0]) {
                heap.pop();
            }
            heap.push(meeting[i][1]);
            ans = max(ans, (int)heap.size());
        }
        return ans;
    }

    // 上面的leetcode题目是会员题，需要付费
    // 如果不想开通leetcode会员，还有一个类似的题，但是注意题意，和课上讲的有细微差别
    // 课上讲的题目，认为[1,4]、[4、5]可以严丝合缝接在一起，不算有重合
    // 但是如下链接的题目，认为[1,4]、[4、5]有重合部分，也就是4
    // 除此之外再无差别
    // 测试链接 : https://leetcode.cn/problems/divide-intervals-into-minimum-number-of-groups/
    // 提交如下代码可以直接通过
    static int minGroups(vector<vector<int>>& meeting) {
        int n = (int)meeting.size();
        sort(meeting.begin(), meeting.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        priority_queue<int, vector<int>, greater<int>> heap;
        int ans = 0;
        for (int i = 0; i < n; i++) {
            // 注意这里的判断
            while (!heap.empty() && heap.top() < meeting[i][0]) {
                heap.pop();
            }
            heap.push(meeting[i][1]);
            ans = max(ans, (int)heap.size());
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 多组数据读到 EOF，和原 Java 的 while (in.nextToken() != TT_EOF) 一致
    while (cin >> Code02_MaxCover::n) {
        for (int i = 0; i < Code02_MaxCover::n; i++) {
            cin >> Code02_MaxCover::line[i][0];
            cin >> Code02_MaxCover::line[i][1];
        }
        cout << Code02_MaxCover::compute() << '\n';
    }
    return 0;
}
#endif
// ============================================================
// 第 027 集【必备】堆结构常见题  ·  Code01_MergeKSortedLists
// 题目：合并K个有序链表
//   给定 k 条各自升序的单链表，把它们合并成一条升序链表并返回头节点。
//   每步只把 k 个「当前头」里最小的那个接到答案尾部，用容量为 k 的小根堆维护。
// 题目链接：https://www.nowcoder.com/practice/65cfde9e5b9b4cf2b6bafa5f3ef33fa6
// 原文件  ：src/class027/Code01_MergeKSortedLists.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MergeKSortedLists.cpp -o Code01
// 说明    ：函数题（非 ACM）。提交到牛客时把 struct Code01_MergeKSortedLists
//           连同内部的 ListNode 一起改成题目要求的写法，方法名 mergeKLists 不变。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MergeKSortedLists {

    // 不要提交这个类
    struct ListNode {
        int val;
        ListNode* next;
        ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
    };

    // Java 的 (a, b) -> a.val - b.val 是小根堆比较器；
    // C++ 的 priority_queue 默认是大根堆，所以这里写 a->val > b->val 把它翻过来。
    // 另外用 > 而不是减法，避免 a.val - b.val 在极端取值下溢出（Java 里其实也有这个隐患）。
    struct Cmp {
        bool operator()(const ListNode* a, const ListNode* b) const {
            return a->val > b->val;
        }
    };

    // 提交以下的方法
    static ListNode* mergeKLists(vector<ListNode*>& arr) {
        // 小根堆
        priority_queue<ListNode*, vector<ListNode*>, Cmp> heap;
        for (ListNode* h : arr) {
            // 遍历所有的头！
            if (h != nullptr) {
                heap.push(h);
            }
        }
        if (heap.empty()) {
            return nullptr;
        }
        // 先弹出一个节点，做总头部
        ListNode* h = heap.top();
        heap.pop();
        ListNode* pre = h;
        if (pre->next != nullptr) {
            heap.push(pre->next);
        }
        while (!heap.empty()) {
            ListNode* cur = heap.top();
            heap.pop();
            pre->next = cur;
            pre = cur;
            if (cur->next != nullptr) {
                heap.push(cur->next);
            }
        }
        return h;
    }
};

#ifndef NO_MAIN
// 本地自测用的输入格式（原题是函数题，没有 main）：
//   k
//   len1 v1 v2 ...
//   len2 v1 v2 ...
//   ...
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    if (!(cin >> k)) return 0;
    vector<Code01_MergeKSortedLists::ListNode*> arr;
    for (int t = 0; t < k; t++) {
        int len;
        cin >> len;
        Code01_MergeKSortedLists::ListNode* head = nullptr;
        Code01_MergeKSortedLists::ListNode* tail = nullptr;
        for (int i = 0; i < len; i++) {
            int v;
            cin >> v;
            Code01_MergeKSortedLists::ListNode* node = new Code01_MergeKSortedLists::ListNode(v);
            if (head == nullptr) {
                head = tail = node;
            } else {
                tail->next = node;
                tail = node;
            }
        }
        arr.push_back(head);
    }
    Code01_MergeKSortedLists::ListNode* h = Code01_MergeKSortedLists::mergeKLists(arr);
    bool first = true;
    for (Code01_MergeKSortedLists::ListNode* p = h; p != nullptr; p = p->next) {
        if (!first) cout << ' ';
        first = false;
        cout << p->val;
    }
    cout << '\n';
    return 0;
}
#endif
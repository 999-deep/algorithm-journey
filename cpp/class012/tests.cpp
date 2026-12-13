// ============================================================
// 第 012 集【入门】链表入门题目-划分链表  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   ->  all pass
// 覆盖：随机对拍（含重复值）、空链表 / 单节点 / 全 <x / 全 >=x、
//       x 落在值域外、LeetCode 上限 n=200、压力 n=1e6，
//       并检查「不丢节点、无环、分区内相对顺序不变」
// ============================================================
#define NO_MAIN
#include "PartitionList.cpp"

#include <random>

using Node = PartitionList::ListNode;

static std::mt19937 rng(20241211u);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static int failures = 0;

static void check(bool cond, const std::string& msg) {
    if (!cond) {
        std::cout << "FAIL: " << msg << "\n";
        failures++;
    }
}

// 按数组建链表（new 出来的节点由调用方释放）
static Node* build(const std::vector<int>& a) {
    Node dummy(0);
    Node* tail = &dummy;
    for (int v : a) {
        tail->next = new Node(v);
        tail = tail->next;
    }
    return dummy.next;
}

// 把链表摊平成数组，同时返回节点个数
static std::vector<int> toArray(Node* head, int* cnt = nullptr) {
    std::vector<int> a;
    for (Node* p = head; p != nullptr; p = p->next) {
        a.push_back(p->val);
    }
    if (cnt != nullptr) {
        *cnt = (int)a.size();
    }
    return a;
}

// 释放整条链表
static void destroy(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// 暴力参考解：std::stable_partition，天然保留相对顺序
static std::vector<int> brute(const std::vector<int>& a, int x) {
    std::vector<int> res = a;
    std::stable_partition(res.begin(), res.end(), [x](int v) { return v < x; });
    return res;
}

// 独立校验：返回值必须满足题目所有约束
static void verify(const std::vector<int>& in, int x, Node* res, const std::string& tag) {
    int cnt = 0;
    std::vector<int> out = toArray(res, &cnt);

    // 1. 节点一个不少、一个不多（只是重排，不是增删）
    check(cnt == (int)in.size(), tag + ": node count");

    // 2. 多重集合一致（防止改值、丢节点、复制节点）
    std::vector<int> s1 = in, s2 = out;
    std::sort(s1.begin(), s1.end());
    std::sort(s2.begin(), s2.end());
    check(s1 == s2, tag + ": multiset");

    // 3. 分区正确：一旦出现 >= x 的节点，后面不能再有 < x 的
    bool seenGe = false;
    bool partitionOk = true;
    for (int v : out) {
        if (v >= x) {
            seenGe = true;
        } else if (seenGe) {
            partitionOk = false;
        }
    }
    check(partitionOk, tag + ": partition order");

    // 4. 分区内相对顺序不变 == 和 stable_partition 的结果完全一致
    check(out == brute(in, x), tag + ": stable order");
}

static void testRandom() {
    for (int t = 0; t < 200000; t++) {
        int n = rndInt(0, 30);
        std::vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = rndInt(-100, 100);   // 题面值域 [-100, 100]，重复值很多
        }
        int x = rndInt(-200, 200);      // 题面 x 值域 [-200, 200]
        Node* head = build(a);
        Node* res = PartitionList::partition(head, x);
        verify(a, x, res, "random");
        destroy(res);
    }
}

static void testEdge() {
    // 空链表
    check(PartitionList::partition(nullptr, 0) == nullptr, "empty list");

    // 单节点
    {
        Node* h = build({5});
        Node* r = PartitionList::partition(h, 5);
        check(toArray(r) == std::vector<int>({5}), "single >= x");
        destroy(r);
    }
    {
        Node* h = build({5});
        Node* r = PartitionList::partition(h, 6);
        check(toArray(r) == std::vector<int>({5}), "single < x");
        destroy(r);
    }

    // 全部 < x（leftTail->next 接的是空 rightHead）
    {
        std::vector<int> a = {1, 2, 3, 4};
        Node* r = PartitionList::partition(build(a), 100);
        check(toArray(r) == a, "all less");
        destroy(r);
    }

    // 全部 >= x（leftHead == null，直接返回 rightHead）
    {
        std::vector<int> a = {9, 8, 7, 6};
        Node* r = PartitionList::partition(build(a), -100);
        check(toArray(r) == a, "all greater");
        destroy(r);
    }

    // x 恰好在值域中间 & 值全部相等
    {
        std::vector<int> a = {3, 3, 3, 3};
        Node* r = PartitionList::partition(build(a), 3);
        check(toArray(r) == a, "all equal to x");
        destroy(r);
    }

    // LeetCode 官方样例 1：1->4->3->2->5->2, x=3 -> 1->2->2->4->3->5
    {
        std::vector<int> a = {1, 4, 3, 2, 5, 2};
        Node* r = PartitionList::partition(build(a), 3);
        check(toArray(r) == std::vector<int>({1, 2, 2, 4, 3, 5}), "sample 1");
        destroy(r);
    }

    // LeetCode 官方样例 2：2->1, x=2 -> 1->2
    {
        std::vector<int> a = {2, 1};
        Node* r = PartitionList::partition(build(a), 2);
        check(toArray(r) == std::vector<int>({1, 2}), "sample 2");
        destroy(r);
    }
}

static void testBig() {
    // LeetCode 题面上限：节点数 200
    for (int t = 0; t < 20000; t++) {
        int n = rndInt(0, 200);
        std::vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rndInt(-100, 100);
        int x = rndInt(-200, 200);
        Node* r = PartitionList::partition(build(a), x);
        verify(a, x, r, "n<=200");
        destroy(r);
    }

    // 压力：100 万个节点，交替大小值，检查不丢节点/不爆栈
    const int N = 1000000;
    std::vector<int> a(N);
    for (int i = 0; i < N; i++) {
        a[i] = (i % 2 == 0) ? rndInt(-100, 99) : rndInt(100, 200);
    }
    std::vector<int> expect = brute(a, 100);
    Node* r = PartitionList::partition(build(a), 100);
    int cnt = 0;
    std::vector<int> out = toArray(r, &cnt);
    check(cnt == N, "1e6 node count");
    check(out == expect, "1e6 stable order");
    destroy(r);

    // 极端：全 < x 的 1e6 链表，验证尾指针不悬空
    std::vector<int> asc(N);
    for (int i = 0; i < N; i++) asc[i] = i % 100;   // 全部 < 100
    Node* r2 = PartitionList::partition(build(asc), 100);
    check(toArray(r2) == asc, "1e6 all less");
    destroy(r2);
}

int main() {
    testRandom();
    testEdge();
    testBig();
    if (failures == 0) {
        std::cout << "all pass" << std::endl;
        return 0;
    }
    std::cout << "failures: " << failures << std::endl;
    return 1;
}
// ============================================================
// 第 034 集【必备】链表高频题目和必备技巧  ·  tests.cpp
// 对拍 + 边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   ->   必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_IntersectionOfTwoLinkedLists.cpp"
#include "Code02_ReverseNodesInkGroup.cpp"
#include "Code03_CopyListWithRandomPointer.cpp"
#include "Code04_PalindromeLinkedList.cpp"
#include "Code05_LinkedListCycleII.cpp"
#include "Code06_SortList.cpp"

#include <random>

using namespace std;

using N1 = Code01_IntersectionOfTwoLinkedLists::ListNode;
using N2 = Code02_ReverseNodesInkGroup::ListNode;
using N3 = Code03_CopyListWithRandomPointer::Node;
using N4 = Code04_PalindromeLinkedList::ListNode;
using N5 = Code05_LinkedListCycleII::ListNode;
using N6 = Code06_SortList::ListNode;

static mt19937 rng(20261211u);

static int rnd(int lo, int hi) {
    return uniform_int_distribution<int>(lo, hi)(rng);
}

static void check(bool cond, const string& what) {
    if (!cond) {
        cout << "FAIL: " << what << '\n';
        exit(1);
    }
}

// 尾部插入建表
template <class N>
static N* build(const vector<int>& v) {
    N* head = nullptr;
    N* tail = nullptr;
    for (int x : v) {
        N* cur = new N(x);
        if (head == nullptr) {
            head = tail = cur;
        } else {
            tail->next = cur;
            tail = cur;
        }
    }
    return head;
}

// 顺序读成数组；超过 limit 说明出现了环，直接判失败
template <class N>
static vector<int> collect(N* h, int limit, const string& what) {
    vector<int> v;
    while (h != nullptr) {
        v.push_back(h->val);
        h = h->next;
        check((int)v.size() <= limit, what + " : 链表出现环或长度超限");
    }
    return v;
}

// ------------------------------------------------------------
// Code01 相交链表
// ------------------------------------------------------------
static void testCode01() {
    for (int t = 0; t < 800; t++) {
        int a = rnd(0, 8);   // A 的前缀长度
        int b = rnd(0, 8);   // B 的前缀长度
        int c = rnd(0, 8);   // 公共尾巴长度

        vector<N1*> tailNodes(c);
        N1* tail = nullptr;
        for (int i = c - 1; i >= 0; i--) {
            tailNodes[i] = new N1(rnd(0, 9), tail);
            tail = tailNodes[i];
        }
        // A 的前缀
        N1* h1 = tail;
        for (int i = 0; i < a; i++) {
            h1 = new N1(rnd(0, 9), h1);
        }
        // B 的前缀
        N1* h2 = tail;
        for (int i = 0; i < b; i++) {
            h2 = new N1(rnd(0, 9), h2);
        }

        // 暴力：把 B 的所有节点塞进 set，A 上第一个命中的就是交点
        set<N1*> inB;
        for (N1* p = h2; p != nullptr; p = p->next) {
            inB.insert(p);
        }
        N1* expect = nullptr;
        for (N1* p = h1; p != nullptr; p = p->next) {
            if (inB.count(p)) {
                expect = p;
                break;
            }
        }

        N1* got = Code01_IntersectionOfTwoLinkedLists::getIntersectionNode(h1, h2);
        check(got == expect, "Code01 交点不一致");
    }

    // 边界：两条单节点链表，同一个节点 / 不同节点
    N1* one = new N1(1);
    check(Code01_IntersectionOfTwoLinkedLists::getIntersectionNode(one, one) == one,
          "Code01 单节点同节点");
    check(Code01_IntersectionOfTwoLinkedLists::getIntersectionNode(one, new N1(2)) == nullptr,
          "Code01 单节点不同节点");
    check(Code01_IntersectionOfTwoLinkedLists::getIntersectionNode(nullptr, nullptr) == nullptr,
          "Code01 空指针");
}

// ------------------------------------------------------------
// Code02 K 个一组翻转
// ------------------------------------------------------------
static vector<int> bruteKGroup(const vector<int>& v, int k) {
    vector<int> r = v;
    for (size_t i = 0; i + k <= r.size(); i += k) {
        reverse(r.begin() + i, r.begin() + i + k);
    }
    return r;
}

static void testCode02() {
    for (int t = 0; t < 800; t++) {
        int n = rnd(0, 12);
        int k = rnd(1, 5);
        vector<int> v(n);
        for (int i = 0; i < n; i++) {
            v[i] = rnd(0, 9);
        }
        N2* head = build<N2>(v);
        N2* got = Code02_ReverseNodesInkGroup::reverseKGroup(head, k);
        vector<int> expect = bruteKGroup(v, k);
        vector<int> real = collect<N2>(got, n, "Code02");
        check(real == expect, "Code02 结果与暴力不一致");
    }

    // 边界：k = 1 不动；k > n 不动；n = 0
    vector<int> v;
    for (int i = 0; i < 9; i++) v.push_back(i);
    for (int k : {1, 9, 100}) {
        N2* h = build<N2>(v);
        vector<int> expect = bruteKGroup(v, k);
        check(collect<N2>(Code02_ReverseNodesInkGroup::reverseKGroup(h, k), 9, "Code02 边界") == expect,
              "Code02 边界 k=" + to_string(k));
    }
    check(Code02_ReverseNodesInkGroup::reverseKGroup(nullptr, 3) == nullptr, "Code02 空表");
}

// ------------------------------------------------------------
// Code03 复制随机指针链表
// ------------------------------------------------------------
static void testCode03() {
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 10);
        vector<N3*> oldNodes(n);
        for (int i = 0; i < n; i++) {
            oldNodes[i] = new N3(rnd(-100, 100));
        }
        for (int i = 0; i + 1 < n; i++) {
            oldNodes[i]->next = oldNodes[i + 1];
        }
        vector<int> randIdx(n, -1);
        for (int i = 0; i < n; i++) {
            if (rnd(0, 1)) {
                randIdx[i] = rnd(0, n - 1);
                oldNodes[i]->random = oldNodes[randIdx[i]];
            }
        }
        vector<int> oldVal = collect<N3>(n ? oldNodes[0] : nullptr, n, "Code03 原表");

        N3* cp = Code03_CopyListWithRandomPointer::copyRandomList(n ? oldNodes[0] : nullptr);

        // 原链表必须没被改动
        check(collect<N3>(n ? oldNodes[0] : nullptr, n, "Code03 原表复查") == oldVal,
              "Code03 原链表被改动");

        vector<N3*> cpNodes(n);
        N3* p = cp;
        int cnt = 0;
        while (p != nullptr) {
            check(cnt < n, "Code03 新链表比原链表长");
            cpNodes[cnt++] = p;
            p = p->next;
        }
        check(cnt == n, "Code03 新链表比原链表短");

        for (int i = 0; i < n; i++) {
            check(cpNodes[i]->val == oldNodes[i]->val, "Code03 val 不一致");
            check(cpNodes[i] != oldNodes[i], "Code03 没有真正深拷贝");
            if (randIdx[i] == -1) {
                check(cpNodes[i]->random == nullptr, "Code03 random 应为空");
            } else {
                check(cpNodes[i]->random == cpNodes[randIdx[i]], "Code03 random 指错节点");
            }
        }
    }
    // 边界：单节点自指 random
    N3* self = new N3(7);
    self->random = self;
    N3* cp = Code03_CopyListWithRandomPointer::copyRandomList(self);
    check(cp != nullptr && cp != self && cp->val == 7 && cp->random == cp && cp->next == nullptr,
          "Code03 单节点自指");
    check(Code03_CopyListWithRandomPointer::copyRandomList(nullptr) == nullptr, "Code03 空表");
}

// ------------------------------------------------------------
// Code04 回文链表
// ------------------------------------------------------------
static bool brutePalindrome(const vector<int>& v) {
    vector<int> r = v;
    reverse(r.begin(), r.end());
    return r == v;
}

static void testCode04() {
    for (int t = 0; t < 800; t++) {
        int n = rnd(0, 11);
        vector<int> v(n);
        if (rnd(0, 1) && n > 0) {
            // 造一个回文
            for (int i = 0; i < (n + 1) / 2; i++) {
                int x = rnd(0, 3);
                v[i] = x;
                v[n - 1 - i] = x;
            }
        } else {
            for (int i = 0; i < n; i++) {
                v[i] = rnd(0, 3);
            }
        }
        N4* head = build<N4>(v);
        bool got = Code04_PalindromeLinkedList::isPalindrome(head);
        check(got == brutePalindrome(v), "Code04 判定结果不对");
        // 判完必须还原成原链表
        check(collect<N4>(head, n, "Code04 还原") == v, "Code04 没有把链表还原");
    }
    // 边界：单节点、两节点相同、两节点不同
    check(Code04_PalindromeLinkedList::isPalindrome(build<N4>({5})), "Code04 单节点");
    check(Code04_PalindromeLinkedList::isPalindrome(build<N4>({5, 5})), "Code04 两节点回文");
    check(!Code04_PalindromeLinkedList::isPalindrome(build<N4>({5, 6})), "Code04 两节点非回文");
}

// ------------------------------------------------------------
// Code05 入环节点
// ------------------------------------------------------------
static N5* bruteCycle(N5* head) {
    set<N5*> seen;
    N5* p = head;
    while (p != nullptr) {
        if (!seen.insert(p).second) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

static void testCode05() {
    for (int t = 0; t < 800; t++) {
        int n = rnd(0, 10);
        int pos = n == 0 ? -1 : rnd(-1, n - 1);   // -1 表示无环
        vector<N5*> nodes(n);
        for (int i = 0; i < n; i++) {
            nodes[i] = new N5(rnd(0, 9));
        }
        for (int i = 0; i + 1 < n; i++) {
            nodes[i]->next = nodes[i + 1];
        }
        if (pos >= 0) {
            nodes[n - 1]->next = nodes[pos];
        }
        N5* head = n == 0 ? nullptr : nodes[0];
        check(Code05_LinkedListCycleII::detectCycle(head) == bruteCycle(head),
              "Code05 入环节点不一致");
    }
    // 边界：单节点自环、两节点互指、纯链
    N5* a = new N5(1);
    a->next = a;
    check(Code05_LinkedListCycleII::detectCycle(a) == a, "Code05 单节点自环");

    N5* b1 = new N5(1);
    N5* b2 = new N5(2);
    b1->next = b2;
    b2->next = b1;
    check(Code05_LinkedListCycleII::detectCycle(b1) == b1, "Code05 两节点互指");

    check(Code05_LinkedListCycleII::detectCycle(nullptr) == nullptr, "Code05 空表");
}

// ------------------------------------------------------------
// Code06 排序链表
// ------------------------------------------------------------
static void testCode06() {
    for (int t = 0; t < 400; t++) {
        int n = rnd(0, 20);
        vector<int> v(n);
        for (int i = 0; i < n; i++) {
            v[i] = rnd(-10, 10);   // 故意留大量重复值
        }
        N6* head = build<N6>(v);
        N6* got = Code06_SortList::sortList(head);
        vector<int> real = collect<N6>(got, n, "Code06");
        vector<int> expect = v;
        sort(expect.begin(), expect.end());
        check(real == expect, "Code06 排序结果不对");
    }
    // 边界：长度 1 直接返回；长度 2 逆序
    N6* single = build<N6>({9});
    check(Code06_SortList::sortList(single) == single, "Code06 单节点");
    check(collect<N6>(Code06_SortList::sortList(build<N6>({2, 1})), 2, "Code06 两节点") ==
              vector<int>({1, 2}),
          "Code06 两节点");

    // 大边界：n = 100000，含大量重复值，检查有序 + 元素多重集合不变
    for (int trial = 0; trial < 3; trial++) {
        const int n = 100000;
        vector<int> v(n);
        for (int i = 0; i < n; i++) {
            v[i] = (int)(rng() % 1000) - 500;
        }
        N6* head = build<N6>(v);
        N6* got = Code06_SortList::sortList(head);
        vector<int> real = collect<N6>(got, n, "Code06 大边界");
        check((int)real.size() == n, "Code06 大边界长度变了");
        vector<int> expect = v;
        sort(expect.begin(), expect.end());
        check(real == expect, "Code06 大边界排序结果不对");
    }
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    cout << "all pass\n";
    return 0;
}
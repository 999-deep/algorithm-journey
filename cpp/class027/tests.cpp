// ============================================================
// 第 027 集【必备】堆结构常见题  ·  tests.cpp
// 对拍 / 边界测试，编译运行后必须输出 all pass
//   g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_MergeKSortedLists.cpp"
#include "Code02_MaxCover.cpp"
#include "Code03_MinimumOperationsToHalveArraySum.cpp"

#include <cassert>
#include <random>

static mt19937 rng(20261211u);

static int rnd(int l, int r) {
    return l + (int)(rng() % (unsigned)(r - l + 1));
}

static void fail(const string& what) {
    cout << "FAILED: " << what << '\n';
    exit(1);
}

static void check(bool ok, const string& what) {
    if (!ok) fail(what);
}

// ============================================================
// Code01 合并K个有序链表
// ============================================================
using Node = Code01_MergeKSortedLists::ListNode;

// 把链表收进 vector，同时防止成环（步数上限兜底）
static vector<int> toVector(Node* h, int limit) {
    vector<int> v;
    for (Node* p = h; p != nullptr; p = p->next) {
        v.push_back(p->val);
        if ((int)v.size() > limit) fail("mergeKLists: 链表成环或长度超限");
    }
    return v;
}

// 独立实现：两两归并（不用堆）
static Node* mergeTwo(Node* a, Node* b) {
    Node dummy;
    Node* t = &dummy;
    while (a != nullptr && b != nullptr) {
        if (a->val <= b->val) {
            t->next = a;
            a = a->next;
        } else {
            t->next = b;
            b = b->next;
        }
        t = t->next;
    }
    t->next = (a != nullptr) ? a : b;
    return dummy.next;
}

// 造 k 条随机升序链表，返回全部节点（用 vector 托管，避免内存管理干扰测试）
struct ListPool {
    deque<Node> nodes;   // 用 deque：push_back 不会让已有节点的地址失效
    Node* make(const vector<int>& vals) {
        Node* head = nullptr;
        Node* tail = nullptr;
        for (int v : vals) {
            nodes.emplace_back(v);
            Node* p = &nodes.back();
            if (head == nullptr) {
                head = tail = p;
            } else {
                tail->next = p;
                tail = p;
            }
        }
        return head;
    }
};

static void testMergeKLists() {
    // 1) 小数据随机对拍
    for (int tc = 0; tc < 400; tc++) {
        int k = rnd(1, 6);
        ListPool poolA, poolB;
        vector<Node*> arrA;
        vector<Node*> arrB;
        vector<int> all;
        int total = 0;
        for (int i = 0; i < k; i++) {
            int len = rnd(0, 6);
            int cur = rnd(-8, 0);
            vector<int> vals;
            for (int j = 0; j < len; j++) {
                cur += rnd(0, 3);
                vals.push_back(cur);
                all.push_back(cur);
            }
            total += len;
            arrA.push_back(poolA.make(vals));
            arrB.push_back(poolB.make(vals));
        }
        Node* h1 = Code01_MergeKSortedLists::mergeKLists(arrA);
        // 独立实现：一条条并
        Node* h2 = nullptr;
        for (Node* x : arrB) h2 = mergeTwo(h2, x);
        vector<int> got = toVector(h1, total + 1);
        vector<int> want = toVector(h2, total + 1);
        sort(all.begin(), all.end());
        check(got == want, "mergeKLists: 和两两归并结果不一致");
        check(got == all, "mergeKLists: 结果不是全体元素升序");
    }

    // 2) 边界：全空
    {
        ListPool pool;
        vector<Node*> arr{nullptr, nullptr, nullptr};
        check(Code01_MergeKSortedLists::mergeKLists(arr) == nullptr, "mergeKLists: 全空应返回 nullptr");
    }

    // 3) 边界：k = 1
    {
        ListPool pool;
        vector<Node*> arr{pool.make({1, 2, 2, 3})};
        check(toVector(Code01_MergeKSortedLists::mergeKLists(arr), 10) == vector<int>({1, 2, 2, 3}),
              "mergeKLists: 单条链表应原样返回");
    }

    // 4) 大边界：1000 条链表共 100000 个元素
    {
        const int K = 1000, PER = 100;
        ListPool pool;
        vector<Node*> arr;
        vector<int> all;
        all.reserve(K * PER);
        vector<vector<int>> keep(K);
        for (int i = 0; i < K; i++) {
            int cur = i - 500;
            for (int j = 0; j < PER; j++) {
                cur += rnd(0, 2);
                keep[i].push_back(cur);
                all.push_back(cur);
            }
        }
        for (int i = 0; i < K; i++) arr.push_back(pool.make(keep[i]));
        Node* h = Code01_MergeKSortedLists::mergeKLists(arr);
        vector<int> got = toVector(h, K * PER + 1);
        sort(all.begin(), all.end());
        check(got == all, "mergeKLists: 100000 元素大边界不正确");
    }
    cout << "  Code01 mergeKLists ............ ok\n";
}

// ============================================================
// Code02 最多线段重合 / 会议室
// ============================================================
// 闭区间暴力：最大重合数一定在某个端点上取到
static int bruteCover(const vector<pair<int, int>>& v) {
    int ans = 0;
    for (auto& seg : v) {
        for (int x : {seg.first, seg.second}) {
            int cnt = 0;
            for (auto& s : v) {
                if (s.first <= x && x <= s.second) cnt++;
            }
            ans = max(ans, cnt);
        }
    }
    return ans;
}

// 半开区间暴力 [l, r)：最大重合数在某个左端点取到
static int bruteRooms(const vector<pair<int, int>>& v) {
    int ans = 0;
    for (auto& seg : v) {
        int x = seg.first;
        int cnt = 0;
        for (auto& s : v) {
            if (s.first <= x && x < s.second) cnt++;
        }
        ans = max(ans, cnt);
    }
    return ans;
}

// 独立实现：扫描线（闭区间 [l, r] 视为 +1 于 l、-1 于 r+1）
static int sweepCover(const vector<pair<int, int>>& v) {
    map<long long, int> ev;
    for (auto& s : v) {
        ev[s.first]++;
        ev[(long long)s.second + 1]--;
    }
    int cur = 0, ans = 0;
    for (auto& e : ev) {
        cur += e.second;
        ans = max(ans, cur);
    }
    return ans;
}

static void testMaxCover() {
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 12);
        vector<pair<int, int>> v;
        vector<vector<int>> mv;
        int curN = Code02_MaxCover::n;
        for (int i = 0; i < n; i++) {
            int l = rnd(0, 12);
            int r = l + rnd(1, 5);   // 保证 l < r：零长度区间在半开语义下不覆盖任何点，
                                     // 而原算法会把它自己算进堆里，不属于题目正常数据
            v.push_back({l, r});
            mv.push_back({l, r});
            Code02_MaxCover::line[i][0] = l;
            Code02_MaxCover::line[i][1] = r;
        }
        Code02_MaxCover::n = n;
        int got = Code02_MaxCover::compute();
        // 注意：原 Java 注释写「左闭右闭」，但代码是 heap[0] <= line[i][0] 才弹，
        // 也就是 [1,4] 与 [4,5] 端点相接不算重合（半开语义），和课上说明一致。
        // 所以这里对拍的是 half-open 暴力，而不是闭区间暴力。
        check(got == bruteRooms(v), "MaxCover: 与半开区间暴力不一致");

        // minMeetingRooms：半开语义，[1,4) 和 [4,5) 不算重合
        vector<vector<int>> m1 = mv;
        check(Code02_MaxCover::minMeetingRooms(m1) == bruteRooms(v), "minMeetingRooms: 与暴力不一致");

        // minGroups：闭语义，[1,4] 和 [4,5] 在 4 处重合
        vector<vector<int>> m2 = mv;
        check(Code02_MaxCover::minGroups(m2) == bruteCover(v), "minGroups: 与暴力不一致");

        Code02_MaxCover::n = curN;
    }

    // 边界：n = 10000（MAXN = 10001），与扫描线交叉验证
    {
        const int N = 10000;
        vector<pair<int, int>> v;
        v.reserve(N);
        for (int i = 0; i < N; i++) {
            int l = rnd(0, 1000000);
            int r = l + rnd(1, 1000);
            v.push_back({l, r});
            Code02_MaxCover::line[i][0] = l;
            Code02_MaxCover::line[i][1] = r;
        }
        Code02_MaxCover::n = N;
        int got = Code02_MaxCover::compute();
        check(got == sweepCover(v), "MaxCover: 10000 条线段大边界不正确");
        check(got >= 1 && got <= N, "MaxCover: 大边界答案越界");
        cout << "  Code02 maxCover(n=10000) ...... ok (" << got << ")\n";
    }

    // 边界：全部相同线段 / 全部不重合
    {
        const int N = 10000;
        for (int i = 0; i < N; i++) {
            Code02_MaxCover::line[i][0] = 5;
            Code02_MaxCover::line[i][1] = 9;
        }
        Code02_MaxCover::n = N;
        check(Code02_MaxCover::compute() == N, "MaxCover: 全相同线段应全部重合");
        for (int i = 0; i < N; i++) {
            Code02_MaxCover::line[i][0] = i * 2;
            Code02_MaxCover::line[i][1] = i * 2 + 1;
        }
        check(Code02_MaxCover::compute() == 1, "MaxCover: 互不相交应为 1");
    }
    cout << "  Code02 maxCover 小数据对拍 ..... ok\n";
}

// ============================================================
// Code03 数组和减半
// ============================================================
// 独立实现：std::multiset 模拟「每次砍当前最大值」
static int simulateHalve(const vector<int>& nums) {
    multiset<long long> s;
    long long sum = 0;
    for (int v : nums) {
        long long x = (long long)v << 20;
        s.insert(x);
        sum += x;
    }
    long long half = sum / 2;
    long long removed = 0;
    int ans = 0;
    while (removed < half) {
        auto it = prev(s.end());
        long long x = *it / 2;
        s.erase(it);
        s.insert(x);
        removed += x;
        ans++;
    }
    return ans;
}

// 真暴力：BFS 搜最少操作次数（不假设「一定砍最大值」）
static int bfsHalve(vector<int> nums) {
    vector<long long> start;
    long long total = 0;
    for (int v : nums) {
        long long x = (long long)v << 20;
        start.push_back(x);
        total += x;
    }
    sort(start.begin(), start.end(), greater<long long>());
    long long half = total / 2;
    auto goal = [&](const vector<long long>& s) {
        long long sum = 0;
        for (long long x : s) sum += x;
        return total - sum >= half;
    };
    if (goal(start)) return 0;
    map<vector<long long>, int> dist;
    queue<vector<long long>> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        vector<long long> cur = q.front();
        q.pop();
        int d = dist[cur];
        if (d > 80) fail("bfsHalve: 深度异常");
        for (size_t i = 0; i < cur.size(); i++) {
            // 只对「值不同的元素」分支一次，去掉重复状态
            if (i > 0 && cur[i] == cur[i - 1]) continue;
            vector<long long> nxt = cur;
            nxt[i] /= 2;
            // 重新排序，保证同一个多重集只有一种状态表示
            sort(nxt.begin(), nxt.end(), greater<long long>());
            if (dist.count(nxt)) continue;
            if (goal(nxt)) return d + 1;
            dist[nxt] = d + 1;
            q.push(nxt);
            if (dist.size() > 2000000) fail("bfsHalve: 状态爆炸");
        }
    }
    return -1;
}

static void testHalveArray() {
    // 1) 两个版本互相对拍：值取 2 的幂以内的整数，double 全程精确
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 40);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 1024);
        int r1 = Code03_MinimumOperationsToHalveArraySum::halveArray1(a);
        int r2 = Code03_MinimumOperationsToHalveArraySum::halveArray2(a);
        check(r1 == r2, "halveArray1/2 结果不一致");
        check(r1 == simulateHalve(a), "halveArray 与 multiset 模拟不一致");
    }

    // 2) 真暴力 BFS 验证贪心最优（小规模）
    for (int tc = 0; tc < 200; tc++) {
        int n = rnd(1, 5);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 32);
        int got = Code03_MinimumOperationsToHalveArraySum::halveArray2(a);
        int want = bfsHalve(a);
        check(got == want, "halveArray2 不是最少操作次数");
    }

    // 3) 边界：n = 100000，每个数取 1e7（题面上限），与 multiset 模拟交叉验证
    {
        const int N = 100000;
        vector<int> a(N, 10000000);
        int got2 = Code03_MinimumOperationsToHalveArraySum::halveArray2(a);
        int want = simulateHalve(a);
        check(got2 == want, "halveArray2: 100000 个 1e7 大边界不正确");
        cout << "  Code03 halveArray(n=100000) .... ok (" << got2 << ")\n";
    }

    // 4) 边界：n = 1，只剩一个数
    {
        vector<int> a{1};
        check(Code03_MinimumOperationsToHalveArraySum::halveArray1(a) == 1, "halveArray: 单元素 1");
        check(Code03_MinimumOperationsToHalveArraySum::halveArray2(a) == 1, "halveArray2: 单元素 1");
        vector<int> b{10000000};
        check(Code03_MinimumOperationsToHalveArraySum::halveArray2(b) == 1, "halveArray2: 单元素 1e7");
    }
    cout << "  Code03 halveArray 对拍+暴力 ..... ok\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testMergeKLists();
    testMaxCover();
    testHalveArray();

    cout << "all pass\n";
    return 0;
}
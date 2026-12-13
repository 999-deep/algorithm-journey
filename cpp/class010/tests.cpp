// ============================================================
// 第 010 集【入门】链表入门题目-合并两个有序链表  ·  tests
// 对拍：随机升序链表 + 排序暴力解交叉验证；大边界 2×100000 节点。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "MergeTwoLists.cpp"

#include <random>

using LL = MergeTwoLists::ListNode;
using Sol = MergeTwoLists::Solution;

// 由升序数组建链表（尾插，保持升序）
static LL *build(const vector<int> &v) {
	LL dummy(0);
	LL *tail = &dummy;
	for (int x : v) {
		tail->next = new LL(x);
		tail = tail->next;
	}
	return dummy.next;
}

// 取链表的值，同时做防环检查
static vector<int> toVec(LL *h, size_t limit) {
	vector<int> v;
	size_t step = 0;
	for (LL *p = h; p != nullptr; p = p->next) {
		if (++step > limit) {
			cout << "FAIL: cycle or too long\n";
			exit(1);
		}
		v.push_back(p->val);
	}
	return v;
}

static void freeList(LL *h) {
	while (h != nullptr) {
		LL *nxt = h->next;
		delete h;
		h = nxt;
	}
}

static vector<int> brute(vector<int> a, vector<int> b) {
	vector<int> all = a;
	all.insert(all.end(), b.begin(), b.end());
	sort(all.begin(), all.end());
	return all;
}

static void dump(const char *name, const vector<int> &v) {
	cout << "  " << name << "=";
	for (size_t i = 0; i < v.size() && i < 20; i++) cout << v[i] << ' ';
	if (v.size() > 20) cout << "...(" << v.size() << " items)";
	cout << "\n";
}

static void check(const vector<int> &a, const vector<int> &b, const string &tag) {
	LL *h1 = build(a);
	LL *h2 = build(b);
	LL *merged = Sol::mergeTwoLists(h1, h2);
	vector<int> got = toVec(merged, a.size() + b.size() + 5);
	vector<int> want = brute(a, b);
	if (got != want) {
		cout << "FAIL " << tag << "\n";
		dump("a", a);
		dump("b", b);
		dump("got", got);
		dump("want", want);
		exit(1);
	}
	// 合并结果必须复用原节点：释放一次即可，不重复 delete
	freeList(merged);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	// 1. 手写边界：空 + 空、空 + 非空、单点、全等值、完全交错、完全前后
	check({}, {}, "empty-empty");
	check({}, {0}, "empty-one");
	check({0}, {}, "one-empty");
	check({1, 2, 4}, {}, "left-only");
	check({}, {1, 3, 4}, "right-only");
	check({1}, {2}, "one-one");
	check({5, 5, 5}, {5, 5, 5}, "all-equal");
	check({1, 3, 5, 7}, {2, 4, 6, 8}, "interleave");
	check({1, 2, 3}, {4, 5, 6}, "left-first");
	check({4, 5, 6}, {1, 2, 3}, "right-first");
	check({-5, -3, 0}, {-4, -2, 9}, "negative");

	// 2. 随机对拍：长度 0..8，值域 -3..3（制造大量重复和相等分支）
	mt19937 rng(20261211);
	uniform_int_distribution<int> len(0, 8), val(-3, 3);
	for (int iter = 0; iter < 20000; iter++) {
		int n = len(rng), m = len(rng);
		vector<int> a(n), b(m);
		for (int &x : a) x = val(rng);
		for (int &x : b) x = val(rng);
		sort(a.begin(), a.end());
		sort(b.begin(), b.end());
		check(a, b, "random#" + to_string(iter));
	}

	// 3. 大边界：两条各 100000 节点的升序链表，总长 200000
	{
		const int N = 100000;
		vector<int> a(N), b(N);
		for (int i = 0; i < N; i++) {
			a[i] = i * 2;          // 偶数
			b[i] = i * 2 + 1;      // 奇数，完全交错
		}
		check(a, b, "big-interleave");
		// 值域压到很小，且保持升序：检验相等分支在大量数据下的正确性
		for (int i = 0; i < N; i++) {
			a[i] = i / 3;      // 每个值连续出现 3 次
			b[i] = (i + 5) / 3;
		}
		check(a, b, "big-duplicates");
	}

	cout << "all pass\n";
	return 0;
}
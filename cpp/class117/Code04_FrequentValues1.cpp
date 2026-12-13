// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  Code04_FrequentValues1
// 题目：出现次数最多的数有几个（对数器版本）
//   数组有序，每次询问 arr[l..r] 上出现次数最多的数出现了几次。
//   本文件 main 是原作者的「对数器」：随机生成 + 与暴力统计对拍。
// 题目链接：无（原始 java 只有对数器；正式提交版见 Code04_FrequentValues2）
// 原文件  ：src/class117/Code04_FrequentValues1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FrequentValues1.cpp -o Code04_1
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 出现次数最多的数有几个
// 给定一个长度为n的数组arr，该数组一定是有序的
// 一共有m次查询，每次查询arr[l~r]上出现次数最多的数有几个
// 对数器验证

struct Code04_FrequentValues1 {

	static const int MAXN = 100001;

	static const int LIMIT = 17;

	inline static int arr[MAXN];

	inline static int log2[MAXN];

	inline static int bucket[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int stmax[MAXN][LIMIT];

	static void build(int n) {
		// 题目给定的数值范围-100000 ~ +100000
		// 把arr[0]设置成不会到达的数字即可
		arr[0] = -23333333;
		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			if (arr[i - 1] != arr[i]) {
				right[cnt] = i - 1;
				left[++cnt] = i;
			}
			bucket[i] = cnt;
		}
		right[cnt] = n;
		log2[0] = -1;
		for (int i = 1; i <= cnt; i++) {
			log2[i] = log2[i >> 1] + 1;
			stmax[i][0] = right[i] - left[i] + 1;
		}
		for (int p = 1; p <= log2[cnt]; p++) {
			for (int i = 1; i + (1 << p) - 1 <= cnt; i++) {
				stmax[i][p] = max(stmax[i][p - 1], stmax[i + (1 << (p - 1))][p - 1]);
			}
		}
	}

	static int query(int l, int r) {
		if (l > r) {
			int tmp = l;
			l = r;
			r = tmp;
		}
		int lbucket = bucket[l];
		int rbucket = bucket[r];
		if (lbucket == rbucket) {
			return r - l + 1;
		}
		// a : 最左侧桶在此时l~r范围上的数字有几个
		// b : 最右侧桶在此时l~r范围上的数字有几个
		int a = right[lbucket] - l + 1, b = r - left[rbucket] + 1, c = 0;
		if (lbucket + 1 < rbucket) {
			int from = lbucket + 1, to = rbucket - 1, p = log2[to - from + 1];
			c = max(stmax[from][p], stmax[to - (1 << p) + 1][p]);
		}
		return max(max(a, b), c);
	}

	// 得到随机数组
	// 为了验证
	// 注意：Java 里是 Math.random()，这里换成 rand()，语义一致（随机 + 排序）
	static void randomArray(int n, int v) {
		for (int i = 1; i <= n; i++) {
			arr[i] = (int) (rand() % (2 * v)) - v;
		}
		sort(arr + 1, arr + n + 1);
	}

	// 暴力方法
	// 直接遍历统计词频
	// 为了验证
	// 注意：Java 用 HashMap，这里用 map，统计结果一致
	static int checkQuery(int l, int r) {
		if (l > r) {
			int tmp = l;
			l = r;
			r = tmp;
		}
		map<int, int> cnt;
		for (int i = l; i <= r; i++) {
			cnt[arr[i]]++;
		}
		int ans = 0;
		for (auto &kv : cnt) {
			ans = max(ans, kv.second);
		}
		return ans;
	}

};

#ifndef NO_MAIN
int main() {
	cout << "测试开始\n";
	int n = 10000;
	int v = 100;
	int m = 5000;
	Code04_FrequentValues1::randomArray(n, v);
	Code04_FrequentValues1::build(n);
	for (int i = 1, l, r; i <= m; i++) {
		l = (int) (rand() % n) + 1;
		r = (int) (rand() % n) + 1;
		if (Code04_FrequentValues1::query(l, r) != Code04_FrequentValues1::checkQuery(l, r)) {
			cout << "出错了!\n";
		}
	}
	cout << "测试结束\n";
	return 0;
}
#endif
// ============================================================
// 第 146 集【扩展】康托展开、约瑟夫环、完美洗牌  ·  Code05_PerfectShuffle
// 题目：完美洗牌算法（对数器验证，无公开题号）
//   给定数组 arr 和范围 arr[l..r]，范围长度为偶数 n = 2k，
//   把 arr[l1,l2,...,lk, r1,r2,...,rk] 调整成 arr[r1,l1,r2,l2,...,rk,lk]，
//   其他位置不动。要求时间 O(n)、额外空间 O(1)。
// 题目链接：（无，原 java 自带随机对数器）
// 原文件  ：src/class146/Code05_PerfectShuffle.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_PerfectShuffle.cpp -o Code05
// 说明    ：shuffle1 是申请额外空间的版本（对数器用），shuffle2 是完美洗牌正式方法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_PerfectShuffle {

	inline static mt19937 rng{ random_device{}() };

	// 申请额外空间的做法
	// 保证调整的范围是偶数长度
	// 为了测试
	static void shuffle1(vector<int>& arr, int l, int r) {
		int n = r - l + 1;
		vector<int> help(n);
		for (int l1 = l, r1 = (l + r) / 2 + 1, j = 0; j < n; l1++, r1++) {
			help[j++] = arr[r1];
			help[j++] = arr[l1];
		}
		for (int i = l, j = 0; j < n; i++, j++) {
			arr[i] = help[j];
		}
	}

	// 正式方法
	// 完美洗牌算法
	static const int MAXN = 20;

	inline static int start[MAXN];

	inline static int split[MAXN];

	inline static int size;

	// 保证调整的范围是偶数长度
	static void shuffle2(vector<int>& arr, int l, int r) {
		int n = r - l + 1;
		build(n);
		for (int i = size, m; n > 0;) {
			if (split[i] <= n) {
				m = (l + r) / 2;
				rotate(arr, l + split[i] / 2, m, m + split[i] / 2);
				circle(arr, l, l + split[i] - 1, i);
				l += split[i];
				n -= split[i];
			} else {
				i--;
			}
		}
	}

	static void build(int n) {
		size = 0;
		for (int s = 1, p = 2; p <= n; s *= 3, p = s * 3 - 1) {
			start[++size] = s;
			split[size] = p;
		}
	}

	static void rotate(vector<int>& arr, int l, int m, int r) {
		reverse(arr, l, m);
		reverse(arr, m + 1, r);
		reverse(arr, l, r);
	}

	static void reverse(vector<int>& arr, int l, int r) {
		while (l < r) {
			swap(arr, l++, r--);
		}
	}

	static void swap(vector<int>& arr, int i, int j) {
		int tmp = arr[i];
		arr[i] = arr[j];
		arr[j] = tmp;
	}

	static void circle(vector<int>& arr, int l, int r, int i) {
		for (int j = 1, init, cur, next, curv, nextv; j <= i; j++) {
			init = cur = l + start[j] - 1;
			next = to(cur, l, r);
			curv = arr[cur];
			while (next != init) {
				nextv = arr[next];
				arr[next] = curv;
				curv = nextv;
				cur = next;
				next = to(cur, l, r);
			}
			arr[init] = curv;
		}
	}

	static int to(int i, int l, int r) {
		if (i <= (l + r) >> 1) {
			return i + (i - l + 1);
		} else {
			return i - (r - i + 1);
		}
	}

	// 生成随机数组
	// 为了测试
	static vector<int> randomArray(int n, int v) {
		vector<int> ans(n);
		for (int i = 0; i < n; i++) {
			ans[i] = (int) (rng() % (unsigned) v);
		}
		return ans;
	}

	// 拷贝数组
	// 为了测试
	static vector<int> copyArray(const vector<int>& arr) {
		int n = (int) arr.size();
		vector<int> ans(n);
		for (int i = 0; i < n; i++) {
			ans[i] = arr[i];
		}
		return ans;
	}
};

#ifndef NO_MAIN
int main() {
	int n = 10000;
	int v = 100000;
	vector<int> arr1 = Code05_PerfectShuffle::randomArray(n, v);
	vector<int> arr2 = Code05_PerfectShuffle::copyArray(arr1);
	int test = 50000;
	cout << "测试开始" << endl;
	for (int i = 1, a, b, l, r; i <= test; i++) {
		a = (int) (Code05_PerfectShuffle::rng() % (unsigned) n);
		b = (int) (Code05_PerfectShuffle::rng() % (unsigned) n);
		l = min(a, b);
		r = max(a, b);
		if (((r - l + 1) & 1) == 0) {
			Code05_PerfectShuffle::shuffle1(arr1, l, r);
			Code05_PerfectShuffle::shuffle2(arr2, l, r);
		}
	}
	for (int i = 0; i < n; i++) {
		if (arr1[i] != arr2[i]) {
			cout << "出错了!" << endl;
		}
	}
	cout << "测试结束" << endl;
	return 0;
}
#endif
// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code02_SkylineLuogu
// 题目：天际线问题(洛谷测试)
//   读入若干行 left height right，输出轮廓的 "x h" 序列。
// 题目链接：https://www.luogu.com.cn/problem/P1904
// 原文件  ：src/class115/Code02_SkylineLuogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SkylineLuogu.cpp -o Code04
// 说明    ：ACM 模式，提交时把结构体名改成 Main 即可。
//           原 java 注释：这是输入输出处理效率很高的写法。
//           堆结构由自己实现。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SkylineLuogu {

	static const int MAXN = 20001;

	// 原 Java 是 int[MAXN][3]；C++ 用 std::array 才能整体排序（原生二维数组不可赋值）
	inline static array<int, 3> arr[MAXN];

	inline static int xsort[MAXN];

	inline static int height[MAXN];

	inline static int heap[MAXN][2];

	inline static int heapSize;

	static int prepare(int n) {
		int size = 0;
		for (int i = 0; i < n; i++) {
			xsort[++size] = arr[i][0];
			xsort[++size] = arr[i][1] - 1;
			xsort[++size] = arr[i][1];
		}
		sort(xsort + 1, xsort + size + 1);
		int m = 1;
		for (int i = 1; i <= size; i++) {
			if (xsort[m] != xsort[i]) {
				xsort[++m] = xsort[i];
			}
		}
		for (int i = 0; i < n; i++) {
			arr[i][0] = rank(m, arr[i][0]);
			arr[i][1] = rank(m, arr[i][1] - 1);
		}
		sort(arr, arr + n, [](const array<int, 3>& a, const array<int, 3>& b) {
			return a[0] < b[0];
		});
		for (int i = 1; i <= m; i++) {
			height[i] = 0;
		}
		return m;
	}

	static int rank(int n, int v) {
		int ans = 0;
		int l = 1, r = n, mid;
		while (l <= r) {
			mid = (l + r) >> 1;
			if (xsort[mid] >= v) {
				ans = mid;
				r = mid - 1;
			} else {
				l = mid + 1;
			}
		}
		return ans;
	}

	static void compute(int n, int m) {
		// 原版依赖静态变量初值为 0；这里显式清零，
		// 保证同一进程内可以反复调用（对拍需要），单次调用结果不变
		heapSize = 0;
		for (int i = 1, j = 0; i <= m; i++) {
			for (; j < n && arr[j][0] <= i; j++) {
				push(arr[j][2], arr[j][1]);
			}
			while (!isEmpty() && peekEnd() < i) {
				poll();
			}
			if (!isEmpty()) {
				height[i] = peekHeight();
			}
		}
	}

	static bool isEmpty() {
		return heapSize == 0;
	}

	static int peekHeight() {
		return heap[0][0];
	}

	static int peekEnd() {
		return heap[0][1];
	}

	static void push(int h, int e) {
		heap[heapSize][0] = h;
		heap[heapSize][1] = e;
		heapInsert(heapSize++);
	}

	static void poll() {
		swap(0, --heapSize);
		heapify(0);
	}

	static void heapInsert(int i) {
		while (heap[i][0] > heap[(i - 1) / 2][0]) {
			swap(i, (i - 1) / 2);
			i = (i - 1) / 2;
		}
	}

	static void heapify(int i) {
		int l = i * 2 + 1;
		while (l < heapSize) {
			int best = l + 1 < heapSize && heap[l + 1][0] > heap[l][0] ? l + 1 : l;
			best = heap[best][0] > heap[i][0] ? best : i;
			if (best == i) {
				break;
			}
			swap(best, i);
			i = best;
			l = i * 2 + 1;
		}
	}

	static void swap(int i, int j) {
		int a0 = heap[i][0], a1 = heap[i][1];
		heap[i][0] = heap[j][0];
		heap[i][1] = heap[j][1];
		heap[j][0] = a0;
		heap[j][1] = a1;
	}

// 为了对拍：main 里的完整输入输出逻辑收进成员函数 solve()，main 只负责调用。
	// 这样 tests.cpp（#define NO_MAIN）也能测到真正的读写流程。
	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		int n = 0;
		int left, high, right;
		while (cin >> left >> high >> right) {
			arr[n][0] = left;
			arr[n][2] = high;
			arr[n][1] = right;
			n++;
		}
		int m = prepare(n);
		compute(n, m);
		cout << xsort[1] << " " << height[1];
		for (int i = 2, pre = height[1]; i <= m; i++) {
			if (pre != height[i]) {
				cout << " " << xsort[i] << " " << height[i];
			}
			pre = height[i];
		}
		cout << "\n";
	}

};

#ifndef NO_MAIN
int main() {
	Code02_SkylineLuogu::solve();
	return 0;
}
#endif
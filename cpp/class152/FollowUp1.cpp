// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  FollowUp1
// FHQ-Treap实现普通有序表，不用词频压缩，数据加强的测试，java版
// 这个文件课上没有讲，测试数据加强了，而且有强制在线的要求
// 基本功能要求都是不变的，可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class152/FollowUp1.java（提交时类名改 Main）
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp1.cpp -o fu1
// 输入    ：第一行 n m；第二行 n 个初始数；之后 m 行 op x（x 要与 lastAns 异或）
// 输出    ：所有查询答案的异或和 ans
// ============================================================
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

using namespace std;

// 保留原 Java 类名
struct FollowUp1 {

	static const int MAXN = 2000001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static double priority[MAXN];

	// 静态数组统一在 init() 里清零，算法函数里不 memset
	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			priority[i] = 0.0;
		}
		cnt = 0;
		head = 0;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void split(int l, int r, int i, int num) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			if (key[i] <= num) {
				right[l] = i;
				split(i, r, right[i], num);
			} else {
				left[r] = i;
				split(l, i, left[i], num);
			}
			up(i);
		}
	}

	static int merge(int l, int r) {
		if (l == 0 || r == 0) {
			return l + r;
		}
		if (priority[l] >= priority[r]) {
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	static void add(int num) {
		split(0, 0, head, num);
		key[++cnt] = num;
		size[cnt] = 1;
		priority[cnt] = (double) rand() / RAND_MAX;
		head = merge(merge(right[0], cnt), left[0]);
	}

	static void remove(int num) {
		split(0, 0, head, num);
		int lm = right[0];
		int r = left[0];
		split(0, 0, lm, num - 1);
		int l = right[0];
		int m = left[0];
		head = merge(merge(l, merge(left[m], right[m])), r);
	}

	static int rank(int num) {
		split(0, 0, head, num - 1);
		int ans = size[right[0]] + 1;
		head = merge(right[0], left[0]);
		return ans;
	}

	static int index(int i, int x) {
		if (size[left[i]] >= x) {
			return index(left[i], x);
		} else if (size[left[i]] + 1 < x) {
			return index(right[i], x - size[left[i]] - 1);
		} else {
			return key[i];
		}
	}

	static int index(int x) {
		return index(head, x);
	}

	static int pre(int i, int num) {
		if (i == 0) {
			return INT_MIN;
		}
		if (key[i] >= num) {
			return pre(left[i], num);
		} else {
			return max(key[i], pre(right[i], num));
		}
	}

	static int pre(int num) {
		return pre(head, num);
	}

	static int post(int i, int num) {
		if (i == 0) {
			return INT_MAX;
		}
		if (key[i] <= num) {
			return post(right[i], num);
		} else {
			return min(key[i], post(left[i], num));
		}
	}

	static int post(int num) {
		return post(head, num);
	}

	static void solve(FILE* src = stdin, FILE* dst = stdout) {
		FastReader in(src);
		FastWriter out(dst);
		srand((unsigned) time(nullptr));
		int n = in.readInt();
		int m = in.readInt();
		for (int i = 1, num; i <= n; i++) {
			num = in.readInt();
			add(num);
		}
		int lastAns = 0;
		int ans = 0;
		for (int i = 1, op, x; i <= m; i++) {
			op = in.readInt();
			x = in.readInt() ^ lastAns;
			if (op == 1) {
				add(x);
			} else if (op == 2) {
				remove(x);
			} else if (op == 3) {
				lastAns = rank(x);
				ans ^= lastAns;
			} else if (op == 4) {
				lastAns = index(x);
				ans ^= lastAns;
			} else if (op == 5) {
				lastAns = pre(x);
				ans ^= lastAns;
			} else {
				lastAns = post(x);
				ans ^= lastAns;
			}
		}
		out.println(ans);
		out.flush();
	}

	// 快读
	struct FastReader {
		FILE* is;
		char inbuf[1024];
		int lenbuf = 0;
		int ptrbuf = 0;

		FastReader(FILE* f = stdin) : is(f), lenbuf(0), ptrbuf(0) {
		}

		int readByte() {
			if (lenbuf == -1) {
				return -1;
			}
			if (ptrbuf >= lenbuf) {
				ptrbuf = 0;
				lenbuf = (int) fread(inbuf, 1, 1024, is);
				if (lenbuf <= 0) {
					return -1;
				}
			}
			return (unsigned char) inbuf[ptrbuf++];
		}

		int readInt() {
			long long num = 0;
			int b;
			bool minus = false;
			while ((b = readByte()) != -1 && !((b >= '0' && b <= '9') || b == '-'))
				;
			if (b == '-') {
				minus = true;
				b = readByte();
			}
			while (true) {
				if (b >= '0' && b <= '9') {
					num = num * 10 + (b - '0');
				} else {
					return (int) (minus ? -num : num);
				}
				b = readByte();
			}
		}
	};

	// 快写
	struct FastWriter {
		static const int BUF_SIZE = 1 << 13;
		char buf[BUF_SIZE];
		FILE* os;
		int cur = 0;

		FastWriter(FILE* f = stdout) : os(f), cur(0) {
		}

		// 移植 bug 修正（2026-12-11）：原生成版缓冲写满时只调了 fflush(os)，
		// 没有把 buf 里的内容 fwrite 出去，缓冲满之后的数据会整体丢掉。
		// 这里改成「先把已缓冲的 cur 字节写出，再清零」，与 java 的 innerflush 一致。
		void write(char c) {
			if (cur == BUF_SIZE) {
				fwrite(buf, 1, (size_t) cur, os);
				cur = 0;
			}
			buf[cur++] = c;
		}

		void write(int num) {
			if (cur > BUF_SIZE - 12) {
				fwrite(buf, 1, (size_t) cur, os);
				cur = 0;
			}
			if (num == 0) {
				buf[cur++] = '0';
				return;
			}
			if (num < 0) {
				buf[cur++] = '-';
				num = -num;
			}
			char tmp[12];
			int len = 0;
			while (num > 0) {
				tmp[len++] = (char) ('0' + num % 10);
				num /= 10;
			}
			while (len > 0) {
				buf[cur++] = tmp[--len];
			}
		}

		void println(int num) {
			write(num);
			write('\n');
		}

		void flush() {
			fwrite(buf, 1, (size_t) cur, os);
			cur = 0;
			fflush(os);
		}
	};
};

#ifndef NO_MAIN
int main() {
	FollowUp1::init();
	FollowUp1::solve();
	return 0;
}
#endif
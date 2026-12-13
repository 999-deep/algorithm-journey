// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code03_TextEditor1
// 文本编辑器，FHQ-Treap实现区间移动，java版本（洛谷 P4008「文本编辑器」）
// 一开始文本为空，光标在文本开头，也就是1位置，请实现如下6种操作
// Move k     : 将光标移动到第k个字符之后，操作保证光标不会到非法位置
// Insert n s : 在光标处插入长度为n的字符串s，光标位置不变
// Delete n   : 删除光标后的n个字符，光标位置不变，操作保证有足够字符
// Get n      : 输出光标后的n个字符，光标位置不变，操作保证有足够字符
// Prev       : 光标前移一个字符，操作保证光标不会到非法位置
// Next       : 光标后移一个字符，操作保证光标不会到非法位置
// Insert操作时，字符串s中ASCII码在[32,126]范围上的字符一定有n个，其他字符请过滤掉
// 测试链接 : https://www.luogu.com.cn/problem/P4008
// 提交以下的code，提交时请把类名改成"Main"
// java实现的逻辑一定是正确的，但是内存占用过大，无法通过测试用例
// 因为这道题只考虑C++能通过的空间标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code03_TextEditor2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
// 讲解172，讲解块状链表时，本题又讲了一遍，分块的方法，可以通过所有测试用例
// 原文件  ：src/class152/Code03_TextEditor1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TextEditor1.cpp -o c03a
//           （2e6 个节点递归较深，建议加 -Wl,--stack,268435456）
// 移植说明：java 的 InputStream/PrintWriter 换成 FILE*，solve(src, dst) 带默认参数，
//           这样 tests.cpp 可以用临时文件端到端验证；main 走默认的 stdin/stdout。
// ============================================================
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// 保留原 Java 类名，类写成 struct，字段全 public
struct Code03_TextEditor1 {

	static const int MAXN = 2000001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static char key[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static double priority[MAXN];

	inline static char ans[MAXN];

	inline static int ansi;

	// 静态数组统一在 init() 里清零，算法函数里不 memset。
	// 只清 [0, cnt]：节点编号顺序发放，cnt 之后的格子一定还是 0。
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
		ansi = 0;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void split(int l, int r, int i, int rank) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			if (size[left[i]] + 1 <= rank) {
				right[l] = i;
				split(i, r, right[i], rank - size[left[i]] - 1);
			} else {
				left[r] = i;
				split(l, i, left[i], rank);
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

	static void inorder(int i) {
		if (i != 0) {
			inorder(left[i]);
			ans[++ansi] = key[i];
			inorder(right[i]);
		}
	}

	static void solve(FILE* src = stdin, FILE* dst = stdout) {
		FastReader in(src);
		srand((unsigned) time(nullptr));
		int n = in.nextInt();
		int pos = 0;
		string op;
		int x;
		for (int i = 1; i <= n; i++) {
			op = in.nextString();
			if (op == "Prev") {
				pos--;
			} else if (op == "Next") {
				pos++;
			} else if (op == "Move") {
				pos = in.nextInt();
			} else if (op == "Delete") {
				x = in.nextInt();
				split(0, 0, head, pos + x);
				int r = left[0];
				int lm = right[0];
				left[0] = right[0] = 0;
				split(0, 0, lm, pos);
				int l = right[0];
				left[0] = right[0] = 0;
				head = merge(l, r);
			} else if (op == "Insert") {
				x = in.nextInt();
				split(0, 0, head, pos);
				int l = right[0];
				int r = left[0];
				left[0] = right[0] = 0;
				for (int j = 1; j <= x; j++) {
					key[++cnt] = in.nextChar();
					size[cnt] = 1;
					priority[cnt] = (double) rand() / RAND_MAX;
					l = merge(l, cnt);
				}
				head = merge(l, r);
			} else {
				x = in.nextInt();
				split(0, 0, head, pos + x);
				int r = left[0];
				int lm = right[0];
				left[0] = right[0] = 0;
				split(0, 0, lm, pos);
				int l = right[0];
				int m = left[0];
				left[0] = right[0] = 0;
				ansi = 0;
				inorder(m);
				head = merge(merge(l, m), r);
				// java 里是 out.print((char) ans[j]) 逐个输出，等价于一次写出 ans[1..ansi]
				fwrite(ans + 1, 1, (size_t) ansi, dst);
				fputc('\n', dst);
			}
		}
		fflush(dst);
	}

	// 读写工具类
	struct FastReader {
		static const int BUFFER_SIZE = 1 << 16;
		FILE* in;
		unsigned char buffer[BUFFER_SIZE];
		int ptr, len;

		FastReader(FILE* f = stdin) : in(f), ptr(0), len(0) {
		}

		bool hasNextByte() {
			if (ptr < len)
				return true;
			ptr = 0;
			len = (int) fread(buffer, 1, BUFFER_SIZE, in);
			return len > 0;
		}

		// java 版返回 byte，EOF 用 -1，这里用 int 回传保持同一语义
		int readByte() {
			if (!hasNextByte())
				return -1;
			return buffer[ptr++];
		}

		char nextChar() {
			int c;
			do {
				c = readByte();
				if (c == -1)
					return 0;
			} while (c < 32 || c > 126);
			return (char) c;
		}

		string nextString() {
			int b = readByte();
			while (isWhitespace(b)) {
				b = readByte();
			}
			string sb;
			sb.reserve(1000);
			while (!isWhitespace(b) && b != -1) {
				sb.append(1, (char) b);
				b = readByte();
			}
			return sb;
		}

		int nextInt() {
			int num = 0;
			int b = readByte();
			while (isWhitespace(b))
				b = readByte();
			bool minus = false;
			if (b == '-') {
				minus = true;
				b = readByte();
			}
			while (!isWhitespace(b) && b != -1) {
				num = num * 10 + (b - '0');
				b = readByte();
			}
			return minus ? -num : num;
		}

		bool isWhitespace(int b) {
			return b == ' ' || b == '\n' || b == '\r' || b == '\t';
		}
	};
};

#ifndef NO_MAIN
int main() {
	Code03_TextEditor1::init();
	Code03_TextEditor1::solve();
	return 0;
}
#endif
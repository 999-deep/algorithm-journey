// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code09_ExclusiveOR
// 题目：异或关系（UVA 12232 / HDU 3234）
//   n 个数（编号 0 ~ n-1），m 个操作：
//   I x v        : 声明 value[x] = v（读入是 2 个数）
//   I x y v      : 声明 value[x] ^ value[y] = v（读入是 3 个数）
//   Q k a1..ak   : 查询这 k 个数异或起来的值，推不出打印 I don't know.
//   声明出现矛盾时打印 The first s facts are conflicting.（s 为声明序号），之后不再处理。
//   1 <= n <= 20000，1 <= m <= 40000，1 <= k <= 15，多组数据以 "0 0" 结尾。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=3234
//          https://www.luogu.com.cn/problem/UVA12232
// 原文件  ：src/class156/Code09_ExclusiveOR.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_ExclusiveOR.cpp -o Code09
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// 异或关系
// 一共n个数，编号0 ~ n-1，实现如下三种类型的操作，一共调用m次
// I x v        : 声明 第x个数 = v
// I x y v      : 声明 第x个数 ^ 第y个数 = v
// Q k a1 .. ak : 查询 一共k个数，编号为a1 .. ak，这些数字异或起来的值是多少
// 对每个Q的操作打印答案，如果根据之前的声明无法推出答案，打印"I don't know."
// 如果处理到第s条声明，发现了矛盾，打印"The first s facts are conflicting."
// 注意只有声明操作出现，s才会增加，查询操作不占用声明操作的计数
// 发现矛盾之后，所有的操作都不再处理，更多的细节可以打开测试链接查看题目
// 1 <= n <= 20000    1 <= m <= 40000    1 <= k <= 15
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=3234
// 测试链接 : https://www.luogu.com.cn/problem/UVA12232
// 测试链接 : https://vjudge.net/problem/UVA-12232
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 不涉及（本文件用的是 father[lf] = rf 直接挂），没有改名问题；
// 3) 原 FastReader 用 InputStream + byte[1<<16] 缓冲，这里换成 std::cin.read 填同一个缓冲区，
//    方法名 read / fillBuffer / skipWhiteSpace / readLine / next / nextInt / numbers 全部保留；
//    原 byte 换成 int（返回值要能表示 -1，避免 C++ char 有无符号的坑）；
// 4) 判定「I 后面是 2 个数还是 3 个数」靠 numbers() 里的 size 字段，与 java 完全一致；
// 5) n 号节点是「虚拟的地（value = 0）」，所以 father/exclu 要开到 n，init 里 0~n 全清。
struct Code09_ExclusiveOR {

	static const int MAXN = 20002;
	static const int MAXK = 21;

	int t, n, m;
	bool conflict;
	int cnti;

	std::vector<int> father;
	std::vector<int> exclu;

	std::vector<int> nums;
	std::vector<int> fas;

	// 原 prepare()
	void prepare() {
		conflict = false;
		cnti = 0;
		for (int i = 0; i <= n; i++) {
			father[i] = i;
			exclu[i] = 0;
		}
	}

	void init(int n_) {
		n = n_;
		father.assign(n + 1, 0);
		exclu.assign(n + 1, 0);
		nums.assign(MAXK, 0);
		fas.assign(MAXK, 0);
		prepare();
	}

	int find(int i) {
		if (i != father[i]) {
			int tmp = father[i];
			father[i] = find(tmp);
			exclu[i] ^= exclu[tmp];
		}
		return father[i];
	}

	bool opi(int l, int r, int v) {
		cnti++;
		int lf = find(l), rf = find(r);
		if (lf == rf) {
			if ((exclu[l] ^ exclu[r]) != v) {
				conflict = true;
				return false;
			}
		} else {
			if (lf == n) {
				lf = rf;
				rf = n;
			}
			father[lf] = rf;
			exclu[lf] = exclu[r] ^ exclu[l] ^ v;
		}
		return true;
	}

	int opq(int k) {
		int ans = 0;
		for (int i = 1, fa; i <= k; i++) {
			fa = find(nums[i]);
			ans ^= exclu[nums[i]];
			fas[i] = fa;
		}
		std::sort(fas.begin() + 1, fas.begin() + k + 1);
		for (int l = 1, r = 1; l <= k; l = ++r) {
			while (r + 1 <= k && fas[r + 1] == fas[l]) {
				r++;
			}
			if ((r - l + 1) % 2 != 0 && fas[l] != n) {
				return -1;
			}
		}
		return ans;
	}

	// 读写工具类（原 java 的内部类 FastReader，这里原样搬过来）
	struct FastReader {

		static const int BUFFER_SIZE = 1 << 16;

		std::vector<char> buffer;
		int pointer, bytesRead;

		int a;
		int b;
		int c;
		int size;

		FastReader() : buffer(BUFFER_SIZE), pointer(0), bytesRead(0), a(0), b(0), c(0), size(0) {
		}

		int read() {
			if (pointer >= bytesRead) {
				fillBuffer();
				if (bytesRead <= 0) {
					return -1;
				}
			}
			return (unsigned char) buffer[pointer++];
		}

		void fillBuffer() {
			std::cin.read(buffer.data(), BUFFER_SIZE);
			bytesRead = (int) std::cin.gcount();
			pointer = 0;
		}

		void skipWhiteSpace() {
			int c;
			while ((c = read()) != -1) {
				if (c > ' ') {
					pointer--;
					break;
				}
			}
		}

		// 读到行尾（原版返回值可能为 null，这里用空串表示"这一行没有内容"）
		std::string readLine() {
			std::string sb;
			while (true) {
				int c = read();
				if (c == -1 || c == '\n') {
					break;
				}
				if (c == '\r') {
					int nextc = read();
					if (nextc != '\n') {
						pointer--;
					}
					break;
				}
				sb.push_back((char) c);
			}
			return sb;
		}

		std::string next() {
			skipWhiteSpace();
			std::string sb;
			int c = read();
			while (c != -1 && c > ' ') {
				sb.push_back((char) c);
				c = read();
			}
			return sb;
		}

		int nextInt() {
			skipWhiteSpace();
			bool negative = false;
			int result = 0;
			int c = read();
			if (c == '-') {
				negative = true;
				c = read();
			}
			while (c >= '0' && c <= '9') {
				result = result * 10 + (c - '0');
				c = read();
			}
			if (c != -1 && c > ' ') {
				pointer--;
			}
			return negative ? -result : result;
		}

		// 把当前行剩下的数字解析到 a / b / c，个数放进 size（最多 3 个）
		void numbers() {
			a = b = c = size = 0;
			std::string line = readLine();
			int vals[3] = { 0, 0, 0 };
			int cnt = 0;
			size_t i = 0;
			while (i < line.size() && cnt < 3) {
				while (i < line.size() && line[i] <= ' ') {
					i++;
				}
				if (i >= line.size()) {
					break;
				}
				int sign = 1;
				if (line[i] == '-') {
					sign = -1;
					i++;
				}
				int v = 0;
				while (i < line.size() && line[i] >= '0' && line[i] <= '9') {
					v = v * 10 + (line[i] - '0');
					i++;
				}
				vals[cnt++] = sign * v;
				while (i < line.size() && line[i] > ' ') {
					i++;
				}
			}
			size = cnt;
			if (size >= 1) {
				a = vals[0];
			}
			if (size >= 2) {
				b = vals[1];
			}
			if (size >= 3) {
				c = vals[2];
			}
		}

		void close() {
		}

	};

	// 对应原 Java 的 main：多组 n m 直到 "0 0"，每组先打印 "Case x:"，末尾空行
	void solve() {
		FastReader in;
		t = 0;
		int n0 = in.nextInt();
		int m0 = in.nextInt();
		while (n0 != 0 || m0 != 0) {
			m = m0;
			init(n0);
			std::cout << "Case " << (++t) << ":" << '\n';
			for (int i = 1; i <= m; i++) {
				std::string op = in.next();
				if (op == "I") {
					int l, r, v;
					in.numbers();
					if (!conflict) {
						if (in.size == 2) {
							l = in.a;
							r = n;
							v = in.b;
						} else {
							l = in.a;
							r = in.b;
							v = in.c;
						}
						if (!opi(l, r, v)) {
							std::cout << "The first " << cnti << " facts are conflicting." << '\n';
						}
					}
				} else {
					int k = in.nextInt();
					for (int j = 1; j <= k; j++) {
						nums[j] = in.nextInt();
					}
					if (!conflict) {
						int ans = opq(k);
						if (ans == -1) {
							std::cout << "I don't know." << '\n';
						} else {
							std::cout << ans << '\n';
						}
					}
				}
			}
			std::cout << '\n';
			n0 = in.nextInt();
			m0 = in.nextInt();
		}
	}

};

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	Code09_ExclusiveOR o;
	o.solve();
	return 0;
}
#endif
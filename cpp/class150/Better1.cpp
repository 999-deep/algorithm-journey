// ============================================================
// 第 150 集【扩展】有序表专题3-替罪羊树  ·  Better1
// 题目：普通平衡树（数据加强版）（洛谷 P6136）
//   六个操作同 P3369，但强制在线：读入的 x 要先 x ^= lastAns，
//   n、m <= 10^5，最后输出所有询问答案的异或和。
//   本文件是「不做词频压缩」的替罪羊树：每个值占一个节点，删除只是标记死亡。
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class150/Better1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Better1.cpp -o Better1
// 提交时把结构体名改成 Main（原 java 注释也是这么写的）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 替罪羊树的更好实现，java版
// 本文件是不做词频压缩的替罪羊树实现，并且数据经过了加强
// 本节课的视频，做了重要更新，补充了很多说明
// 介绍了我设计的替罪羊树，对比经典的替罪羊树，有哪些独特性和便利性
// 说明了我设计的替罪羊树和经典替罪羊树，复杂度是一样的
// 注意如下实现中的注释文字
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Better1 {

	static const int MAXN = 2000001;

	inline static int cntn;
	inline static int root;
	inline static int key[MAXN];
	inline static int ls[MAXN];
	inline static int rs[MAXN];

	// 节点是否存活，删掉就算死亡
	inline static bool alive[MAXN];

	// 子树的存活节点数量
	inline static int aliveSiz[MAXN];

	inline static double ALPHA = 0.7;
	inline static int top;
	inline static int father;
	inline static int side;
	inline static int collect[MAXN];
	inline static int collectSiz;

	static int init(int num) {
		key[++cntn] = num;
		ls[cntn] = rs[cntn] = 0;
		alive[cntn] = true;
		aliveSiz[cntn] = 1;
		return cntn;
	}

	// 汇总存活节点数量
	static void up(int i) {
		aliveSiz[i] = (alive[i] ? 1 : 0) + aliveSiz[ls[i]] + aliveSiz[rs[i]];
	}

	static void inorder(int i) {
		// 增加剪枝：整棵树上没有存活节点也跳过
		if (i != 0 && aliveSiz[i] != 0) {
			inorder(ls[i]);
			if (alive[i]) {
				collect[++collectSiz] = i;
			}
			inorder(rs[i]);
		}
	}

	static int build(int l, int r) {
		if (l > r) {
			return 0;
		}
		int m = (l + r) / 2;
		int h = collect[m];
		ls[h] = build(l, m - 1);
		rs[h] = build(m + 1, r);
		up(h);
		return h;
	}

	static void rebuild() {
		if (top != 0) {
			collectSiz = 0;
			inorder(top);
			int newRoot = build(1, collectSiz);
			if (father == 0) {
				root = newRoot;
			} else if (side == 1) {
				ls[father] = newRoot;
			} else {
				rs[father] = newRoot;
			}
		}
	}

	static bool balance(int i) {
		return ALPHA * aliveSiz[i] >= std::max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
	}

	// 返回头节点编号
	static int add(int i, int f, int s, int num) {
		// 增加剪枝：整棵树上没有存活节点就算空树
		if (i == 0 || aliveSiz[i] == 0) {
			return init(num);
		}
		if (num <= key[i]) {
			ls[i] = add(ls[i], i, 1, num);
		} else {
			rs[i] = add(rs[i], i, 2, num);
		}
		up(i);
		if (!balance(i)) {
			top = i;
			father = f;
			side = s;
		}
		return i;
	}

	static void add(int num) {
		top = father = side = 0;
		root = add(root, 0, 0, num);
		rebuild();
	}

	static int small(int i, int num) {
		// 增加剪枝：整棵树上没有存活节点，就算空树
		if (i == 0 || aliveSiz[i] == 0) {
			return 0;
		}
		if (num <= key[i]) {
			return small(ls[i], num);
		} else {
			return aliveSiz[ls[i]] + (alive[i] ? 1 : 0) + small(rs[i], num);
		}
	}

	static int rank(int num) {
		return small(root, num) + 1;
	}

	static int index(int i, int x) {
		if (x <= aliveSiz[ls[i]]) {
			return index(ls[i], x);
		} else {
			int less = aliveSiz[ls[i]] + (alive[i] ? 1 : 0);
			if (less < x) {
				return index(rs[i], x - less);
			}
		}
		return key[i];
	}

	static int index(int x) {
		return index(root, x);
	}

	static int pre(int num) {
		int kth = rank(num);
		if (kth == 1) {
			return INT_MIN;
		} else {
			return index(kth - 1);
		}
	}

	static int post(int num) {
		int kth = rank(num + 1);
		if (kth == aliveSiz[root] + 1) {
			return INT_MAX;
		} else {
			return index(kth);
		}
	}

	// 注意remove方法
	// 因为替罪羊树会重构，所以值相同的一批节点，重构时假设选出的头为h
	// 那么这批节点，有可能在h的左侧，也有可能在h的右侧
	// 所以删除时，如果h已经被删，还要继续寻找其他key值相同的节点
	// 此时只根据key值的大小关系，方向无法确定是左还是右
	// 所以先求出目标的排名，再按排名删除，这样移动方向是确定的
	static void remove(int i, int f, int s, int rank) {
		int lsiz = aliveSiz[ls[i]];
		if (rank <= lsiz) {
			remove(ls[i], i, 1, rank);
		} else {
			int cur = alive[i] ? 1 : 0;
			if (alive[i] && rank == lsiz + cur) {
				alive[i] = false;
			} else {
				remove(rs[i], i, 2, rank - lsiz - cur);
			}
		}
		up(i);
		if (!balance(i)) {
			top = i;
			father = f;
			side = s;
		}
	}

	static void remove(int num) {
		int rank1 = rank(num);
		int rank2 = rank(num + 1);
		if (rank1 != rank2) {
			top = father = side = 0;
			remove(root, 0, 0, rank1);
			rebuild();
		}
	}

	// 读写工具类
	// 原 Java 是 1<<16 字节缓冲的 FastReader，这里逐字节等价搬过来
	struct FastReader {

		// 原 Java 是 byte[]，C++ 里不能叫 byte（C++17 有 std::byte），用 unsigned char
		unsigned char buffer[1 << 16];
		int ptr = 0, len = 0;
		FILE *in;

		FastReader(FILE *in) : in(in) {}

		int readByte() {
			if (ptr >= len) {
				len = (int) fread(buffer, 1, sizeof(buffer), in);
				ptr = 0;
				if (len <= 0)
					return -1;
			}
			return (int) buffer[ptr++];
		}

		int nextInt() {
			int c;
			do {
				c = readByte();
			} while (c <= ' ' && c != -1);
			bool neg = false;
			if (c == '-') {
				neg = true;
				c = readByte();
			}
			int val = 0;
			while (c > ' ' && c != -1) {
				val = val * 10 + (c - '0');
				c = readByte();
			}
			return neg ? -val : val;
		}
	};
};

#ifndef NO_MAIN
int main() {
	Better1::FastReader in(stdin);
	int n = in.nextInt();
	int m = in.nextInt();
	for (int i = 1, num; i <= n; i++) {
		num = in.nextInt();
		Better1::add(num);
	}
	int lastAns = 0;
	int ans = 0;
	for (int i = 1, op, x; i <= m; i++) {
		op = in.nextInt();
		x = in.nextInt();
		x ^= lastAns;
		if (op == 1) {
			Better1::add(x);
		} else if (op == 2) {
			Better1::remove(x);
		} else if (op == 3) {
			lastAns = Better1::rank(x);
			ans ^= lastAns;
		} else if (op == 4) {
			lastAns = Better1::index(x);
			ans ^= lastAns;
		} else if (op == 5) {
			lastAns = Better1::pre(x);
			ans ^= lastAns;
		} else {
			lastAns = Better1::post(x);
			ans ^= lastAns;
		}
	}
	printf("%d\n", ans);
	return 0;
}
#endif
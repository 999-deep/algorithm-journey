// ============================================================
// 第 150 集【扩展】有序表专题3-替罪羊树  ·  Better2
// 题目：普通平衡树（数据加强版）（洛谷 P6136）—— 同一份算法的 C++ 版写法
//   六个操作同 P3369，强制在线（x ^= lastAns），n、m <= 10^5，
//   输出所有询问答案的异或和。不做词频压缩，删除只打死亡标记。
// 题目链接：https://www.luogu.com.cn/problem/P6136
// 原文件  ：src/class150/Better2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Better2.cpp -o Better2
// 提交时把结构体名改成 Main
// ------------------------------------------------------------
// 说明：原 java 文件里这份 C++ 代码是「整体被 // 注释掉」的状态（课上发的
// 就是一份注释稿）。这里把它还原成可编译的结构体成员：变量名 key / ls /
// rs / alive / aliveSiz、方法名 init / up / inorder / build / rebuild /
// balance / add / small / getRank / index / pre / post / remove 一律照
// 原样保留，注释也照原样保留。逻辑与 Better1 完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 替罪羊树的更好实现，C++版
// 本文件是不做词频压缩的替罪羊树实现，并且数据经过了加强
// 本节课的视频，做了重要更新，补充了很多说明
// 介绍了我设计的替罪羊树，对比经典的替罪羊树，有哪些独特性和便利性
// 说明了我设计的替罪羊树和经典替罪羊树，复杂度是一样的
// 注意如下实现中的注释文字
// 测试链接 : https://www.luogu.com.cn/problem/P6136
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

// 保留原 Java 类名
struct Better2 {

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
		return ALPHA * aliveSiz[i] >= max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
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

	static int getRank(int num) {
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
		int kth = getRank(num);
		if (kth == 1) {
			return INT_MIN;
		} else {
			return index(kth - 1);
		}
	}

	static int post(int num) {
		int kth = getRank(num + 1);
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
		int rank1 = getRank(num);
		int rank2 = getRank(num + 1);
		if (rank1 != rank2) {
			top = father = side = 0;
			remove(root, 0, 0, rank1);
			rebuild();
		}
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, m;
	cin >> n >> m;
	for (int i = 1, num; i <= n; i++) {
		cin >> num;
		Better2::add(num);
	}
	int lastAns = 0;
	int ans = 0;
	for (int i = 1, op, x; i <= m; i++) {
		cin >> op >> x;
		x ^= lastAns;
		if (op == 1) {
			Better2::add(x);
		} else if (op == 2) {
			Better2::remove(x);
		} else if (op == 3) {
			lastAns = Better2::getRank(x);
			ans ^= lastAns;
		} else if (op == 4) {
			lastAns = Better2::index(x);
			ans ^= lastAns;
		} else if (op == 5) {
			lastAns = Better2::pre(x);
			ans ^= lastAns;
		} else {
			lastAns = Better2::post(x);
			ans ^= lastAns;
		}
	}
	cout << ans << "\n";
	return 0;
}
#endif
// 线段树套平衡树，java版
// 给定一个长度为n的数组arr，下标1~n，每条操作都是如下5种类型中的一种，一共进行m次操作
// 操作 1 x y z : 查询数字z在arr[x..y]中的排名
// 操作 2 x y z : 查询arr[x..y]中排第z名的数字
// 操作 3 x y   : arr中x位置的数字改成y
// 操作 4 x y z : 查询数字z在arr[x..y]中的前驱，不存在返回-2147483647
// 操作 5 x y z : 查询数字z在arr[x..y]中的后继，不存在返回+2147483647
// 1 <= n、m <= 2 * 10^5
// 数组中的值永远在[0, 10^8]范围内
// 测试链接 : https://www.luogu.com.cn/problem/P3380
// 线段树套平衡树不是正解，操作2的复杂度较高，正解是题目4的实现
// 加上是java实现，常数较大，无法通过
// 想通过用C++实现，本节课Code03_SegmentWithBalanced2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++17 移植说明：
// 1. 外层是下标线段树（节点 i 对应一棵替罪羊树 root[i]），内层替罪羊树维护该段的值域，
//    与 Java 版逐行对应：insert 1 个节点、删除只打 alive 标记、重建复用节点。
// 2. 递归深度：外层线段树 O(log n)，内层替罪羊树高度 O(log n)，最坏 ~2 * 18 层，不用改迭代。
// 3. INF 用 INT_MAX，-INF 就是 -INT_MAX（= -2147483647），和题面要求的哨兵值一致。

#include <cstdio>
#include <cstdlib>
#include <climits>
#include <algorithm>

const int MAXN = 200001;
const int MAXT = MAXN * 40;
const int INF = INT_MAX;
int n, m;
int arr[MAXN];

// 替罪羊树的节点计数
int cntn;

// 线段树维护的替罪羊树根节点编号
int root[MAXN << 2];

// 替罪羊树，讲解150
int key[MAXT];
int ls[MAXT];
int rs[MAXT];
bool alive[MAXT];
int aliveSiz[MAXT];

const double ALPHA = 0.7;
int top;
int father;
int side;
int collect[MAXN];
int collectSiz;

// 初始化替罪羊树的节点，返回节点编号
int init(int num) {
	key[++cntn] = num;
	ls[cntn] = rs[cntn] = 0;
	alive[cntn] = true;
	aliveSiz[cntn] = 1;
	return cntn;
}

// 汇总存活节点信息
void up(int i) {
	aliveSiz[i] = (alive[i] ? 1 : 0) + aliveSiz[ls[i]] + aliveSiz[rs[i]];
}

// 替罪羊树判断平衡
bool balance(int i) {
	return ALPHA * aliveSiz[i] >= std::max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
}

// 中序遍历收集不平衡子树的存活节点
void inorder(int i) {
	if (i != 0 && aliveSiz[i] != 0) {
		inorder(ls[i]);
		if (alive[i]) {
			collect[++collectSiz] = i;
		}
		inorder(rs[i]);
	}
}

// 替罪羊树建树
int build(int l, int r) {
	if (l > r) {
		return 0;
	}
	int mid = (l + r) / 2;
	int h = collect[mid];
	ls[h] = build(l, mid - 1);
	rs[h] = build(mid + 1, r);
	up(h);
	return h;
}

// 替罪羊树上，加入数字num，返回头节点编号
int treeAdd(int i, int f, int s, int num) {
	if (i == 0 || aliveSiz[i] == 0) {
		return init(num);
	}
	if (num <= key[i]) {
		ls[i] = treeAdd(ls[i], i, 1, num);
	} else {
		rs[i] = treeAdd(rs[i], i, 2, num);
	}
	up(i);
	if (!balance(i)) {
		top = i;
		father = f;
		side = s;
	}
	return i;
}

// 替罪羊树上，查询<num的数字个数
int treeSmall(int i, int num) {
	if (i == 0 || aliveSiz[i] == 0) {
		return 0;
	}
	if (num <= key[i]) {
		return treeSmall(ls[i], num);
	} else {
		return aliveSiz[ls[i]] + (alive[i] ? 1 : 0) + treeSmall(rs[i], num);
	}
}

// 替罪羊树上，查询第x小的数字
int treeIndex(int i, int x) {
	if (x <= aliveSiz[ls[i]]) {
		return treeIndex(ls[i], x);
	} else {
		int less = aliveSiz[ls[i]] + (alive[i] ? 1 : 0);
		if (less < x) {
			return treeIndex(rs[i], x - less);
		}
	}
	return key[i];
}

// 替罪羊树上，删除排名是rank的数字
void treeRemove(int i, int f, int s, int rank) {
	int lsiz = aliveSiz[ls[i]];
	if (rank <= lsiz) {
		treeRemove(ls[i], i, 1, rank);
	} else {
		int cur = alive[i] ? 1 : 0;
		if (alive[i] && rank == lsiz + cur) {
			alive[i] = false;
		} else {
			treeRemove(rs[i], i, 2, rank - lsiz - cur);
		}
	}
	up(i);
	if (!balance(i)) {
		top = i;
		father = f;
		side = s;
	}
}

// 替罪羊树的局部重构，如果整棵树换头，则修改root[version]
void rebuild(int version) {
	if (top != 0) {
		collectSiz = 0;
		inorder(top);
		int newRoot = build(1, collectSiz);
		if (father == 0) {
			root[version] = newRoot;
		} else if (side == 1) {
			ls[father] = newRoot;
		} else {
			rs[father] = newRoot;
		}
	}
}

// 内层替罪羊树，版本是version，头节点是root[version]，加入数字num
void innerAdd(int version, int num) {
	top = father = side = 0;
	root[version] = treeAdd(root[version], 0, 0, num);
	rebuild(version);
}

// 内层替罪羊树，版本是version，头节点是root[version]，查询num的排名
int innerRank(int version, int num) {
	return treeSmall(root[version], num) + 1;
}

// 内层替罪羊树，版本是version，头节点是root[version]，删除数字num
void innerRemove(int version, int num) {
	int rank1 = innerRank(version, num);
	int rank2 = innerRank(version, num + 1);
	if (rank1 != rank2) {
		top = father = side = 0;
		treeRemove(root[version], 0, 0, rank1);
		rebuild(version);
	}
}

// 内层替罪羊树，版本是version，头节点是root[version]，查询num的前驱
int innerPre(int version, int num) {
	int rank = innerRank(version, num);
	if (rank == 1) {
		return -INF;
	} else {
		return treeIndex(root[version], rank - 1);
	}
}

// 内层替罪羊树，版本是version，头节点是root[version]，查询num的后继
int innerPost(int version, int num) {
	int rank = innerRank(version, num + 1);
	if (rank == aliveSiz[root[version]] + 1) {
		return INF;
	} else {
		return treeIndex(root[version], rank);
	}
}

// 外层线段树
void add(int jobi, int jobv, int l, int r, int i) {
	innerAdd(i, jobv);
	if (l < r) {
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			add(jobi, jobv, l, mid, i << 1);
		} else {
			add(jobi, jobv, mid + 1, r, i << 1 | 1);
		}
	}
}

// 外层线段树
void update(int jobi, int jobv, int l, int r, int i) {
	innerRemove(i, arr[jobi]);
	innerAdd(i, jobv);
	if (l < r) {
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			update(jobi, jobv, l, mid, i << 1);
		} else {
			update(jobi, jobv, mid + 1, r, i << 1 | 1);
		}
	}
}

// 外层线段树
int small(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return treeSmall(root[i], jobv);
	}
	int mid = (l + r) >> 1;
	int ans = 0;
	if (jobl <= mid) {
		ans += small(jobl, jobr, jobv, l, mid, i << 1);
	}
	if (jobr > mid) {
		ans += small(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
	}
	return ans;
}

// 外层线段树
int number(int jobl, int jobr, int jobk) {
	int l = 0, r = 100000000, mid, ans = 0;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (small(jobl, jobr, mid + 1, 1, n, 1) + 1 > jobk) {
			ans = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
	}
	return ans;
}

// 外层线段树
int pre(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return innerPre(i, jobv);
	}
	int mid = (l + r) >> 1;
	int ans = -INF;
	if (jobl <= mid) {
		ans = std::max(ans, pre(jobl, jobr, jobv, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::max(ans, pre(jobl, jobr, jobv, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

// 外层线段树
int post(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return innerPost(i, jobv);
	}
	int mid = (l + r) >> 1;
	int ans = INF;
	if (jobl <= mid) {
		ans = std::min(ans, post(jobl, jobr, jobv, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::min(ans, post(jobl, jobr, jobv, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

// 读写工具类，对应 Java 里的 FastReader（fread 版）
static char rbuf[1 << 16];
static int rptr = 0, rlen = 0;
static char rtoken[64];

static int readByte() {
	if (rptr >= rlen) {
		rlen = (int) fread(rbuf, 1, sizeof(rbuf), stdin);
		rptr = 0;
		if (rlen <= 0) {
			return -1;
		}
	}
	return rbuf[rptr++];
}

static const char *nextToken() {
	int c = readByte();
	while (c != -1 && c <= ' ') {
		c = readByte();
	}
	int len = 0;
	while (c != -1 && c > ' ' && len < 63) {
		rtoken[len++] = (char) c;
		c = readByte();
	}
	rtoken[len] = 0;
	return rtoken;
}

static int nextInt() {
	return atoi(nextToken());
}

#ifndef NO_MAIN
int main() {
	n = nextInt();
	m = nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = nextInt();
	}
	for (int i = 1; i <= n; i++) {
		add(i, arr[i], 1, n, 1);
	}
	for (int i = 1, op, x, y, z; i <= m; i++) {
		op = nextInt();
		x = nextInt();
		y = nextInt();
		if (op == 3) {
			update(x, y, 1, n, 1);
			arr[x] = y;
		} else {
			z = nextInt();
			if (op == 1) {
				printf("%d\n", small(x, y, z, 1, n, 1) + 1);
			} else if (op == 2) {
				printf("%d\n", number(x, y, z));
			} else if (op == 4) {
				printf("%d\n", pre(x, y, z, 1, n, 1));
			} else {
				printf("%d\n", post(x, y, z, 1, n, 1));
			}
		}
	}
	return 0;
}
#endif
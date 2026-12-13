// ============================================================
// 第 151 集【扩展】有序表专题4-笛卡尔树、Treap树  ·  Code02_Treap2
// 题目：Treap 树实现普通有序表（洛谷 P3369，C++ 提交版）
//   六种操作同 Code02_Treap1：增 / 删 / 排名 / 第 k 小 / 前驱 / 后继。
//   操作次数 <= 10^5，-10^7 <= x <= +10^7
// 题目链接：https://www.luogu.com.cn/problem/P3369
// 原文件  ：src/class151/Code02_Treap2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Treap2.cpp -o Code02b
// 说明    ：原 java 文件里是一段被整体注释掉的 C++ 参考实现，
//           这里原文保留在注释中（见下），再给出可编译的同逻辑 struct 版本。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ------------------------------------------------------------
// 原 java 文件里的 C++ 参考实现（原文保留，未改动）
// ------------------------------------------------------------
// Treap树的实现(C++版)
// 实现一种结构，支持如下操作，要求单次调用的时间复杂度O(log n)
// 1，增加x，重复加入算多个词频
// 2，删除x，如果有多个，只删掉一个
// 3，查询x的排名，x的排名为，比x小的数的个数+1
// 4，查询数据中排名为x的数
// 5，查询x的前驱，x的前驱为，小于x的数中最大的数，不存在返回整数最小值
// 6，查询x的后继，x的后继为，大于x的数中最小的数，不存在返回整数最大值
// 所有操作的次数 <= 10^5
// -10^7 <= x <= +10^7
// 测试链接 : https://www.luogu.com.cn/problem/P3369
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAXN = 100001;
//
//int cnt = 0;
//int head = 0;
//int key[MAXN];
//int key_count[MAXN];
//int ls[MAXN];
//int rs[MAXN];
//int siz[MAXN];
//double priority[MAXN];
//
//void up(int i) {
//    siz[i] = siz[ls[i]] + siz[rs[i]] + key_count[i];
//}
//
//int leftRotate(int i) {
//    int r = rs[i];
//    rs[i] = ls[r];
//    ls[r] = i;
//    up(i);
//    up(r);
//    return r;
//}
//
//int rightRotate(int i) {
//    int l = ls[i];
//    ls[i] = rs[l];
//    rs[l] = i;
//    up(i);
//    up(l);
//    return l;
//}
//
//int add(int i, int num) {
//    if (i == 0) {
//        key[++cnt] = num;
//        key_count[cnt] = siz[cnt] = 1;
//        priority[cnt] = static_cast<double>(rand()) / RAND_MAX;
//        return cnt;
//    }
//    if (key[i] == num) {
//        key_count[i]++;
//    } else if (key[i] > num) {
//        ls[i] = add(ls[i], num);
//    } else {
//        rs[i] = add(rs[i], num);
//    }
//    up(i);
//    if (ls[i] != 0 && priority[ls[i]] > priority[i]) {
//        return rightRotate(i);
//    }
//    if (rs[i] != 0 && priority[rs[i]] > priority[i]) {
//        return leftRotate(i);
//    }
//    return i;
//}
//
//void add(int num) {
//    head = add(head, num);
//}
//
//int small(int i, int num) {
//    if (i == 0) {
//        return 0;
//    }
//    if (key[i] >= num) {
//        return small(ls[i], num);
//    } else {
//        return siz[ls[i]] + key_count[i] + small(rs[i], num);
//    }
//}
//
//int getRank(int num) {
//    return small(head, num) + 1;
//}
//
//int index(int i, int x) {
//    if (siz[ls[i]] >= x) {
//        return index(ls[i], x);
//    } else if (siz[ls[i]] + key_count[i] < x) {
//        return index(rs[i], x - siz[ls[i]] - key_count[i]);
//    }
//    return key[i];
//}
//
//int index(int x) {
//    return index(head, x);
//}
//
//int pre(int i, int num) {
//    if (i == 0) {
//        return INT_MIN;
//    }
//    if (key[i] >= num) {
//        return pre(ls[i], num);
//    } else {
//        return max(key[i], pre(rs[i], num));
//    }
//}
//
//int pre(int num) {
//    return pre(head, num);
//}
//
//int post(int i, int num) {
//    if (i == 0) {
//        return INT_MAX;
//    }
//    if (key[i] <= num) {
//        return post(rs[i], num);
//    } else {
//        return min(key[i], post(ls[i], num));
//    }
//}
//
//int post(int num) {
//    return post(head, num);
//}
//
//int remove(int i, int num) {
//    if (key[i] < num) {
//        rs[i] = remove(rs[i], num);
//    } else if (key[i] > num) {
//        ls[i] = remove(ls[i], num);
//    } else {
//        if (key_count[i] > 1) {
//            key_count[i]--;
//        } else {
//            if (ls[i] == 0 && rs[i] == 0) {
//                return 0;
//            } else if (ls[i] != 0 && rs[i] == 0) {
//                i = ls[i];
//            } else if (ls[i] == 0 && rs[i] != 0) {
//                i = rs[i];
//            } else {
//                if (priority[ls[i]] >= priority[rs[i]]) {
//                    i = rightRotate(i);
//                    rs[i] = remove(rs[i], num);
//                } else {
//                    i = leftRotate(i);
//                    ls[i] = remove(ls[i], num);
//                }
//            }
//        }
//    }
//    up(i);
//    return i;
//}
//
//void remove(int num) {
//    if (getRank(num) != getRank(num + 1)) {
//        head = remove(head, num);
//    }
//}
//
//void clear() {
//    memset(key + 1, 0, cnt * sizeof(int));
//    memset(key_count + 1, 0, cnt * sizeof(int));
//    memset(ls + 1, 0, cnt * sizeof(int));
//    memset(rs + 1, 0, cnt * sizeof(int));
//    memset(siz + 1, 0, cnt * sizeof(int));
//    memset(priority + 1, 0, cnt * sizeof(int));
//    cnt = 0;
//    head = 0;
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    srand(time(0));
//    int n;
//    cin >> n;
//    for (int i = 1, op, x; i <= n; i++) {
//        cin >> op >> x;
//        if (op == 1) {
//            add(x);
//        } else if (op == 2) {
//            remove(x);
//        } else if (op == 3) {
//            cout << getRank(x) << endl;
//        } else if (op == 4) {
//            cout << index(x) << endl;
//        } else if (op == 5) {
//            cout << pre(x) << endl;
//        } else {
//            cout << post(x) << endl;
//        }
//    }
//    clear();
//    return 0;
//}

// ------------------------------------------------------------
// 上面这段就是原文件内容，下面按同一逻辑写成课程用的 struct 形式
// （方法名沿用 java 版：key/count/left/right/size）
// ------------------------------------------------------------
// 保留原 Java 类名
struct Code02_Treap2 {

	static const int MAXN = 100001;

	inline static int head = 0;

	inline static int cnt = 0;

	inline static int key[MAXN];

	inline static int count[MAXN];

	inline static int left[MAXN];

	inline static int right[MAXN];

	inline static int size[MAXN];

	inline static double priority[MAXN];

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + count[i];
	}

	static int leftRotate(int i) {
		int r = right[i];
		right[i] = left[r];
		left[r] = i;
		up(i);
		up(r);
		return r;
	}

	static int rightRotate(int i) {
		int l = left[i];
		left[i] = right[l];
		right[l] = i;
		up(i);
		up(l);
		return l;
	}

	static int add(int i, int num) {
		if (i == 0) {
			key[++cnt] = num;
			count[cnt] = size[cnt] = 1;
			priority[cnt] = (double) rand() / RAND_MAX;
			return cnt;
		}
		if (key[i] == num) {
			count[i]++;
		} else if (key[i] > num) {
			left[i] = add(left[i], num);
		} else {
			right[i] = add(right[i], num);
		}
		up(i);
		if (left[i] != 0 && priority[left[i]] > priority[i]) {
			return rightRotate(i);
		}
		if (right[i] != 0 && priority[right[i]] > priority[i]) {
			return leftRotate(i);
		}
		return i;
	}

	static void add(int num) {
		head = add(head, num);
	}

	static int small(int i, int num) {
		if (i == 0) {
			return 0;
		}
		if (key[i] >= num) {
			return small(left[i], num);
		} else {
			return size[left[i]] + count[i] + small(right[i], num);
		}
	}

	static int rank(int num) {
		return small(head, num) + 1;
	}

	static int index(int i, int x) {
		if (size[left[i]] >= x) {
			return index(left[i], x);
		} else if (size[left[i]] + count[i] < x) {
			return index(right[i], x - size[left[i]] - count[i]);
		}
		return key[i];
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

	static int remove(int i, int num) {
		if (key[i] < num) {
			right[i] = remove(right[i], num);
		} else if (key[i] > num) {
			left[i] = remove(left[i], num);
		} else {
			if (count[i] > 1) {
				count[i]--;
			} else {
				if (left[i] == 0 && right[i] == 0) {
					return 0;
				} else if (left[i] != 0 && right[i] == 0) {
					i = left[i];
				} else if (left[i] == 0 && right[i] != 0) {
					i = right[i];
				} else {
					if (priority[left[i]] >= priority[right[i]]) {
						i = rightRotate(i);
						right[i] = remove(right[i], num);
					} else {
						i = leftRotate(i);
						left[i] = remove(left[i], num);
					}
				}
			}
		}
		up(i);
		return i;
	}

	static void remove(int num) {
		if (rank(num) != rank(num + 1)) {
			head = remove(head, num);
		}
	}

	static void clear() {
		fill(key + 1, key + cnt + 1, 0);
		fill(count + 1, count + cnt + 1, 0);
		fill(left + 1, left + cnt + 1, 0);
		fill(right + 1, right + cnt + 1, 0);
		fill(size + 1, size + cnt + 1, 0);
		fill(priority + 1, priority + cnt + 1, 0.0);
		cnt = 0;
		head = 0;
	}
};

#ifndef NO_MAIN
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	srand((unsigned) time(0));
	using T = Code02_Treap2;
	int n;
	cin >> n;
	for (int i = 1, op, x; i <= n; i++) {
		cin >> op >> x;
		if (op == 1) {
			T::add(x);
		} else if (op == 2) {
			T::remove(x);
		} else if (op == 3) {
			cout << T::rank(x) << "\n";
		} else if (op == 4) {
			cout << T::index(x) << "\n";
		} else if (op == 5) {
			cout << T::pre(x) << "\n";
		} else {
			cout << T::post(x) << "\n";
		}
	}
	T::clear();
	return 0;
}
#endif
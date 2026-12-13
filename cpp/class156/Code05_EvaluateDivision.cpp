// ============================================================
// 第 156 集【挺难】带权并查集的原理和扩展题目  ·  Code05_EvaluateDivision
// 题目：除法求值（LeetCode 399）
//   给定若干 "a / b = v" 的等式，回答若干 "x / y = ?"；推不出来或变量没出现过都返回 -1.0。
// 题目链接：https://leetcode.cn/problems/evaluate-division/
// 原文件  ：src/class156/Code05_EvaluateDivision.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_EvaluateDivision.cpp -o Code05
// ★ 提交 LeetCode 时：把结构体名改成 Solution（只需要 calcEquation 这一个方法），
//   并删掉文件里的 #ifndef NO_MAIN 本地自测 main。
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <iomanip>

// 除法求值
// 所有变量都用字符串表示，并且给定若干组等式
// 比如等式
// ["ab", "ef"] = 8，代表ab / ef = 8
// ["ct", "ef"] = 2，代表ct / ef = 2
// 所有等式都是正确的并且可以进行推断，给定所有等式之后，会给你若干条查询
// 比如查询，["ab", "ct"]，根据上面的等式推断，ab / ct = 4
// 如果某条查询中的变量，从来没在等式中出现过，认为答案是-1.0
// 如果某条查询的答案根本推断不出来，认为答案是-1.0
// 返回所有查询的答案
// 测试链接 : https://leetcode.cn/problems/evaluate-division/

// C++ 移植说明：
// 1) 类改 struct，类名 / 方法名 / 变量名 / 中文注释原样保留；
// 2) union 是 C++ 关键字，原方法 union(l, r, v) 改名 unite(l, r, v)；
// 3) 原 Java 用 null 表示「这个变量从没在等式里出现过」，C++ 的 std::string 没有 null，
//    统一用空串 "" 表示（find 返回 "" 即"不存在"，query 里判 empty()）；
// 4) father / dist 与原版一样是"按字符串索引"的哈希表，直接对应 java 的 HashMap。
struct Code05_EvaluateDivision {

	std::unordered_map<std::string, std::string> father;
	std::unordered_map<std::string, double> dist;

	void prepare(const std::vector<std::vector<std::string>>& equations) {
		father.clear();
		dist.clear();
		for (const std::vector<std::string>& list : equations) {
			for (const std::string& key : list) {
				father[key] = key;
				dist[key] = 1.0;
			}
		}
	}

	// 返回代表节点；变量不存在时原版返回 null，这里返回空串 ""
	std::string find(const std::string& x) {
		auto it = father.find(x);
		if (it == father.end()) {
			return "";
		}
		std::string tmp, fa = x;
		if (x != it->second) {
			tmp = it->second;
			fa = find(tmp);
			dist[x] = dist[x] * dist[tmp];
			father[x] = fa;
		}
		return fa;
	}

	// 原方法名 union 与 C++ 关键字冲突，改名 unite
	void unite(const std::string& l, const std::string& r, double v) {
		std::string lf = find(l), rf = find(r);
		if (lf != rf) {
			father[lf] = rf;
			dist[lf] = dist[r] / dist[l] * v;
		}
	}

	double query(const std::string& l, const std::string& r) {
		std::string lf = find(l), rf = find(r);
		if (lf.empty() || rf.empty() || lf != rf) {
			return -1.0;
		}
		return dist[l] / dist[r];
	}

	std::vector<double> calcEquation(const std::vector<std::vector<std::string>>& equations,
			const std::vector<double>& values, const std::vector<std::vector<std::string>>& queries) {
		prepare(equations);
		for (size_t i = 0; i < values.size(); i++) {
			unite(equations[i][0], equations[i][1], values[i]);
		}
		std::vector<double> ans(queries.size());
		for (size_t i = 0; i < queries.size(); i++) {
			ans[i] = query(queries[i][0], queries[i][1]);
		}
		return ans;
	}

};

#ifndef NO_MAIN
// 本地自测：LeetCode 第 1 组样例，期望 6 / 0.5 / -1 / 1 / -1
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::vector<std::vector<std::string>> equations = { {"a", "b"}, {"b", "c"} };
	std::vector<double> values = { 2.0, 3.0 };
	std::vector<std::vector<std::string>> queries = { {"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"} };
	Code05_EvaluateDivision o;
	std::vector<double> ans = o.calcEquation(equations, values, queries);
	std::cout << std::fixed << std::setprecision(5);
	for (size_t i = 0; i < ans.size(); i++) {
		std::cout << (i ? " " : "") << ans[i];
	}
	std::cout << '\n';
	return 0;
}
#endif
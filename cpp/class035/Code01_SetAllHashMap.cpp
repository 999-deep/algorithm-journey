// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code01_SetAllHashMap
// 题目：setAll 功能的哈希表
//   维护一个哈希表，支持 put(k,v)、get(k)、setAll(v) 三种操作；
//   get 不存在的 key 返回 -1，setAll 把当前所有已存在的 key 的值统一改成 v，
//   之后新 put 进来的 key 不受这次 setAll 影响。多组数据读到 EOF。
// 题目链接：https://www.nowcoder.com/practice/7c4559f138e74ceb9ba57d76fd169967
// 原文件  ：src/class035/Code01_SetAllHashMap.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SetAllHashMap.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SetAllHashMap {

    // 原版是 HashMap<Integer, int[]>，int[0] 存值，int[1] 存该 key 最后一次被单独赋值的时间戳
    inline static unordered_map<int, array<int, 2>> map;
    // 最近一次 setAll 的值
    inline static int setAllValue;
    // 最近一次 setAll 的时间戳
    inline static int setAllTime;
    // 单调递增的时间戳（相当于逻辑时钟）
    inline static int cnt;

    static void put(int k, int v) {
        auto it = map.find(k);
        if (it != map.end()) {
            it->second[0] = v;
            it->second[1] = cnt++;
        } else {
            map.emplace(k, array<int, 2>{v, cnt++});
        }
    }

    static void setAll(int v) {
        setAllValue = v;
        setAllTime = cnt++;
    }

    static int get(int k) {
        auto it = map.find(k);
        if (it == map.end()) {
            return -1;
        }
        // 比 setAll 更新，说明这个 key 在 setAll 之后被单独 put 过
        if (it->second[1] > setAllTime) {
            return it->second[0];
        } else {
            return setAllValue;
        }
    }

    // ---------------- 原 main 的快速输入 ----------------
    // 原 Java 用 BufferedReader + StreamTokenizer，注释里强调"输入输出处理效率很高"。
    // C++ 这里用 fread 手写整数扫描，等价地做到高效读写。
    inline static char ibuf[1 << 16];
    inline static int ipos = 0, ilen = 0;

    static int readChar() {
        if (ipos == ilen) {
            ilen = (int) fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) {
                return EOF;
            }
        }
        return (unsigned char) ibuf[ipos++];
    }

    // 读一个整数，读到 EOF 返回 false
    static bool readInt(int &out) {
        int c = readChar();
        while (c != EOF && (c < '0' || c > '9') && c != '-') {
            c = readChar();
        }
        if (c == EOF) {
            return false;
        }
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readChar();
        }
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = readChar();
        }
        out = neg ? -x : x;
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    int n, op, a, b;
    // 多组数据，读到 EOF
    while (Code01_SetAllHashMap::readInt(n)) {
        Code01_SetAllHashMap::map.clear();
        Code01_SetAllHashMap::map.reserve((size_t) n * 2 + 1);
        Code01_SetAllHashMap::setAllValue = 0;
        Code01_SetAllHashMap::setAllTime = -1;
        Code01_SetAllHashMap::cnt = 0;
        string out;
        out.reserve((size_t) n * 3);
        for (int i = 0; i < n; i++) {
            Code01_SetAllHashMap::readInt(op);
            if (op == 1) {
                Code01_SetAllHashMap::readInt(a);
                Code01_SetAllHashMap::readInt(b);
                Code01_SetAllHashMap::put(a, b);
            } else if (op == 2) {
                Code01_SetAllHashMap::readInt(a);
                out += to_string(Code01_SetAllHashMap::get(a));
                out += '\n';
            } else {
                Code01_SetAllHashMap::readInt(a);
                Code01_SetAllHashMap::setAll(a);
            }
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
#endif
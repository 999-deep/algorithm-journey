// ============================================================
// 第 039 集【必备】嵌套类问题的递归解题套路  ·  tests.cpp
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：./tests  期望输出 all pass
//
// 三题都是「递归 + 全局 where 指针」的嵌套类套路，测试用三份互相独立的实现：
//   1) 递归主解（本集 cpp）
//   2) 栈式迭代（暴力实现，不共享任何代码）
//   3) 随机生成时顺手算出的直接答案
// ============================================================
#define NO_MAIN
#include "Code01_BasicCalculatorIII.cpp"
#include "Code02_DecodeString.cpp"
#include "Code03_NumberOfAtoms.cpp"

#include <random>

using namespace std;

static int g_fail = 0;

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL: " << what << '\n';
        ++g_fail;
    }
}

// ============================================================
// 一、表达式求值：递归下降做「独立参考实现」
// ============================================================
struct BruteCalc {
    const string& s;
    int p;
    explicit BruteCalc(const string& str) : s(str), p(0) {}

    long long expr() {
        long long v = term();
        while (p < (int)s.size() && (s[p] == '+' || s[p] == '-')) {
            char op = s[p++];
            long long r = term();
            v = (op == '+') ? v + r : v - r;
        }
        return v;
    }
    long long term() {
        long long v = factor();
        while (p < (int)s.size() && (s[p] == '*' || s[p] == '/')) {
            char op = s[p++];
            long long r = factor();
            v = (op == '*') ? v * r : v / r;   // 除数为 0 由生成器避免
        }
        return v;
    }
    long long factor() {
        if (s[p] == '(') {
            ++p;
            long long v = expr();
            ++p;                                // 跳过 ')'
            return v;
        }
        long long v = 0;
        while (p < (int)s.size() && isdigit((unsigned char)s[p])) {
            v = v * 10 + (s[p++] - '0');
        }
        return v;
    }
};

static long long bruteCalc(const string& s) {
    BruteCalc bc(s);
    return bc.expr();
}

// 随机表达式：边生成边算值，子树自带括号
static mt19937 rng(20261211u);

static pair<string, long long> genExpr(int depth) {
    if (depth <= 0 || rng() % 3 == 0) {
        long long v = (long long)(rng() % 100);
        return {to_string(v), v};
    }
    int op = (int)(rng() % 4);
    auto a = genExpr(depth - 1);
    auto b = genExpr(depth - 1);
    if (op == 3) {
        int guard = 0;
        while (b.second == 0 && guard++ < 30) b = genExpr(depth - 1);
        if (b.second == 0) b = {"1", 1};
    }
    char c = "+-*/"[op];
    long long val = 0;
    switch (op) {
        case 0: val = a.second + b.second; break;
        case 1: val = a.second - b.second; break;
        case 2: val = a.second * b.second; break;
        default: val = a.second / b.second; break;
    }
    // 数值太大就退化成左子树，避免 int 溢出和字符串爆炸
    if (val > 1000000LL || val < -1000000LL) return a;
    string out = "(" + a.first + c + b.first + ")";
    return {out, val};
}

// ============================================================
// 二、字符串解码：栈式迭代做「独立参考实现」
// ============================================================
static string bruteDecode(const string& s) {
    // 栈里放「进入这层之前的字符串」和「这一层的重复次数」
    vector<pair<string, int>> st;
    string cur;
    int num = 0;
    for (char c : s) {
        if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
        } else if (c == '[') {
            st.push_back({cur, num});
            cur.clear();
            num = 0;
        } else if (c == ']') {
            string prev = st.back().first;
            int k = st.back().second;
            st.pop_back();
            string block;
            for (int i = 0; i < k; i++) block += cur;
            cur = prev + block;
        } else {
            cur.push_back(c);
        }
    }
    return cur;
}

static pair<string, string> genDecode(int depth) {
    string enc, dec;
    int parts = 1 + (int)(rng() % 3);
    for (int i = 0; i < parts; i++) {
        if (depth > 0 && rng() % 2 == 0) {
            int k = 1 + (int)(rng() % 3);
            auto sub = genDecode(depth - 1);
            enc += to_string(k) + "[" + sub.first + "]";
            for (int t = 0; t < k; t++) dec += sub.second;
        } else {
            int len = 1 + (int)(rng() % 4);
            for (int t = 0; t < len; t++) {
                char c = (char)('a' + rng() % 3);
                enc.push_back(c);
                dec.push_back(c);
            }
        }
    }
    if (enc.empty()) return {"a", "a"};
    return {enc, dec};
}

// ============================================================
// 三、分子式：栈式迭代做「独立参考实现」
// ============================================================
static void appendMap(string& out, const map<string, int>& mp) {
    for (const auto& kv : mp) {
        out += kv.first;
        if (kv.second > 1) out += to_string(kv.second);
    }
}

static string bruteAtoms(const string& s) {
    vector<map<string, int>> st(1);
    int i = 0, n = (int)s.size();
    while (i < n) {
        char c = s[i];
        if (c == '(') {
            st.push_back({});
            ++i;
        } else if (c == ')') {
            ++i;
            int cnt = 0;
            bool has = false;
            while (i < n && isdigit((unsigned char)s[i])) {
                cnt = cnt * 10 + (s[i++] - '0');
                has = true;
            }
            if (!has) cnt = 1;
            map<string, int> top = st.back();
            st.pop_back();
            for (const auto& kv : top) st.back()[kv.first] += kv.second * cnt;
        } else if (c >= 'A' && c <= 'Z') {
            string name(1, c);
            ++i;
            while (i < n && s[i] >= 'a' && s[i] <= 'z') name.push_back(s[i++]);
            int cnt = 0;
            bool has = false;
            while (i < n && isdigit((unsigned char)s[i])) {
                cnt = cnt * 10 + (s[i++] - '0');
                has = true;
            }
            if (!has) cnt = 1;
            st.back()[name] += cnt;
        } else {
            ++i;
        }
    }
    string out;
    appendMap(out, st.front());
    return out;
}

static pair<string, map<string, int>> genFormula(int depth) {
    static const char* EL[] = {"H", "O", "C", "N", "Mg", "Na", "Cl", "S", "Fe", "Zn"};
    string out;
    map<string, int> total;
    int parts = 1 + (int)(rng() % 3);
    for (int p = 0; p < parts; p++) {
        if (depth > 0 && rng() % 3 == 0) {
            auto sub = genFormula(depth - 1);
            int k = 1 + (int)(rng() % 3);
            out += "(" + sub.first + ")";
            if (k > 1) out += to_string(k);
            for (const auto& kv : sub.second) total[kv.first] += kv.second * k;
        } else {
            string name = EL[rng() % 10];
            int k = 1 + (int)(rng() % 4);
            out += name;
            if (k > 1) out += to_string(k);
            total[name] += k;
        }
    }
    return {out, total};
}

int main() {
    // ---------------- 1. 表达式求值：样例 ----------------
    {
        struct Case { string s; int want; };
        vector<Case> cases = {
            {"1+1", 2},
            {"6-4/2", 4},
            {"2*(5+5*2)/3+(6/2+8)", 21},
            {"(2+6*3+5-(3*14/7+2)*5)+3", -12},
            {"0", 0},
            {"1*2-3/4+5*6-7*8+9/10", -24},
            {"(1+(4+5+2)-3)+(6+8)", 23},
            {"1+(2+3*(4+5))", 30},   // 4+5=9, 3*9=27, 2+27=29, 1+29=30
            {"(7)-(0)+(4)", 11},
        };
        for (auto& c : cases) {
            int got = Code01_BasicCalculatorIII::calculate(c.s);
            check(got == c.want, "calc 样例 " + c.s + " got=" + to_string(got));
        }
        // 一元负号：原算法只支持「段首」负号（靠先压一个 0 处理），
        // 像 "3*-2" 这种中缀里再出一元负号不在题目约定内，原 java 也算不对，
        // 所以这里只测段首负号。
        check(Code01_BasicCalculatorIII::calculate("-1+2") == 1, "calc -1+2");
        check(Code01_BasicCalculatorIII::calculate("-(2+3)") == -5, "calc -(2+3)");
        check(Code01_BasicCalculatorIII::calculate("(-1)+(-2)") == -3, "calc (-1)+(-2)");
    }

    // ---------------- 2. 表达式求值：随机对拍 ----------------
    for (int it = 0; it < 4000; it++) {
        auto e = genExpr(1 + (int)(rng() % 4));
        long long want = bruteCalc(e.first);
        int got = Code01_BasicCalculatorIII::calculate(e.first);
        if (got != (int)want) {
            check(false, "calc 随机 " + e.first + " want=" + to_string(want) + " got=" + to_string(got));
            break;
        }
    }

    // ---------------- 3. 表达式求值：长链 + 深嵌套 ----------------
    {
        string s = "0";
        long long want = 0;
        for (int i = 1; i <= 5000; i++) {
            s += (i % 2 ? "+" : "-");
            s += to_string(i);
            want += (i % 2 ? i : -i);
        }
        long long got = Code01_BasicCalculatorIII::calculate(s);
        check(got == want, "calc 5000 项长链");

        string deep;
        for (int i = 0; i < 300; i++) deep += "(";
        deep += "1+2*3";
        for (int i = 0; i < 300; i++) deep += ")";
        check(Code01_BasicCalculatorIII::calculate(deep) == 7, "calc 300 层括号");

        string nest = "2*(";
        for (int i = 0; i < 100; i++) nest += "3+(";
        nest += "4";
        for (int i = 0; i < 101; i++) nest += ")";
        // 最内层 4，每层 +3 再被 2* 包一次。直接交给参考实现
        check(Code01_BasicCalculatorIII::calculate(nest) == (int)bruteCalc(nest), "calc 101 层嵌套");
    }

    // ---------------- 4. 字符串解码：样例 ----------------
    {
        struct Case { string s; string want; };
        vector<Case> cases = {
            {"3[a]2[bc]", "aaabcbc"},
            {"3[a2[c]]", "accaccacc"},
            {"2[abc]3[cd]ef", "abcabccdcdcdef"},
            {"abc3[cd]xyz", "abccdcdcdxyz"},
            {"10[a]", "aaaaaaaaaa"},
            {"1[a]", "a"},
            {"2[2[2[a]]]", "aaaaaaaa"},
            {"a", "a"},
        };
        for (auto& c : cases) {
            string got = Code02_DecodeString::decodeString(c.s);
            check(got == c.want, "decode 样例 " + c.s + " got=" + got);
        }
        check(Code02_DecodeString::decodeString("2[3[a]b]") == "aaabaaab", "decode 2[3[a]b]");
    }

    // ---------------- 5. 字符串解码：随机三路对拍 ----------------
    for (int it = 0; it < 3000; it++) {
        auto g = genDecode(1 + (int)(rng() % 3));
        string a = Code02_DecodeString::decodeString(g.first);
        string b = bruteDecode(g.first);
        if (a != g.second || b != g.second) {
            check(false, "decode 随机 " + g.first + " 递归=" + a + " 栈=" + b + " 期望=" + g.second);
            break;
        }
    }

    // ---------------- 6. 字符串解码：深嵌套 + 大长度 ----------------
    {
        string deep;
        for (int i = 0; i < 200; i++) deep += "1[";
        deep += "a";
        for (int i = 0; i < 200; i++) deep += "]";
        check(Code02_DecodeString::decodeString(deep) == "a", "decode 200 层 1[]");

        string wide;
        string want;
        for (int i = 0; i < 1000; i++) {
            wide += "3[ab]";
            want += "ababab";
        }
        check(Code02_DecodeString::decodeString(wide) == want, "decode 1000 段 3[ab]");
        check(Code02_DecodeString::decodeString(wide).size() == 6000, "decode 长度 6000");
    }

    // ---------------- 7. 分子式：样例 ----------------
    {
        struct Case { string s; string want; };
        vector<Case> cases = {
            {"H2O", "H2O"},
            {"Mg(OH)2", "H2MgO2"},
            {"K4(ON(SO3)2)2", "K4N2O14S4"},
            {"Be32", "Be32"},
            {"(H2O)", "H2O"},
            {"((H2O)2)3", "H12O6"},   // (H2O)2 = H4O2, 再乘 3
            {"(NH4)2SO4", "H8N2O4S"},
            {"NaCl", "ClNa"},
        };
        for (auto& c : cases) {
            string got = Code03_NumberOfAtoms::countOfAtoms(c.s);
            check(got == c.want, "atoms 样例 " + c.s + " got=" + got);
        }
        check(Code03_NumberOfAtoms::countOfAtoms("((H2O)100)100") == "H20000O10000", "atoms 大计数");
    }

    // ---------------- 8. 分子式：随机三路对拍 ----------------
    for (int it = 0; it < 3000; it++) {
        auto g = genFormula(1 + (int)(rng() % 3));
        string expect;
        appendMap(expect, g.second);
        string a = Code03_NumberOfAtoms::countOfAtoms(g.first);
        string b = bruteAtoms(g.first);
        if (a != expect || b != expect) {
            check(false, "atoms 随机 " + g.first + " 递归=" + a + " 栈=" + b + " 期望=" + expect);
            break;
        }
    }

    // ---------------- 9. 分子式：深嵌套 ----------------
    {
        string deep;
        for (int i = 0; i < 300; i++) deep += "(";
        deep += "H2O";
        for (int i = 0; i < 300; i++) deep += ")";
        check(Code03_NumberOfAtoms::countOfAtoms(deep) == "H2O", "atoms 300 层括号");

        string deep2;
        for (int i = 0; i < 100; i++) deep2 += "((H2O)2)";
        // 100 层、每层 (x2) 再外乘 2 => 2^100 倍，这里只验证与栈式实现一致
        check(Code03_NumberOfAtoms::countOfAtoms(deep2) == bruteAtoms(deep2), "atoms 100 层乘 2");
    }

    if (g_fail == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed: " << g_fail << '\n';
    return 1;
}
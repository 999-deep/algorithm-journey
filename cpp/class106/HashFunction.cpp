// ============================================================
// 第 106 集【扩展】哈希函数、哈希表、布隆过滤器、一致性哈希  ·  HashFunction
// 题目：哈希函数演示（MD5 求哈希值 + 枚举字符串看哈希值分布）
//   本节不是平台题，是课件配套的演示程序：
//   1）打印支持的哈希算法，用 MD5 把 7 个只差一点点的字符串压成哈希值；
//   2）枚举长度为 20、字符来自 {'a','b'} 的全部字符串（2^20 个），
//      统计不同哈希值的数量，再看哈希值 % 13 的余数分布是否均匀。
// 题目链接：无（原 Java 没有测试链接，属于课堂演示代码）
// 原文件  ：src/class106/HashFunction.java
// 编译    ：g++ -std=c++17 -O2 -Wall HashFunction.cpp -o HashFunction
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// ------------------------------------------------------------
// 移植辅助：C++ 标准库没有 java.security.MessageDigest，
// 这里内置一份 RFC 1321 的 MD5，接口只保留「输入字节串，输出 32 位十六进制小写串」。
// 原 Java 的 Hash 类只用到 digest(byte[]) 这一步，语义完全一致。
// ------------------------------------------------------------
struct MD5Core {

    // MD5 每轮的左移位数
    inline static constexpr int S[64] = {
        7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
        5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
        4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
        6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21
    };

    // MD5 的 64 个常量：K[i] = floor(abs(sin(i+1)) * 2^32)
    inline static constexpr uint32_t K[64] = {
        0xd76aa478u, 0xe8c7b756u, 0x242070dbu, 0xc1bdceeeu,
        0xf57c0fafu, 0x4787c62au, 0xa8304613u, 0xfd469501u,
        0x698098d8u, 0x8b44f7afu, 0xffff5bb1u, 0x895cd7beu,
        0x6b901122u, 0xfd987193u, 0xa679438eu, 0x49b40821u,
        0xf61e2562u, 0xc040b340u, 0x265e5a51u, 0xe9b6c7aau,
        0xd62f105du, 0x02441453u, 0xd8a1e681u, 0xe7d3fbc8u,
        0x21e1cde6u, 0xc33707d6u, 0xf4d50d87u, 0x455a14edu,
        0xa9e3e905u, 0xfcefa3f8u, 0x676f02d9u, 0x8d2a4c8au,
        0xfffa3942u, 0x8771f681u, 0x6d9d6122u, 0xfde5380cu,
        0xa4beea44u, 0x4bdecfa9u, 0xf6bb4b60u, 0xbebfbc70u,
        0x289b7ec6u, 0xeaa127fau, 0xd4ef3085u, 0x04881d05u,
        0xd9d4d039u, 0xe6db99e5u, 0x1fa27cf8u, 0xc4ac5665u,
        0xf4292244u, 0x432aff97u, 0xab9423a7u, 0xfc93a039u,
        0x655b59c3u, 0x8f0ccc92u, 0xffeff47du, 0x85845dd1u,
        0x6fa87e4fu, 0xfe2ce6e0u, 0xa3014314u, 0x4e0811a1u,
        0xf7537e82u, 0xbd3af235u, 0x2ad7d2bbu, 0xeb86d391u
    };

    static uint32_t leftRotate(uint32_t x, int c) {
        return (x << c) | (x >> (32 - c));
    }

    // 返回 32 位小写十六进制串（不裁前导 0，裁 0 的事交给 Hash::hashValue，
    // 因为那是 java.math.BigInteger.toString(16) 的行为）
    static string digestHex(const string& msg) {
        uint32_t a0 = 0x67452301u;
        uint32_t b0 = 0xefcdab89u;
        uint32_t c0 = 0x98badcfeu;
        uint32_t d0 = 0x10325476u;

        // 补位：先补 1 个 0x80，再补 0 到长度 % 64 == 56，最后补 8 字节小端比特长度
        string data = msg;
        uint64_t bitLen = (uint64_t) msg.size() * 8;
        data.push_back((char) 0x80);
        while (data.size() % 64 != 56) {
            data.push_back('\0');
        }
        for (int i = 0; i < 8; i++) {
            data.push_back((char) ((bitLen >> (8 * i)) & 0xFFu));
        }

        for (size_t off = 0; off < data.size(); off += 64) {
            uint32_t M[16];
            for (int i = 0; i < 16; i++) {
                const unsigned char* p = (const unsigned char*) data.data() + off + 4 * i;
                // 小端读入 4 个字节
                M[i] = (uint32_t) p[0]
                     | ((uint32_t) p[1] << 8)
                     | ((uint32_t) p[2] << 16)
                     | ((uint32_t) p[3] << 24);
            }
            uint32_t A = a0;
            uint32_t B = b0;
            uint32_t C = c0;
            uint32_t D = d0;
            for (int i = 0; i < 64; i++) {
                uint32_t F;
                int g;
                if (i < 16) {
                    F = (B & C) | (~B & D);
                    g = i;
                } else if (i < 32) {
                    F = (D & B) | (~D & C);
                    g = (5 * i + 1) % 16;
                } else if (i < 48) {
                    F = B ^ C ^ D;
                    g = (3 * i + 5) % 16;
                } else {
                    F = C ^ (B | ~D);
                    g = (7 * i) % 16;
                }
                uint32_t tmp = D;
                D = C;
                C = B;
                B = B + leftRotate(A + F + K[i] + M[g], S[i]);
                A = tmp;
            }
            a0 += A;
            b0 += B;
            c0 += C;
            d0 += D;
        }

        // 四个寄存器按小端顺序输出，每个字节两位十六进制
        static const char* hex = "0123456789abcdef";
        string out;
        out.reserve(32);
        uint32_t reg[4] = { a0, b0, c0, d0 };
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                unsigned char byte = (unsigned char) ((reg[i] >> (8 * j)) & 0xFFu);
                out.push_back(hex[byte >> 4]);
                out.push_back(hex[byte & 0x0F]);
            }
        }
        return out;
    }
};

struct HashFunction {

    // 哈希函数实例
    struct Hash {

        // MessageDigest md 的替代：本移植只实现 MD5，用算法名做一次校验
        bool md;
        string algorithm;

        // 打印支持哪些哈希算法
        // 原版调用 Security.getAlgorithms("MessageDigest") 枚举 JDK 全部实现，
        // C++ 没有对应的运行时注册表，这里列出本移植真正实现的算法（只有 MD5）
        static void showAlgorithms() {
            cout << "MD5" << '\n';
        }

        // 用具体算法名字构造实例
        explicit Hash(const string& algorithm) : md(false), algorithm(algorithm) {
            // 原版 getInstance 失败会抛 NoSuchAlgorithmException、打印栈、md 保持 null；
            // 这里同样不抛，只把 md 置为 false，由 hashValue 返回空串（见下面的注释）
            if (algorithm == "MD5") {
                md = true;
            }
        }

        // 输入字符串返回哈希值
        string hashValue(const string& input) {
            if (!md) {
                // 原版此处会对 null 调用 digest，直接 NullPointerException。
                // 移植版不制造崩溃，返回空串表示「算法不可用」。
                return "";
            }
            // 原版：md.digest(input.getBytes(StandardCharsets.UTF_8))
            // C++ 的 std::string 本来就是字节串，调用方按 UTF-8 传入即等价
            string hashText = MD5Core::digestHex(input);
            // 原版：new BigInteger(1, hashInBytes).toString(16)
            // BigInteger 会把前导 0 吃掉（0 本身输出 "0"），这里照做，保持输出逐字符一致
            size_t p = 0;
            while (p + 1 < hashText.size() && hashText[p] == '0') {
                p++;
            }
            return hashText.substr(p);
        }

    };

    static vector<string> generateStrings(const vector<char>& arr, int n) {
        string path((size_t) n, '\0');
        vector<string> ans;
        f(arr, 0, n, path, ans);
        return ans;
    }

    static void f(const vector<char>& arr, int i, int n, string& path, vector<string>& ans) {
        if (i == n) {
            ans.push_back(path);
        } else {
            for (char cha : arr) {
                path[(size_t) i] = cha;
                f(arr, i + 1, n, path, ans);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    cout << "支持的哈希算法 : " << '\n';
    HashFunction::Hash::showAlgorithms();
    cout << '\n';

    string algorithm = "MD5";
    HashFunction::Hash hash(algorithm);
    string str1 = "zuochengyunzuochengyunzuochengyun1";
    string str2 = "zuochengyunzuochengyunzuochengyun2";
    string str3 = "zuochengyunzuochengyunzuochengyun3";
    string str4 = "zuochengyunzuochengyunZuochengyun1";
    string str5 = "zuochengyunzuoChengyunzuochengyun2";
    string str6 = "zuochengyunzuochengyunzuochengyUn3";
    string str7 = "zuochengyunzuochengyunzuochengyun1";
    cout << "7个字符串得到的哈希值 : " << '\n';
    cout << hash.hashValue(str1) << '\n';
    cout << hash.hashValue(str2) << '\n';
    cout << hash.hashValue(str3) << '\n';
    cout << hash.hashValue(str4) << '\n';
    cout << hash.hashValue(str5) << '\n';
    cout << hash.hashValue(str6) << '\n';
    cout << hash.hashValue(str7) << '\n';
    cout << '\n';

    vector<char> arr = { 'a', 'b' };
    int n = 20;
    cout << "生成长度为n，字符来自arr，所有可能的字符串" << '\n';
    vector<string> strs = HashFunction::generateStrings(arr, n);
    //		for (String str : strs) {
    //			System.out.println(str);
    //		}
    cout << "不同字符串的数量 : " << strs.size() << '\n';
    unordered_set<string> set;
    for (const string& str : strs) {
        set.insert(hash.hashValue(str));
    }
    //		for (String str : set) {
    //			System.out.println(str);
    //		}
    cout << "不同哈希值的数量 : " << set.size() << '\n';
    cout << '\n';

    int m = 13;
    vector<int> cnts((size_t) m, 0);
    cout << "现在看看这些哈希值，% " << m << " 之后的余数分布情况" << '\n';
    // 原版用 BigInteger(hashCode, 16).mod(mod) 求余数，这里按十六进制位滚动取模，
    // 两者结果相同（前导 0 不影响数值），而且不需要大整数类
    for (const string& hashCode : set) {
        int ans = 0;
        for (char c : hashCode) {
            int digit = (c <= '9') ? (c - '0') : (c - 'a' + 10);
            ans = (ans * 16 + digit) % m;
        }
        cnts[(size_t) ans]++;
    }
    for (int i = 0; i < m; i++) {
        cout << "余数 " << i << " 出现了 " << cnts[(size_t) i] << " 次" << '\n';
    }
    return 0;
}
#endif
import re, sys, json
sys.path.insert(0, r"C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class163\bin")
import fetch_samples as F
import urllib.error
for pid in ("U41492","P9233","P3302"):
    for url in ("https://www.luogu.com.cn/problem/%s" % pid,
                "https://www.luogu.com.cn/problem/%s?_contentOnly=1" % pid):
        try:
            h = F.get(url)
            m = re.search(r'"samples":\s*(\[.*?\])', h, re.S)
            if m:
                arr = json.loads(m.group(1))
                pairs = [(str(s.get("input","")), str(s.get("output",""))) for s in arr]
                print(pid, "OK", len(pairs), url.split("?")[-1])
                F.save(pid, pairs)
                break
            else:
                print(pid, "页面无 samples 字段", url.split("?")[-1], "len", len(h))
        except urllib.error.HTTPError as e:
            print(pid, "HTTP", e.code, url.split("?")[-1])
        except Exception as e:
            print(pid, "err", repr(e)[:80], url.split("?")[-1])

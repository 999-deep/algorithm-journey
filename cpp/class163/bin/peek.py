import sys
sys.path.insert(0, r"C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class163\bin")
import fetch_samples as F
for pid in ("246/E", "208/E"):
    try:
        pairs = F.cf_samples(pid)
    except Exception as e:
        print(pid, "失败", repr(e)); continue
    print("==", pid, len(pairs), "组")
    for a, b in pairs:
        print("--in--"); print(a); print("--out--"); print(b)

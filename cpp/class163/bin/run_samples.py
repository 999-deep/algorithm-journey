import os
import subprocess
import sys

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

BASE = r"C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class163"
BIN = os.path.join(BASE, "bin")
SMP = os.path.join(BIN, "samples")
ENV = dict(os.environ)
ENV["TEMP"] = r"C:\Users\16581\Desktop\deeoseek\toolchain\tmp"
ENV["TMP"] = ENV["TEMP"]

PAIRS = [
    ("Code03_LomsatGelral1", "CF600E_0"),
    ("Code03_LomsatGelral1", "CF600E_1"),
    ("Code03_LomsatGelral2", "CF600E_0"),
    ("Code03_LomsatGelral2", "CF600E_1"),
    ("Code06_RearrangePalindrome1", "CF741D_0"),
    ("Code06_RearrangePalindrome1", "CF741D_1"),
    ("Code06_RearrangePalindrome2", "CF741D_0"),
    ("Code06_RearrangePalindrome2", "CF741D_1"),
    ("Code04_DifferntName1", "CF246E_0"),
    ("Code04_DifferntName1", "CF246E_1"),
    ("Code04_DifferntName2", "CF246E_0"),
    ("Code04_DifferntName2", "CF246E_1"),
    ("Code05_BloodCousins1", "CF208E_0"),
    ("Code05_BloodCousins2", "CF208E_0"),
]


def main():
    ok = 0
    bad = 0
    for exe, smp in PAIRS:
        inp = open(os.path.join(SMP, smp + ".in"), "r", encoding="utf-8").read()
        want = open(os.path.join(SMP, smp + ".ans"), "r", encoding="utf-8").read().split()
        r = subprocess.run([os.path.join(BIN, exe + ".exe")], input=inp.encode(),
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=ENV, timeout=120)
        got = r.stdout.decode("utf-8", errors="replace").split()
        if got == want:
            ok += 1
            print("样例通过  %-30s %s" % (exe, smp))
        else:
            bad += 1
            print("样例不符  %-30s %s" % (exe, smp))
            print("   期望:", " ".join(want))
            print("   实际:", " ".join(got))
            if r.stderr:
                print("   stderr:", r.stderr.decode("utf-8", errors="replace")[:300])
    print("样例合计 %d 组，通过 %d，失败 %d" % (ok + bad, ok, bad))
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
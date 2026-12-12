import sys
sys.path.insert(0, r"C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class163\bin")
import fetch_samples as F
pairs = F.cf_samples("246/E"); F.save("CF246E", pairs)
pairs = F.cf_samples("208/E"); F.save("CF208E", pairs)

#include <iostream>
#include <cstdio>
#include <io.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    ios::sync_with_stdio(true);
    int a; cin >> a;
    int c = getchar();
    printf("first=%d second=%d\n", a, c);
    // 再试 fd 重定向
    FILE* f = fopen("probe_in.txt","wb"); fputs("77\nxy", f); fclose(f);
    int old = _dup(_fileno(stdin));
    FILE* fi = fopen("probe_in.txt","rb");
    _dup2(_fileno(fi), _fileno(stdin));
    int b = 0; cin >> b; int d = getchar();
    _dup2(old, _fileno(stdin)); _close(old); fclose(fi);
    printf("second-run=%d third=%d\n", b, d);
    return 0;
}

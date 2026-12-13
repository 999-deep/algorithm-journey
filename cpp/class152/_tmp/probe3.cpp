#include <iostream>
#include <cstdio>
#include <io.h>
using namespace std;
static void runOnce(int k){
    char inName[64], outName[64];
    sprintf(inName,"in%d.txt",k); sprintf(outName,"out%d.txt",k);
    fflush(stdin); fflush(stdout); clearerr(stdin);
    int oldIn=_dup(_fileno(stdin)), oldOut=_dup(_fileno(stdout));
    FILE* fi=fopen(inName,"rb"); FILE* fo=fopen(outName,"wb");
    _dup2(_fileno(fi),_fileno(stdin)); _dup2(_fileno(fo),_fileno(stdout));
    int n; cin >> n;
    for(int i=0;i<n;i++){
        char op[16]; cin >> op;
        if(op[0]=='I'){ int len; cin >> len; cout << "I:";
            for(int j=0;j<len;j++){ int c=getchar(); cout << c << ","; }
            cout << "\n"; }
    }
    cout.flush(); fflush(stdout);
    _dup2(oldIn,_fileno(stdin)); _dup2(oldOut,_fileno(stdout));
    _close(oldIn); _close(oldOut); fclose(fi); fclose(fo);
    fflush(stdin); clearerr(stdin);
}
int main(){
    FILE* f=fopen("in1.txt","wb"); fputs("2\nInsert 3\nabc\nDelete 2\n",f); fclose(f);
    f=fopen("in2.txt","wb"); fputs("1\nInsert 2\nxy\n",f); fclose(f);
    runOnce(1); runOnce(2);
    printf("restored ok\n");
    for(int k=1;k<=2;k++){ char nm[64]; sprintf(nm,"out%d.txt",k); FILE* r=fopen(nm,"rb"); char b[256]={0}; size_t got=fread(b,1,255,r); (void)got; fclose(r); printf("out%d=[%s]\n",k,b); }
    return 0;
}

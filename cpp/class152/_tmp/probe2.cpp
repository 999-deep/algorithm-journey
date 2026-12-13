#include <iostream>
#include <cstdio>
using namespace std;
static void runOnce(int k){
    char inName[64], outName[64];
    sprintf(inName,"in%d.txt",k); sprintf(outName,"out%d.txt",k);
    freopen(inName,"rb",stdin);
    freopen(outName,"wb",stdout);
    int n; cin >> n;
    for(int i=0;i<n;i++){
        char op[16]; cin >> op;
        if(op[0]=='I'){ int len; cin >> len; cout << "I:";
            for(int j=0;j<len;j++){ int c=getchar(); cout << c << ","; }
            cout << "\n"; }
    }
    fflush(stdout);
    freopen("CONIN$","rb",stdin);
    freopen("CONOUT$","wb",stdout);
}
int main(){
    FILE* f=fopen("in1.txt","wb"); fputs("2\nInsert 3\nabc\nDelete 2\n",f); fclose(f);
    f=fopen("in2.txt","wb"); fputs("1\nInsert 2\nxy\n",f); fclose(f);
    runOnce(1); runOnce(2);
    printf("restored ok\n");
    for(int k=1;k<=2;k++){ char nm[64]; sprintf(nm,"out%d.txt",k); FILE* r=fopen(nm,"rb"); char b[256]={0}; fread(b,1,255,r); fclose(r); printf("out%d=[%s]\n",k,b); }
    return 0;
}

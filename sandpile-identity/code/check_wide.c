/*
 * Independent certificate for an odd square stored by odd_identity.c.
 * Compile with cc -O3 -std=c11 check_wide.c -o check_wide
 * Run ./check_wide 59049 uncompressed.bin
 *
 * The checker reconstructs an integer potential from the heights and
 * performs Dhar's deletion test. It uses no checkpoints from the solver.
 * It tries equality of the central and adjacent potential lines as a
 * candidate. Every equation is then checked or solved exactly. Failure
 * to find such a potential is inconclusive, success proves zero class.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef int64_t I;
typedef unsigned char Byte;
static int m;
static Byte *h;
static uint64_t *stack;
static uint32_t *potential;
static size_t pending, capacity;
static void check(int ok,const char *why){
    if(!ok){puts(why);exit(1);}
}
static unsigned pos(int i,int j){return 1+(uint64_t)i*(i+1)/2+j;}
static unsigned fold(int i,int j){
    if(i<0)i=-i;
    if(j<0)j=-j;
    if(i>m || j>m)return 0;
    return i>j?pos(i,j):pos(j,i);
}
static I certificate(void){
    // Solve the 1D axis equation with q(0,0)=q(1,0) and q(m+1,0)=0.
    I *storage=calloc((m+2)*3,sizeof(I));
    check(storage!=NULL,"Potential allocation failed");
    I *prev=storage,*cur=prev+m+2,*next=cur+m+2;
    I diff=0,center=0;
    for(int i=1;i<=m;i++){
        diff+=h[pos(i,0)];
        center+=diff;
    }
    prev[0]=cur[0]=center;
    diff=0;
    for(int i=1;i<=m;i++){
        prev[i]=cur[i]=prev[i-1]-diff;
        diff+=h[pos(i,0)];
    }
    check(4*(prev[0]-prev[1])==h[1],"Center mismatch");
    for(int i=1;i<=m;i++)
        check(4*prev[i]-prev[i-1]-prev[i+1]-2*cur[i]==h[pos(i,0)],"Axis mismatch");

    // q(i,j+1) is uniquely forced by the equation at (i,j) for i>j.
    // On the diagonal, symmetry leaves an extra consistency check.
    if(potential)for(int i=0;i<=m;i++)potential[pos(i,0)]=(uint32_t)prev[i];
    for(int j=1;j<=m;j++){
        if(potential)for(int i=j;i<=m;i++)potential[pos(i,j)]=(uint32_t)cur[i];
        check(4*cur[j]-2*(prev[j]+cur[j+1])==h[pos(j,j)],"Diagonal mismatch");
        for(int i=j+1;i<=m;i++){
            next[i]=4*cur[i]-prev[i]-cur[i-1]-cur[i+1]-h[pos(i,j)];
            check(next[i]>=0 && next[i]<=center,"Inconsistent potential");
        }
        I *tmp=prev;prev=cur;cur=next;next=tmp;
    }
    free(storage);
    return center;
}
static void consider(int i,int j){
    unsigned p=fold(i,j);
    if(h[p]>=4)return;
    // Keep repeated neighbours. A site on a symmetry axis can have two
    // neighbours in the same orbit. Sites within one orbit never touch.
    int degree=(h[fold(i-1,j)]<4)+(h[fold(i+1,j)]<4)
              +(h[fold(i,j-1)]<4)+(h[fold(i,j+1)]<4);
    if(h[p]>=degree){
        h[p]=4;
        if(i<0)i=-i;
        if(j<0)j=-j;
        if(i<j){int tmp=i;i=j;j=tmp;}
        if(pending==capacity){
            capacity*=2;
            uint64_t *more=calloc(capacity,sizeof(uint64_t));
            check(more!=NULL,"Burn allocation failed");
            for(size_t k=0;k<pending;k++)more[k]=stack[k];
            free(stack);
            stack=more;
        }
        stack[pending++]=((uint64_t)i<<32)+(uint32_t)j;
    }
}
int main(int argc,char **argv){
    check(argc==3 || argc==4,"usage: check_wide odd_side uncompressed.bin [small.q]");
    int n=atoi(argv[1]);
    check(n>=3 && n<=177147 && n%2==1,"Invalid side");
    m=n/2;
    unsigned count=pos(m+1,0)-1;
    if(argc==4){
        check(n<=59049,"Coarse potential only available through 59049");
        potential=calloc(count+1,sizeof(uint32_t));check(potential!=NULL,"Potential allocation");
    }
    h=calloc(count+1,1);
    FILE *f=fopen(argv[2],"rb");
    check(h && f && fread(h+1,1,count,f)==count,"Missing or incomplete data");
    Byte extra;
    check(fread(&extra,1,1,f)==0,"Excess data");
    fclose(f);
    unsigned long long histogram[4]={0};
    for(int i=0;i<=m;i++)for(int j=0;j<=i;j++){
        Byte v=h[pos(i,j)];
        check(v<=3,"Unstable height");
        histogram[v]+=i==0?1:j==0||j==i?4:8;
    }
    check(histogram[0]+histogram[1]+histogram[2]+histogram[3]==(uint64_t)n*n,"Orbit count mismatch");
    printf("side=%d counts=%llu,%llu,%llu,%llu mass=%llu\n",n,
            histogram[0],histogram[1],histogram[2],histogram[3],
            histogram[1]+2*histogram[2]+3*histogram[3]);
    printf("exact potential verified, q(center)=%lld\n",(long long)certificate());
    fflush(NULL);
    capacity=8*(m+1);
    stack=calloc(capacity,sizeof(uint64_t));
    check(stack!=NULL,"Stack allocation failed");
    h[0]=4; // wired sink
    for(int j=0;j<=m;j++)consider(m,j);
    unsigned burned=0;
    while(pending){
        uint64_t z=stack[--pending];
        int i=(int)(z>>32),j=(int)(uint32_t)z;
        ++burned;
        consider(i-1,j);consider(i+1,j);consider(i,j-1);consider(i,j+1);
    }
    printf("burned=%u of %u orbits\n",burned,count);
    check(burned==count,"Some sites did not burn");
    puts("Identity verified");
    if(potential){
        FILE *out=fopen(argv[3],"wbx");
        check(out && fwrite(potential+1,sizeof(uint32_t),count,out)==count && !fclose(out),"Write failed");
        free(potential);
    }
    free(h);free(stack);
    return 0;
}

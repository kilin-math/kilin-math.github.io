/*
 * Odd square wired sandpile identity.  cc -std=c11 -O3 odd_identity.c -o odd_identity
 * Run ./odd_identity 2187 [optional-output-file]. The output is one height byte
 * per representative (i,j), 0 <= j <= i <= n/2, in increasing i then j.
 * Use sorted absolute distances from the centre, larger first.
 *
 * q is minus the potential in the manuscript. A guessed q need not
 * satisfy any inequality. Lowering q at sites where 4q-sum > 3 gives
 * an upper-stable height field, possibly with negative heights. Adding
 * one to q on the entire box adds the burning configuration. If this
 * stabilizes back to the same q, every site fired exactly once, proving
 * recurrence once the exact range 0..3 of 4q-sum is checked.
 * Since the heights are the wired Laplacian of -q they are in the zero
 * class. Floating point is used only to choose the starting integers.
 *
 * Related coarse-grid approach: https://eavan.blog/posts/big-identity-sandpiles.html
 * Here we extrapolate the integer potential directly from two smaller
 * odd grids and only store one representative of each symmetry orbit.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

enum { BLOCK=64 };
typedef uint32_t U;
typedef uint64_t Count;
typedef struct {
    int m, stride;
    U *data, **row;
    unsigned char *dirty;
} Grid;
static int lo(int s, int m) {return s>m?s-m:0;}
static void fail(const char *msg) {puts(msg);exit(1);}
static void *alloc(size_t n,size_t width){
    void *p=calloc(n,width);
    if(!p) fail("Allocation failed");
    return p;
}
static Grid create(int m){
    Grid a={.m=m,.stride=m/BLOCK+3};
    size_t count=(size_t)(m+1)*(m+2)/2;
    a.data=alloc(count+10*(m+1),sizeof(U));
    a.row=alloc(2*m+2,sizeof(U*));
    a.dirty=alloc((2*m+1)*a.stride,1);
    U *next=a.data+2;
    // Anti-diagonals s=i+j, indexed by j. Consecutive sites in a
    // row are independent, with neighbours in the rows s-1 and s+1.
    for(int s=0;s<=2*m+1;s++){
        a.row[s]=next-lo(s,m);
        next+=s/2-lo(s,m)+1+3;
    }
    return a;
}
static void release(Grid a){free(a.data);free(a.row);free(a.dirty);}
static U get(Grid a,int i,int j){
    if(i<0) i=-i;
    if(j<0) j=-j;
    if(i>a.m || j>a.m) return 0;
    return a.row[i+j][i<j?i:j];
}
static int64_t height(Grid a,int i,int j){
    return 4*(int64_t)get(a,i,j)-get(a,i-1,j)-get(a,i+1,j)-get(a,i,j-1)-get(a,i,j+1);
}
static U checked(double x){
    if(!(x>=0 && x<=UINT32_MAX/4)) fail("Starting potential outside 30-bit range");
    return (U)x;
}
static U seed(Grid b,int n,int i,int j){
    // Interpolate at half-cell coordinates, rescale quadratically.
    // The central row and column of an odd grid are treated as copies
    // of the adjacent line for this initial guess only.
    if(!b.m) return 0;
    int k=2*b.m+1;
    double x=((double)(i?2*i-1:0)*k/n+1)/2;
    double y=((double)(j?2*j-1:0)*k/n+1)/2;
    int u=(int)x,v=(int)y;
    x-=u; y-=v;
    double r=(1-x)*((1-y)*get(b,u,v)+y*get(b,u,v+1))
             +x*((1-y)*get(b,u+1,v)+y*get(b,u+1,v+1));
    return checked(r*n/k*n/k+0.5);
}
static Count add(Grid a,U h){
    if(h>UINT32_MAX/4) fail("Offset too large");
    Count sum=0;
    for(int s=0;s<=2*a.m;s++)
        for(int j=lo(s,a.m);j<=s/2;j++){
            U *p=a.row[s]+j;
            if(*p>UINT32_MAX/4-h) fail("Potential exceeds fast arithmetic range");
            sum+=*p;
            *p+=h;
        }
    return sum;
}
// A toppling decrements q by one. Lowering q to ceil(sum(neighbours)/4)
// batches all currently legal topplings there. Reflections preserve
// checkerboard parity, so distinct sites of one orbit are never adjacent.
// Only the two neighbouring rows can become unstable after an update.
// All values are checked to fit 30 bits before a sweep, so sum+3 fits U.
static void relax(Grid a){
    int m=a.m,w=a.stride;
    unsigned char *flags=a.dirty;
    for(int t=0;t<(2*m+1)*w;t++) flags[t]=1;
    for(int dir=-1;;dir=-dir){
        int changed=0;
        for(int s=dir<0?2*m:0;s>=0 && s<=2*m;s+=dir){
            U *q=a.row[s];
            unsigned char *f=flags+s*w+1;
            if(!s){
                if(q[0]>a.row[1][0]){
                    q[0]=a.row[1][0]; f[w]=1; changed=1;
                }
                continue;
            }
            U *prev=a.row[s-1],*next=a.row[s+1];
            if(s<=m) prev[-1]=next[1]; // j=-1 reflected to j=1
            if(s%2==0){
                prev[s/2]=prev[s/2-1]; // i=j on the target row
                next[s/2+1]=next[s/2];
            }
            for(int t=lo(s,m)/BLOCK;t<=s/2/BLOCK;t++){
                if(!f[t])continue;
                f[t]=0;
                int start=t*BLOCK,end=start+BLOCK;
                if(start<lo(s,m)) start=lo(s,m);
                if(end>s/2+1) end=s/2+1;
                U diff=0;
                for(int j=start;j<end;j++){
                    U avg=(prev[j]+prev[j-1]+next[j]+next[j+1]+3)/4;
                    U old=q[j],z=old<avg?old:avg;
                    q[j]=z;
                    diff|=old-z;
                }
                if(diff){
                    changed=1;
                    f[t-w-1]=f[t-w]=f[t-w+1]=1;
                    if(s<2*m) f[t+w-1]=f[t+w]=f[t+w+1]=1;
                }
            }
        }
        if(!changed) break;
    }
}
#ifdef FAST_BANDS
#include "odd_identity_bands.h"
#define stabilize fastrelax
#else
#define stabilize relax
#endif
#ifdef ODD_EXPERIMENTS
#include "odd_identity_experiments.h"
#endif
static Grid solve(int n,Grid *coarse){
    Grid b={0}, c={0};
#ifdef ODD_EXPERIMENTS
    if(n==target_side && cache_input){
        b=readlevel(n/3,coarse_b);
        c=readlevel(n/9,coarse_a);
    }else
#endif
    if(n>=9) b=solve((n/3)|1,&c);
    clock_t start=clock();
    int m=n/2;
    Grid a=create(m);
    // The central formula gives (1+d^2)n^2/8 at leading order for
    // even n. For odd n use this as a guess, with an empirical linear
    // correction. Estimate the spatial shape of the error from the last
    // two levels. The factor 9 corresponds to tripling the side length.
    const double d=0.5831563736988945;
    double gap=(1+d*d)/8*n*n-0.18*n-(b.m?seed(b,n,0,0):0.);
    double drift=c.m?(double)get(b,0,0)-seed(c,2*b.m+1,0,0):0;
    double slope=(drift>n/20 && gap>0)?gap/(9*drift):0;
#ifdef ODD_EXPERIMENTS
    Plan plan=fill_trial(a,b,c,n,gap,slope);
#else
    for(int i=0;i<=m;i++) for(int j=0;j<=i;j++){
        U z=seed(b,n,i,j);
        double corr=slope?(z-(double)seed(c,n,i,j))*slope:gap;
        a.row[i+j][j]=checked(z+(corr>0?corr:0));
    }
#endif
    if(coarse) *coarse=b;
    else release(b);
    release(c);
    // Empirical safety margin. An underestimate triggers a fresh burn
    // after a larger shift. No assumption on the approximation is needed.
#ifdef ODD_EXPERIMENTS
    U step=plan.step, added=plan.first;
    add(a,plan.first);
#else
    U step=n/16+3;
    add(a,step);
#endif
    stabilize(a);
    int tries=0;
    for(;;){
        Count before=add(a,1);
        stabilize(a);
        // No representative can fall below its previous value:
        // the previous q has 4q-sum <= 3. Equality of sums suffices.
        if(add(a,0)==before) break;
        if(++tries>20 || step>=UINT32_MAX/8)fail("Burn failed");
#ifdef ODD_EXPERIMENTS
        if(plan.kind) step=after_failure(plan,tries);
        added+=step+1;
        printf("retry=%d add=%u boundary_total=%u\n",tries,step,added);fflush(NULL);
        add(a,step);
        if(!plan.kind) step*=2;
#else
        add(a,step);step*=2;
#endif
        stabilize(a);
    }
    Count mass=0;
    for(int i=0;i<=m;i++)for(int j=0;j<=i;j++){
        int64_t h=height(a,i,j);
        if(h<0||h>3)fail("Height check failed");
        mass+=h*(!i?1:!j||i==j?4:8);
    }
    printf("n=%d q_center=%u grains=%llu retries=%d cpu_seconds=%.5f\n",
           n,get(a,0,0),(unsigned long long)mass,tries,(clock()-start)/(double)CLOCKS_PER_SEC);
    fflush(NULL);
    return a;
}
int main(int argc,char **argv){
    int n=0;
    if(argc>=2) for(const char *p=argv[1];*p;p++){
        if(*p<'0' || *p>'9' || n>59049) fail("Invalid side");
        n=10*n+(*p-'0');
    }
#ifdef ODD_EXPERIMENTS
    if(n<3||n>59049||n%2==0)fail("Expected an odd side in 3..59049");
    options(argc,argv,n);
#else
    if(argc>3||n<3||n>59049||n%2==0)fail("usage: odd_identity odd_side_in_3_to_59049 [out.bin]");
#endif
    Grid a=solve(n,NULL);
#ifdef ODD_EXPERIMENTS
    if(level_out)writelevel(a,level_out);
#endif
    if(argc>=3){
        FILE *out=fopen(argv[2],"wbx");
        if(!out)fail("Cannot create new file");
        unsigned char *row=alloc(a.m+1,1);
        for(int i=0;i<=a.m;i++){
            for(int j=0;j<=i;j++) row[j]=(unsigned char)height(a,i,j);
            if(fwrite(row,1,i+1,out)!=(size_t)i+1)fail("Output error");
        }
        if(fclose(out))fail("Close error");
        free(row);
    }
    release(a);
    return 0;
}

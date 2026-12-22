/*
 * Low-memory continuation of the refined odd-square solver for N=3^k.
 * cc -O3 -std=c11 -DFAST_BANDS wide_identity.c -o wide_identity  (macOS)
 * cc -O3 -std=c11 -fopenmp wide_identity.c -o wide_identity     (OpenMP)
 * Omit both switches for sequential use. See README.md for verification.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef FAST_BANDS
#include <dispatch/dispatch.h>
static double sec(void){return clock_gettime_nsec_np(CLOCK_MONOTONIC_RAW)*1.e-9;}
#else
static double sec(void){struct timespec t;timespec_get(&t,TIME_UTC);return t.tv_sec+1.e-9*t.tv_nsec;}
#endif
#ifndef JOBS
#define JOBS 5
#endif
typedef uint32_t U;
typedef unsigned char B;
typedef unsigned long long Word;
typedef int64_t I;
static void check(int ok,const char *why){if(!ok){puts(why);fflush(NULL);exit(1);}}
static void *mem(size_t n,size_t width){
    void *p=calloc(n,width); check(p!=NULL,"Insufficient memory");return p;
}
static int lo(int s,int m){return s>m?s-m:0;}
static int imin(int x,int y){return x<y?x:y;}
static size_t count(int m){return (size_t)(m+1)*(m+2)/2;}
static double mn(double a,double b){return a<b?a:b;}
static double mx(double a,double b){return a>b?a:b;}
typedef struct {int m; U **row,*data;} Grid;
static Grid coarse(const char *name,int n){
    int m=n/2;
    Grid g={m,mem(2*m+1,sizeof(U*)),mem(count(m),sizeof(U))};
    U *p=g.data;
    for(int s=0;s<=2*m;s++){g.row[s]=p-lo(s,m);p+=s/2-lo(s,m)+1;}
    FILE *f=fopen(name,"rb");
    check(f!=NULL,"Missing coarse grid");
    U *buf=mem(m+1,sizeof(U));
    for(int i=0;i<=m;i++){
        check(fread(buf,sizeof(U),i+1,f)==(size_t)i+1,"Bad coarse file");
        for(int j=0;j<=i;j++){
            check(buf[j]<=UINT32_MAX/4,"Bad coarse value");g.row[i+j][j]=buf[j];
        }
    }
    check(fgetc(f)==EOF && !ferror(f),"Excess coarse data");fclose(f);free(buf);return g;
}
static inline U get(Grid g,int i,int j){
    if(i>g.m || j>g.m)return 0;
    return g.row[i+j][imin(i,j)];
}
static inline double interp(Grid g,double x,double y){
    int i=(int)x,j=(int)y;x-=i;y-=j;
    return (1-x)*((1-y)*get(g,i,j)+y*get(g,i,j+1))
        +x*((1-y)*get(g,i+1,j)+y*get(g,i+1,j+1));
}
static inline I seed(Grid g,int n,int i,int j){
    int k=g.m*2+1;
    double x=((double)(i?2*i-1:0)*k/n+1)/2;
    double y=((double)(j?2*j-1:0)*k/n+1)/2;
    return (I)(interp(g,x,y)*n/k*n/k+0.5);
}
static double wired(Grid g,int n,int i,int j){
    double t=(2.*g.m+2)/(n+1.);
    return interp(g,i*t,j*t);
}
static I fixed(Grid b,Grid c,int n,int i,int j){
    double x=12.*wired(b,n,i,j)-27.*wired(c,n,i,j);
    I k=(I)x;
    double r=x-k;
    if(r>.5 || (r==.5 && k%2))return k+1;
    if(r<-.5 || (r==-.5 && k%2))return k-1;
    return k;
}
static U taper(int n,int i,int j,double H){
    double x=2.*i/n,y=2.*j/n,e=0.5*(n+1)-i;
    double side=mx(2.*e,3.25*e-3.*j)+mn(n/128.,12.*e+12.);
    double corner=mx(n/40.,1.25*(5.*n/6.-i-j));
    double mid=mx(0.87*H,H-0.7*n*mx(0.,x-0.44-0.25*y));
    double outer=n*(1./32+mx(1.375*(0.46-y),0.65*(y-0.46))
                    +3.*mx(0.,0.53+0.4*y-x));
    return (U)mn(mn(mid,outer),mn(side,corner));
}
enum { LANES=64,BAND=80 };
typedef struct {
    B *block,**row;
    Word *mask;
    int m,w,dir,bands,next;
    unsigned *stats;
    size_t bytes;
} Fast;
static Fast create(int m){
    int w=m/(LANES*64)+3,bands_n=2*m/BAND+1;
    Fast a={.m=m,.w=w,.bands=bands_n,.bytes=count(m)+10*(m+1)};
    a.row=mem(2*m+2,sizeof(B*));
    a.block=mem(a.bytes,1);
    a.mask=mem((2*m+2)*w,sizeof(Word));
    a.stats=mem(bands_n,sizeof(unsigned));
    B *p=a.block+2;
    for(int s=0;s<=2*m+1;s++){
        a.row[s]=p-lo(s,m);
        p+=s/2-lo(s,m)+1+3;
    }
    return a;
}
static B val(Fast *a,int i,int j){
    if(i<0)i=-i;
    if(j<0)j=-j;
    if(i>a->m||j>a->m)return 0;
    return a->row[i+j][imin(i,j)];
}
static int height(Fast *a,int i,int j){
    return (int8_t)(4*val(a,i,j)-val(a,i+1,j)-val(a,i-1,j)-val(a,i,j+1)-val(a,i,j-1));
}
typedef struct {int mode,step,tries,added;} Plan;
static Plan seed_grid(Fast *a,const char *third,const char *ninth){
    int m=a->m,n=2*m+1;
    Grid b=coarse(third,n/3),c=coarse(ninth,n/9);
    const double d=0.5831563736988945;
    double target=(1+d*d)/8*n*n-0.18*n;
    double gap=target-seed(b,n,0,0);
    double drift=(double)get(b,0,0)-seed(c,n/3,0,0);
    double slope=(drift>n/20 && gap>0)?gap/(9*drift):0;
    double miss=target-fixed(b,c,n,0,0);
    int mode=miss>=n/5.?5:(n>=19683?1:0);
    int step=n/16+3;
    Plan p={mode, step,0,mode==5?0:step};
    printf("side=%d coarse=%u,%u target=%.6f gap=%.6f slope=%.12f miss=%.6f mode=%d first=%d\n",
           n,get(b,0,0),get(c,0,0),target,gap,slope,miss,mode,p.added);fflush(NULL);
    /* Only three adjacent diagonals need full 64-bit values. Validate
       every initial height before relying on its signed byte residue. */
    I *storage=mem(3*(m+5),sizeof(I));
    I *last=storage+2,*cur=last+m+5,*next=cur+m+5;
    I low=0,high=0;
    for(int s=0;s<=2*m+1;s++){
        int l=lo(s,m);
        next[l-1]=next[s/2+1]=0;
        for(int j=l;j<=s/2;j++){
            int i=s-j;
            I z;
            if(mode==5){
                z=fixed(b,c,n,i,j)+taper(n,i,j,.875*miss);
                if(z<0)z=0;
            }else{
                I u=seed(b,n,i,j);
                double extra=slope?(u-(double)seed(c,n,i,j))*slope:gap;
                z=(I)(u+mx(extra,0.));
            }
            next[j]=z;a->row[s][j]=(B)z;
        }
        if(!s){printf("predicted_center=%lld\n",(long long)next[0]);}
        if(s){
            int r=s-1;
            if(r<=m)last[-1]=next[1];
            if(!(r&1) && r){
                last[r/2]=last[r/2-1];next[r/2+1]=next[r/2];
            }
            for(int j=lo(r,m);j<=r/2;j++){
                I h=r?4*cur[j]-last[j-1]-last[j]-next[j]-next[j+1]:4*(cur[0]-next[0]);
                if(h<low)low=h;if(h>high)high=h;
                if(h< -128 || h>112){
                    printf("initial height out of range at %d,%d = %lld\n",r-j,j,(long long)h);
                    check(0,"Use a different seed");
                }
            }
        }
        I *tmp=last;last=cur;cur=next;next=tmp;
        if(s && s%20000==0){printf("initialized %d/%d diagonals\n",s,2*m+1);fflush(NULL);}
    }
    printf("initial height range %lld..%lld\n",(long long)low,(long long)high);fflush(NULL);
    free(storage);free(b.data);free(b.row);free(c.data);free(c.row);
    return p;
}
/* Add M boundary configurations. Keep the extra firings in a strip as
   32-bit integers until the remaining heights fit in signed bytes.
   Each update fires floor((h-48)/4) times at a site with h>64. The first
   untouched ring is checked as well. */
static void add(Fast *a,int M){
    if(!M)return;
    int m=a->m;
    int width=imin(m,768);
    int w=m+1;
    U *T=NULL;
    if(M>1){
        T=mem((size_t)(width+2)*w,sizeof(U));
        int *h=mem((size_t)(width+1)*w,sizeof(int));
        int reached=-1,front=0;
        for(int pass=0;;pass++){
            int peak=0;
            int lim=front;
            for(int k=0;k<=lim;k++){
                int i=m-k;
                U *t=T+(size_t)w*k;
                int *v=h+(size_t)w*k;
                if(k>reached){
                    reached=k;
                    for(int j=0;j<=i;j++)v[j]=height(a,i,j)+(k?0:M*(1+(j==m)));
                }
                for(int j=0;j<=i;j++){
                    int up=k?(int)t[j-w]:0;
                    int sum;
                    if(!i)sum=4*up;
                    else if(j==i)sum=2*(up+(int)t[j-1]);
                    else sum=up+(int)t[j+w]+(int)t[j+1]+(int)t[j?j-1:1];
                    int z=v[j]+sum-4*(int)t[j];
                    if(z>peak)peak=z;
                    if(z>64){
                        check(k<width,"Boundary preparation exceeded strip");
                        if(k==front)front++;
                        t[j]+=(U)(z-48)/4;
                    }
                }
            }
            if(peak<=64)break;
            check(pass<100000,"Boundary preparation failed");
        }
        free(h);
        printf("prepared %d boundary rings\n",reached+1);fflush(NULL);
    }
    for(int s=0;s<=2*m;s++){
        int l=lo(s,m),r=s/2;
        B *q=a->row[s];
        for(int j=l;j<=r;j++)q[j]+=(B)M;
        if(T)for(int j=l;j<=r && m-s+j<width;j++)q[j]-=(B)T[(size_t)(m-s+j)*w+j];
    }
    free(T);
}
/* Every sweep visits a site at most once and allows one firing.
   Between its last nonfiring visit and now a site can gain at most
   four chips per complete intervening sweep and eight at the ends.
   Its own firings cancel the complete sweeps. If it always fires the
   upper bound is its initial height plus four. The lower bound is
   min(0,initial). Consequently signed byte heights are exact. */
static inline unsigned strip(Fast *a,int s){
    int m=a->m;
    Word *mask=a->mask+s*a->w+1;
    B *q=a->row[s];
    if(!s){
        if((int8_t)(q[0]-a->row[1][0])>0){
            q[0]--;mask[a->w]|=1;return 1;
        }
        return 0;
    }
    int L=lo(s,m),H=s/2;
    B *prev=a->row[s-1],*next=a->row[s+1];
    if(s<=m) prev[-1]=next[1];
    if(!(s&1)){
        prev[s/2]=prev[s/2-1];
        next[s/2+1]=next[s/2];
    }
    unsigned changed=0;
    int left=L/LANES,right=H/LANES;
    for(int k=left/64;k<=right/64;k++){
        Word bits=mask[k];
        if(!bits)continue;
        mask[k]=0;
        Word same=0,down=0,up=0;
        while(bits){
            int tz=__builtin_ctzll(bits);
            int t=k*64+tz;bits&=bits-1;
            if(t<left || t>right)continue;
            int start=t*LANES,end=start+LANES;
            int j0=start<L?L:start,j1=end>H+1?H+1:end;
            B o0=q[j0],o1=q[j1-1];
            B chg=0;
            if(start==j0 && end==j1){
                B *restrict p=q+start;
                B *x=prev+start,*y=next+start;
                for(int j=0;j<LANES;j++){
                    int8_t h=(int8_t)(4*p[j]-x[j-1]-x[j]-y[j]-y[j+1]);
                    B b=(h>3); p[j]-=b;chg|=b;
                }
            }else{
                for(int j=j0;j<j1;j++){
                    int8_t h=(int8_t)(4*q[j]-prev[j-1]-prev[j]-next[j]-next[j+1]);
                    B b=(h>3);q[j]-=b;chg|=b;
                }
            }
            same|=(Word)chg<<tz;
            down|=(Word)(o0!=q[j0])<<tz;
            up|=(Word)(o1!=q[j1-1])<<tz;
        }
        if(same){
            int w=a->w;
            // A firing may leave height >=4 even if no neighbour fires.
            mask[k]|=same;
            mask[k-w]|=same|(down>>1);
            mask[k+w]|=same|(up<<1);
            if(down&1)mask[k-1-w]|=1ULL<<63;
            if(up>>63)mask[k+1+w]|=1;
            changed+=__builtin_popcountll(same);
        }
    }
    return changed;
}
static void bands(void *ctx,size_t job){
    (void)job;
    Fast *a=ctx;
    for(;;){
        int k=__atomic_fetch_add(&a->next,2,__ATOMIC_RELAXED);
        if(k>=a->bands)break;
        int from=k*BAND,to=from+BAND-1;
        if(to>2*a->m)to=2*a->m;
        unsigned changes=0;
        if(a->dir<0)for(int s=to;s>=from;s--)changes+=strip(a,s);
        else for(int s=from;s<=to;s++)changes+=strip(a,s);
        a->stats[k]=changes;
    }
}
static const char *path,*scratch;
static double saved;
static void checkpoint(Fast *a,Plan p){
    if(!path)return;
    FILE *f=fopen(scratch,"wbx");
    if(!f){puts("Cannot open temporary snapshot");return;}
    int ok=fwrite(&a->m,sizeof(int),1,f)==1 && fwrite(&p,sizeof(p),1,f)==1
        && fwrite(a->block,1,a->bytes,f)==a->bytes;
    int err=fclose(f);
    if(!ok || err || rename(scratch,path))puts("Snapshot write failed");
    else printf("saved checkpoint at retry=%d\n",p.tries);
    saved=sec();fflush(NULL);
}
static Plan restore(Fast *a){
    FILE *f=fopen(path,"rb");Plan p;int m;
    check(f && fread(&m,sizeof(int),1,f)==1 && m==a->m && fread(&p,sizeof(p),1,f)==1
        && fread(a->block,1,a->bytes,f)==a->bytes && fgetc(f)==EOF && !ferror(f),"Bad checkpoint");
    fclose(f);return p;
}
static void stabilize(Fast *a,Plan p,int burn){
    for(int s=0;s<=2*a->m;s++)for(int k=0;k<a->w;k++)a->mask[s*a->w+k]=~0ULL;
    double st=sec(),report=st;
    int sweeps=0;
#ifdef FAST_BANDS
    dispatch_queue_t queue=dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT,0);
#endif
    for(;;){
        a->dir=(sweeps%2)?1:-1;
        for(int k=0;k<2;k++){
           a->next=k;
#ifdef FAST_BANDS
           dispatch_apply_f(JOBS,queue,a,bands);
#elif defined(_OPENMP)
#pragma omp parallel num_threads(JOBS)
           { bands(a,0); }
#else
           bands(a,0);
#endif
        }
        unsigned changes=0;
        for(int k=0;k<a->bands;k++)changes+=a->stats[k];
        sweeps++;
        if(!changes || sweeps%128==0){
            if(!changes || sec()-report>60 || sweeps==128){
                report=sec();
                printf("burn=%d sweep=%d changed=%u elapsed=%.2f %s\n",burn,sweeps,changes,report-st,changes?"":"stable");
                fflush(NULL);
            }
            if(!burn && path && sec()-saved>2700)checkpoint(a,p);
        }
        if(!changes)break;
    }
    // Independent full pass, without the activity masks.
    for(int s=0;s<=2*a->m;s++)for(int j=lo(s,a->m);j<=s/2;j++){
        if(height(a,s-j,j)>3)check(0,"Stabilization did not close");
    }
}
/* With one burn no site fires twice. A second firing would require
   more than one from a neighbour before the first such second firing.
   Thus equality modulo 256 of q before/after suffices. */
static int test(Fast *a,Plan p){
    int m=a->m;
    B *before=mem(a->bytes,1);
    for(size_t u=0;u<a->bytes;u++)before[u]=a->block[u];
    add(a,1);stabilize(a,p,1);
    size_t missed=0;
    for(int s=0;s<=2*m;s++){
        B *q=a->row[s],*old=before+(q-a->block);
        for(int j=lo(s,m);j<=s/2;j++){
            B d=(B)(q[j]-old[j]);check(d<2,"Burn displacement error");missed+=d;
        }
    }
    free(before);
    printf("missed=%llu\n",(Word)missed);fflush(NULL);
    return missed==0;
}
static void output(Fast *a,const char *name){
    FILE *f=fopen(name,"wbx");check(f!=NULL,"Cannot open new output");
    int m=a->m;
    /* Block the transpose from diagonal to triangular file order. */
    enum { ROWS=128 };
    B *buf=mem((size_t)ROWS*(m+1),1);
    Word mass=0;
    for(int start=0;start<=m;start+=ROWS){
        int end=imin(start+ROWS-1,m);
        for(int s=start;s<=2*end;s++){
            int left=s>end?s-end:0,right=imin(s-start,s/2);
            for(int j=left;j<=right;j++){
                int i=s-j;
                int h=height(a,i,j);
                check(h>=0 && h<=3,"Invalid final height");
                buf[(i-start)*(m+1)+j]=(B)h;
                mass+=h*(!i?1:(!j||i==j)?4:8);
            }
        }
        for(int i=start;i<=end;i++)
            check(fwrite(buf+(i-start)*(m+1),1,i+1,f)==(size_t)i+1,"Write failed");
    }
    free(buf);
    check(fclose(f)==0,"Close failed");
    printf("grains=%llu representatives=%llu\n",mass,(Word)count(m));fflush(NULL);
}
int main(int argc,char **argv){
    check(argc==5||argc==7||argc==8,"usage: wide_identity N new.bin third.q ninth.q [state state.tmp [resume]]");
    int n=atoi(argv[1]);
    check(n==729 || n==2187 || n==6561 || n==19683 || n==59049 || n==177147,"Unsupported side");
    check(!fopen(argv[2],"rb"),"Output already exists");
    if(argc>=7){
        path=argv[5];scratch=argv[6];
        if(argc==7)check(!fopen(path,"rb"),"Choose a fresh checkpoint or request resume");
        if(argc==8)check(argv[7][0]=='r',"Expected resume");
        check(!fopen(scratch,"rb"),"Choose a fresh temporary checkpoint name");
    }
    Fast a=create(n/2);Plan p;
    saved=sec();
    if(argc==8)p=restore(&a);
    else{
        p=seed_grid(&a,argv[3],argv[4]);add(&a,p.added);
        checkpoint(&a,p);
    }
    for(;;){
        stabilize(&a,p,0);
        if(test(&a,p))break;
        int s=p.step, k=++p.tries;
        check(k<=14,"Retry limit reached");
        int batch=(s+7)/8;
        if(!p.mode)batch=s<<(k-1);
        else if(p.mode==1 && k==1)batch=s;
        else if(p.mode==1 && k==2)batch=(s+1)/2;
        else if(k>=6)batch<<=(k-5);
        check(batch<=1000000,"Batch too large");
        p.added+=1+batch;
        printf("retry=%d add=%d total=%d\n",k,batch,p.added);fflush(NULL);
        add(&a,batch);checkpoint(&a,p);
    }
    printf("successful burn, retries=%d copies=%d\n",p.tries,p.added+1);fflush(NULL);
    output(&a,argv[2]);
    free(a.block);free(a.row);free(a.mask);free(a.stats);
    return 0;
}

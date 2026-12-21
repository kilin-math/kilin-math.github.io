/* Active blocks are 64 cells. uint8 mirrors only used after the height
   range check. One toppling per vertex per sweep, in bands separated
   by at least 80 diagonals. At any vertex the height during these sweeps
   stays between min(H_initial,0) and max(H_initial+4,11). For the upper
   bound, after the last visit without a firing its height was <= 3,
   and each neighbour can have fired at most once in the last sweep
   and once in each following sweep. The intervening firings at the
   vertex cancel the interior rounds. If it always fires, from the start
   of this phase it can gain at most four. Thus we can recover the
   current height from q mod 256 and refresh q every 224 sweeps. */
typedef unsigned char B;
typedef unsigned long long Word;
#include <dispatch/dispatch.h>
static double sec(void){return clock_gettime_nsec_np(CLOCK_MONOTONIC_RAW)*1.e-9;}
enum { LANES=64, BAND=80, PERIOD=224, JOBS=3 };
typedef struct {
    B *block,**row;
    Word *mask,*touched;
    int m,w,dir,bands,next;
    unsigned *stats;
} Fast;
static inline Word bit(int t){return 1ULL<<(t&63);}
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
            a->touched[s*w+1+k]|=same;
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
static void syncq(Grid a,Fast f){
    a.row[0][0]-=(B)(a.row[0][0]-f.row[0][0]);
    for(int s=1;s<=2*f.m;s++){
        int L=lo(s,f.m),H=s/2;
        Word *touched=f.touched+s*f.w+1;
        for(int k=L/(LANES*64);k<=H/(LANES*64);k++){
            Word b=touched[k];
            if(!b)continue;
            touched[k]=0;
            while(b){
                int t=k*64+__builtin_ctzll(b);
                b&=b-1;
                int start=t*LANES,end=start+LANES;
                if(start<L)start=L;
                if(end>H+1)end=H+1;
                U *q=a.row[s]; B *p=f.row[s];
                for(int j=start;j<end;j++){
                   q[j]-=(B)(q[j]-p[j]);
                }
            }
        }
    }
}
/* Process large heights near the wired boundary before byte sweeps. */
static int settle(Grid a){
    int m=a.m;
    for(int pass=0;;pass++){
        int peak=0,low=0;
        for(int r=0;r<=2*m;r++){
            int s=2*m-r;
            U *q=a.row[s];
            if(!s){
                int64_t h=4*((int64_t)q[0]-a.row[1][0]);
                if(h< -128 || h>INT32_MAX)return 0;
                if(h<low)low=h;
                if(h>peak)peak=h;
                if(h>3)q[0]=a.row[1][0];
                continue;
            }
            U *prev=a.row[s-1],*next=a.row[s+1];
            if(s<=m) prev[-1]=next[1];
            if(!(s&1)){
                prev[s/2]=prev[s/2-1];
                next[s/2+1]=next[s/2];
            }
            int L=lo(s,m),H=s/2;
            for(int j=L;j<=H;j++){
                U ns=prev[j-1]+prev[j]+next[j]+next[j+1];
                int64_t h=4*(int64_t)q[j]-ns;
                if(h< -128 || h>INT32_MAX)return 0;
                if(h>peak)peak=h;
                if(h<low)low=h;
                if(h>3)q[j]=(ns+3)/4;
            }
        }

        if(peak<=80){
            // At most four neighbours fire later in this sweep, each at
            // most 20 times. The final height is therefore at most 83.
            printf("prep passes %d last height range %d..%d\n",pass+1,low,peak);fflush(NULL);
            return 1;
        }
    }
}
static void fastrelax(Grid a){
    int m=a.m;
    if(m<200 || !settle(a)){relax(a);return;}
    size_t cnt=(size_t)(m+1)*(m+2)/2+10*(m+1);
    int w=m/(LANES*64)+3,bands_n=2*m/BAND+1;
    Fast f={.m=m,.w=w,.bands=bands_n};
    f.row=alloc(2*m+2,sizeof(B*));
    f.block=alloc(cnt,1);
    f.mask=alloc((2*m+2)*w,sizeof(Word));
    f.touched=alloc((2*m+2)*w,sizeof(Word));
    f.stats=alloc(bands_n,sizeof(unsigned));
    for(size_t t=0;t<cnt;t++) f.block[t]=(B)a.data[t];
    for(int s=0;s<=2*m+1;s++){
        f.row[s]=f.block+(a.row[s]-a.data);
        for(int k=0;k<w;k++)f.mask[s*w+k]=~0ULL;
    }
    double st=sec(),report=st;
    int sweeps=0;
    dispatch_queue_t queue=dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT,0);
    // A band only touches the neighbouring rows. The separation
    // within each parity class makes concurrent writes disjoint.
    for(;;){
        f.dir=(sweeps%2)?1:-1;
        for(int k=0;k<2;k++){
           f.next=k;
           dispatch_apply_f(JOBS,queue,&f,bands);
        }
        unsigned changes=0;
        for(int k=0;k<bands_n;k++)changes+=f.stats[k];
        sweeps++;
        int done=!changes;
        if(done || sweeps%PERIOD==0){
            syncq(a,f);
            if(done || sec()-report>30 || sweeps==PERIOD){
                report=sec();
                printf("fast sweep=%d changed=%u q=%u wall=%.2f %s\n",sweeps,changes,get(a,0,0),report-st,done?"stable":"");
                fflush(NULL);
            }
        }
        if(done)break;
    }
    free(f.row);free(f.block);free(f.mask);free(f.touched);free(f.stats);
    // Verify closure and finish with the 32-bit sweep.
    relax(a);
}

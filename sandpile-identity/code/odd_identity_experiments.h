/*
 * Optional seed and boundary schedules for odd_identity.c. Compile with
 * -DODD_EXPERIMENTS and optionally -DFAST_BANDS. Modes:
 * 0 original, 1 same prediction with smaller last batches,
 * 2 fixed two-level extrapolation with staged uniform boundary additions,
 * 3 adaptive combination with a tapered shift, 4 untapered two-level shift,
 * 5 refined version of 3 with a second cap in the outer part of the square.
 *
 * The estimates below only select trial integers. The ordinary burning and
 * range checks are used in every mode. No target grid is an input.
 */
static int experiment;
static int target_side;
static int cache_input;
static const char *level_out;
static const char *coarse_b, *coarse_a;
static const char *variant_names[]={"original","staged","fixed","hybrid","plain","refined"};
static int same_string(const char *a, const char *b){
    while(*a && *a==*b){a++;b++;}
    return *a==*b;
}
static void options(int argc, char **argv, int n) {
    if(argc!=4 && argc!=5 && argc!=6)
        fail("usage: odd_identity N new.bin original|staged|fixed|hybrid|plain|refined [new.q OR third.q ninth.q]");
    target_side=n;
    experiment=-1;
    for(int k=0;k<6;k++)if(same_string(argv[3],variant_names[k]))experiment=k;
    if(experiment<0) fail("Unknown mode");
    if(argc==5) level_out=argv[4];
    if(argc==6){
        if(n<27 || n%9)fail("Cached solve needs an odd multiple of 9 >= 27");
        cache_input=1;coarse_b=argv[4];coarse_a=argv[5];
    }
}
static Grid readlevel(int n, const char *name) {
    Grid a=create(n/2);
    FILE *f=fopen(name,"rb");
    U *buf=alloc(n,sizeof(U));
    for(int i=0;i<=a.m;i++){
        if(!f || fread(buf,sizeof(U),i+1,f)!=(size_t)(i+1))fail("Bad coarse file");
        for(int j=0;j<=i;j++){
            if(buf[j]>UINT32_MAX/4)fail("Coarse value out of range");
            a.row[i+j][j]=buf[j];
        }
    }
    unsigned char excess;
    if(fread(&excess,1,1,f)!=0 || ferror(f))fail("Unexpected cache size");
    fclose(f);free(buf);return a;
}
static void writelevel(Grid a,const char *name){
    FILE *f=fopen(name,"wbx");
    if(!f)fail("Cannot open new potential file");
    U *buf=alloc(a.m+1,sizeof(U));
    for(int i=0;i<=a.m;i++){
        for(int j=0;j<=i;j++)buf[j]=a.row[i+j][j];
        if(fwrite(buf,sizeof(U),i+1,f)!=(size_t)(i+1))fail("Potential output error");
    }
    if(fclose(f))fail("Potential close failed");
    free(buf);
}
/* Align the zero exterior, using the centered map t -> t (k+1)/(n+1).
 * Fixed weights apply BEFORE any rounding. */
static double wired(Grid a,int n,int i,int j){
    double t=(2.*a.m+2)/(n+1.);
    double x=i*t,y=j*t;
    int u=(int)x,v=(int)y;
    x-=u; y-=v;
    return (1-x)*((1-y)*get(a,u,v)+y*get(a,u,v+1))
              +x*((1-y)*get(a,u+1,v)+y*get(a,u+1,v+1));
}
static int64_t round_even(double x){
    if(!(x> -4294967296. && x<4294967296.))fail("Prediction out of range");
    int64_t i=(int64_t)x;
    double f=x-i;
    if(f>0.5 || (f==0.5 && i%2))return i+1;
    if(f< -0.5 || (f== -0.5 && i%2))return i-1;
    return i;
}
static int64_t predict(Grid b,Grid c,int n,int i,int j){
    return round_even(12.*wired(b,n,i,j)-27.*wired(c,n,i,j));
}
static double mn(double a,double b){return a<b?a:b;}
static double mx(double a,double b){return a>b?a:b;}
/* A constant added to the potential is expensive near the exterior,
 * where the true correction must vanish. Clip it using distance to a
 * side and distance along the diagonal. Reduce it outside the middle.
 * These are performance heuristics, not bounds on the identity. */
static U taper(int n,int i,int j,double H){
    double x=2.*i/n,y=2.*j/n;
    double edge=0.5*(n+1)-i;
    double side=mn(3.25*edge,mx(2.25*edge,3.25*edge-j));
    double corner=mx(n/40.,1.25*(5.*n/6.-i-j));
    double mid=mx(0.875*H,H-0.7*n*mx(0.,x-0.44-0.25*y));
    return (U)mn(mid,mn(side,corner));
}
/* Both tapers were tuned on samples of the known 59049 square. The
 * smaller slope along the side reduces excess away from the axis.
 * Keep a thin margin at the edge, then impose a V-shaped cap around
 * y=0.46 beyond x=0.53+0.4*y, easing it off towards the centre. */
static U refined_taper(int n,int i,int j,double H){
    double x=2.*i/n,y=2.*j/n;
    double edge=0.5*(n+1)-i;
    double side=mx(2.*edge,3.25*edge-3.*j)+mn(n/128.,12.*edge+12.);
    double corner=mx(n/40.,1.25*(5.*n/6.-i-j));
    double mid=mx(0.87*H,H-0.7*n*mx(0.,x-0.44-0.25*y));
    double outer=n*(1./32+mx(1.375*(0.46-y),0.65*(y-0.46))
                    +3.*mx(0.,0.53+0.4*y-x));
    return (U)mn(mn(mid,outer),mn(side,corner));
}
typedef struct {int kind; U first; U step;} Plan;
static Plan fill_trial(Grid a,Grid b,Grid c,int n,double gap,double slope){
    int mode=experiment;
    if(n%9 || n<729)mode=0;
    U step=n/16+3;
    double miss=mode?gap+seed(b,n,0,0)-predict(b,c,n,0,0):0;
    if((mode==3 || mode==5) && miss<n/5.)mode=1;
    if(mode==1 && n<19683)mode=0;
    double H=mx(0.,0.875*miss);
    if(H>n*2.)fail("Shift out of range");
    for(int i=0;i<=a.m;i++)for(int j=0;j<=i;j++){
        U z;
        if(mode<2){
            U p=seed(b,n,i,j);
            double corr=slope?(p-(double)seed(c,n,i,j))*slope:gap;
            z=checked(p+(corr>0?corr:0));
        }else{
            int64_t p=predict(b,c,n,i,j);
            if(mode==3)p+=taper(n,i,j,H);
            if(mode==5)p+=refined_taper(n,i,j,H);
            z=checked(p>0?(double)p:0.);
        }
        a.row[i+j][j]=z;
    }
    U first=step;
    if(mode==2)first=(U)mx(step,0.75*miss+0.5);
    if(mode==3 || mode==5)first=0;
    if(mode==4)first=(U)mx(step,H+0.5);
    printf("plan n=%d mode=%s miss=%.2f center_before_shift=%u first=%u\n",
           n,variant_names[mode],miss,get(a,0,0),first);fflush(NULL);
    return (Plan){mode,first,step};
}
static U after_failure(Plan p,int tries){
    if(p.kind==0)return p.step;
    if(p.kind==1 && tries==1)return p.step;
    if(p.kind!=3 && p.kind!=5 && tries<=1+(p.kind==1))return (p.step+1)/2;
    U small=(p.step+7)/8;
    if(tries<6)return small;
    /* Fall back to growth if a prediction badly underestimates the answer. */
    return small<<(tries-5);
}

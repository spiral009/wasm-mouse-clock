/* Mouse-trailing clock — core logic in WebAssembly.
 * Ported from siakhooi/javascript-clock-mouse-pointer (classic DHTML clock).
 * The easing/trail physics and all trig positioning run here; JS only does DOM.
 * sin/cos are imported from the JS host (freestanding wasm has no libm).
 */
#define MAXN 16      /* max face/hand elements */
#define MAXD 48      /* max date characters    */

extern double js_sin(double);
extern double js_cos(double);

static const double PI    = 3.141592653589793;
static const double CH    = 40.0;   /* ClockHeight */
static const double CW    = 40.0;   /* ClockWidth  */
static const double SPEED = 0.6;
static const double STEP  = 0.06;
static const double HANDY = -7.0;
static const double HANDX = -2.5;

static int N = 12, HN = 3, MN = 4, SN = 5, DN = 0;

/* trail A (face + hands share it), trail B (date) */
static double Yf[MAXN], Xf[MAXN]; static int yi[MAXN], xi[MAXN];
static double Yd[MAXD], Xd[MAXD]; static int dyi[MAXD], dxi[MAXD];
static double currStep = 0.0;

/* output: (top,left) pairs in order face,hours,minutes,seconds,date */
static double out[2 * (MAXN + MAXN + MAXN + MAXN + MAXD)];

static int jround(double v){ return (int)(v >= 0 ? v + 0.5 : v - 0.5); }

__attribute__((visibility("default")))
void set_counts(int n,int hn,int mn,int sn,int dn){
  if(n>MAXN)n=MAXN; if(hn>MAXN)hn=MAXN; if(mn>MAXN)mn=MAXN;
  if(sn>MAXN)sn=MAXN; if(dn>MAXD)dn=MAXD;
  N=n; HN=hn; MN=mn; SN=sn; DN=dn;
}

__attribute__((visibility("default")))
double* out_ptr(void){ return out; }

__attribute__((visibility("default")))
double* tick(double xmouse,double ymouse,int secs,int mins,int hr){
  double sec = -1.57  + (PI*secs)/30.0;
  double mn  = -1.57  + (PI*mins)/30.0;
  double hrs = -1.575 + (PI*hr)/6.0 + (PI*mins)/360.0;

  double Split  = 360.0 / (N ? N : 1);
  double Dsplit = DN ? 360.0 / DN : 0.0;
  double HH = CH/4.5, HW = CW/4.5;

  /* easing trail B (date) */
  if(DN){
    Yd[0]+=(ymouse-Yd[0])*SPEED; dyi[0]=jround(Yd[0]);
    Xd[0]+=(xmouse-Xd[0])*SPEED; dxi[0]=jround(Xd[0]);
    for(int i=1;i<DN;i++){
      Yd[i]+=(dyi[i-1]-Yd[i])*SPEED; dyi[i]=jround(Yd[i]);
      Xd[i]+=(dxi[i-1]-Xd[i])*SPEED; dxi[i]=jround(Xd[i]);
    }
  }
  /* easing trail A (face + hands) */
  Yf[0]+=(ymouse-Yf[0])*SPEED; yi[0]=jround(Yf[0]);
  Xf[0]+=(xmouse-Xf[0])*SPEED; xi[0]=jround(Xf[0]);
  for(int i=1;i<N;i++){
    Yf[i]+=(yi[i-1]-Yf[i])*SPEED; yi[i]=jround(Yf[i]);
    Xf[i]+=(xi[i-1]-Xf[i])*SPEED; xi[i]=jround(Xf[i]);
  }

  int o=0;
  for(int i=0;i<N;i++){
    double a=-1.0471+(i*Split*PI)/180.0;
    out[o++]=yi[i]+CH*js_sin(a);
    out[o++]=xi[i]+CW*js_cos(a);
  }
  for(int i=0;i<HN;i++){ out[o++]=yi[i]+HANDY+i*HH*js_sin(hrs); out[o++]=xi[i]+HANDX+i*HW*js_cos(hrs); }
  for(int i=0;i<MN;i++){ out[o++]=yi[i]+HANDY+i*HH*js_sin(mn);  out[o++]=xi[i]+HANDX+i*HW*js_cos(mn);  }
  for(int i=0;i<SN;i++){ out[o++]=yi[i]+HANDY+i*HH*js_sin(sec); out[o++]=xi[i]+HANDX+i*HW*js_cos(sec); }
  for(int i=0;i<DN;i++){
    double a=currStep+(i*Dsplit*PI)/180.0;
    out[o++]=dyi[i]+CH*1.5*js_sin(a);
    out[o++]=dxi[i]+CW*1.5*js_cos(a);
  }
  currStep-=STEP;
  return out;
}

#include <quantiva/aabb3_expand_i32.h>
#include <assert.h>
#include <stdint.h>
static uint32_t state=UINT32_C(0x9aabb190);
static uint32_t rnd(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int32_t sv(void){uint32_t u=rnd();if(u<=(uint32_t)INT32_MAX)return(int32_t)u;return(int32_t)(-(int32_t)(UINT32_MAX-u)-1);}
static int32_t mn(int32_t a,int32_t b){return a<b?a:b;}static int32_t mx(int32_t a,int32_t b){return a>b?a:b;}
static int oracle(const int32_t*b,uint32_t d,int32_t*r){for(unsigned i=0;i<3;++i){int64_t l=(int64_t)b[i]-(int64_t)d,u=(int64_t)b[i+3]+(int64_t)d;if(b[i]>b[i+3]||l<INT32_MIN||u>INT32_MAX)return 0;r[i]=(int32_t)l;r[i+3]=(int32_t)u;}return 1;}
int main(void){
 static int32_t boxes[3375][6]; int32_t out[6]; unsigned n=0;
 for(int32_t x0=-2;x0<=2;++x0)for(int32_t x1=x0;x1<=2;++x1)
 for(int32_t y0=-2;y0<=2;++y0)for(int32_t y1=y0;y1<=2;++y1)
 for(int32_t z0=-2;z0<=2;++z0)for(int32_t z1=z0;z1<=2;++z1){boxes[n][0]=x0;boxes[n][1]=y0;boxes[n][2]=z0;boxes[n][3]=x1;boxes[n][4]=y1;boxes[n][5]=z1;++n;}
 for(unsigned i=0;i<n;++i)for(uint32_t d=0;d<3;++d){int32_t r[6];int ok=oracle(boxes[i],d,r);int actual=quantiva_aabb3_expand_i32(boxes[i][0],boxes[i][1],boxes[i][2],boxes[i][3],boxes[i][4],boxes[i][5],d,out);assert(actual==ok);if(ok)for(unsigned k=0;k<6;++k)assert(out[k]==r[k]);}
 for(unsigned i=0;i<100000;++i){int32_t v[6],b[6],r[6];for(unsigned k=0;k<6;++k)v[k]=sv();for(unsigned k=0;k<3;++k){b[k]=mn(v[k],v[k+3]);b[k+3]=mx(v[k],v[k+3]);}uint32_t d=rnd();int ok=oracle(b,d,r);int actual=quantiva_aabb3_expand_i32(b[0],b[1],b[2],b[3],b[4],b[5],d,out);assert(actual==ok);if(ok)for(unsigned k=0;k<6;++k)assert(out[k]==r[k]);}
 for(unsigned k=0;k<6;++k)out[k]=(int32_t)(70+k);
 assert(!quantiva_aabb3_expand_i32(INT32_MIN,0,0,INT32_MIN,1,1,1,out));for(unsigned k=0;k<6;++k)assert(out[k]==(int32_t)(70+k));
 assert(!quantiva_aabb3_expand_i32(0,0,0,1,1,1,0,0));
 return 0;
}

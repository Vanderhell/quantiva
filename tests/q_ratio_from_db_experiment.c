#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <quantiva/q_ratio_from_db_q16.h>
static uint32_t s=596;static uint32_t rng(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}static int64_t even(long double v){long double f=floorl(v),r=v-f;int64_t q=(int64_t)f;if(r>0.5L||(r==0.5L&&q%2!=0))++q;return q;}
static int64_t maxerr=0;
static int check(int32_t db){int32_t o=77;long double v=powl(10.0L,((long double)db/65536.0L)/20.0L)*65536.0L;int64_t q=even(v);int ok=q<=INT32_MAX;if(quantiva_q_ratio_from_db_q16(db,&o)!=ok)return 0;if(ok&&llabs((long long)o-q)>maxerr)maxerr=llabs((long long)o-q);if(ok&&llabs((long long)o-q)>3){printf("mismatch db=%ld got=%ld ref=%lld err=%lld\n",(long)db,(long)o,(long long)q,(long long)llabs((long long)o-q));return 0;}if(!ok&&o!=77)return 0;return 1;}
int main(void){int32_t db;uint32_t i;
#ifdef QUANTIVA_EMBEDDED_TEST
 const int32_t db_step=131072;const uint32_t random_count=100u;
#else
 const int32_t db_step=1;const uint32_t random_count=1000000u;
#endif
 for(db=-7000000;db<=6553600;db+=db_step)if(!check(db))return 1;
 if(!check(-7000000)||!check(6553600))return 1;
 for(i=0;i<random_count;i++){db=(int32_t)(rng()%13553601u)-7000000;if(!check(db))return 2;}int32_t o=77;if(!quantiva_q_ratio_from_db_q16(INT32_MIN,&o)||o!=0)return 3;o=77;if(quantiva_q_ratio_from_db_q16(INT32_MAX,&o)||o!=77)return 4;if(quantiva_q_ratio_from_db_q16(0,0))return 5;printf("range grid + seeded long-double pow differential PASS; max error %lld raw codes\n",(long long)maxerr);return 0;}

#include <assert.h>
#include <stdint.h>
#include <quantiva/required_velocity_q.h>
int main(void){int32_t o=123;assert(quantiva_required_velocity_q(0,32768,65536,&o)&&o==65536);assert(quantiva_required_velocity_q(0,0,65536,&o)&&o==0);o=123;assert(!quantiva_required_velocity_q(0,-32768,65536,&o)&&o==123);assert(!quantiva_required_velocity_q(0,0,0,0));return 0;}

#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif


void shifter(
	//Input
  const TOP_TYPE_I*    	  x_i,      // x_i[n-1:0]
  const TOP_TYPE_I*    	  y_i,      // y_i[n-1:0]
  const TOP_OPC_TYPE*     opc_i,
	
	//Output
  TOP_TYPE_O*         	  res_o     // res_o[n:0], carry=res_o[n]
)
{
	const uint8_t steps = y_i->sig & SHIFT_MASK;
	uint64_t carry_bit, carry;
	switch (opc_i->sig) {
		case SHL:
			if (steps > 0) {
				carry_bit = 1ULL << (TOP_WIDTH_I - steps);
				carry = x_i->sig & carry_bit;
				if (carry > 0) {
					carry = 1ULL << TOP_WIDTH_I;
				}
				res_o->sig = x_i->sig << steps;
				res_o->sig = res_o->sig | carry;
			}
			else {
				res_o->sig = x_i->sig;
			}
			break;
		case SHR:
			if (steps > 0) {
				carry_bit = 1ULL << (steps - 1);
				carry = x_i->sig & carry_bit;
				if (carry > 0) {
					carry = 1ULL << TOP_WIDTH_I;
				}
				res_o->sig = x_i->sig >> steps;
				res_o->sig = res_o->sig | carry;
			}
			else {
				res_o->sig = x_i->sig;
			}
			break;
		case RLA:
			carry_bit = 1ULL << (TOP_WIDTH_I - 1);
			carry = x_i->sig & carry_bit;
			if (carry > 0) {
				carry = 1ULL << TOP_WIDTH_I;
			}
			res_o->sig = x_i->sig << 1;
			res_o->sig = res_o->sig | carry;
			break;
		default:
			res_o->sig = 0;
	}
	
	
}

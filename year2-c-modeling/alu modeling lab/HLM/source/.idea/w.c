#ifndef LOGIC_TYPE_H
#include "../../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../../header/generic.h"
#endif


static uint64_t merge_nibbles(uint64_t x, uint64_t y) {
	uint64_t pair_1 = (x & slice_1) | ((y & slice_1) << 4);
	uint64_t pair_2 = (x & slice_2) | ((y & slice_2) << 4);
	uint64_t pair_3 = (x & slice_3) | ((y & slice_3) << 4);
	uint64_t pair_4 = (x & slice_4) | ((y & slice_4) << 4);
	return (pair_1 | (pair_2 << 4) | (pair_3 << 8) | (pair_4 << 12)) & TOP_MASK_I;
}



void shifter12(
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
		case SHLA:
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
		case SHLC:
			if (steps > 0) {
				carry_bit = 1ULL << (TOP_WIDTH_I - steps);
				carry = x_i->sig & carry_bit;
				if (carry > 0) {
					carry = 1ULL << TOP_WIDTH_I;
				}
				res_o->sig = ((x_i->sig << steps) | (x_i->sig >> (TOP_WIDTH_I - steps))) & TOP_MASK_I;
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
		case SHRA:
			if (steps > 0) {
				carry_bit = 1ULL << (steps - 1);
				carry = x_i->sig & carry_bit;
				if (carry > 0) {
					carry = 1ULL << TOP_WIDTH_I;
				}
				uint64_t sign_ext = 0;
				if ((x_i->sig & TOP_MSBMASK_I) != 0) {
					sign_ext = ((1ULL << steps) - 1) << (TOP_WIDTH_I - steps);
				}
				res_o->sig = (x_i->sig >> steps) | sign_ext;
				res_o->sig = res_o->sig | carry;
			}
			else {
				res_o->sig = x_i->sig;
			}
			break;
		case SHRC:
			if (steps > 0) {
				carry_bit = 1ULL << (steps - 1);
				carry = x_i->sig & carry_bit;
				if (carry > 0) {
					carry = 1ULL << TOP_WIDTH_I;
				}
				res_o->sig = ((x_i->sig >> steps) | (x_i->sig << (TOP_WIDTH_I - steps))) & TOP_MASK_I;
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
		case RRA:
			carry_bit = 1ULL;
			carry = x_i->sig & carry_bit;
			if (carry > 0) {
				carry = 1ULL << TOP_WIDTH_I;
			}
			res_o->sig = x_i->sig >> 1;
			res_o->sig = res_o->sig | carry;
			break;
		default:
			res_o->sig = 0;
			break;
	}
}

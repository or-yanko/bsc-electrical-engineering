#ifndef LOGIC_TYPE_H
#include "../lib/logic_type.h"
#endif

#ifndef SIM_CONST_H
#include "../header/generic.h"
#endif

void arithmetic(
	// Input
	const TOP_TYPE_I *x_i, // x_i[n-1:0]
	const TOP_TYPE_I *y_i, // y_i[n-1:0]
	const TOP_OPC_TYPE *opc_i,
	// Output
	TOP_TYPE_O *res_o // res_o[n:0], carry=res_o[n]
)
{
	uint64_t x = (uint64_t)(x_i->sig & TOP_MASK_I);
	uint64_t y = (uint64_t)(y_i->sig & TOP_MASK_I);
	uint64_t res = 0;
	switch (opc_i->sig)
	{
		case ADD:
			res = x + y;
			break;
		case SUB:
			res = x - y;
			break;
		case MUL:
			res = x * y;
			break;
		case NEG:
			res = 0 - x;
			break;
		default:
			res = 0;
			break;
	}
	// we create 1FFFF hex with defined and mask it with res to get the 17 little bits.
	res_o->sig = res & (TOP_MSBMASK_O | TOP_MASK_I);
}

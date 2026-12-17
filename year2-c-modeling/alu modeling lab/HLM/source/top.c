#include "arithmetic.c"
#include "logic.c"
#include "shifter.c"

/*******************************************************************************
                                Top module
*******************************************************************************/
void top(
    // Input
    const TOP_TYPE_I *x_i, // x_i[n-1:0]
    const TOP_TYPE_I *y_i, // y_i[n-1:0]
    const TOP_OPC_TYPE *opc_i,

    // Output
    TOP_TYPE_O *alures_o, // alures_o[n:0]
    logic1 *Cflag_o,
    logic1 *Nflag_o,
    logic1 *Zflag_o,
    logic1 *Vflag_o)
{
  // set all in signals to 0
  TOP_TYPE_I x_arith = {0}, y_arith = {0};
  TOP_TYPE_I x_logic = {0}, y_logic = {0};
  TOP_TYPE_I x_shift = {0}, y_shift = {0};

  // set all out signals to 0
  TOP_TYPE_O res_arith = {0};
  TOP_TYPE_O res_logic = {0};
  TOP_TYPE_O res_shift = {0};

  // mask and get the opcode
  uint8_t module_sel = opc_i->sig & ALU_MODULE_MASK;

  // set the unit inputs that have matching opcode
  switch (module_sel)
  {
  case ARITHMETIC_SEL:
    x_arith.sig = x_i->sig;
    y_arith.sig = y_i->sig;
    break;
  case SHIFTER_SEL:
    x_shift.sig = x_i->sig;
    y_shift.sig = y_i->sig;
    break;
  case LOGIC_SEL:
    x_logic.sig = x_i->sig;
    y_logic.sig = y_i->sig;
    break;
  default:
    break;
  }

  // activate 3 modules
  arithmetic(&x_arith, &y_arith, opc_i, &res_arith);
  logic(&x_logic, &y_logic, opc_i, &res_logic);
  shifter(&x_shift, &y_shift, opc_i, &res_shift);

  // set output for unit
  switch (module_sel)
  {
  case ARITHMETIC_SEL:
    alures_o->sig = res_arith.sig;
    break;
  case SHIFTER_SEL:
    alures_o->sig = res_shift.sig;
    break;
  case LOGIC_SEL:
    alures_o->sig = res_logic.sig;
    break;
  default:
    alures_o->sig = 0;
    break;
  }

  /*calc flags*/
  // most left bit : n
  if ((alures_o->sig & TOP_MSBMASK_O) != 0)
    Cflag_o->sig = 1;
  else
    Cflag_o->sig = 0;

  // sign bit : n-1

  if ((alures_o->sig & TOP_MSBMASK_I) != 0)
    Nflag_o->sig = 1;
  else
    Nflag_o->sig = 0;

  // res is 0
  if ((alures_o->sig & TOP_MASK_I) == 0)
    Zflag_o->sig = 1;
  else
    Zflag_o->sig = 0;

  // do v flag ==========================================<>
  Vflag_o->sig = 0;

  if (opc_i->sig == ADD || opc_i->sig == SUB)
  {
    uint8_t x_msb = 0;
    uint8_t y_msb = 0;
    uint8_t r_msb = 0;
    uint8_t opc0 = opc_i->sig & 1;

    if ((x_i->sig & TOP_MSBMASK_I) != 0)
      x_msb = 1;
    if ((y_i->sig & TOP_MSBMASK_I) != 0)
      y_msb = 1;
    if ((alures_o->sig & TOP_MSBMASK_I) != 0)
      r_msb = 1;

    Vflag_o->sig = !(x_msb ^ y_msb ^ opc0) && (x_msb ^ r_msb);
  }
}





#include "f4_common.h"


// @f4 0x141ecb130
// hkbAttachmentModifier::isValid   hkbattachmentmodifier.cpp:144
namespace f4m_141ecb140 {
extern uint64_t hkStringPtr_op_assign(uint64_t, uint64_t);

uint8_t hkbAttachmentModifier_isValid(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 0x98);
  if (value1 == 0) {
    value2 = hkStringPtr_op_assign((uint64_t)(argument3), (uint64_t)("You must provide an Attachment Setup"));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  if (((*(char *)(value1 + 0x2c) == '\x03') && (*(float *)(value1 + 0x18) == 0.0)) &&
     (*(float *)(value1 + 0x20) == 0.0)) {
    value2 = hkStringPtr_op_assign((uint64_t)(argument3), (uint64_t)("When using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL both the gain and fixUpGain cannot be zero."));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  return (1);
}
}   // namespace f4m_141ecb140

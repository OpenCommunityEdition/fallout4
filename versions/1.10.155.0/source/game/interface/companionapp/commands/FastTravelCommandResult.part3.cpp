#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f8d90
// FastTravelCommandResult::Serialize   fasttravelcommandresult.cpp:39
namespace f4m_1409f8da0 {
extern uint8_t DAT_142c4bb83[];
extern uint8_t FastTravelCommandResult_FastTravelAllowedKeySC[];
extern uint8_t FastTravelCommandResult_FailureMessageKeySC[];
void PipboyCommandResult_Serialize();
uint64_t BSFixedStringCS_QString(uint64_t);
uint64_t Json_Value_ctor(uint64_t, uint8_t);
uint64_t Json_Value_op_at(uint64_t, uint64_t);
void Json_Value_op_assign(uint64_t, uint64_t);
uint64_t Json_Value_ctor_2(uint64_t, uint64_t);

void FastTravelCommandResult_Serialize(int64_t argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t *value3;
  uint8_t value4 [48];
  
  PipboyCommandResult_Serialize();
  value1 = BSFixedStringCS_QString((uint64_t)(reinterpret_cast<uintptr_t>(FastTravelCommandResult_FastTravelAllowedKeySC)));
  value2 = Json_Value_ctor((uint64_t)(value4),(uint8_t)(*(uint8_t *)(argument1 + 0x10)));
  value1 = Json_Value_op_at((uint64_t)(argument2),(uint64_t)(value1));
  Json_Value_op_assign((uint64_t)(value1),(uint64_t)(value2));
  if (*(char *)(argument1 + 0x10) == '\0') {
    value3 = DAT_142c4bb83;
    if (*(uint8_t **)(argument1 + 0x18) != (uint8_t *)0x0) {
      value3 = *(uint8_t **)(argument1 + 0x18);
    }
    value1 = BSFixedStringCS_QString((uint64_t)(reinterpret_cast<uintptr_t>(FastTravelCommandResult_FailureMessageKeySC)));
    value2 = Json_Value_ctor_2((uint64_t)(value4),(uint64_t)(value3));
    value1 = Json_Value_op_at((uint64_t)(argument2),(uint64_t)(value1));
    Json_Value_op_assign((uint64_t)(value1),(uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_1409f8da0

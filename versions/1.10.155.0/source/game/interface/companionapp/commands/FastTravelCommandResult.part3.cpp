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

// @f4 0x142a76110
// `dynamic initializer for 'FastTravelCommandResult::FailureMessageKeySC''   fasttravelcommandresult.cpp:25
namespace f4m_142a76120 {
class BSFixedString;

extern BSFixedString FastTravelCommandResult_FailureMessageKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_FailureMessageKeySC();
extern int atexit_f(void (*cleanup)());

void init_FailureMessageKeySC()
{
    BSFixedStringCS_ctor(&FastTravelCommandResult_FailureMessageKeySC, "message");
    atexit_f(destroy_FailureMessageKeySC);
}
}   // namespace f4m_142a76120

// @f4 0x142a76140
// `dynamic initializer for 'FastTravelCommandResult::FastTravelAllowedKeySC''   fasttravelcommandresult.cpp:24
namespace f4m_142a76150 {
class BSFixedString;

extern BSFixedString FastTravelCommandResult_FastTravelAllowedKeySC;
extern void BSFixedStringCS_ctor(BSFixedString* value, const char* text);
extern void destroy_FastTravelAllowedKeySC();
extern int atexit_f(void (*cleanup)());

void init_FastTravelAllowedKeySC()
{
    BSFixedStringCS_ctor(&FastTravelCommandResult_FastTravelAllowedKeySC, "allowed");
    atexit_f(destroy_FastTravelAllowedKeySC);
}
}   // namespace f4m_142a76150

// @f4 0x142bc7390
// `dynamic atexit destructor for 'FastTravelCommandResult::FailureMessageKeySC''
namespace f4m_142bc73a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelCommandResult_FailureMessageKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_FailureMessageKeySC() { BSFixedStringCS_dtor(&FastTravelCommandResult_FailureMessageKeySC); }
}   // namespace f4m_142bc73a0

// @f4 0x142bc73a0
// `dynamic atexit destructor for 'FastTravelCommandResult::FastTravelAllowedKeySC''
namespace f4m_142bc73b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelCommandResult_FastTravelAllowedKeySC;
void BSFixedStringCS_dtor(void *object);

void destroy_FastTravelAllowedKeySC() { BSFixedStringCS_dtor(&FastTravelCommandResult_FastTravelAllowedKeySC); }
}   // namespace f4m_142bc73b0

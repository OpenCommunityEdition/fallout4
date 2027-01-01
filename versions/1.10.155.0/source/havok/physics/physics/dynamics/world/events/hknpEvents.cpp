#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418eed40
// hknpBodyActivationEvent::printCommand   hknpevents.cpp:13
namespace f4m_1418eed50 {
struct BodyActivationEvent_1418eed50 {
    uint64_t unk00;
    uint32_t id;         
    uint8_t activated;   
};

void* hkOstream_op_shift_left(void* stream, const char* text);
void* hkOstream_op_shift_left_2(void* stream, uint32_t value);

void* hknpBodyActivationEvent_printCommand(BodyActivationEvent_1418eed50* event, void* unused, void* stream)
{
    hkOstream_op_shift_left(stream, "BodyActivationEvent ");
    if (event->activated != 0)
        hkOstream_op_shift_left(stream, " Activated");
    else
        hkOstream_op_shift_left(stream, " Deactivated");
    uint32_t id = event->id;
    void* result = hkOstream_op_shift_left(stream, " Id=");
    return hkOstream_op_shift_left_2(result, id);
}
}   // namespace f4m_1418eed50

// @f4 0x1418eedb0
// hknpBodyExitedBroadPhaseEvent::printCommand   hknpevents.cpp:29
namespace f4m_1418eedc0 {
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);
extern void hkOstream_op_shift_left_2(uint64_t, uint64_t);

void hknpBodyExitedBroadPhaseEvent_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left((uint64_t)(argument3), (uint64_t)("BodyExitedBroadPhaseEvent id="));
  hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1418eedc0

// @f4 0x1418eede0
// hknpBodyBreachedExpandedAabbEvent::printCommand   hknpevents.cpp:34
namespace f4m_1418eedf0 {
class hkOstream {
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int u);
};
class hknpWorld;

struct hknpEvent {
    uint16_t m_type;
    uint16_t m_sizeInBytes;
    uint32_t m_flags;
};
struct hknpUnaryBodyEvent : public hknpEvent {
    uint32_t m_bodyId;   // 08
};
struct hknpBodyBreachedExpandedAabbEvent : public hknpUnaryBodyEvent {
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1418eedf0
void hknpBodyBreachedExpandedAabbEvent::printCommand(hknpWorld* world, hkOstream& out) const {
    const unsigned int id = m_bodyId;
    out << "BodyBreachedExpandedAabbEvent id=" << id;
}
}   // namespace f4m_1418eedf0

// @f4 0x1418eee10
// hknpUnaryBodyDebugEvent::printCommand   hknpevents.cpp:45
namespace f4m_1418eee20 {
extern uint8_t DAT_142cfcc10[];
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left_2(uint64_t, uint64_t);

void hknpUnaryBodyDebugEvent_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_op_shift_left((uint64_t)(argument3), (uint64_t)("UnaryBodyDebugEvent id="));
  value2 = hkOstream_op_shift_left_2((uint64_t)(value2), (uint64_t)(value1));
  hkOstream_op_shift_left((uint64_t)(value2), (uint64_t)(DAT_142cfcc10));
  hkOstream_op_shift_left((uint64_t)(argument3), (uint64_t)(argument1 + 0xc));
  return;
}
}   // namespace f4m_1418eee20

// @f4 0x1418eee80
// hknpBinaryBodyDebugEvent::printCommand   hknpevents.cpp:39
namespace f4m_1418eee90 {
extern uint8_t DAT_142cfcc10[];
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);
extern uint64_t hkOstream_op_shift_left_2(uint64_t, uint64_t);

void hknpBinaryBodyDebugEvent_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_op_shift_left((uint64_t)(argument3), (uint64_t)("BinaryBodyDebugEvent id[0]="));
  value3 = hkOstream_op_shift_left_2((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_op_shift_left((uint64_t)(value3), (uint64_t)(", id[1]="));
  value3 = hkOstream_op_shift_left_2((uint64_t)(value3), (uint64_t)(value1));
  hkOstream_op_shift_left((uint64_t)(value3), (uint64_t)(DAT_142cfcc10));
  hkOstream_op_shift_left((uint64_t)(argument3), (uint64_t)(argument1 + 0x10));
  return;
}
}   // namespace f4m_1418eee90

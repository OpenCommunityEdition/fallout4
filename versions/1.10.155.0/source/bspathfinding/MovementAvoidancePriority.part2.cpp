#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14253a210
// MovementAvoidancePriority::Write   movementavoidancepriority.cpp:26
namespace f4m_14253a220 {
class Stream_14253a220
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteUInt32(uint32_t value);
};

struct Pair_14253a220
{
    void MovementAvoidancePriority_Write(Stream_14253a220* stream);

    uint32_t first;
    uint32_t second;
};

void Pair_14253a220::MovementAvoidancePriority_Write(Stream_14253a220* stream)
{
    stream->WriteUInt32(first);
    stream->WriteUInt32(second);
}
}   // namespace f4m_14253a220

// @f4 0x14253a250
// MovementAvoidancePriority::Read   movementavoidancepriority.cpp:34
namespace f4m_14253a260 {
struct Stream_14253a260 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

// Writes the object's first two 32-bit members to the stream, one after the other (its fifth virtual function).
void MovementAvoidancePriority_Read(uint32_t* object, Stream_14253a260* stream)
{
    stream->Write(object);
    stream->Write(object + 1);
}
}   // namespace f4m_14253a260

// @f4 0x142b3cad0
// `dynamic initializer for 'MovementAvoidancePriority::MaxPrioritySC''   movementavoidancepriority.cpp:20
namespace f4m_142b3cae0 {
void destroy_MaxPrioritySC();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxPrioritySC()
{
    atexit_f(destroy_MaxPrioritySC);
}
}   // namespace f4m_142b3cae0

// @f4 0x142b3cae0
// `dynamic initializer for 'MovementAvoidancePriority::MinPrioritySC''   movementavoidancepriority.cpp:21
namespace f4m_142b3caf0 {
void destroy_MinPrioritySC();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MinPrioritySC()
{
    atexit_f(destroy_MinPrioritySC);
}
}   // namespace f4m_142b3caf0

// @f4 0x142b3caf0
// `dynamic initializer for 'MovementAvoidancePriority::StaticPrioritySC''   movementavoidancepriority.cpp:22
namespace f4m_142b3cb00 {
void destroy_StaticPrioritySC();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_StaticPrioritySC()
{
    atexit_f(destroy_StaticPrioritySC);
}
}   // namespace f4m_142b3cb00

// @f4 0x142c03280
// `dynamic atexit destructor for 'MovementAvoidancePriority::MaxPrioritySC''
namespace f4m_142c03290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxPrioritySC()
{
}
}   // namespace f4m_142c03290

// @f4 0x142c03290
// `dynamic atexit destructor for 'MovementAvoidancePriority::MinPrioritySC''
namespace f4m_142c032a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MinPrioritySC()
{
}
}   // namespace f4m_142c032a0

// @f4 0x142c032a0
// `dynamic atexit destructor for 'MovementAvoidancePriority::StaticPrioritySC''
namespace f4m_142c032b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_StaticPrioritySC()
{
}
}   // namespace f4m_142c032b0

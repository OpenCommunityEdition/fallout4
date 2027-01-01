#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x142535dd0
// MovementMessageWarpToMultiple::GetType   movementmessagewarptomultiple.cpp:44
namespace f4m_142535de0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535de0

// @f4 0x142535e10
// MovementMessageWarpToMultiple::GetClassType   movementmessagewarptomultiple.cpp:52
namespace f4m_142535e20 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535e20

// @f4 0x142535e60
// MovementMessageWarpToMultiple::Write   movementmessagewarptomultiple.cpp:72
namespace f4m_142535e70 {
// src: RTTI (MovementMessageWarpToMultiple, virtual slot 3) and a reasoned name: writes the number of warp targets to
// the stream, then lets each 0x50-byte target write itself through the same slot.

class MessageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

class WarpTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    char unk08[0x50 - 0x08];
};

// src: RTTI (MovementMessage)
class MovementMessage
{
public:
    virtual ~MovementMessage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    void* unk08;   // 08
};

// src: RTTI (MovementMessageWarpToMultiple)
class MovementMessageWarpToMultiple : public MovementMessage
{
public:
    void Write(MessageStream& stream);

    BSTArrayHeapAllocator targets;   // 10: WarpTarget block
    BSTArrayBase targetCount;        // 20
};

void MovementMessageWarpToMultiple::Write(MessageStream& stream)
{
    uint32_t count = targetCount.size;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        WarpTarget& target = ((WarpTarget*)targets.data)[i];
        target.Write(stream);
    }
}
}   // namespace f4m_142535e70

// @f4 0x142b3c4f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageWarpToMultiple''   movementmessagewarptomultiple.cpp:24
namespace f4m_142b3c500 {
extern int icrc;
extern unsigned char DAT_146594a80[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageWarpToMultiple();

void init_autoRegisterMovementMessageWarpToMultiple()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a80, icrc);
    atexit_f(destroy_autoRegisterMovementMessageWarpToMultiple);
}
}   // namespace f4m_142b3c500

// @f4 0x142c03170
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageWarpToMultiple''
namespace f4m_142c03180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a80;

void destroy_autoRegisterMovementMessageWarpToMultiple()
{
    DAT_146594a80 = &DAT_142d484d8;
}
}   // namespace f4m_142c03180

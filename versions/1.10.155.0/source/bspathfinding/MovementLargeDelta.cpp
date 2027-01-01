#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1424f3250
// MovementLargeDelta::CurrentState::SaveGame   movementlargedelta.cpp:94
namespace f4m_1424f3260 {
struct Src_1424f3260 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void MovementLargeDelta_CurrentState_SaveGame(Src_1424f3260* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(obj, self->unk00);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(obj, self->unk04);
}
}   // namespace f4m_1424f3260

// @f4 0x1424f3290
// MovementLargeDelta::CurrentState::LoadGame   movementlargedelta.cpp:101
namespace f4m_1424f32a0 {
struct VTable_1424f32a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*func20)(void* self, uint32_t* out);
};

struct Object_1424f32a0 {
    VTable_1424f32a0* vtable;
};

extern "C" void MovementLargeDelta_CurrentState_LoadGame(uint32_t* out, Object_1424f32a0* obj)
{
    uint32_t value;
    obj->vtable->func20(obj, &value);
    out[0] = value;
    obj->vtable->func20(obj, &value);
    out[1] = value;
}
}   // namespace f4m_1424f32a0

// @f4 0x1424f32e0
// MovementLargeDelta::DesiredState::Clear   movementlargedelta.cpp:118
namespace f4m_1424f32f0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows MovementLargeDelta::DesiredState here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// Clears a spin lock, releasing its owning thread and lock count.
void MovementLargeDelta_DesiredState_Clear(PairOfUInt32* lock)
{
    lock->first = 0;
    lock->second = 0;
}
}   // namespace f4m_1424f32f0

// @f4 0x1424f32f0
// MovementLargeDelta::DesiredState::SaveGame   movementlargedelta.cpp:125
namespace f4m_1424f3300 {
struct Src_1424f3260 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void MovementLargeDelta_DesiredState_SaveGame(Src_1424f3260* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(obj, self->unk00);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(obj, self->unk04);
}
}   // namespace f4m_1424f3300

// @f4 0x1424f3330
// MovementLargeDelta::DesiredState::LoadGame   movementlargedelta.cpp:132
namespace f4m_1424f3340 {
struct VTable_1424f32a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*func20)(void* self, uint32_t* out);
};

struct Object_1424f32a0 {
    VTable_1424f32a0* vtable;
};

extern "C" void MovementLargeDelta_DesiredState_LoadGame(uint32_t* out, Object_1424f32a0* obj)
{
    uint32_t value;
    obj->vtable->func20(obj, &value);
    out[0] = value;
    obj->vtable->func20(obj, &value);
    out[1] = value;
}
}   // namespace f4m_1424f3340

// @f4 0x1424f3380
// MovementLargeDelta::IdleSelectionData::Clear   movementlargedelta.cpp:148
namespace f4m_1424f3390 {
struct Object_1424f3390
{
    void MovementLargeDelta_IdleSelectionData_Clear();

    void* first; // 0x00
    void* second; // 0x08
};

// Clears both pointers.
void Object_1424f3390::MovementLargeDelta_IdleSelectionData_Clear()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1424f3390

// @f4 0x1424f3390
// MovementLargeDelta::IdleSelectionData::SaveGame   movementlargedelta.cpp:156
namespace f4m_1424f33a0 {
struct Stream_1424f33a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

// Writes the record's four 32-bit values to the stream (its fifth virtual function), one after the other.
void MovementLargeDelta_IdleSelectionData_SaveGame(const uint32_t* record, Stream_1424f33a0* stream)
{
    stream->Write(record[0]);
    stream->Write(record[1]);
    stream->Write(record[2]);
    stream->Write(record[3]);
}
}   // namespace f4m_1424f33a0

// @f4 0x1424f33e0
// MovementLargeDelta::IdleSelectionData::LoadGame   movementlargedelta.cpp:163
namespace f4m_1424f33f0 {
class DispatchInterface1424f33f0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f33f0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f33f0_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f33f0_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t MovementLargeDelta_IdleSelectionData_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface1424f33f0_1b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1) = value3;
    reinterpret_cast<DispatchInterface1424f33f0_2f*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value7;
    reinterpret_cast<DispatchInterface1424f33f0_44*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value11 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value11;
    reinterpret_cast<DispatchInterface1424f33f0_59*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value15 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value15;
    return value15;
}
}   // namespace f4m_1424f33f0

// @f4 0x1424f3480
// MovementLargeDelta::SetFromStateFromUInt32   movementlargedelta.cpp:299
namespace f4m_1424f3490 {
bool MovementLargeDelta_SetFromStateFromUInt32(uint32_t packed, uint32_t* out)
{
    uint32_t group = packed >> 16;
    bool valid = group < 3 && (packed & 0xffff) < 4;
    if (valid) {
        out[0] = group;
        out[1] = packed & 0xffff;
    }
    return valid;
}
}   // namespace f4m_1424f3490

// @f4 0x1424f34b0
// MovementLargeDelta::SetToStateFromUInt32   movementlargedelta.cpp:314
namespace f4m_1424f34c0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

uint8_t MovementLargeDelta_SetToStateFromUInt32(uint32_t argument1, uint32_t *argument2)
{
    uint8_t valid = (argument1 >> 0x10) < 3 && (argument1 & 0xffff) < 7;
    if (valid) {
        *argument2 = argument1 >> 0x10;
        *(argument2 + 1) = argument1 & 0xffff;
    }
    return valid;
}
}   // namespace f4m_1424f34c0

// @f4 0x1424f3820
// MovementLargeDelta::GenerateIdleSelectionString   movementlargedelta.cpp:326
namespace f4m_1424f3830 {
extern "C" unsigned char __ImageBase[];
extern const char DAT_142c4bb83[];
extern const char DAT_142c5cf1c[];

int BSsprintf(char*, unsigned long long, const char*, ...);

struct MovementLargeDelta {
    struct CurrentState {
        int eFromSpeed;      // SPEED of the state we are coming from
        int eFromDirection;  // FROM_DIRECTION of that state
    };

    static void GenerateIdleSelectionString(const CurrentState& arFromState, char* apBuffer,
                                            unsigned int auiMaxBufferSize);
};

// src: PC_PDB_2019 0x1424f3830
void MovementLargeDelta::GenerateIdleSelectionString(const CurrentState& arFromState, char* apBuffer,
                                                     unsigned int auiMaxBufferSize)
{
    const char* const* speedNames = (const char* const*)(&__ImageBase[0x38a4818]);
    const char* const* directionNames = (const char* const*)(&__ImageBase[0x38a4830]);

    bool moving = arFromState.eFromSpeed != 0;
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", speedNames[arFromState.eFromSpeed],
              moving ? DAT_142c5cf1c : DAT_142c4bb83,
              moving ? directionNames[arFromState.eFromDirection] : DAT_142c4bb83);
}
}   // namespace f4m_1424f3830

// @f4 0x1424f38a0
// MovementLargeDelta::GenerateIdleSelectionString   movementlargedelta.cpp:336
namespace f4m_1424f38b0 {
// src: PC_PDB_2019 0x1424f38b0

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (BSsprintf and its parameters)
int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

// the two tables of names (speeds and directions), globals the shared map does not name
extern const char* const DAT_1438a4818[];
extern const char* const DAT_1438a4850[];

// src: PDB 1.10.155 (the scope's enumerations, DesiredState and GenerateIdleSelectionString)
namespace MovementLargeDelta
{
enum SPEED
{
    STANDING = 0,
    WALKING = 1,
    RUNNING = 2,
    SPEED_COUNT = 3
};

enum TO_DIRECTION
{
    TO_FACING_FORWARD = 0,
    TO_STRAFING_RIGHT = 1,
    TO_STRAFING_BACKWARD = 2,
    TO_STRAFING_LEFT = 3,
    TO_FACING_RIGHT = 4,
    TO_FACING_BACKWARD = 5,
    TO_FACING_LEFT = 6,
    TO_DIRECTION_COUNT = 7
};

struct DesiredState
{
    SPEED eToSpeed;
    TO_DIRECTION eToDirection;
};

void GenerateIdleSelectionString(const DesiredState& arToState, char* apBuffer, unsigned int auiMaxBufferSize);

void GenerateIdleSelectionString(const DesiredState& arToState, char* apBuffer, unsigned int auiMaxBufferSize)
{
    const bool bMoving = arToState.eToSpeed != STANDING;
    const bool bNotStrafing = arToState.eToDirection < TO_STRAFING_RIGHT || arToState.eToDirection > TO_STRAFING_LEFT;
    const char* pszDirection = (bMoving || bNotStrafing) ? DAT_1438a4850[arToState.eToDirection] : "";
    const char* pszSeparator = (bMoving || bNotStrafing) ? "_" : "";
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", DAT_1438a4818[arToState.eToSpeed], pszSeparator, pszDirection);
}
}
}   // namespace f4m_1424f38b0

// @f4 0x1424f3940
// MovementLargeDelta::IEnumVisitor::~IEnumVisitor   movementlargedelta.cpp:170
namespace f4m_1424f3950 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c980d8[];
}

void MovementLargeDelta_IEnumVisitor_dtor(void* self)
{
    *(void**)self = DAT_142c980d8;
}
}   // namespace f4m_1424f3950

// @f4 0x1424f3960
// MovementLargeDelta::ForEachPossibleFromState   movementlargedelta.cpp:348
namespace f4m_1424f3970 {
struct SearchState_1424f3970
{
    uint32_t first;                  
    uint32_t second;                 
};

struct SearchObject_1424f3970
{
    virtual void unk00() = 0;        
    virtual void unk08() = 0;        
    virtual int unk10(SearchState_1424f3970* state) = 0;  
};

void MovementLargeDelta_ForEachPossibleFromState(SearchObject_1424f3970* object)
{
    SearchState_1424f3970 state = {0, 0};
    int result = object->unk10(&state);
    if (result == 1)
    {
        for (uint32_t first = 1; result == 1 && first < 3; ++first)
        {
            state.first = first;
            for (uint32_t second = 0; result == 1 && second < 4; ++second)
            {
                state.second = second;
                result = object->unk10(&state);
            }
        }
    }
}
}   // namespace f4m_1424f3970

// @f4 0x1424f39e0
// MovementLargeDelta::ForEachPossibleToState   movementlargedelta.cpp:373
namespace f4m_1424f39f0 {
namespace MovementLargeDelta
{
// src: reasoned names for the two indices of a destination state
struct ToState
{
    unsigned int group;
    unsigned int index;
};

// src: reasoned name for the visitor's continuation result
enum VisitResult
{
    kContinue = 1
};

// src: PC_PDB_2019 0x1424f39f0
struct IEnumVisitor
{
    virtual ~IEnumVisitor() = 0;
    virtual VisitResult Visit(const ToState& state) = 0; // src: reasoned from the state callback
};

void ForEachPossibleToState(IEnumVisitor& arVisitor);
}

// src: PC_PDB_2019 0x1424f39f0
void MovementLargeDelta::ForEachPossibleToState(MovementLargeDelta::IEnumVisitor& arVisitor)
{
    ToState toState = { 0, 0 };
    VisitResult result = arVisitor.Visit(toState);
    if (result == kContinue)
    {
        unsigned int group = 1;
        for (unsigned int index = 4; result == kContinue && index < 7; ++index)
        {
            toState.index = index;
            result = arVisitor.Visit(toState);
        }

        VisitResult groupResult = result;
        for (; groupResult == kContinue && group < 3; ++group)
        {
            toState.group = group;
            for (unsigned int index = 0; groupResult == kContinue && index < 7; ++index)
            {
                toState.index = index;
                groupResult = arVisitor.Visit(toState);
            }
        }
    }
}
}   // namespace f4m_1424f39f0

// @f4 0x1424f3aa0
// BSPathingStreamRead::ReadEnum<enum MovementLargeDelta::FROM_DIRECTION>   bspathingstream.h:142
namespace f4m_1424f3ab0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source1424f3ab0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source1424f3ab0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_1424f3ab0

// @f4 0x1424f3ac0
// BSPathingStreamRead::ReadEnum<enum MovementLargeDelta::SPEED>   bspathingstream.h:142
namespace f4m_1424f3ad0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source1424f3ad0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_2(Source1424f3ad0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_1424f3ad0

// @f4 0x1424f3ae0
// BSPathingStreamRead::ReadEnum<enum MovementLargeDelta::TO_DIRECTION>   bspathingstream.h:142
namespace f4m_1424f3af0 {
struct ValueReader
{
    void** dispatch;

    int Read(uint32_t& value)
    {
        typedef int (*ReadValue)(ValueReader*, uint32_t&);
        return reinterpret_cast<ReadValue>(dispatch[4])(this, value);
    }
};

int BSPathingStreamRead_ReadEnum_3(ValueReader* reader, uint32_t& result)
{
    uint32_t value;
    const int status = reader->Read(value);
    result = value;
    return status;
}
}   // namespace f4m_1424f3af0

// @f4 0x142b399f0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b39a00 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b39a00

// @f4 0x142b39a10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b39a20 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b39a20

// @f4 0x142b39a30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b39a40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b39a40

// @f4 0x142b39a50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b39a60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b39a60

// @f4 0x142b39a70
// `anonymous namespace'::`dynamic initializer for 'fMaxForwardAngleSC''   movementlargedelta.cpp:57
namespace f4m_142b39a80 {
extern float DEG_TO_RAD;
extern float DAT_142c494e8;
extern float fMaxForwardAngleSC_f;

void init_fMaxForwardAngleSC()
{
	fMaxForwardAngleSC_f = DAT_142c494e8 * DEG_TO_RAD;
}
}   // namespace f4m_142b39a80

// @f4 0x142b39a90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b39aa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b39aa0

// @f4 0x142b39ab0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b39ac0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b39ac0

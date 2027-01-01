#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142567a30
// PathIdleData::Write   pathfollowerstateplayidle.cpp:31
namespace f4m_142567a40 {
uint64_t MovementCorrection_Write(uint64_t);
uint64_t IdleResultMovementData_Write(uint64_t, uint64_t);
class DispatchInterface142567a40_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142567a40_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface142567a40_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t PathIdleData_Write(uint64_t arg1, uint64_t arg2)
{
    MovementCorrection_Write((arg1 + 4));
    IdleResultMovementData_Write(arg1 + 0xa0, arg2);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x180);
    reinterpret_cast<DispatchInterface142567a40_36*>(arg2)->Invoke(value4);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(arg1 + 0x184);
    reinterpret_cast<DispatchInterface142567a40_46*>(arg2)->Invoke(static_cast<uint32_t>(value7));
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg1 + 0x185);
    return reinterpret_cast<DispatchInterface142567a40_60*>(arg2)->Invoke(static_cast<uint32_t>(value10));
}
}   // namespace f4m_142567a40

// @f4 0x142567aa0
// PathIdleData::Read   pathfollowerstateplayidle.cpp:41
namespace f4m_142567ab0 {
struct BSPathingStreamRead {
    virtual void vf0() = 0;
    virtual void DoRead_2(float* out) = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void DoRead_11(bool* out) = 0;
};

void MovementCorrection_Read(unsigned char* correction, BSPathingStreamRead* stream); // MovementCorrection::Read // src: PDB 1.10.155
void IdleResultMovementData_Read(unsigned char* idleData, BSPathingStreamRead* stream);   // IdleResultMovementData::Read // src: PDB 1.10.155

struct PathIdleData { // src: PDB 1.10.155
    unsigned int m_uiRefCount;       // 0x0, BSIntrusiveRefCounted
    unsigned char Correction[0x9c];  // 0x4
    unsigned char IdleData[0xe0];    // 0xa0
    float StrafingZAngle;            // 0x180
    bool UsingGoalAngle;             // 0x184
    bool StrafingIdle;               // 0x185
};

void PathIdleData_Read(PathIdleData* self, BSPathingStreamRead* arStream) { // PathIdleData::Read // src: PDB 1.10.155
    MovementCorrection_Read(self->Correction, arStream);
    IdleResultMovementData_Read(self->IdleData, arStream);
    arStream->DoRead_2(&self->StrafingZAngle);
    arStream->DoRead_11(&self->UsingGoalAngle);
    arStream->DoRead_11(&self->StrafingIdle);
}
}   // namespace f4m_142567ab0

// @f4 0x142567b10
// PathFollowerStatePlayIdle::PathFollowerStatePlayIdle   pathfollowerstateplayidle.cpp:54
namespace f4m_142567b20 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_1430366c8[];
void IPathFollowerState_ctor(Object* apThis);

Object* PathFollowerStatePlayIdle_ctor(Object* apThis)
{
	IPathFollowerState_ctor(apThis);
	apThis->pVtable = DAT_1430366c8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_142567b20

// @f4 0x142567b40
// PathFollowerStatePlayIdle::~PathFollowerStatePlayIdle   pathfollowerstateplayidle.cpp:60
namespace f4m_142567b50 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void IPathFollowerState_dtor(void* self);
extern "C" void* DAT_1430366c8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct PathFollowerStatePlayIdle_142567b50 {
    void* vtable;
    long* ref;
};

extern "C" void PathFollowerStatePlayIdle_dtor(PathFollowerStatePlayIdle_142567b50* self)
{
    long* ref = self->ref;
    self->vtable = &DAT_1430366c8;
    if (ref != nullptr) {
        if (_InterlockedDecrement(ref) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(ref) + 0x170);
            MovementCorrection_dtor(reinterpret_cast<uint8_t*>(ref) + 4);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ref, false);
        }
    }
    IPathFollowerState_dtor(self);
}
}   // namespace f4m_142567b50

// @f4 0x142567bc0
// PathFollowerStatePlayIdle::Init   pathfollowerstateplayidle.cpp:68
namespace f4m_142567bd0 {
extern const float NiPoint3_ZERO[3];  // the zero point

void PathFollowerStatePlayIdle_Init(void* object, void* first, void* second, const float* offset, float radius, void* third);

// Calls PathFollowerStatePlayIdle_Init with the zero point NiPoint3_ZERO as the offset and a radius of 0.
void PathFollowerStatePlayIdle_Init_2(void* object, void* first, void* second, void* third)
{
    PathFollowerStatePlayIdle_Init(object, first, second, NiPoint3_ZERO, 0.0f, third);
}
}   // namespace f4m_142567bd0

// @f4 0x142567de0
// PathFollowerStatePlayIdle::OnPlayIdleResult   pathfollowerstateplayidle.cpp:160
namespace f4m_142567df0 {
struct Counted_142568a00 {
    volatile long refCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(Counted_142568a00* object);  // drops one reference

// Moves the state at +0x10 on (4 becomes 5, anything else 3) and drops the reference held at +0x8.
void PathFollowerStatePlayIdle_OnPlayIdleResult(char* object)
{
    uint32_t& state = *reinterpret_cast<uint32_t*>(object + 0x10);
    state = state == 4 ? 5 : 3;
    Counted_142568a00* held = *reinterpret_cast<Counted_142568a00**>(object + 8);
    if (held) {
        *reinterpret_cast<Counted_142568a00**>(object + 8) = 0;
        BSTSmartPointerIntrusiveRefCount_Release(held);
    }
}
}   // namespace f4m_142567df0

// @f4 0x142567e20
// PathFollowerStatePlayIdle::Update   pathfollowerstateplayidle.cpp:121
namespace f4m_142567e30 {
class PathFollowerStatePlayIdle;

// src: reasoned layout: the interface the idle player is asked for; slot 6 reports whether the idle still plays
class PlayIdleInterface {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual bool IsPlaying();  // slot 6
};

extern char IMovementSelectIdle_TypeString;  // the identifier of the interface asked for

// src: reasoned layout: an object that hands out interfaces by identifier (slot 3)
class PlayIdleInterfaceSource {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual PlayIdleInterface* GetInterface(const void* id);  // slot 3
};

// src: reasoned layout from this function: the path-following context, its idle source at +0x38
struct PlayIdleContextView {
    uint8_t unk00[0x38];
    PlayIdleInterfaceSource* idleSource;  // 38
};

// src: RTTI (.?AVPathFollowerStatePlayIdle@@); fields from this function
struct PathFollowerStatePlayIdleView {
    void* vtable;
    void* unk08;
    int state;  // 10
};

// src: RTTI (slot 1 of PathFollowerStatePlayIdle's vtable); the function's name is not known. Steps the idle
// state: 5 moves to 3; 3 waits while the context's idle still plays, then moves to 2; 2 reports 1.
int PathFollowerStatePlayIdle_Update(PathFollowerStatePlayIdleView* follower, PlayIdleContextView* context)
{
    switch (follower->state) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        if (context->idleSource) {
            PlayIdleInterface* idle = context->idleSource->GetInterface(&IMovementSelectIdle_TypeString);
            if (idle && idle->IsPlaying()) {
                return 0;
            }
        }
        follower->state = 2;
        return 1;
    case 5:
        follower->state = 3;
        return 0;
    }
    return 0;
}
}   // namespace f4m_142567e30

// @f4 0x142567ea0
// PathFollowerStatePlayIdle::SaveGame   pathfollowerstateplayidle.cpp:174
namespace f4m_142567eb0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);

void PathFollowerStatePlayIdle_SaveGame(int64_t argument1,int64_t *argument2)



{

  bool value1;

  

  value1 = *(int64_t *)(argument1 + 8) != 0;

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x50)))((uint64_t)(argument2), (uint64_t)(value1));

  if (value1) {

    (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(*(int64_t *)(argument1 + 8) + 0x178)));

  }

                    

                    

  (*reinterpret_cast<const StoredCallback3*>((*argument2 + 0x20)))((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));

  return;

}
}   // namespace f4m_142567eb0

// @f4 0x142567f10
// PathFollowerStatePlayIdle::LoadGame   pathfollowerstateplayidle.cpp:193
namespace f4m_142567f20 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct TargetData_142567f20;

TargetData_142567f20* MemoryManager_Allocate(uint64_t* manager, uint64_t size, uint32_t alignment, bool aligned);
TargetData_142567f20* PathIdleData_ctor(TargetData_142567f20* data);
void BSTSmartPointerIntrusiveRefCount_Release(TargetData_142567f20* data);

struct TargetData_142567f20
{
    long refCount;                 
    uint8_t unk04[0x174];          
    uint8_t unk178;                
};

struct TargetObject_142567f20
{
    uint8_t unk00[8];              
    TargetData_142567f20* data;    
    uint32_t result;               
};

struct SourceObject_142567f20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t* value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(bool* needed);
    virtual void unk58();
    virtual void unk60(void* data);
};

void PathFollowerStatePlayIdle_LoadGame(TargetObject_142567f20* target, SourceObject_142567f20* source)
{
    bool needed = false;
    source->unk50(&needed);
    if (needed) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        TargetData_142567f20* fresh = MemoryManager_Allocate(&DAT_1438cc980, 0x190, 0, false);
        if (fresh)
            fresh = PathIdleData_ctor(fresh);
        TargetData_142567f20* old = target->data;
        if (fresh != old) {
            if (fresh)
                _InterlockedIncrement(&fresh->refCount);
            target->data = fresh;
            BSTSmartPointerIntrusiveRefCount_Release(old);
        }
        source->unk60(&target->data->unk178);
    }
    uint32_t value;
    source->unk20(&value);
    target->result = value;
}
}   // namespace f4m_142567f20

// @f4 0x142567fd0
// BSPathingStreamRead::ReadEnum<enum PathFollowerStatePlayIdle::STATE>   bspathingstream.h:142
namespace f4m_142567fe0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142567fe0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source142567fe0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142567fe0

// @f4 0x142568000
// BSTSmartPointer<PathIdleData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_142568010 {
// Counted-pointer assignment: when the object changes, adds a reference to the new one (count at +0x00), stores it
// and releases the old one.

struct CountedData
{
	long refCount;  // 00
};

void BSTSmartPointerIntrusiveRefCount_Release(CountedData* a_object);

struct CountedDataPtr
{
	CountedDataPtr* BSTSmartPointer_op_assign(const CountedDataPtr& a_rhs);

	CountedData* ptr;  // 00
};

CountedDataPtr* CountedDataPtr::BSTSmartPointer_op_assign(const CountedDataPtr& a_rhs)
{
	CountedData* object = a_rhs.ptr;
	CountedData* old = ptr;
	if (object != old) {
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
		BSTSmartPointerIntrusiveRefCount_Release(old);
	}
	return this;
}
}   // namespace f4m_142568010

// @f4 0x142568030
// PathFollowerStatePlayIdle::`scalar deleting destructor'
namespace f4m_142568040 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathFollowerStatePlayIdle_dtor(void*, int);

void* PathFollowerStatePlayIdle_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathFollowerStatePlayIdle_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142568040

// @f4 0x142b406a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b406b0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b406b0

// @f4 0x142b406c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b406d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b406d0

// @f4 0x142b406e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b406f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b406f0

// @f4 0x142b40700
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40710 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b40710

// @f4 0x142b40720
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40730 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40730

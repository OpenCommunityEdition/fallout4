#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>
#include "BSTArray.h"

// @f4 0x142569f30
// PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle   pathfollowerstateturntoangle.cpp:32
namespace f4m_142569f40 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& src) throw() : x(src.x), y(src.y), z(src.z) {}
    float x, y, z;
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;


class IPathFollowerState
{
public:
    IPathFollowerState() throw();
    virtual ~IPathFollowerState();
};

struct BSPathingFaceTarget
{
    BSPathingFaceTarget() throw()
        : eType(0)
        , Direction(NiPoint3_INFINITY_POINT3)
    {
        fAngle = 0.0f;
        fMin = FLT_MAX;
        fMax = FLT_MAX;
    }

    uint32_t eType;     // 0x00
    NiPoint3 Direction; // 0x04
    float fAngle;       // 0x10
    float fMin;         // 0x14
    float fMax;         // 0x18
};

// src: RTTI
class PathFollowerStateTurnToAngle : public IPathFollowerState
{
public:
    PathFollowerStateTurnToAngle() throw();
    virtual ~PathFollowerStateTurnToAngle();

    BSPathingFaceTarget FaceTarget;     // 0x08
};

// src: PC_PDB_2019 0x142569f40
PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle() throw()
{
}
}   // namespace f4m_142569f40

// @f4 0x142569fa0
// PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle   pathfollowerstateturntoangle.cpp:38
namespace f4m_142569fb0 {
struct DispatchObject142569fb0 { const void* dispatch; };
extern const char DAT_1430369a8[];
void IPathFollowerState_dtor(DispatchObject142569fb0* self);

void PathFollowerStateTurnToAngle_dtor(DispatchObject142569fb0* self)
{
    self->dispatch = DAT_1430369a8;
    IPathFollowerState_dtor(self);
}
}   // namespace f4m_142569fb0

// @f4 0x142569fc0
// PathFollowerStateTurnToAngle::Init   pathfollowerstateturntoangle.cpp:45
namespace f4m_142569fd0 {
// Copies the seven 32-bit values of the source record into the target from offset 0x8 on.
void PathFollowerStateTurnToAngle_Init(char* target, const uint32_t* source)
{
    uint32_t* fields = reinterpret_cast<uint32_t*>(target + 8);
    fields[0] = source[0];
    fields[4] = source[4];
    fields[1] = source[1];
    fields[2] = source[2];
    fields[3] = source[3];
    fields[5] = source[5];
    fields[6] = source[6];
}
}   // namespace f4m_142569fd0

// @f4 0x14256a1d0
// PathFollowerStateTurnToAngle::SaveGame   pathfollowerstateturntoangle.cpp:105
namespace f4m_14256a1e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSPathingFaceTarget_Write(void*);

void PathFollowerStateTurnToAngle_SaveGame(Object* apArg1)
{
    BSPathingFaceTarget_Write(&apArg1->m8);
}
}   // namespace f4m_14256a1e0

// @f4 0x14256a1e0
// PathFollowerStateTurnToAngle::LoadGame   pathfollowerstateturntoangle.cpp:115
namespace f4m_14256a1f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSPathingFaceTarget_Read(void*);

void PathFollowerStateTurnToAngle_LoadGame(Object* apArg1)
{
    BSPathingFaceTarget_Read(&apArg1->m8);
}
}   // namespace f4m_14256a1f0

// @f4 0x14256a1f0
// BSPathingStreamRead::Read<BSPathingFaceTarget>   bspathingstream.h:122
namespace f4m_14256a200 {
// src: reasoned name

void BSPathingFaceTarget_Read(void*, void*);

bool BSPathingStreamRead_Read(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a200

// @f4 0x14256a210
// BSPathingStreamWrite::Write<BSPathingFaceTarget>   bspathingstream.h:215
namespace f4m_14256a220 {
// src: reasoned name

void BSPathingFaceTarget_Write(void*, void*);

bool BSPathingStreamWrite_Write(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a220

// @f4 0x14256a230
// PathFollowerStateTurnToAngle::`scalar deleting destructor'
namespace f4m_14256a240 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IPathFollowerState_dtor(void* object);

// src: RTTI (PathFollowerStateTurnToAngle, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateTurnToAngle
{
public:
	virtual ~PathFollowerStateTurnToAngle() { IPathFollowerState_dtor(this); }

	void* PathFollowerStateTurnToAngle_scalar_deleting_destructor(unsigned int flags);
};

void* PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle_scalar_deleting_destructor(unsigned int flags)
{
	this->PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14256a240

// @f4 0x14256a290
// BSPathingStream::Trait<BSPathingFaceTarget>::Read   bspathingstream.h:69
namespace f4m_14256a2a0 {
// src: reasoned name

void BSPathingFaceTarget_Read(void*, void*);

bool BSPathingStream_Trait_Read(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a2a0

// @f4 0x14256a2b0
// BSPathingStream::Trait<BSPathingFaceTarget>::Write   bspathingstream.h:64
namespace f4m_14256a2c0 {
// src: reasoned name

void BSPathingFaceTarget_Write(void*, void*);

bool BSPathingStream_Trait_Write(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_14256a2c0

// @f4 0x142b40a90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40aa0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40aa0

// @f4 0x142b40ab0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40ac0 {
extern "C" float DEG_TO_RAD;
extern "C" float DEG_1_f;

void init_DEG_1()
{
    float val = DEG_TO_RAD;
    DEG_1_f = val;
}
}   // namespace f4m_142b40ac0

// @f4 0x142b40ad0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40ae0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40ae0

// @f4 0x142b40af0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40b00 {
extern "C" float DEG_1_f;
extern "C" float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    float val = DEG_1_f;
    fSmallAngleS_f = val;
}
}   // namespace f4m_142b40b00

// @f4 0x142b40b10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40b20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40b20

#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <atomic>
#include <float.h>

// @f4 0x142568fd0
// PathFollowerStateKeepLastDirection::PathFollowerStateKeepLastDirection   pathfollowerstatekeeplastdirection.cpp:32
namespace f4m_142568fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_1430367b8[];
void IPathFollowerState_ctor(void*);

void* PathFollowerStateKeepLastDirection_ctor(Object* apArg1)
{
    IPathFollowerState_ctor(apArg1);
    apArg1->m0 = DAT_1430367b8;
    apArg1->m10 = NiPoint3_ZERO;
    apArg1->m14 = DAT_145c08da4;
    (&apArg1->m18)[0] = DAT_145c08da8;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_142568fe0

// @f4 0x142569200
// PathFollowerStateKeepLastDirection::SaveGame   pathfollowerstatekeeplastdirection.cpp:85
namespace f4m_142569210 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class KeepDirectionSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the ID map (slot 1 gives an object's saved ID)
class KeepDirectionIDMap {
public:
    virtual void v00();
    virtual uint32_t GetID(const void* object);
};

// src: RTTI (.?AVPathFollowerStateKeepLastDirection@@); fields from this function
struct PathFollowerStateKeepLastDirectionView {
    uint8_t unk00[0x10];
    float x;          // 10
    float y;          // 14
    float z;          // 18
    uint8_t unk1C[4];
    float unk20;      // 20
    uint8_t unk24[4];
    void* target;     // 28
};

// src: RTTI (slot 2 of PathFollowerStateKeepLastDirection's vtable); the function's name is not known. Saves the
// direction, the float at +0x20 and the saved ID of the object at +0x28.
void PathFollowerStateKeepLastDirection_SaveGame(PathFollowerStateKeepLastDirectionView* state, KeepDirectionSaveStream* stream, KeepDirectionIDMap* ids)
{
    stream->WriteFloat(state->x);
    stream->WriteFloat(state->y);
    stream->WriteFloat(state->z);
    stream->WriteFloat(state->unk20);
    uint32_t id = ids->GetID(state->target);
    stream->WriteUInt32(id);
}
}   // namespace f4m_142569210

// @f4 0x142569280
// PathFollowerStateKeepLastDirection::LoadGame   pathfollowerstatekeeplastdirection.cpp:98
namespace f4m_142569290 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// Checks whether a path follower reached the end of its path.  src: RTTI (ICheckEndReachedFunctor)
struct ICheckEndReachedFunctor;

// Turns end-reached functors into ids for save games and back.  src: RTTI (ICheckEndReachedFunctorMapper)
struct ICheckEndReachedFunctorMapper {
    virtual ~ICheckEndReachedFunctorMapper();
    virtual uint32_t Unknown08(const ICheckEndReachedFunctor* apFunctor) const;
    virtual const ICheckEndReachedFunctor* Unknown10(uint32_t auiID) const;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3A> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3A& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A state of a path follower.  src: PC_PDB_2019 IPathFollowerState
class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);
};

// Keeps moving in the last direction.  src: PC_PDB_2019 PathFollowerStateKeepLastDirection
class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);

    NiPoint3A LastDirectionEuler;
    float fLastSpeed;
    const ICheckEndReachedFunctor* pCheckEndReachedFunctor;
};

// Reads the last direction and speed, then the end-reached functor by its id.  src: PC_PDB_2019 0x142569290
void PathFollowerStateKeepLastDirection::LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper)
{
    BSPathingStream::Trait<NiPoint3A>::Read(arStream, LastDirectionEuler);
    arStream.ReadFloat(fLastSpeed);
    uint32_t uiFunctorID = 0xffffffff;
    arStream.ReadUInt32(uiFunctorID);
    pCheckEndReachedFunctor = arFunctorMapper.Unknown10(uiFunctorID);
}
}   // namespace f4m_142569290

// @f4 0x142b40910
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b40920 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b40920

// @f4 0x142b40930
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b40940 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b40940

// @f4 0x142b40950
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b40960 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b40960

#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141af5000
// BSNullImplAudioListener::BSNullImplAudioListener   bsnullimplaudiolistener.cpp:17
namespace f4m_141af5010 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSAudioListener_ctor(ConstructedObject* object);

extern const char DAT_142e09c30;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNullImplAudioListener_ctor(ConstructedObject* object)
{
    BSAudioListener_ctor(object);
    object->vtable = &DAT_142e09c30;
    return object;
}
}   // namespace f4m_141af5010

// @f4 0x141af5030
// BSNullImplAudioListener::SetPosition   bsnullimplaudiolistener.cpp:21
namespace f4m_141af5040 {
// src: REASONED copies the observed fields in order.
void CopyDword0To8And4ToCAnd8To10(uint32_t* dest, const uint32_t* src) {
    dest[2] = src[0];
    dest[3] = src[1];
    dest[4] = src[2];
}
}   // namespace f4m_141af5040

// @f4 0x141af5050
// BSNullImplAudioListener::SetOrientation   bsnullimplaudiolistener.cpp:27
namespace f4m_141af5060 {
// A three-component audio vector, stored as 32-bit components.
struct AudioVec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

// The state a null audio listener keeps for one emitter.
struct NullListenerState {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t posX;
    uint32_t posY;
    uint32_t posZ;
    uint32_t dirX;
    uint32_t dirY;
    uint32_t dirZ;
};

void BSNullImplAudioListener_SetOrientation(NullListenerState* self, const AudioVec3* position, const AudioVec3* direction)
{
    self->dirX = direction->x;
    self->dirY = direction->y;
    self->dirZ = direction->z;
    self->posX = position->x;
    self->posY = position->y;
    self->posZ = position->z;
}
}   // namespace f4m_141af5060

// @f4 0x141af5080
// BSAudioListener::BSAudioListener   bsaudiolistener.h:48
namespace f4m_141af5090 {
extern float NiPoint3_UNIT_X;
extern float DAT_1438487a4;
extern float DAT_1438487a8;
extern float NiPoint3_UNIT_Z;
extern float DAT_1438487c4;
extern float DAT_1438487c8;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener();
    virtual ~BSAudioListener();

    Field<float> unk08;   // 08
    Field<float> unk0c;   // 0c
    Field<float> unk10;   // 10
    Field<float> unk14;   // 14
    Field<float> unk18;   // 18
    Field<float> unk1c;   // 1c
    Field<float> unk20;   // 20
    Field<float> unk24;   // 24
    Field<float> unk28;   // 28
    Field<float> unk2c;   // 2c
    Field<float> unk30;   // 30
    Field<float> unk34;   // 34
    Field<uint64_t> unk38;   // 38
    Field<uint32_t> unk40;   // 40
};

BSAudioListener::BSAudioListener() : unk08(NiPoint3_ZERO), unk0c(DAT_145c08da4), unk10(DAT_145c08da8), unk14(NiPoint3_UNIT_X), unk18(DAT_1438487a4), unk1c(DAT_1438487a8), unk20(NiPoint3_UNIT_Z), unk24(DAT_1438487c4), unk28(DAT_1438487c8), unk2c(NiPoint3_ZERO), unk30(DAT_145c08da4), unk34(DAT_145c08da8), unk38(0), unk40(0)
{
}
}   // namespace f4m_141af5090

// @f4 0x141af5140
// BSAudioListener::~BSAudioListener   bsaudiolistener.h:51
namespace f4m_141af5150 {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void BSAudioListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::BSAudioListener_dtor()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace f4m_141af5150

// @f4 0x141af5150
// BSNullImplAudioListener::~BSNullImplAudioListener
namespace f4m_141af5160 {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void BSNullImplAudioListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::BSNullImplAudioListener_dtor()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace f4m_141af5160

// @f4 0x141af5160
// BSAudioListener::`scalar deleting destructor'
namespace f4m_141af5170 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (slot 0 of BSAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioListener* object, unsigned int flags)
{
    object->BSAudioListener::~BSAudioListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af5170

// @f4 0x141af51b0
// BSNullImplAudioListener::`scalar deleting destructor'
namespace f4m_141af51c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSNullImplAudioListener@@)
class BSNullImplAudioListener : public BSAudioListener {
public:
    virtual ~BSNullImplAudioListener() {}
};

// src: RTTI (slot 0 of BSNullImplAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudioListener* object, unsigned int flags)
{
    object->BSNullImplAudioListener::~BSNullImplAudioListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af51c0

#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141aee3c0
// BSAudio::~BSAudio   bsaudio.cpp:35
namespace f4m_141aee3d0 {
// src: RTTI
class BSAudio
{
public:
    BSAudio() {}
    virtual ~BSAudio();

    void BSAudio_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudio::BSAudio_dtor()
{
    this->BSAudio::BSAudio();
}
}   // namespace f4m_141aee3d0

// @f4 0x141aee3e0
// BSAudio::Init   bsaudio.cpp:39
namespace f4m_141aee3f0 {
struct Record_141aee3f0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char value;
};
bool BSAudio_Init(Record_141aee3f0* record)
{
    record->value = 0x1u;
    return true;
}
}   // namespace f4m_141aee3f0

// @f4 0x141aee3f0
// BSAudio::Shutdown   bsaudio.cpp:46
namespace f4m_141aee400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
};

void BSAudio_Shutdown(UnkObject* self) {
    self->unk14 = 0;
}
}   // namespace f4m_141aee400

// @f4 0x141aee400
// BSAudio::GetListenerPosition   bsaudio.cpp:52
namespace f4m_141aee410 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_INFINITY_POINT3;

// The part's member at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* BSAudio_GetListenerPosition() const;
};

// The part's member, or the default when there is no part.
Member* Owner::BSAudio_GetListenerPosition() const
{
    return part ? &part->member : &NiPoint3_INFINITY_POINT3;
}
}   // namespace f4m_141aee410

// @f4 0x141aee420
// BSAudio::GetListenerFront   bsaudio.cpp:59
namespace f4m_141aee430 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_UNIT_X;

// The part's member at +0x14.  src: reasoned name
struct Part {
    char unknown000[0x14];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* BSAudio_GetListenerFront() const;
};

// The part's member, or the default when there is no part.
Member* Owner::BSAudio_GetListenerFront() const
{
    return part ? &part->member : &NiPoint3_UNIT_X;
}
}   // namespace f4m_141aee430

// @f4 0x141aee440
// BSAudio::GetListenerTop   bsaudio.cpp:66
namespace f4m_141aee450 {
struct Data_141aee450
{
    char pad00[0x20];
    char payload[0x8];          // 0x20
};

struct Holder_141aee450
{
    void* unknown00;
    Data_141aee450* data;       // 0x08
};

extern char NiPoint3_UNIT_Z;      // empty default

// The holder's payload, or the shared empty default when it has no data.
void* BSAudio_GetListenerTop(Holder_141aee450* holder)
{
    return holder->data ? (void*)holder->data->payload : (void*)&NiPoint3_UNIT_Z;
}
}   // namespace f4m_141aee450

// @f4 0x141aee460
// BSAudio::ApplyReverbType   bsaudio.cpp:71
namespace f4m_141aee470 {
class BSNullImplAudio;

void BSAudio_ApplyReverbType(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee470

// @f4 0x141aee470
// BSAudio::SetSpeedOfSound   bsaudio.cpp:72
namespace f4m_141aee480 {
class BSNullImplAudio;

void BSAudio_SetSpeedOfSound(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee480

// @f4 0x141aee480
// BSAudio::PostGameSoundUpdates   bsaudio.cpp:73
namespace f4m_141aee490 {
class BSNullImplAudio;

void BSAudio_PostGameSoundUpdates(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee490

// @f4 0x141aee490
// BSAudio::GetDeviceInfo   bsaudio.cpp:74
namespace f4m_141aee4a0 {
class BSNullImplAudio;

void BSAudio_GetDeviceInfo(BSNullImplAudio*)
{
}
}   // namespace f4m_141aee4a0

// @f4 0x141aee4a0
// BSAudio::BSAudio   bsaudio.cpp:31
namespace f4m_141aee4b0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
};
extern void* DAT_142e09658[];

Object* BSAudio_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e09658;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u14 = 0;
	return apThis;
}
}   // namespace f4m_141aee4b0

// @f4 0x141aee4c0
// BSAudioMonitor::Receiver::Receiver   bsaudio.h:49
namespace f4m_141aee4d0 {
unsigned __int64* BSAudioMonitor_Receiver_ctor(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141aee4d0

// @f4 0x141aee4d0
// BSAudio::`scalar deleting destructor'
namespace f4m_141aee4e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudio@@)
class BSAudio {
public:
    virtual ~BSAudio() {}
};

// src: RTTI (slot 0 of BSAudio's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudio* object, unsigned int flags)
{
    object->BSAudio::~BSAudio();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aee4e0

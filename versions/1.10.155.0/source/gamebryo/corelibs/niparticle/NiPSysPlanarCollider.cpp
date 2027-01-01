#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141c75320
// NiPSysPlanarCollider::CopyMembers   nipsysplanarcollider.cpp:242
namespace f4m_141c75330 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

void NiPSysCollider_CopyMembers();

void NiPSysPlanarCollider_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysCollider_CopyMembers();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	apArg1->u5c = apThis->u5c;
	apArg1->u60 = apThis->u60;
	unsigned int v0 = apThis->u64;
	apArg1->u64 = v0;
}
}   // namespace f4m_141c75330

// @f4 0x141c75380
// NiPSysPlanarCollider::LoadBinary   nipsysplanarcollider.cpp:281
namespace f4m_141c75390 {
// NiPSysPlanarCollider::LoadBinary (vtable slot 27): loads the base
// collider data and the collider object link, then the width, height and axes.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysPlanarCollider
{
	char pad00[0x48];
	float width;     // +0x48
	float height;    // +0x4C
	NiPoint3 xAxis;  // +0x50
	NiPoint3 yAxis;  // +0x5C
};

void NiPSysCollider_LoadBinary(NiPSysPlanarCollider* self, NiStream* stream);

void NiPSysPlanarCollider_LoadBinary(NiPSysPlanarCollider* self, NiStream* stream)
{
	NiPSysCollider_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	NiPoint3_LoadBinary(&self->xAxis, stream);
	NiPoint3_LoadBinary(&self->yAxis, stream);
}
}   // namespace f4m_141c75390

// @f4 0x141c75410
// NiPSysPlanarCollider::LinkObject   nipsysplanarcollider.cpp:292
namespace f4m_141c75420 {
struct Stream{void* NiStream_GetObjectFromLinkID();};struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* target;void NiPSysCollider_LinkObject(Stream*);void NiPSysPlanarCollider_LinkObject(Stream*);};void Controller::NiPSysPlanarCollider_LinkObject(Stream* stream){NiPSysCollider_LinkObject(stream);target=stream->NiStream_GetObjectFromLinkID();}
}   // namespace f4m_141c75420

// @f4 0x141c75450
// NiPSysPlanarCollider::RegisterStreamables   nipsysplanarcollider.cpp:299
namespace f4m_141c75460 {
void NiPSysCollider_RegisterStreamables();

void NiPSysPlanarCollider_RegisterStreamables(void)
{
    NiPSysCollider_RegisterStreamables();
    return;
}
}   // namespace f4m_141c75460

// @f4 0x141c75460
// NiPSysPlanarCollider::SaveBinary   nipsysplanarcollider.cpp:304
namespace f4m_141c75470 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class ColliderBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class ColliderStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    ColliderBinaryStream* input;    // 398
    ColliderBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void ColliderSaveBinary(ColliderStream& stream, const T& value)
{
    ColliderBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiPSysPlanarCollider@@, an NiPSysCollider); the fields this function streams
struct NiPSysPlanarColliderStreamView {
    uint8_t unk00[0x40];
    void* colliderObject;   // 40
    float width;            // 48
    float height;           // 4C
    float xAxis[3];         // 50 (an NiPoint3)
    float yAxis[3];         // 5C (an NiPoint3)
};

void NiPSysCollider_SaveBinary(NiPSysPlanarColliderStreamView* collider, ColliderStream& stream);   // NiPSysCollider::SaveBinary
void NiPoint3_SaveBinary(const float* point, ColliderStream& stream);                         // NiPoint3::SaveBinary

// src: RTTI (slot 30 of NiPSysPlanarCollider's vtable) and Gamebryo (NiPSysPlanarCollider::SaveBinary): the base
// collider, the link to the collider object, the width and height, then the two axes.
void SaveBinary(NiPSysPlanarColliderStreamView* collider, ColliderStream& stream)
{
    NiPSysCollider_SaveBinary(collider, stream);
    stream.SaveLinkID(collider->colliderObject);
    ColliderSaveBinary(stream, collider->width);
    ColliderSaveBinary(stream, collider->height);
    NiPoint3_SaveBinary(collider->xAxis, stream);
    NiPoint3_SaveBinary(collider->yAxis, stream);
}
}   // namespace f4m_141c75470

// @f4 0x141c75700
// NiPSysPlanarCollider::NiPSysPlanarCollider   nipsysplanarcollider.cpp:37
namespace f4m_141c75710 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    float m48; // +0x48
    float m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    float m80; // +0x80
    float m84; // +0x84
    float m88; // +0x88
    uint8_t pad8c[0x4];
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x3b];
    int mfc; // +0xfc
    unsigned char m100; // +0x100
    uint8_t pad101[0x3b];
    int m13c; // +0x13c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};


extern __m128 NiMatrix3_IDENTITY;
extern __m128 DAT_143848820;
extern __m128 DAT_143848830;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_142e2bd58[];
void NiTransform_MakeIdentity(void*);
void NiPlane_ctor(void*, void*, float);
void NiPSysCollider_ctor(void*, void*, void*, void*, void*);

void* NiPSysPlanarCollider_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, float apArg7, float apArg8, Object2* apArg9, Object3* apArg10)
{
    NiPSysCollider_ctor(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m48 = apArg7;
    apArg1->m4c = apArg8;
    apArg1->m0 = DAT_142e2bd58;
    apArg1->m40 = apArg6;
    apArg1->m50 = apArg9->m0;
    apArg1->m54 = apArg9->m4;
    apArg1->m58 = apArg9->m8;
    apArg1->m5c = apArg10->m0;
    apArg1->m60 = apArg10->m4;
    (&apArg1->m64)[0] = apArg10->m8;
    apArg1->m68 = 0x3f000000;
    apArg1->m6c = 0x3f000000;
    NiPlane_ctor(&apArg1->m70, &NiPoint3_ZERO, 0.0f);
    apArg1->m80 = NiPoint3_ZERO;
    apArg1->m84 = DAT_145c08da4;
    apArg1->m88 = DAT_145c08da8;
    apArg1->m90 = NiMatrix3_IDENTITY;
    apArg1->ma0 = DAT_143848820;
    (&apArg1->mb0)[0] = DAT_143848830;
    apArg1->mfc = 0x3f800000;
    apArg1->m13c = 0x3f800000;
    NiTransform_MakeIdentity(&apArg1->mc0);
    NiTransform_MakeIdentity(&apArg1->m100);
    return apArg1;
}
}   // namespace f4m_141c75710

// @f4 0x141c76a20
// NiPSysPlanarCollider::ProcessClone   nipsysplanarcollider.cpp:252
namespace f4m_141c76a30 {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysCollider_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct Owner_141c76a30 {
    char pad00[0x40];
    NiObject* field;   // +0x40
};

void NiPSysPlanarCollider_ProcessClone(Owner_141c76a30* self, NiCloningProcess* cloning)
{
    NiPSysCollider_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner_141c76a30* dest = (Owner_141c76a30*)clone;
    if (self->field) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->field, fieldClone);
        dest->field = cloned ? fieldClone : self->field;
    }
}
}   // namespace f4m_141c76a30

// @f4 0x141c76b30
// CreateNS_NiPSysPlanarCollider::Create   nipsysplanarcollider.cpp:278
namespace f4m_141c76b40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysPlanarCollider_CreateObject();

void CreateNS_NiPSysPlanarCollider_Create(void)
{
    NiPSysPlanarCollider_CreateObject();
    return;
}
}   // namespace f4m_141c76b40

// @f4 0x141c76b40
// NiPSysCollider::~NiPSysCollider
namespace f4m_141c76b50 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject_141c76b50 {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct RefCounted_141c76b50 {
    void* vtable;
    volatile long refCount;
};

extern "C" void NiPSysCollider_dtor(NiRefObject_141c76b50* self)
{
    RefCounted_141c76b50* obj = static_cast<RefCounted_141c76b50*>(self->unk38);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141c76b50

// @f4 0x141c76b80
// NiPSysPlanarCollider::~NiPSysPlanarCollider
namespace f4m_141c76b90 {
extern "C" void* DAT_142c4cc38;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject_141c76b50 {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct RefCounted_141c76b50 {
    void* vtable;
    volatile long refCount;
};

extern "C" void NiPSysPlanarCollider_dtor(NiRefObject_141c76b50* self)
{
    RefCounted_141c76b50* obj = static_cast<RefCounted_141c76b50*>(self->unk38);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
        }
    }
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141c76b90

// @f4 0x141c76bc0
// NiPSysPlanarCollider::operator new   nipsysplanarcollider.h:35
namespace f4m_141c76bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiPSysPlanarCollider_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141c76bd0

// @f4 0x141c76c10
// NiPSysPlanarCollider::operator delete   nipsysplanarcollider.h:35
namespace f4m_141c76c20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiPSysPlanarCollider_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141c76c20

// @f4 0x141c76c50
// NiPSysPlanarCollider::`scalar deleting destructor'
namespace f4m_141c76c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    Object2* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* NiPSysPlanarCollider_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        Object2* value = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141c76c60

// @f4 0x141c76cd0
// NiPSysPlanarCollider::GetRTTI   nipsysplanarcollider.h:29
namespace f4m_141c76ce0 {
struct NiRTTI;
extern const NiRTTI NiPSysPlanarCollider_ms_RTTI;

class NiPSysPlanarCollider {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysPlanarCollider::GetRTTI() const
{
    return &NiPSysPlanarCollider_ms_RTTI;
}
}   // namespace f4m_141c76ce0

// @f4 0x141c76ce0
// NiPSysModifier::GetSystemPointer   nipsysmodifier.inl:37
namespace f4m_141c76cf0 {
// Stand-in for the class this getter belongs to; only the layout up to the
// returned field is known. src: reasoned (reads the qword at this+0x20).
class Unk_141c76cf0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

    uint64_t NiPSysModifier_GetSystemPointer();
};

// Returns the 64-bit field at offset 0x20.
uint64_t Unk_141c76cf0::NiPSysModifier_GetSystemPointer()
{
    return unk20;
}

static_assert(offsetof(Unk_141c76cf0, unk20) == 0x20, "field at 0x20");
}   // namespace f4m_141c76cf0

// @f4 0x142af3a80
// `dynamic initializer for 'NiPSysPlanarCollider::ms_RTTI''   nipsysplanarcollider.cpp:23
namespace f4m_142af3a90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysPlanarCollider_ms_RTTI;
extern TypeInfo NiPSysCollider_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysPlanarCollider type by name.  src: STRING "NiPSysPlanarCollider"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysPlanarCollider_ms_RTTI, "NiPSysPlanarCollider", &NiPSysCollider_ms_RTTI);
}
}   // namespace f4m_142af3a90

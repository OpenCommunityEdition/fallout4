#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141c3e0a0
// NiLookAtInterpolator::CopyMembers   nilookatinterpolator.cpp:315
namespace f4m_141c3e0b0 {
// src: PC_PDB_2019 0x141c3e0b0
// NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)

class String {
public:
    const char* value;
    void BSFixedString_ctor(const char* text);
    void BSFixedString_op_assign(const String& other);
};
extern "C" String DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" const char DAT_142c4bb83[];
extern "C" void QEmptyString_2_destroy_empty();
extern "C" int atexit(void (*)());

struct Ref {
    virtual void v0();
    virtual void DeleteThis();
    long count;
    Ref* NiObject_Clone();
};
struct Ptr {
    Ref* value;
    Ptr& operator=(Ref* p) {
        Ref* old = value;
        if (old != p) {
            if (p) _InterlockedIncrement(&p->count);
            value = p;
            if (old) {
                uint32_t newRefCount = _InterlockedDecrement(&old->count);
                if (newRefCount == 0) old->DeleteThis();
            }
        }
        return *this;
    }
};

union Flags {
    unsigned short w;
    struct {
        unsigned short bit0 : 1;
        unsigned short mid : 2;
        unsigned short rest : 13;
    } f;
    void SetBit(bool b, unsigned short m) { if (b) w |= m; else w &= ~m; }
};
struct Transform {
    unsigned field00, field04, field08, field0c, field10, field14, field18, field1c;
};
class NiCloningProcess {};
class NiLookAtInterpolator {
public:
    void* field00;
    void* field08;
    void* field10;
    Flags flags;
    unsigned short field1a;
    unsigned field1c;
    void* field20;
    String name;
    Transform transform;
    Ptr refs[3];
    void NiInterpolator_CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone);
    void CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone); // src: PC_PDB_2019 0x141c3e0b0
};

void NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone)
{
    NiInterpolator_CopyMembers(dest, clone);
    dest->flags.w = flags.w;
    dest->flags.SetBit((flags.w & 1) != 0, 1);
    dest->flags.f.mid = flags.f.mid;
    dest->field20 = field20;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString_ctor(DAT_142c4bb83);
        atexit(&QEmptyString_2_destroy_empty);
    }
    dest->name.BSFixedString_op_assign(DAT_1458d4170);
    dest->transform = transform;
    for (int i = 0; i < 3; ++i)
        if (refs[i].value)
            dest->refs[i] = refs[i].value->NiObject_Clone();
}
}   // namespace f4m_141c3e0b0

// @f4 0x141c3e1d0
// NiLookAtInterpolator::LoadBinary   nilookatinterpolator.cpp:362
namespace f4m_141c3e1e0 {
extern "C" void NiInterpolator_LoadBinary(void* self);
extern "C" void* NiStream_ResolveLinkID(void* self);
extern "C" void NiStream_LoadFixedString(void* self, void* out);
extern "C" void NiQuatTransform_LoadBinary(void* self, void* src);

struct Cls_141c3e1e0 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x08];
    void* unk20;
    uint8_t unk28[0x08];
    uint8_t unk30[0x20];
};

struct RefCounted_141c3e1e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Src_141c3e1e0 {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void NiLookAtInterpolator_LoadBinary(Cls_141c3e1e0* self, Src_141c3e1e0* src)
{
    NiInterpolator_LoadBinary(self);
    void* rbx = src->unk398;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk18, 2);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) =
        reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8)) + reinterpret_cast<uintptr_t>(rax));
    void* r = NiStream_ResolveLinkID(src);
    self->unk20 = r;
    NiStream_LoadFixedString(src, &self->unk28);
    NiQuatTransform_LoadBinary(&self->unk30, src);

    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x50;
    uint64_t count = 3;
    do {
        void* rax2 = NiStream_ResolveLinkID(src);
        void* rcx = *reinterpret_cast<void**>(p);
        if (rcx != rax2) {
            if (rax2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rax2)->refCount);
            }
            *reinterpret_cast<void**>(p) = rax2;
            if (rcx != nullptr) {
                long count50 = _InterlockedDecrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rcx)->refCount);
                if (count50 == 0) {
                    void** vtbl2 = *reinterpret_cast<void***>(rcx);
                    reinterpret_cast<void(*)(void*)>(vtbl2[1])(rcx);
                }
            }
        }
        p += 8;
        --count;
    } while (count != 0);
}
}   // namespace f4m_141c3e1e0

// @f4 0x141c3e330
// NiLookAtInterpolator::SaveBinary   nilookatinterpolator.cpp:402
namespace f4m_141c3e340 {
// Reference: saved FNV nilookatinterpolator.cpp SaveToStream; binary stream and virtual link ABI independently checked, local helper family task0849.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual unsigned __int64 Write(const void*,unsigned __int64);unsigned __int64 position;void BinaryWrite(const void* p,unsigned __int64 bytes){position+=Write(p,bytes);}};
struct Stream {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void RegisterObject(void*);
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
void* field398;
BinaryStream* underlying;void NiStream_SaveFixedString(const void*);};
struct Name {void* data;};struct Transform {void* field0;void* field8;void* field10;void* field18;void NiQuatTransform_SaveBinary(Stream*);};
struct Object {void* field0;void* field8;void* field10;unsigned short flags,field1a;unsigned field1c;void* target;Name name;Transform transform;void* children[3];void NiInterpolator_SaveBinary(Stream*);void NiLookAtInterpolator_SaveBinary(Stream*);};
void Object::NiLookAtInterpolator_SaveBinary(Stream* stream){NiInterpolator_SaveBinary(stream);stream->underlying->BinaryWrite(&flags,sizeof(flags));stream->RegisterObject(target);stream->NiStream_SaveFixedString(&name);transform.NiQuatTransform_SaveBinary(stream);for(unsigned i=0;i<3;++i)stream->RegisterObject(children[i]);}
}   // namespace f4m_141c3e340

// @f4 0x141c3e3d0
// NiLookAtInterpolator::IsEqual   nilookatinterpolator.cpp:416
namespace f4m_141c3e3e0 {
// src: PC_PDB_2019 0x141c3e3e0
// NiLookAtInterpolator equality: the interpolator base state, the look-at flags,
// the looked-at object, the transform value and the three child interpolator
// slots all have to agree.


// Base class of every game object: a vtable pointer and the reference count.
// The engine's object base declares thirty virtual functions ahead of IsEqual,
// so IsEqual sits in slot 31 (vtable offset 0xf8).
class NiObject
{
public:
    virtual ~NiObject();
    virtual void vBase01(); virtual void vBase02(); virtual void vBase03(); virtual void vBase04(); virtual void vBase05();
    virtual void vBase06(); virtual void vBase07(); virtual void vBase08(); virtual void vBase09(); virtual void vBase10();
    virtual void vBase11(); virtual void vBase12(); virtual void vBase13(); virtual void vBase14(); virtual void vBase15();
    virtual void vBase16(); virtual void vBase17(); virtual void vBase18(); virtual void vBase19(); virtual void vBase20();
    virtual void vBase21(); virtual void vBase22(); virtual void vBase23(); virtual void vBase24(); virtual void vBase25();
    virtual void vBase26(); virtual void vBase27(); virtual void vBase28(); virtual void vBase29(); virtual void vBase30();
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t m_uiRefCount;      // 0x08
    uint32_t m_uiUnknown;       // 0x0c
};

// Base class of the interpolators: a plain NiObject with animation state.
class NiInterpolator : public NiObject
{
public:
    bool NiInterpolator_IsEqual(NiObject* pkObject);

    char m_kBase[0x18 - 0x10 - 4];  // 0x10: interpolator state
};

// A quaternion transform: rotation, translation and scale in one value.
class NiQuatTransform
{
public:
    bool operator!=(const NiQuatTransform& kRhs) const;

    float m_afValues[8];        // 0x00
};

// An interpolator that keeps an object pointed at another one.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    uint16_t m_uFlags;                            // 0x18: look-at flags
    NiObject* m_pkLookAt;                         // 0x20: the looked-at object
    void* m_kLookAtName;                          // 0x28: name of the looked-at node
    NiQuatTransform m_kTransformValue;            // 0x30: current transform
    NiObject* m_aspInterpolators[3];               // 0x50: the child interpolators
};

bool NiLookAtInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiInterpolator_IsEqual(pkObject))
        return false;

    NiLookAtInterpolator* pkDest = (NiLookAtInterpolator*)pkObject;

    if (m_uFlags != pkDest->m_uFlags)
        return false;

    if ((m_pkLookAt && !pkDest->m_pkLookAt) || (!m_pkLookAt && pkDest->m_pkLookAt))
        return false;

    if (m_pkLookAt && pkDest->m_pkLookAt && !m_pkLookAt->IsEqual(pkDest->m_pkLookAt))
        return false;

    if (m_kTransformValue != pkDest->m_kTransformValue)
        return false;

    for (uint32_t i = 0; i < 3; ++i)
    {
        NiObject* pkA = m_aspInterpolators[i];
        NiObject* pkB = pkDest->m_aspInterpolators[i];

        // One of the two slots holds an object, or both hold different ones.
        if ((pkA && (!pkB || !pkA->IsEqual(pkB))) || (!pkA && pkB))
            return false;
    }

    return true;
}
}   // namespace f4m_141c3e3e0

// @f4 0x141c3f070
// NiLookAtInterpolator::ProcessClone   nilookatinterpolator.cpp:335
namespace f4m_141c3f080 {
// NiLookAtInterpolator::ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiObject_ProcessClone(NiObject* self, void* cloning);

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

struct NiLookAtInterpolator {
    char pad00[0x20];
    NiObject* lookAt;   // +0x20
};

void NiLookAtInterpolator_ProcessClone(NiLookAtInterpolator* self, NiCloningProcess* cloning)
{
    NiObject_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtInterpolator* dest = (NiLookAtInterpolator*)clone;
    NiObject* lookAtClone;
    bool cloned = cloning->cloneMap.Lookup(self->lookAt, lookAtClone);
    dest->lookAt = cloned ? lookAtClone : self->lookAt;
}
}   // namespace f4m_141c3f080

// @f4 0x141c3f2c0
// NiLookAtInterpolator::GetSequenceInterpolator   nilookatinterpolator.cpp:77
namespace f4m_141c3f2d0 {
// Reference: saved FNV nilookatinterpolator.cpp interval-clone method. Target adds null-result guard and retained child replacement; method identity unknown.
struct Interpolator {virtual void slot0();virtual void DeleteThis();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual Interpolator* GetInterval(float,float);long references;};
struct Ptr {Interpolator* data;Ptr& operator=(Interpolator* replacement){Interpolator* old=data;if(old!=replacement){if(replacement)_InterlockedIncrement(&replacement->references);data=replacement;if(old && !_InterlockedDecrement(&old->references))old->DeleteThis();}return *this;}};
struct Object:Interpolator {
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
Ptr children[3];Object* NiInterpolator_GetSequenceInterpolator(float,float);Object* NiLookAtInterpolator_GetSequenceInterpolator(float,float);};
Object* Object::NiLookAtInterpolator_GetSequenceInterpolator(float start,float end){Object* result=NiInterpolator_GetSequenceInterpolator(start,end);if(result){for(int i=0;i<3;++i)if(children[i].data)result->children[i]=children[i].data->GetInterval(start,end);}return result;}
}   // namespace f4m_141c3f2d0

// @f4 0x141c3f520
// NiLookAtInterpolator::`scalar deleting destructor'
namespace f4m_141c3f530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiLookAtInterpolator_dtor(void*, int);

void* NiLookAtInterpolator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiLookAtInterpolator_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c3f530

// @f4 0x142af1a30
// `dynamic initializer for 'NiLookAtInterpolator::ms_RTTI''   nilookatinterpolator.cpp:23
namespace f4m_142af1a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtInterpolator type by name.  src: STRING "NiLookAtInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtInterpolator_ms_RTTI, "NiLookAtInterpolator", &NiInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1a40

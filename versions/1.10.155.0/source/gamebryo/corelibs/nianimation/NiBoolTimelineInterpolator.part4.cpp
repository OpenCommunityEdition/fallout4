#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>

// @f4 0x141c348c0
// NiBoolTimelineInterpolator::LoadBinary   nibooltimelineinterpolator.cpp:152
namespace f4m_141c348d0 {
void NiBoolInterpolator_LoadBinary();

void NiBoolTimelineInterpolator_LoadBinary(void)
{
    NiBoolInterpolator_LoadBinary();
    return;
}
}   // namespace f4m_141c348d0

// @f4 0x141c348d0
// NiBoolTimelineInterpolator::LinkObject   nibooltimelineinterpolator.cpp:157
namespace f4m_141c348e0 {
void NiBoolInterpolator_LinkObject();

void NiBoolTimelineInterpolator_LinkObject(void)
{
    NiBoolInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c348e0

// @f4 0x141c348e0
// NiBoolTimelineInterpolator::RegisterStreamables   nibooltimelineinterpolator.cpp:162
namespace f4m_141c348f0 {
void NiBoolInterpolator_RegisterStreamables();

void NiBoolTimelineInterpolator_RegisterStreamables(void)
{
    NiBoolInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c348f0

// @f4 0x141c348f0
// NiBoolTimelineInterpolator::SaveBinary   nibooltimelineinterpolator.cpp:167
namespace f4m_141c34900 {
void NiBoolInterpolator_SaveBinary();

void NiBoolTimelineInterpolator_SaveBinary(void)
{
    NiBoolInterpolator_SaveBinary();
    return;
}
}   // namespace f4m_141c34900

// @f4 0x141c34900
// NiBoolTimelineInterpolator::IsEqual   nibooltimelineinterpolator.cpp:172
namespace f4m_141c34910 {
void NiBoolInterpolator_IsEqual();

void NiBoolTimelineInterpolator_IsEqual(void)
{
    NiBoolInterpolator_IsEqual();
    return;
}
}   // namespace f4m_141c34910

// @f4 0x141c34910
// NiBoolTimelineInterpolator::CreateObject   nibooltimelineinterpolator.cpp:148
namespace f4m_141c34920 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiBoolTimelineInterpolator {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t m30;
    uint8_t m34;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e20548[];
extern __declspec(thread) int etMemContextS;
void NiBoolInterpolator_ctor(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_CreateObject()
{
    ContextGuard guard(0x74);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiBoolTimelineInterpolator* obj = (NiBoolTimelineInterpolator*)DAT_1438cc980.Allocate(0x38, 0, false);
    if (obj)
    {
        NiBoolInterpolator_ctor(obj, 0);
        ((void**)obj)[0] = (void*)DAT_142e20548;
        obj->m30 = 0;
        obj->m34 = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141c34920

// @f4 0x141c349d0
// NiBoolTimelineInterpolator::NiBoolTimelineInterpolator   nibooltimelineinterpolator.cpp:26
namespace f4m_141c349e0 {
extern "C" uint8_t DAT_142e20548[];

extern "C" void NiBoolInterpolator_ctor(void* self);

// src: RTTI (??_7NiBoolTimelineInterpolator@@6B@)
struct NiBoolTimelineInterpolator
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;  // 0x30
    uint8_t m_uField34;   // 0x34
};

// src: reasoned name — initialises the interpolator.
NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_ctor(NiBoolTimelineInterpolator* self)
{
    NiBoolInterpolator_ctor(self);
    self->m_pVtable = DAT_142e20548;
    self->m_uField30 = 0;
    self->m_uField34 = 0;
    return self;
}
}   // namespace f4m_141c349e0

// @f4 0x141c34a10
// NiBoolTimelineInterpolator::NiBoolTimelineInterpolator   nibooltimelineinterpolator.cpp:32
namespace f4m_141c34a20 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned char u34;
};
extern void* DAT_142e20548[];
void NiBoolInterpolator_ctor_2(Object* apThis);

Object* NiBoolTimelineInterpolator_ctor_2(Object* apThis)
{
	NiBoolInterpolator_ctor_2(apThis);
	apThis->pVtable = DAT_142e20548;
	apThis->u30 = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_141c34a20

// @f4 0x141c34c10
// CreateNS_NiBoolTimelineInterpolator::Create   nibooltimelineinterpolator.cpp:148
namespace f4m_141c34c20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolTimelineInterpolator_CreateObject();

void CreateNS_NiBoolTimelineInterpolator_Create(void)
{
    NiBoolTimelineInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c34c20

// @f4 0x141c34c20
// NiBoolTimelineInterpolator::~NiBoolTimelineInterpolator
namespace f4m_141c34c30 {
extern "C" {
    void NiKeyBasedInterpolator_dtor(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void NiBoolTimelineInterpolator_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace f4m_141c34c30

// @f4 0x141c34c50
// NiBoolTimelineInterpolator::`scalar deleting destructor'
namespace f4m_141c34c60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void NiKeyBasedInterpolator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiBoolTimelineInterpolator_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiKeyBasedInterpolator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141c34c60

// @f4 0x141c34cc0
// NiBoolTimelineInterpolator::GetRTTI   nibooltimelineinterpolator.h:22
namespace f4m_141c34cd0 {
struct NiRTTI;
extern const NiRTTI NiBoolTimelineInterpolator_ms_RTTI;

class NiBoolTimelineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolTimelineInterpolator::GetRTTI() const
{
    return &NiBoolTimelineInterpolator_ms_RTTI;
}
}   // namespace f4m_141c34cd0

// @f4 0x141c34cd0
// NiBoolTimelineInterpolator::Update   nibooltimelineinterpolator.h:35
namespace f4m_141c34ce0 {
void NiInterpolator_Update();

void NiBoolTimelineInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c34ce0

// @f4 0x141c34ce0
// NiBoolTimelineInterpolator::Update   nibooltimelineinterpolator.h:38
namespace f4m_141c34cf0 {
void NiInterpolator_Update_2();

void NiBoolTimelineInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c34cf0

// @f4 0x141c34cf0
// NiBoolTimelineInterpolator::Update   nibooltimelineinterpolator.h:37
namespace f4m_141c34d00 {
void NiInterpolator_Update_3();

void NiBoolTimelineInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c34d00

// @f4 0x141c34d00
// NiBoolTimelineInterpolator::Update   nibooltimelineinterpolator.h:39
namespace f4m_141c34d10 {
void NiInterpolator_Update_4();

void NiBoolTimelineInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c34d10

// @f4 0x141c34d10
// NiBoolTimelineInterpolator::Update   nibooltimelineinterpolator.h:36
namespace f4m_141c34d20 {
void NiInterpolator_Update_5();

void NiBoolTimelineInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c34d20

// @f4 0x142af15a0
// `dynamic initializer for 'NiBoolTimelineInterpolator::ms_RTTI''   nibooltimelineinterpolator.cpp:20
namespace f4m_142af15b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolTimelineInterpolator_ms_RTTI;
extern TypeInfo NiBoolInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolTimelineInterpolator type by name.  src: STRING "NiBoolTimelineInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolTimelineInterpolator_ms_RTTI, "NiBoolTimelineInterpolator", &NiBoolInterpolator_ms_RTTI);
}
}   // namespace f4m_142af15b0

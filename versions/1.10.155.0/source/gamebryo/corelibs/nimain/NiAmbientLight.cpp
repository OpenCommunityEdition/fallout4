#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141bcfad0
// NiAmbientLight::CreateClone   niambientlight.cpp:29
namespace f4m_141bcfae0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bb5ae0 {
    void** vtable;
    char unknown008[0x168];
};

void NiLight_ctor(ObjectBase141bb5ae0* base) throw();

// src: RTTI NiAmbientLight
extern void* DAT_142e19628[];

// src: RTTI NiAmbientLight
struct NiAmbientLight : ObjectBase141bb5ae0 {
    NiAmbientLight()
    {
        NiLight_ctor(this);
        vtable = DAT_142e19628;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct ObjectStream;
void NiLight_CopyMembers(ObjectStream* stream, NiAmbientLight* object, void* arg) throw();

// Creates a NiAmbientLight with the thread context set to 0x3b and loads it from the stream.
NiAmbientLight* NiAmbientLight_CreateClone(ObjectStream* stream, void* arg)
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiAmbientLight), 0x10, true);
    NiAmbientLight* object = memory ? new (memory) NiAmbientLight() : nullptr;
    NiLight_CopyMembers(stream, object, arg);
    return object;
}
}   // namespace f4m_141bcfae0

// @f4 0x141bcfbb0
// NiAmbientLight::LoadBinary   niambientlight.cpp:44
namespace f4m_141bcfbc0 {
void NiLight_LoadBinary();

void NiAmbientLight_LoadBinary(void)
{
    NiLight_LoadBinary();
    return;
}
}   // namespace f4m_141bcfbc0

// @f4 0x141bcfbc0
// NiAmbientLight::LinkObject   niambientlight.cpp:49
namespace f4m_141bcfbd0 {
void NiLight_LinkObject();

void NiAmbientLight_LinkObject(void)
{
    NiLight_LinkObject();
    return;
}
}   // namespace f4m_141bcfbd0

// @f4 0x141bcfbd0
// NiAmbientLight::RegisterStreamables   niambientlight.cpp:57
namespace f4m_141bcfbe0 {
void NiLight_RegisterStreamables();

void NiAmbientLight_RegisterStreamables(void)
{
    NiLight_RegisterStreamables();
    return;
}
}   // namespace f4m_141bcfbe0

// @f4 0x141bcfbe0
// NiAmbientLight::SaveBinary   niambientlight.cpp:65
namespace f4m_141bcfbf0 {
void NiLight_SaveBinary();

void NiAmbientLight_SaveBinary(void)
{
    NiLight_SaveBinary();
    return;
}
}   // namespace f4m_141bcfbf0

// @f4 0x141bcfbf0
// NiAmbientLight::IsEqual   niambientlight.cpp:70
namespace f4m_141bcfc00 {
void NiLight_IsEqual();

void NiAmbientLight_IsEqual(void)
{
    NiLight_IsEqual();
    return;
}
}   // namespace f4m_141bcfc00

// @f4 0x141bcfc00
// NiAmbientLight::CreateObject   niambientlight.cpp:41
namespace f4m_141bcfc10 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bb5ae0 {
    void** vtable;
    char unknown008[0x168];
};

void NiLight_ctor(ObjectBase141bb5ae0* base) throw();

// src: RTTI NiAmbientLight
extern void* DAT_142e19628[];

// src: RTTI NiAmbientLight
struct NiAmbientLight : ObjectBase141bb5ae0 {
    NiAmbientLight()
    {
        NiLight_ctor(this);
        vtable = DAT_142e19628;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiAmbientLight (16-byte aligned) with the thread context set to 0x3b.
NiAmbientLight* NiAmbientLight_CreateObject()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiAmbientLight), 0x10, true);
    if (memory)
        return new (memory) NiAmbientLight();
    return nullptr;
}
}   // namespace f4m_141bcfc10

// @f4 0x141bcfcb0
// NiAmbientLight::NiAmbientLight   niambientlight.cpp:23
namespace f4m_141bcfcc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e19628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiAmbientLight_ctor();
};
// Base class constructor.
void NiLight_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiAmbientLight_ctor()
{
    NiLight_ctor(this);
    vftable = DAT_142e19628;
    return this;
}
}   // namespace f4m_141bcfcc0

// @f4 0x141bcfd00
// NiAmbientLight::`scalar deleting destructor'
namespace f4m_141bcfd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiAmbientLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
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
}   // namespace f4m_141bcfd10

// @f4 0x141bcfd60
// NiAmbientLight::GetRTTI   niambientlight.h:23
namespace f4m_141bcfd70 {
struct NiRTTI;
extern const NiRTTI NiAmbientLight_ms_RTTI;

class NiAmbientLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAmbientLight::GetRTTI() const
{
    return &NiAmbientLight_ms_RTTI;
}
}   // namespace f4m_141bcfd70

// @f4 0x142aefdb0
// `dynamic initializer for 'NiAmbientLight::ms_RTTI''   niambientlight.cpp:19
namespace f4m_142aefdc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAmbientLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAmbientLight type by name.  src: STRING "NiAmbientLight"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiAmbientLight_ms_RTTI, "NiAmbientLight", &NiLight_ms_RTTI);
}
}   // namespace f4m_142aefdc0

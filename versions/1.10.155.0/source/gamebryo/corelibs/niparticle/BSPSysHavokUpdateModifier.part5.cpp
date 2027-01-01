#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <new>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141c60750
// BSPSysHavokUpdateModifier::IsEqual   bspsyshavokupdatemodifier.cpp:217
namespace f4m_141c60760 {
// Reference-counted root of the scene-graph objects; only its vtable and the reference count are needed here.
// Base of every particle modifier: name, order, flags and the object it acts on.
class NiPSysModifier : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    const char* m_pcName;        // 0x10
    uint32_t m_uiOrder;          // 0x18
    uint32_t m_uiFlags;          // 0x1C
    NiObject* m_pkTarget;        // 0x20
    void* m_pkUnk28;             // 0x28
    void* m_pkUnk30;             // 0x30
    void* m_pkUnk38;             // 0x38
    void* m_pkUnk40;             // 0x40
};

// A modifier that keeps a set of meshes in step with the particle system.
class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

// A modifier that rotates particles over their lifetime.
class NiPSysRotationModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

// The Havok update modifier: it hands collisions to a handler and can borrow the rotation settings of another
// modifier.
class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    virtual bool IsEqual(NiObject* apObject);

    NiObject* pCollisionObjectHandler;              // 0x48
    NiPSysRotationModifier* spRotationModifier;     // 0x50
};

// Equal when the mesh-update part is equal and both modifiers reference the same rotation modifier, or reference
// none at all, or their rotation modifiers are equal themselves.
// src: PC_PDB_2019 0x141c60760
bool BSPSysHavokUpdateModifier::IsEqual(NiObject* apObject)
{
    BSPSysHavokUpdateModifier* pkObject = (BSPSysHavokUpdateModifier*)apObject;

    bool bEqual = NiPSysMeshUpdateModifier::IsEqual(apObject);
    if (bEqual)
        bEqual &= ((!spRotationModifier && !pkObject->spRotationModifier) ||
                   (spRotationModifier && pkObject->spRotationModifier &&
                    spRotationModifier->IsEqual(pkObject->spRotationModifier)));
    return bEqual;
}
}   // namespace f4m_141c60760

// @f4 0x141c60900
// BSPSysHavokUpdateModifier::~BSPSysHavokUpdateModifier   bspsyshavokupdatemodifier.cpp:28
namespace f4m_141c60910 {
uint64_t NiTNewInterface_Deallocate(uint64_t);
uint64_t NiPSysModifier_dtor(uint64_t);
class DispatchInterface141c60910_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141c60910_24 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142e265b8[];
extern unsigned char DAT_142e147f0[];

uint64_t BSPSysHavokUpdateModifier_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e265b8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
        if (value3 == 0) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
            const uint64_t callResult1 = NiTNewInterface_Deallocate(value4);
            return NiPSysModifier_dtor(arg1);
        }
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue4 != 0) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
            const uint64_t callResult1 = NiTNewInterface_Deallocate(value5);
            return NiPSysModifier_dtor(arg1);
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c60910_40*>(value3)->Invoke();
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
        const uint64_t callResult2 = NiTNewInterface_Deallocate(value7);
        return NiPSysModifier_dtor(arg1);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c60910_24*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value6 == 0) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
        const uint64_t callResult2 = NiTNewInterface_Deallocate(value7);
        return NiPSysModifier_dtor(arg1);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
        const uint64_t callResult2 = NiTNewInterface_Deallocate(value8);
        return NiPSysModifier_dtor(arg1);
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c60910_40*>(value6)->Invoke();
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142e147f0);
    NiTNewInterface_Deallocate(value10);
    return NiPSysModifier_dtor(arg1);
}
}   // namespace f4m_141c60910

// @f4 0x141c609f0
// BSPSysHavokUpdateModifier::Update   bspsyshavokupdatemodifier.cpp:110
namespace f4m_141c60a00 {
// src: modding community (Gamebryo NiUpdateData: time, culler, flags)
struct NiUpdateData {
    float time;        // 00
    uint32_t unk04;
    void* culler;      // 08
    uint64_t flags;    // 10
    uint32_t unk18;    // 18
};

// src: RTTI (.?AVNiAVObject@@) seen through its vtable slot 48, Update(NiUpdateData&, flags) (reasoned); a separate
// stand-in name because another function of this file declares NiAVObject with a different slot list.
class ParticleMeshObject {
public:
    virtual ~ParticleMeshObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Update(NiUpdateData& data, uint32_t flags);
};

// src: reasoned layout. The node holding the particle meshes (its child array storage at +0x128, NiNode's).
struct HavokParticleMeshNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ParticleMeshObject** children;  // 128
};

// src: reasoned layout. One particle of a particle system (32 bytes).
struct ParticleRecord {
    float unk00;
    float unk04;
    float unk08;
    float age;         // 0C
    float unk10;
    float lastUpdate;  // 14
    float unk18;
    float unk1C;
};

// src: reasoned layout. The mesh particle data the modifier updates.
struct ParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;       // 14
    uint16_t unk16;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    ParticleRecord* particles;  // 90
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    HavokParticleMeshNode* meshes;   // B0
};

class BSPSysHavokUpdateModifier;

// src: RTTI (slot 40 of BSPSysHavokUpdateModifier's vtable) and a reasoned name. Updates every active particle's mesh
// for the particle's age and stamps the particle with the current time.
bool Update(BSPSysHavokUpdateModifier* modifier, float time, ParticleData* data)
{
    for (uint16_t i = 0; i < data->activeCount; ++i) {
        ParticleRecord* particle = &data->particles[i];
        ParticleMeshObject* mesh = data->meshes->children[i];
        NiUpdateData update;
        update.time = particle->age;
        update.culler = 0;
        update.flags = 1;
        update.unk18 = 0;
        mesh->Update(update, 0);
        particle->lastUpdate = time;
    }
    return true;
}
}   // namespace f4m_141c60a00

// @f4 0x141c60d20
// BSPSysHavokUpdateModifier::CopyUpdateModifier   bspsyshavokupdatemodifier.cpp:35
namespace f4m_141c60d30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual __int64 s26(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

struct SmartPtr {
    __int64 m_p; // +0x0
    __forceinline operator bool() const { return m_p != 0; }
    __forceinline vc1* operator->() const { return (vc1*)m_p; }
};

extern unsigned char DAT_1436d8ca8[];
extern unsigned char DAT_1436d8cac[];
extern unsigned char NiObjectNET_ms_cAppendCharacter[];
extern unsigned char NiObjectNET_ms_eCopyType[];
void BSTScatterTableBase_dtor(__int64);
void BSTScatterTableBase_dtor_2(__int64);
void NiPSysMeshUpdateModifier_SetMeshAt(__int64, int, __int64, __int64);

void BSPSysHavokUpdateModifier_CopyUpdateModifier(__int64 a0, __int64 a1)
{
    unsigned int v1008;
    struct { __int64 q[15]; } lframe;
    
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    
    unsigned int v1015;
    unsigned int v1014;
    unsigned int v1016;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1020;
    __int64 v1019;
    __int64 v1021;
    __int64 v1022;
    __int64 v1027;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1039;
    __declspec(align(16)) SmartPtr v_lh2;
    __int64 v1070;
    
    __int64 v1084;
    
    v1008 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a1)) + 0x42));
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)DAT_1436d8ca8);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 12) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 20) = (int)((unsigned int)(v1009));
    v1011 = (__int64)((__int64)DAT_1436d8cac);
    v1012 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1011);
    v1014 = (unsigned int)((int)(*(int*)NiObjectNET_ms_eCopyType));
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 96) = (int)(v1014);
    v1015 = (unsigned int)((unsigned char)(*(bool*)NiObjectNET_ms_cAppendCharacter));
    *(__int64*)((char*)((__int64)&lframe) + 60) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 68) = (int)((unsigned int)(v1009));
    *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 112) = (int)((int)0x3f800000u);
    *(unsigned char*)((char*)((__int64)&lframe) + 100) = (unsigned char)((unsigned char)(v1015));
    *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)1065353216);
    *(int*)((char*)((__int64)&lframe) + 104) = (int)((int)1065353216);
    v1016 = (unsigned int)((unsigned int)(v1009));
    if (v1008 != (unsigned int)0) {
        v1017 = (unsigned int)((unsigned int)(v1009));
        do {
            v1018 = (unsigned int)(*(unsigned short*)((char*)(v1012) + 66));
            if (v1016 < v1018) {
                v1019 = (__int64)(*(__int64*)((char*)(v1012) + 56));
                v1020 = (__int64)(*(__int64*)((char*)(v1017) + v1019));
                if (v1020 != (__int64)0) {
                    v1021 = (__int64)(*(__int64*)((char*)(v1020)));
                    v1022 = (__int64)((__int64)&lframe);
                    v1027 = (__int64)((vc0*)(v1020))->s26((__int64)(v1022));
                    v1036 = (__int64)((__int64)&v_lh2);
                    v1037 = (unsigned int)(v1016);
                    v1038 = (__int64)(((__int64)((__int64)(a0))));
                    v1039 = (__int64)(v1027);
                    v_lh2.m_p = v1009;
                    NiPSysMeshUpdateModifier_SetMeshAt((__int64)(v1038), (int)((unsigned int)(v1037)), (__int64)(v1039), (__int64)&v_lh2);
                    if (v_lh2) {
                        long cnt = _InterlockedDecrement((long*)((char*)v_lh2.operator->() + 8));
                        if (cnt == 0) {
                            v_lh2.operator->()->s1();
                        }
                    }
                }
            }
            v1016 = (unsigned int)(v1016 + (unsigned int)1);
            v1017 = (__int64)(v1017 + (__int64)8);
        } while (v1008 > v1016);
    }
    v1070 = (__int64)((__int64)&lframe + (__int64)56);
    BSTScatterTableBase_dtor_2((__int64)(v1070));
    v1084 = (__int64)((__int64)&lframe + (__int64)8);
    BSTScatterTableBase_dtor((__int64)(v1084));
    return;
}
}   // namespace f4m_141c60d30

// @f4 0x141c60f60
// BSPSysHavokUpdateModifier::`scalar deleting destructor'
namespace f4m_141c60f70 {
// The modifier's virtual table and the pointer array's virtual table.
extern const void* const DAT_142e265b8[];
extern const void* const DAT_142e147f0[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct DeletingMember
{
    virtual ~DeletingMember();
};

struct RefCountedHandle
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;      // 0x08
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: RTTI (class name; this is its virtual function slot 0)
class BSPSysHavokUpdateModifier
{
public:
    const void* const* vtable;  // 0x00
    uint64_t unk08, unk10, unk18, unk20, unk28;
    const void* const* unk30;
    void* unk38;
    uint64_t unk40;
    DeletingMember* unk48;
    RefCountedHandle* unk50;

    void* BSPSysHavokUpdateModifier_scalar_deleting_destructor(uint32_t flags);
};

void NiTNewInterface_Deallocate(void* array);
void NiPSysModifier_dtor(BSPSysHavokUpdateModifier* object);

void* BSPSysHavokUpdateModifier::BSPSysHavokUpdateModifier_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142e265b8;

    if (unk48) {
        delete unk48;
        unk48 = 0;
    }

    RefCountedHandle* handle = unk50;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->DeleteThis();

    unk30 = DAT_142e147f0;
    NiTNewInterface_Deallocate(unk38);
    NiPSysModifier_dtor(this);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c60f70

// @f4 0x142af25b0
// `dynamic initializer for 'BSPSysHavokUpdateModifier::HavokUpdateModTagS''   bspsyshavokupdatemodifier.cpp:18
namespace f4m_142af25c0 {
class BSFixedString;

extern BSFixedString BSPSysHavokUpdateModifier_HavokUpdateModTagS;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_HavokUpdateModTagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPSysHavokUpdateModifierFixedString()
{
    BSFixedString_ctor(&BSPSysHavokUpdateModifier_HavokUpdateModTagS, "BSPSysHavokUpdateModifier");
    atexit_f(destroy_HavokUpdateModTagS);
}
}   // namespace f4m_142af25c0

// @f4 0x142af25e0
// `dynamic initializer for 'BSPSysHavokUpdateModifier::ms_RTTI''   bspsyshavokupdatemodifier.cpp:16
namespace f4m_142af25f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysHavokUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysMeshUpdateModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysHavokUpdateModifier type by name.  src: STRING "BSPSysHavokUpdateModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysHavokUpdateModifier_ms_RTTI, "BSPSysHavokUpdateModifier", &NiPSysMeshUpdateModifier_ms_RTTI);
}
}   // namespace f4m_142af25f0

// @f4 0x142bfe270
// `dynamic atexit destructor for 'BSPSysHavokUpdateModifier::HavokUpdateModTagS''
namespace f4m_142bfe280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPSysHavokUpdateModifier_HavokUpdateModTagS;
void BSFixedString_dtor(void *object);

void destroy_HavokUpdateModTagS() { BSFixedString_dtor(&BSPSysHavokUpdateModifier_HavokUpdateModTagS); }
}   // namespace f4m_142bfe280

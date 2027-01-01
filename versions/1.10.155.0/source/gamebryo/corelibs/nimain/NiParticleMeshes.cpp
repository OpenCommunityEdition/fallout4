#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x141bd40a0
// NiParticleMeshes::CreateClone   niparticlemeshes.cpp:128
namespace f4m_141bd40b0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int { kCamera = 0x3b };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};

class NiCloningProcess;

class NiParticles : public NiObject
{
protected:
    __declspec(nothrow) NiParticles();

public:
    void CopyMembers(NiParticles* clone, NiCloningProcess& kCloning);

protected:
    char particlesData[352];
};

struct TimeBase
{
    float m_fTime;
};

class NiParticleMeshes : public NiParticles, public TimeBase
{
public:
    NiParticleMeshes() : m_bUpdateControllers(true) { m_fTime = 0.0f; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    bool m_bUpdateControllers;
    char tailPad[8];
};

// src: PC_PDB_2019 0x141bd40b0
NiObject* NiParticleMeshes::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    NiParticleMeshes* clone = new NiParticleMeshes;
    CopyMembers(clone, kCloning);
    etMemContextS = context.previousContext;
    return clone;
}
}   // namespace f4m_141bd40b0

// @f4 0x141bd4190
// NiParticleMeshes::LoadBinary   niparticlemeshes.cpp:143
namespace f4m_141bd41a0 {
void NiParticles_LoadBinary();

void NiParticleMeshes_LoadBinary(void)
{
    NiParticles_LoadBinary();
    return;
}
}   // namespace f4m_141bd41a0

// @f4 0x141bd41a0
// NiParticleMeshes::LinkObject   niparticlemeshes.cpp:148
namespace f4m_141bd41b0 {
void NiParticles_LinkObject();

void NiParticleMeshes_LinkObject(void)
{
    NiParticles_LinkObject();
    return;
}
}   // namespace f4m_141bd41b0

// @f4 0x141bd41b0
// NiParticleMeshes::RegisterStreamables   niparticlemeshes.cpp:153
namespace f4m_141bd41c0 {
void NiParticles_RegisterStreamables();

void NiParticleMeshes_RegisterStreamables(void)
{
    NiParticles_RegisterStreamables();
    return;
}
}   // namespace f4m_141bd41c0

// @f4 0x141bd41c0
// NiParticleMeshes::SaveBinary   niparticlemeshes.cpp:158
namespace f4m_141bd41d0 {
void NiParticles_SaveBinary();

void NiParticleMeshes_SaveBinary(void)
{
    NiParticles_SaveBinary();
    return;
}
}   // namespace f4m_141bd41d0

// @f4 0x141bd41d0
// NiParticleMeshes::IsEqual   niparticlemeshes.cpp:163
namespace f4m_141bd41e0 {
void NiParticles_IsEqual();

void NiParticleMeshes_IsEqual(void)
{
    NiParticles_IsEqual();
    return;
}
}   // namespace f4m_141bd41e0

// @f4 0x141bd42a0
// NiParticleMeshes::NiParticleMeshes   niparticlemeshes.cpp:24
namespace f4m_141bd42b0 {
extern "C" void NiParticles_ctor(void* self);
extern "C" void* DAT_142e1a618;

struct NiParticleMeshes_141bd42b0 {
    void* vtable;
    uint8_t unk08[0x168];
    uint32_t unk170;
    uint8_t unk174;
};

extern "C" NiParticleMeshes_141bd42b0* NiParticleMeshes_ctor(NiParticleMeshes_141bd42b0* self)
{
    NiParticles_ctor(self);
    self->vtable = &DAT_142e1a618;
    self->unk174 = 1;
    self->unk170 = 0;
    return self;
}
}   // namespace f4m_141bd42b0

// @f4 0x141bd42e0
// NiParticleMeshes::UpdateDownwardPass   niparticlemeshes.cpp:68
namespace f4m_141bd42f0 {
extern "C" void BSGeometry_UpdateDownwardPass(void* rcx, void* rdx);

struct TargetData {
    uint8_t unk00[0x10];
    uint8_t flag;
};

void NiParticleMeshes_UpdateDownwardPass(void* rcx, void* rdx) {
    uint32_t* field_170 = (uint32_t*)((uint8_t*)rcx + 0x170);
    uint32_t val_rdx = *(uint32_t*)rdx;
    *field_170 = val_rdx;

    uint8_t* field_174 = (uint8_t*)((uint8_t*)rcx + 0x174);
    TargetData* data_rdx = (TargetData*)rdx;
    *field_174 = data_rdx->flag & 1;

    BSGeometry_UpdateDownwardPass(rcx, rdx);
}
}   // namespace f4m_141bd42f0

// @f4 0x141bd4300
// NiParticleMeshes::UpdateSelectedDownwardPass   niparticlemeshes.cpp:79
namespace f4m_141bd4310 {
void BSGeometry_UpdateSelectedDownwardPass();

struct Mesh
{
    uint8_t unknown000[0x170];
    uint32_t flags;
};

void NiParticleMeshes_UpdateSelectedDownwardPass(Mesh* object, const uint32_t& flags)
{
    object->flags = flags;
    BSGeometry_UpdateSelectedDownwardPass();
}
}   // namespace f4m_141bd4310

// @f4 0x141bd4320
// NiParticleMeshes::UpdateRigidDownwardPass   niparticlemeshes.cpp:90
namespace f4m_141bd4330 {
void BSGeometry_UpdateRigidDownwardPass(void *object);

void NiParticleMeshes_UpdateRigidDownwardPass(void *object, const uint32_t *source) {
  uint32_t value = *source;
  *reinterpret_cast<uint32_t *>(static_cast<char *>(object) + 0x170) = value;
  BSGeometry_UpdateRigidDownwardPass(object);
}
}   // namespace f4m_141bd4330

// @f4 0x141bd4340
// NiParticleMeshes::UpdateWorldData   niparticlemeshes.cpp:41
namespace f4m_141bd4350 {
// src: PC_PDB_2019 0x141bd4350
// NiParticleMeshes::UpdateWorldData(NiUpdateData* apData)

class NiUpdateData;

// BSGeometry's update is the base call this override forwards to.
class BSGeometry
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);
};

class NiParticleMeshesData;

// The object each particle mesh keeps at +0x90 holds a per-frame state block and
// refreshes it through a virtual at vtable slot 48.
class NiParticleMeshesRendererData
{
public:
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual void vtbl6() = 0;
    virtual void vtbl7() = 0;
    virtual void vtbl8() = 0;
    virtual void vtbl9() = 0;
    virtual void vtbl10() = 0;
    virtual void vtbl11() = 0;
    virtual void vtbl12() = 0;
    virtual void vtbl13() = 0;
    virtual void vtbl14() = 0;
    virtual void vtbl15() = 0;
    virtual void vtbl16() = 0;
    virtual void vtbl17() = 0;
    virtual void vtbl18() = 0;
    virtual void vtbl19() = 0;
    virtual void vtbl20() = 0;
    virtual void vtbl21() = 0;
    virtual void vtbl22() = 0;
    virtual void vtbl23() = 0;
    virtual void vtbl24() = 0;
    virtual void vtbl25() = 0;
    virtual void vtbl26() = 0;
    virtual void vtbl27() = 0;
    virtual void vtbl28() = 0;
    virtual void vtbl29() = 0;
    virtual void vtbl30() = 0;
    virtual void vtbl31() = 0;
    virtual void vtbl32() = 0;
    virtual void vtbl33() = 0;
    virtual void vtbl34() = 0;
    virtual void vtbl35() = 0;
    virtual void vtbl36() = 0;
    virtual void vtbl37() = 0;
    virtual void vtbl38() = 0;
    virtual void vtbl39() = 0;
    virtual void vtbl40() = 0;
    virtual void vtbl41() = 0;
    virtual void vtbl42() = 0;
    virtual void vtbl43() = 0;
    virtual void vtbl44() = 0;
    virtual void vtbl45() = 0;
    virtual void vtbl46() = 0;
    virtual void vtbl47() = 0;

    virtual void UpdateData(NiUpdateData* apData, unsigned int uiFlags);  // 48

    void* pad8[5];      // 0x08
    int   iState0;      // 0x30
    float fState0x;     // 0x34
    float fState0y;     // 0x38
    float fState0z;     // 0x3c
    int   iState1;      // 0x40
    float fState1x;     // 0x44
    float fState1y;     // 0x48
    float fState1z;     // 0x4c
    int   iState2;      // 0x50
    float fState2x;     // 0x54
    float fState2y;     // 0x58
    float fState2z;     // 0x5c
    int   iState3;      // 0x60
    int   iState4;      // 0x64
    int   iState5;      // 0x68
    float fMagnitude;   // 0x6c
};

class NiParticleMeshesData
{
public:
    void UpdateParticles();

    void*  pad0[0x12];
    NiParticleMeshesRendererData* m_pRendererData;  // 0x90
};

class NiParticleMeshes
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

    void* padBase[0x0d];      // 0x08
    int   iAccum0;            // 0x70
    float fAccum0x;           // 0x74
    float fAccum0y;           // 0x78
    float fAccum0z;           // 0x7c
    int   iAccum1;            // 0x80
    float fAccum1x;           // 0x84
    float fAccum1y;           // 0x88
    float fAccum1z;           // 0x8c
    int   iAccum2;            // 0x90
    float fAccum2x;           // 0x94
    float fAccum2y;           // 0x98
    float fAccum2z;           // 0x9c
    int   iAccum3;            // 0xa0
    int   iAccum4;            // 0xa4
    int   iAccum5;            // 0xa8
    float fAccumMagnitude;    // 0xac
    void* padTail[0x16];      // 0xb0
    NiParticleMeshesData* m_spData;  // 0x160
};

void NiParticleMeshes::UpdateWorldData(NiUpdateData* apData)
{
    ((BSGeometry*)this)->BSGeometry::UpdateWorldData(apData);

    if (!apData)
        return;

    NiParticleMeshesData* pData = m_spData;
    pData->UpdateParticles();
    NiParticleMeshesRendererData* pRenderer = pData->m_pRendererData;

    float f0z = fAccum0z, f0y = fAccum0y, f0x = fAccum0x;
    pRenderer->iState0 = iAccum0;
    pRenderer->fState0x = f0x;
    pRenderer->fState0y = f0y;
    pRenderer->fState0z = f0z;

    float f1x = fAccum1x, f1y = fAccum1y, f1z = fAccum1z;
    pRenderer->iState1 = iAccum1;
    pRenderer->fState1x = f1x;
    pRenderer->fState1y = f1y;
    pRenderer->fState1z = f1z;

    float f2x = fAccum2x, f2y = fAccum2y, f2z = fAccum2z;
    pRenderer->iState2 = iAccum2;
    pRenderer->fState2x = f2x;
    pRenderer->fState2y = f2y;
    pRenderer->fState2z = f2z;

    pRenderer->iState3 = iAccum3;
    pRenderer->iState4 = iAccum4;
    pRenderer->iState5 = iAccum5;

    float fMag = _mm_cvtss_f32(
        _mm_and_ps(_mm_load_ss(&fAccumMagnitude),
                   _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
    pRenderer->fMagnitude = fMag;
    pRenderer->UpdateData(apData, 0);
}
}   // namespace f4m_141bd4350

// @f4 0x141bd4460
// NiParticleMeshes::OnVisible   niparticlemeshes.cpp:118
namespace f4m_141bd4470 {
class Target_141bd4470 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void* Slot57(void* a, void* b);
};

struct Inner_141bd4470 {
    char unk00[0x90];
    Target_141bd4470* target;  // 90
};

struct Object_141bd4470 {
    char unk000[0x160];
    Inner_141bd4470* inner;  // 160
};

// src: reasoned; forwards both arguments to slot 57 of the inner target. Name unknown.
void* NiParticleMeshes_OnVisible(const Object_141bd4470* object, void* a, void* b)
{
    return object->inner->target->Slot57(a, b);
}
}   // namespace f4m_141bd4470

// @f4 0x141bd4480
// NiParticleMeshes::SetSelectiveUpdateFlags   niparticlemeshes.cpp:102
namespace f4m_141bd4490 {
struct Object;
struct Type1_160;
class Type2_90;
struct Arg3;

struct Object
{
	char pad00[0x160];
	Type1_160* p160;
};

struct Type1_160
{
	char pad00[0x90];
	Type2_90* p90;
};

class Type2_90
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual unsigned __int64 V47(unsigned __int64, unsigned char, Arg3*);
	char pad08[0x100];
	unsigned __int64 u108;
};

struct Arg3
{
	unsigned char u0;
};

void BSGeometry_SetSelectiveUpdateFlags(Object*, unsigned __int64, unsigned char);

void NiParticleMeshes_SetSelectiveUpdateFlags(Object* apThis, unsigned __int64 auiArg1, void*, Arg3* apArg3)
{
	BSGeometry_SetSelectiveUpdateFlags(apThis, auiArg1, 1);
	Type2_90* v0 = apThis->p160->p90;
	unsigned __int64 r1 = v0->V47(auiArg1, 1, apArg3);
	unsigned __int64 v1 = r1;
	apArg3->u0 = 0;
	v0->u108 = v0->u108 & 0xffffffffffffffef;
}
}   // namespace f4m_141bd4490

// @f4 0x141bd44f0
// NiParticleMeshes::NiParticleMeshes   niparticlemeshes.cpp:32
namespace f4m_141bd4500 {
extern "C" void NiParticles_ctor_2(void* self);
extern "C" void* DAT_142e1a618;

struct NiParticleMeshes_141bd42b0 {
    void* vtable;
    uint8_t unk08[0x168];
    uint32_t unk170;
    uint8_t unk174;
};

extern "C" NiParticleMeshes_141bd42b0* NiParticleMeshes_ctor_2(NiParticleMeshes_141bd42b0* self)
{
    NiParticles_ctor_2(self);
    self->vtable = &DAT_142e1a618;
    self->unk174 = 1;
    self->unk170 = 0;
    return self;
}
}   // namespace f4m_141bd4500

// @f4 0x141bd4550
// NiParticleMeshes::`scalar deleting destructor'
namespace f4m_141bd4560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiParticles_dtor(void*, int);

void* NiParticleMeshes_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiParticles_dtor(apArg1, apArg2);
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
}   // namespace f4m_141bd4560

// @f4 0x141bd45c0
// NiParticleMeshes::GetRTTI   niparticlemeshes.h:26
namespace f4m_141bd45d0 {
struct NiRTTI;
extern const NiRTTI NiParticleMeshes_ms_RTTI;

class NiParticleMeshes {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleMeshes::GetRTTI() const
{
    return &NiParticleMeshes_ms_RTTI;
}
}   // namespace f4m_141bd45d0

// @f4 0x141bd45d0
// NiPointer<NiParticlesData>::getPtr   nismartpointer.h:191
namespace f4m_141bd45e0 {
__int64 NiPointer_getPtr(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bd45e0

// @f4 0x142af0040
// `dynamic initializer for 'NiParticleMeshes::ms_RTTI''   niparticlemeshes.cpp:19
namespace f4m_142af0050 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticleMeshes_ms_RTTI;
extern TypeInfo NiParticles_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleMeshes type by name.  src: STRING "NiParticleMeshes"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiParticleMeshes_ms_RTTI, "NiParticleMeshes", &NiParticles_ms_RTTI);
}
}   // namespace f4m_142af0050

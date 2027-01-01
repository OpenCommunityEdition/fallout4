#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c629a0
// BSStripParticleSystem::LoadBinary   bsstripparticlesystem.cpp:77
namespace f4m_141c629b0 {
void NiParticleSystem_LoadBinary();

void BSStripParticleSystem_LoadBinary(void)
{
    NiParticleSystem_LoadBinary();
    return;
}
}   // namespace f4m_141c629b0

// @f4 0x141c629b0
// BSStripParticleSystem::LinkObject   bsstripparticlesystem.cpp:82
namespace f4m_141c629c0 {
void NiParticleSystem_LinkObject();

void BSStripParticleSystem_LinkObject(void)
{
    NiParticleSystem_LinkObject();
    return;
}
}   // namespace f4m_141c629c0

// @f4 0x141c629c0
// BSStripParticleSystem::RegisterStreamables   bsstripparticlesystem.cpp:87
namespace f4m_141c629d0 {
void NiParticleSystem_RegisterStreamables();

void BSStripParticleSystem_RegisterStreamables(void)
{
    NiParticleSystem_RegisterStreamables();
    return;
}
}   // namespace f4m_141c629d0

// @f4 0x141c629d0
// BSStripParticleSystem::SaveBinary   bsstripparticlesystem.cpp:92
namespace f4m_141c629e0 {
void NiParticleSystem_SaveBinary();

void BSStripParticleSystem_SaveBinary(void)
{
    NiParticleSystem_SaveBinary();
    return;
}
}   // namespace f4m_141c629e0

// @f4 0x141c629e0
// BSStripParticleSystem::IsEqual   bsstripparticlesystem.cpp:97
namespace f4m_141c629f0 {
void NiParticleSystem_IsEqual();

void BSStripParticleSystem_IsEqual(void)
{
    NiParticleSystem_IsEqual();
    return;
}
}   // namespace f4m_141c629f0

// @f4 0x141c62ab0
// BSStripParticleSystem::BSStripParticleSystem   bsstripparticlesystem.cpp:33
namespace f4m_141c62ac0 {
extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const unsigned char DAT_142e270f8[];
}

extern "C" void MemoryManager_UpdateInitState(void* aBuffer, void* aState);
extern "C" void* MemoryManager_Allocate(void* aBuffer, unsigned __int64 aSize, unsigned int aAlign, bool aClear);
extern "C" void* BSStripPSysData_ctor(void* aData, unsigned short aMaxParticles, bool aHasColors,
                              unsigned short aMaxSegments, float aStartCapSize, float aEndCapSize,
                              bool aDoZPrePass);
extern "C" void NiParticleSystem_ctor(void* aSystem, void* aData, bool aWorldSpace);

// BSStripParticleSystem::BSStripParticleSystem  // src: PDB 1.10.155
void* BSStripParticleSystem__BSStripParticleSystem(void* aThis, unsigned short aMaxParticles, bool aHasColors,
                    unsigned short aMaxSegments, float aStartCapSize, float aEndCapSize,
                    bool aDoZPrePass, bool aWorldSpace)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* data = MemoryManager_Allocate(&DAT_1438cc980, 0xd0, 0, false);
    if (data != nullptr)
        data = BSStripPSysData_ctor(data, aMaxParticles, aHasColors, aMaxSegments,
                             aStartCapSize, aEndCapSize, aDoZPrePass);

    NiParticleSystem_ctor(aThis, data, aWorldSpace);
    *(void**)aThis = (void*)&DAT_142e270f8;
    return aThis;
}
}   // namespace f4m_141c62ac0

// @f4 0x141c62b80
// BSStripParticleSystem::OnVisible   bsstripparticlesystem.cpp:56
namespace f4m_141c62b90 {
void BSGeometry_OnVisible();

void BSStripParticleSystem_OnVisible(void)
{
    BSGeometry_OnVisible();
    return;
}
}   // namespace f4m_141c62b90

// @f4 0x141c62b90
// BSStripParticleSystem::BSStripParticleSystem   bsstripparticlesystem.cpp:43
namespace f4m_141c62ba0 {
struct Object
{
	void** pVtable;
	char pad08[0x150];
	unsigned char uiValue;
};
extern void* DAT_142e270f8[];
void NiParticleSystem_ctor_2(Object* apThis);

Object* BSStripParticleSystem_ctor(Object* apThis)
{
	NiParticleSystem_ctor_2(apThis);
	apThis->pVtable = DAT_142e270f8;
	apThis->uiValue = 2;
	return apThis;
}
}   // namespace f4m_141c62ba0

// @f4 0x141c62bc0
// CreateNS_BSStripParticleSystem::Create   bsstripparticlesystem.cpp:74
namespace f4m_141c62bd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSStripParticleSystem_CreateObject();

void CreateNS_BSStripParticleSystem_Create(void)
{
    BSStripParticleSystem_CreateObject();
    return;
}
}   // namespace f4m_141c62bd0

// @f4 0x141c62c00
// BSStripParticleSystem::`scalar deleting destructor'
namespace f4m_141c62c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x170];
    unsigned char m170; // +0x170
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiParticles_dtor(void*);
void* NiTPointerListBase_RemoveAll(void*, int);

void* BSStripParticleSystem_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    NiTPointerListBase_RemoveAll(&apArg1->m170, apArg2);
    NiParticles_dtor(apArg1);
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
}   // namespace f4m_141c62c10

// @f4 0x142af2780
// `dynamic initializer for 'BSStripParticleSystem::ms_RTTI''   bsstripparticlesystem.cpp:13
namespace f4m_142af2790 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSStripParticleSystem_ms_RTTI;
extern TypeInfo NiParticleSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSStripParticleSystem type by name.  src: STRING "BSStripParticleSystem"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSStripParticleSystem_ms_RTTI, "BSStripParticleSystem", &NiParticleSystem_ms_RTTI);
}
}   // namespace f4m_142af2790

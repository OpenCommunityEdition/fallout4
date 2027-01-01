#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <new>
#include <string.h>
#include <intrin.h>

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

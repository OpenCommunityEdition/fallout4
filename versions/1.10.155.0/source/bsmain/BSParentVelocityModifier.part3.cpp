#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfc160
// BSParentVelocityModifier::BSParentVelocityModifier   bsparentvelocitymodifier.cpp:47
namespace f4m_141cfc170 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for NiPSysModifier (src: RTTI); its constructor is NiPSysModifier_ctor_2.
class NiPSysModifier_FUN_141c651d0
{
public:
	NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
	virtual ~NiPSysModifier_FUN_141c651d0();

	char pad08[0x30 - 0x8];
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

#pragma pack(push, 4)
// src: RTTI (class name)
class BSParentVelocityModifier : public NiPSysModifier_FUN_141c651d0
{
public:
	BSParentVelocityModifier(const char* name) throw();
	virtual ~BSParentVelocityModifier();

	uint32_t damping;		// 0x30
	uint64_t pad34;			// 0x34 (packed)
	float a[3];				// 0x3c
	float b[3];				// 0x48
};
#pragma pack(pop)

BSParentVelocityModifier::BSParentVelocityModifier(const char* name) throw()
	: NiPSysModifier_FUN_141c651d0(BSFixedString(name), 3000)
{
	a[0] = NiPoint3_ZERO;
	a[1] = DAT_145c08da4;
	a[2] = DAT_145c08da8;
	b[0] = NiPoint3_ZERO;
	b[1] = DAT_145c08da4;
	b[2] = DAT_145c08da8;
	pad34 = 0;
	damping = 0;
}
}   // namespace f4m_141cfc170

// @f4 0x141cfc460
// BSParentVelocityModifier::Initialize   bsparentvelocitymodifier.cpp:62
namespace f4m_141cfc470 {
// BSParentVelocityModifier_Initialize: 144 bytes, BSParentVelocityModifier, virtual function slot 41.
// Real name (PC_PDB_2019): BSParentVelocityModifier::Initialize
// Declaration: virtual void BSParentVelocityModifier::Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts)
// Decorated: ?Initialize@BSParentVelocityModifier@@UEAAXPEAVNiPSysData@@GPEAVNiPoint3@@@Z
// Original source file: BSMain/BSParentVelocityModifier.cpp
// Tag it: // src: PC_PDB_2019 0x141cfc470   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141cfc470` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x141cfc470

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3& operator+=(const NiPoint3& pt) { x += pt.x; y += pt.y; z += pt.z; return *this; }
    NiPoint3& operator-=(const NiPoint3& pt) { x -= pt.x; y -= pt.y; z -= pt.z; return *this; }
};

class __declspec(align(16)) NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
};

class NiPSysData
{
public:
    char pad[0x90];
    NiParticleInfo* m_pkParticleInfo;
};

class NiPSysSystem;

class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    unsigned int m_uiRefCount;
    const char* m_kName;
    unsigned int m_uiOrder;
    NiPSysSystem* m_pkTarget;
    bool m_bActive;
};

class BSParentVelocityModifier : public NiPSysModifier
{
public:
    virtual void Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts);

    float fLastTimeDelta;
    float fTimeLast;
    float fDamping;
    NiPoint3 pntLast;
    NiPoint3 velLast;
};

void BSParentVelocityModifier::Initialize(NiPSysData* apData, unsigned short aiNewParticle, NiPoint3* apVerts)
{
    NiParticleInfo& kInfo = apData->m_pkParticleInfo[aiNewParticle];
    kInfo.m_kVelocity = velLast + kInfo.m_kVelocity;
    apVerts[aiNewParticle] -= velLast * fLastTimeDelta;
}
}   // namespace f4m_141cfc470

// @f4 0x142af5890
// `dynamic initializer for 'BSParentVelocityModifier::ms_RTTI''   bsparentvelocitymodifier.cpp:24
namespace f4m_142af58a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSParentVelocityModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParentVelocityModifier type by name.  src: STRING "BSParentVelocityModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSParentVelocityModifier_ms_RTTI, "BSParentVelocityModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af58a0

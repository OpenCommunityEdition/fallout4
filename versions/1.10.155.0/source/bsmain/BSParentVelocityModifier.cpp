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

// @f4 0x141cfbea0
// BSParentVelocityModifier::CreateClone   bsparentvelocitymodifier.cpp:151
namespace f4m_141cfbeb0 {
struct Object;
struct Result2;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

struct Result2
{
	char pad00[0x38];
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
Result2* BSParentVelocityModifier_ctor(unsigned __int64);
void NiPSysModifier_CopyMembers(Object*, Result2*, unsigned __int64);

Result2* BSParentVelocityModifier_CreateClone(Object* apThis, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x58, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = BSParentVelocityModifier_ctor(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	NiPSysModifier_CopyMembers(apThis, v0, auiArg1);
	v0->u38 = apThis->u38;
	return v0;
}
}   // namespace f4m_141cfbeb0

// @f4 0x141cfbf30
// BSParentVelocityModifier::CopyMembers   bsparentvelocitymodifier.cpp:162
namespace f4m_141cfbf40 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

void NiPSysModifier_CopyMembers();

void BSParentVelocityModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	unsigned int v0 = apThis->u38;
	apArg1->u38 = v0;
}
}   // namespace f4m_141cfbf40

// @f4 0x141cfbf60
// BSParentVelocityModifier::LoadBinary   bsparentvelocitymodifier.cpp:190
namespace f4m_141cfbf70 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint32_t value;

    void BSParentVelocityModifier_LoadBinary(File* file);
};

void NiPSysModifier_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSParentVelocityModifier_LoadBinary(File* file)
{
    NiPSysModifier_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cfbf70

// @f4 0x141cfbfb0
// BSParentVelocityModifier::LinkObject   bsparentvelocitymodifier.cpp:201
namespace f4m_141cfbfc0 {
void NiPSysModifier_LinkObject();

void BSParentVelocityModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace f4m_141cfbfc0

// @f4 0x141cfbfc0
// BSParentVelocityModifier::RegisterStreamables   bsparentvelocitymodifier.cpp:211
namespace f4m_141cfbfd0 {
void NiPSysModifier_RegisterStreamables();

void BSParentVelocityModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141cfbfd0

// @f4 0x141cfbfd0
// BSParentVelocityModifier::SaveBinary   bsparentvelocitymodifier.cpp:220
namespace f4m_141cfbfe0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint32_t value;

    void BSParentVelocityModifier_SaveBinary(File* file);
};

void NiPSysModifier_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSParentVelocityModifier_SaveBinary(File* file)
{
    NiPSysModifier_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cfbfe0

// @f4 0x141cfc070
// BSParentVelocityModifier::CreateObject   bsparentvelocitymodifier.cpp:180
namespace f4m_141cfc080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParentVelocityModifier_ctor(void*);

void BSParentVelocityModifier_CreateObject()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 88, 0, 0);
    if (result != 0) {
        BSParentVelocityModifier_ctor(result);
    }
}
}   // namespace f4m_141cfc080

// @f4 0x141cfc0d0
// BSParentVelocityModifier::BSParentVelocityModifier   bsparentvelocitymodifier.cpp:33
namespace f4m_141cfc0e0 {
// BSParentVelocityModifier::BSParentVelocityModifier  // src: PDB 1.10.155
// Constructs a parent velocity modifier with zeroed history.

extern const unsigned char DAT_142e33f08[];     // BSParentVelocityModifier vftable  // src: PDB 1.10.155

void NiPSysModifier_ctor(void* object);               // NiPSysModifier::NiPSysModifier  // src: PDB 1.10.155

struct NiPoint3                                 // src: PDB 1.10.155
{
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;            // NiPoint3::ZERO  // src: PDB 1.10.155

struct BSParentVelocityModifier                 // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad_08[0x10];          // 0x08
    int m_uiOrder;              // 0x18
    char pad_1c[0x14];          // 0x1c
    float fLastTimeDelta;       // 0x30
    float fTimeLast;            // 0x34
    float fDamping;             // 0x38
    NiPoint3 pntLast;           // 0x3c
    NiPoint3 velLast;           // 0x48
};

BSParentVelocityModifier* BSParentVelocityModifier_ctor(BSParentVelocityModifier* self)
{
    NiPSysModifier_ctor(self);
    self->m_uiOrder = 3000;
    self->vftable = DAT_142e33f08;
    self->pntLast = NiPoint3_ZERO;
    self->velLast = NiPoint3_ZERO;
    *reinterpret_cast<__int64*>(&self->fTimeLast) = 0;
    self->fLastTimeDelta = 0.0f;
    return self;
}
}   // namespace f4m_141cfc0e0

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

// @f4 0x141cfc500
// BSParentVelocityModifier::HandleReset   bsparentvelocitymodifier.cpp:138
namespace f4m_141cfc510 {
extern float NiPoint3_ZERO; // NiPoint3::ZERO
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: RTTI
class BSParentVelocityModifier
{
public:
    void BSParentVelocityModifier_HandleReset();

    uint8_t  unk00[0x3C];
    NiPoint3 velocity; // 0x3C
};

// Virtual slot 42: clears the stored parent velocity.
void BSParentVelocityModifier::BSParentVelocityModifier_HandleReset()
{
    velocity.x = NiPoint3_ZERO;
    velocity.y = DAT_145c08da4;
    velocity.z = DAT_145c08da8;
}
}   // namespace f4m_141cfc510

// @f4 0x141cfc530
// CreateNS_BSParentVelocityModifier::Create   bsparentvelocitymodifier.cpp:183
namespace f4m_141cfc540 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParentVelocityModifier_ctor(void*);

void CreateNS_BSParentVelocityModifier_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 88, 0, 0);
    if (result != 0) {
        BSParentVelocityModifier_ctor(result);
    }
}
}   // namespace f4m_141cfc540

// @f4 0x141cfc590
// BSParentVelocityModifier::`scalar deleting destructor'
namespace f4m_141cfc5a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSParentVelocityModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace f4m_141cfc5a0

// @f4 0x141cfc5f0
// BSParentVelocityModifier::GetRTTI   bsparentvelocitymodifier.h:44
namespace f4m_141cfc600 {
struct NiRTTI;
extern const NiRTTI BSParentVelocityModifier_ms_RTTI;

class BSParentVelocityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSParentVelocityModifier::GetRTTI() const
{
    return &BSParentVelocityModifier_ms_RTTI;
}
}   // namespace f4m_141cfc600

// @f4 0x141cfc600
// BSParentVelocityModifier::SetPercentage   bsparentvelocitymodifier.h:60
namespace f4m_141cfc610 {
// movss dword ptr [rcx + 0x38], xmm1. // src: reasoned name

void BSParentVelocityModifier_SetPercentage(void* self, float a1)
{
    *(float*)((char*)self + 0x38) = a1;
}
}   // namespace f4m_141cfc610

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

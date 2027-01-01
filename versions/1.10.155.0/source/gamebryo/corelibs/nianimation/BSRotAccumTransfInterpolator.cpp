#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c49280
// BSRotAccumTransfInterpolator::LoadBinary   bsrotaccumtransfinterpolator.cpp:61
namespace f4m_141c49290 {
void NiTransformInterpolator_LoadBinary();

void BSRotAccumTransfInterpolator_LoadBinary(void)
{
    NiTransformInterpolator_LoadBinary();
    return;
}
}   // namespace f4m_141c49290

// @f4 0x141c49290
// BSRotAccumTransfInterpolator::LinkObject   bsrotaccumtransfinterpolator.cpp:70
namespace f4m_141c492a0 {
__int64 NiTransformInterpolator_LinkObject();

__int64 BSRotAccumTransfInterpolator_LinkObject(__int64 obj)
{
    __int64 ptr2;
    __int64 result = NiTransformInterpolator_LinkObject();
    __int64 ptr = *(__int64*)((char*)obj + 0x38);
    if (ptr != 0) {
        result = (unsigned int)*(unsigned short*)((char*)ptr + 0x10);
        ptr2 = *(__int64*)((char*)ptr + 0x28);
        if ((unsigned int)result != 0) {
            *(int*)((char*)obj + 0x48) = (unsigned int)*(int*)((char*)ptr2 + 4);
            *(int*)((char*)obj + 0x4c) = (unsigned int)*(int*)((char*)ptr2 + 8);
            *(int*)((char*)obj + 0x50) = (unsigned int)*(int*)((char*)ptr2 + 0xc);
            result = (unsigned int)*(int*)((char*)ptr2 + 0x10);
            *(int*)((char*)obj + 0x54) = (unsigned int)result;
        }
    }
    return result;
}
}   // namespace f4m_141c492a0

// @f4 0x141c492e0
// BSRotAccumTransfInterpolator::RegisterStreamables   bsrotaccumtransfinterpolator.cpp:88
namespace f4m_141c492f0 {
void NiTransformInterpolator_RegisterStreamables();

void BSRotAccumTransfInterpolator_RegisterStreamables(void)
{
    NiTransformInterpolator_RegisterStreamables();
    return;
}
}   // namespace f4m_141c492f0

// @f4 0x141c492f0
// BSRotAccumTransfInterpolator::SaveBinary   bsrotaccumtransfinterpolator.cpp:99
namespace f4m_141c49300 {
class NiStream;

class NiTransformInterpolator
{
public:
    virtual void SaveBinary(NiStream& arStream);
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    virtual void SaveBinary(NiStream& arStream) override;
};

// src: PC_PDB_2019 0x141c49300
void BSRotAccumTransfInterpolator::SaveBinary(NiStream& arStream)
{
    NiTransformInterpolator::SaveBinary(arStream);
}
}   // namespace f4m_141c49300

// @f4 0x141c49300
// BSRotAccumTransfInterpolator::IsEqual   bsrotaccumtransfinterpolator.cpp:109
namespace f4m_141c49310 {
void NiTransformInterpolator_IsEqual();

void BSRotAccumTransfInterpolator_IsEqual(void)
{
    NiTransformInterpolator_IsEqual();
    return;
}
}   // namespace f4m_141c49310

// @f4 0x141c49310
// BSRotAccumTransfInterpolator::CreateObject   bsrotaccumtransfinterpolator.cpp:54
namespace f4m_141c49320 {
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

enum MEM_CONTEXT : int
{
    kRotAccumTransfInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};


struct NiRefData_141c200d0
{
};

class NiTransformInterpolator : public NiObject
{
public:
    __declspec(nothrow) NiTransformInterpolator(NiRefData_141c200d0* data);

private:
    char interpolatorState[56];
};

static_assert(sizeof(NiTransformInterpolator) == 72, "layout");

struct NiQuaternion
{
    unsigned int x, y, z, w;

    NiQuaternion() {}
    NiQuaternion(const NiQuaternion& other)
        : x(other.x), y(other.y), z(other.z), w(other.w) {}
};

extern const NiQuaternion NiQuaternion_IDENTITY;

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    static NiObject* CreateObject();

private:
    BSRotAccumTransfInterpolator()
        : NiTransformInterpolator(nullptr), PrevKeyRot(NiQuaternion_IDENTITY)
    {
    }

    NiQuaternion PrevKeyRot;
};

static_assert(sizeof(BSRotAccumTransfInterpolator) == 88, "layout");

// src: PC_PDB_2019 0x141c49320
NiObject* BSRotAccumTransfInterpolator::CreateObject()
{
    AutoMemContext context(kRotAccumTransfInterpolator);
    return new BSRotAccumTransfInterpolator;
}
}   // namespace f4m_141c49320

// @f4 0x141c49500
// BSRotAccumTransfInterpolator::CopyMembers   bsrotaccumtransfinterpolator.cpp:124
namespace f4m_141c49510 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

void NiTransformInterpolator_CopyMembers();

void BSRotAccumTransfInterpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiTransformInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	unsigned int v0 = apThis->u54;
	apArg1->u54 = v0;
}
}   // namespace f4m_141c49510

// @f4 0x141c49540
// BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator   bsrotaccumtransfinterpolator.cpp:32
namespace f4m_141c49550 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
};

extern unsigned int NiQuaternion_IDENTITY;
extern unsigned int DAT_143848c04;
extern unsigned int DAT_143848c08;
extern unsigned int DAT_143848c0c;
extern void* DAT_142e24868[];
void NiTransformInterpolator_ctor(Object*, unsigned int);

Object* BSRotAccumTransfInterpolator_ctor(Object* apThis)
{
	NiTransformInterpolator_ctor(apThis, 0);
	apThis->pVtable = DAT_142e24868;
	apThis->u48 = NiQuaternion_IDENTITY;
	apThis->u4c = DAT_143848c04;
	apThis->u50 = DAT_143848c08;
	apThis->u54 = DAT_143848c0c;
	return apThis;
}
}   // namespace f4m_141c49550

// @f4 0x141c49590
// BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator   bsrotaccumtransfinterpolator.cpp:36
namespace f4m_141c495a0 {
// src: PC_PDB_2019 0x141c495a0 BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator(NiTransformInterpolator*)

struct NiQuaternion_141c495a0
{
    float w;
    float x;
    float y;
    float z;
};

struct NiRotKey_141c495a0
{
    float m_fTime;
    NiQuaternion_141c495a0 m_quat;
};

class NiTransformData
{
public:
    void* vtbl;
    uint32_t m_uiRefCount;
    uint32_t pad0c;
    uint16_t m_usNumRotKeys;
    uint16_t m_usNumPosKeys;
    uint16_t m_usNumScaleKeys;
    uint32_t m_eRotType;
    uint32_t m_ePosType;
    uint32_t m_eScaleType;
    uint8_t m_ucRotSize;
    uint8_t m_ucPosSize;
    uint8_t m_ucScaleSize;
    NiRotKey_141c495a0* m_pkRotKeys;

    NiRotKey_141c495a0* GetRotAnim(unsigned int& uiNumKeys, uint32_t& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumRotKeys;
        eType = m_eRotType;
        ucSize = m_ucRotSize;
        return m_pkRotKeys;
    }
};

class NiTransformInterpolator
{
public:
    NiTransformInterpolator(NiTransformData* pkData);

    void* vtbl;
    uint8_t pad08[0x30];
    NiTransformData* m_spData;
    uint8_t pad40[0x8];
    NiQuaternion_141c495a0 m_kRotValue;

    NiRotKey_141c495a0* GetRotData(unsigned int& uiNumKeys, uint32_t& eType, unsigned char& ucSize) const
    {
        if (m_spData)
            return m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = 0;
        ucSize = 0;
        return 0;
    }
};

extern void* DAT_142e24868[];

class BSRotAccumTransfInterpolator_ctor_2 : public NiTransformInterpolator
{
public:
    BSRotAccumTransfInterpolator_ctor_2(NiTransformInterpolator* pkInterp);
};

BSRotAccumTransfInterpolator_ctor_2::BSRotAccumTransfInterpolator_ctor_2(NiTransformInterpolator* pkInterp)
    : NiTransformInterpolator(pkInterp->m_spData)
{
    vtbl = DAT_142e24868;
    unsigned int uiNumKeys;
    uint32_t eType;
    unsigned char ucSize;
    NiRotKey_141c495a0* pkKeys = GetRotData(uiNumKeys, eType, ucSize);
    if (uiNumKeys)
        m_kRotValue = pkKeys->m_quat;
}
}   // namespace f4m_141c495a0

// @f4 0x141c495f0
// BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator   bsrotaccumtransfinterpolator.cpp:51
namespace f4m_141c49600 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x30];
	NiRefObject* p38;
};
extern void* DAT_142e24868[];
void NiKeyBasedInterpolator_dtor(Object* apThis);

void BSRotAccumTransfInterpolator_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e24868;
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace f4m_141c49600

// @f4 0x141c499a0
// CreateNS_BSRotAccumTransfInterpolator::Create   bsrotaccumtransfinterpolator.cpp:54
namespace f4m_141c499b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSRotAccumTransfInterpolator_CreateObject();

void CreateNS_BSRotAccumTransfInterpolator_Create(void)
{
    BSRotAccumTransfInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c499b0

// @f4 0x141c499b0
// BSRotAccumTransfInterpolator::`scalar deleting destructor'
namespace f4m_141c499c0 {
// BSRotAccumTransfInterpolator_scalar_deleting_destructor: BSRotAccumTransfInterpolator, virtual function slot 0 (deleting destructor):
// drops the held reference, runs the base interpolator teardown and returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct InterpRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

class BSRotAccumTransfInterpolator
{
public:
    virtual ~BSRotAccumTransfInterpolator() {}

    BSRotAccumTransfInterpolator* BSRotAccumTransfInterpolator_scalar_deleting_destructor(unsigned int a_flags);
    void NiKeyBasedInterpolator_dtor();

    unsigned char pad08[0x30];
    InterpRefObject* accum;
};

BSRotAccumTransfInterpolator* BSRotAccumTransfInterpolator::BSRotAccumTransfInterpolator_scalar_deleting_destructor(unsigned int a_flags)
{
    this->BSRotAccumTransfInterpolator::~BSRotAccumTransfInterpolator();
    InterpRefObject* ref = accum;
    if (ref && _InterlockedDecrement(&ref->refCount) == 0) {
        ref->DeleteThis();
    }
    NiKeyBasedInterpolator_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c499c0

// @f4 0x141c49a30
// BSRotAccumTransfInterpolator::GetRTTI   bsrotaccumtransfinterpolator.h:33
namespace f4m_141c49a40 {
struct NiRTTI;
extern const NiRTTI BSRotAccumTransfInterpolator_ms_RTTI;

class BSRotAccumTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSRotAccumTransfInterpolator::GetRTTI() const
{
    return &BSRotAccumTransfInterpolator_ms_RTTI;
}
}   // namespace f4m_141c49a40

// @f4 0x141c49a40
// BSRotAccumTransfInterpolator::Update   bsrotaccumtransfinterpolator.h:47
namespace f4m_141c49a50 {
void NiInterpolator_Update();

void BSRotAccumTransfInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c49a50

// @f4 0x141c49a50
// BSRotAccumTransfInterpolator::Update   bsrotaccumtransfinterpolator.h:49
namespace f4m_141c49a60 {
void NiInterpolator_Update_2();

void BSRotAccumTransfInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c49a60

// @f4 0x141c49a60
// BSRotAccumTransfInterpolator::Update   bsrotaccumtransfinterpolator.h:48
namespace f4m_141c49a70 {
void NiInterpolator_Update_3();

void BSRotAccumTransfInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c49a70

// @f4 0x141c49a70
// BSRotAccumTransfInterpolator::Update   bsrotaccumtransfinterpolator.h:50
namespace f4m_141c49a80 {
void NiInterpolator_Update_4();

void BSRotAccumTransfInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c49a80

// @f4 0x141c49a80
// BSRotAccumTransfInterpolator::Update   bsrotaccumtransfinterpolator.h:46
namespace f4m_141c49a90 {
void NiInterpolator_Update_5();

void BSRotAccumTransfInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c49a90

// @f4 0x142af1dc0
// `dynamic initializer for 'BSRotAccumTransfInterpolator::ms_RTTI''   bsrotaccumtransfinterpolator.cpp:25
namespace f4m_142af1dd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSRotAccumTransfInterpolator_ms_RTTI;
extern TypeInfo NiTransformInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSRotAccumTransfInterpolator type by name.  src: STRING "BSRotAccumTransfInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSRotAccumTransfInterpolator_ms_RTTI, "BSRotAccumTransfInterpolator", &NiTransformInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1dd0

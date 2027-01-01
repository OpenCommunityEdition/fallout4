#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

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

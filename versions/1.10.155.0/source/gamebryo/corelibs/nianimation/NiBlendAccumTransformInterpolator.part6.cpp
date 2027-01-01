#include "f4_common.h"
#include <atomic>
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c277f0
// NiBlendAccumTransformInterpolator::CreateClone   niblendaccumtransforminterpolator.cpp:625
namespace f4m_141c27800 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c27800
{
    explicit ScopedMemoryContext_141c27800(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141c27800() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiObject;

// src: RTTI
class NiBlendAccumTransformInterpolator
{
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiBlendAccumTransformInterpolator* pkDest, NiCloningProcess& kCloning) throw();

protected:
    NiBlendAccumTransformInterpolator() throw();

    char data[0x78 - 8];
};

// src: PC_PDB_2019 0x141c27800
NiObject* NiBlendAccumTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141c27800 context(0x74);
    NiBlendAccumTransformInterpolator* pkClone = new NiBlendAccumTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return (NiObject*)pkClone;
}
}   // namespace f4m_141c27800

// @f4 0x141c278b0
// NiBlendAccumTransformInterpolator::CopyMembers   niblendaccumtransforminterpolator.cpp:629
namespace f4m_141c278c0 {
// NiBlendAccumTransformInterpolator_CopyMembers: NiBlendAccumTransformInterpolator::CopyMembers  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void NiBlendInterpolator_CopyMembers(void* thisObj, void* destObj, void* cloning);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initState);
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int alignment, bool clear);
void NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(void* item);
void NiBlendAccumTransformInterpolator_AccumArrayItem_op_assign(void* destItem, const void* srcItem);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2u)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0u, false);
}

struct NiPoint3
{
    float x, y, z;
};

struct NiQuaternion
{
    float w, x, y, z;
};

struct NiQuatTransform
{
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

struct AccumArrayItem
{
    unsigned char unused[0x80];
};

struct NiBlendAccumTransformInterpolator
{
    unsigned char pad0[0x19];
    unsigned char m_ucArraySize;
    unsigned char pad1[0x2e];
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;

    void NiBlendAccumTransformInterpolator_CopyMembers(NiBlendAccumTransformInterpolator* destObj, void* cloning);
};

void NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator_CopyMembers(
    NiBlendAccumTransformInterpolator* destObj, void* cloning)
{
    NiBlendInterpolator_CopyMembers(this, destObj, cloning);

    int arraySize = m_ucArraySize;
    AccumArrayItem* newArray = new AccumArrayItem[arraySize];

    if (newArray)
    {
        AccumArrayItem* item = newArray;
        for (int i = arraySize - 1; i >= 0; --i)
            NiBlendAccumTransformInterpolator_AccumArrayItem_ctor(item++);
    }
    else
    {
        newArray = nullptr;
    }
    destObj->m_pkAccumArray = newArray;

    for (unsigned char i = 0; i < m_ucArraySize; ++i)
        NiBlendAccumTransformInterpolator_AccumArrayItem_op_assign(&destObj->m_pkAccumArray[i], &m_pkAccumArray[i]);

    NiQuatTransform& src = m_kAccumulatedTransformValue;
    NiQuatTransform& dst = destObj->m_kAccumulatedTransformValue;
    dst.m_kTranslate.x = src.m_kTranslate.x;
    dst.m_kTranslate.y = src.m_kTranslate.y;
    dst.m_kTranslate.z = src.m_kTranslate.z;
    dst.m_kRotate.w = src.m_kRotate.w;
    dst.m_kRotate.x = src.m_kRotate.x;
    dst.m_kRotate.y = src.m_kRotate.y;
    dst.m_kRotate.z = src.m_kRotate.z;
    dst.m_fScale = src.m_fScale;
}
}   // namespace f4m_141c278c0

// @f4 0x141c279c0
// NiBlendAccumTransformInterpolator::LoadBinary   niblendaccumtransforminterpolator.cpp:649
namespace f4m_141c279d0 {
// src: PC_PDB_2019 0x141c279d0

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class NiStream { public: void* vptr; char pad[0x6f0]; };
typedef struct { char pad[0x30]; void LoadBinary(NiStream&); } NiMatrix3;
typedef struct { char pad[0x20]; void LoadBinary(NiStream&); } NiQuatTransform;

struct NiBlendInterpolator
{
    virtual ~NiBlendInterpolator() throw() {}
    virtual void LoadBinary(NiStream&);
    char pad[0x11];
    unsigned char m_ucArrayCount; // +0x19
    char pad2[0x48 - 0x1a];
};

struct MemoryManager
{
    friend struct MemoryManagerInit;
    friend struct NiBlendAccumTransformInterpolator;
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(size_t, unsigned int, bool);
};
struct MemoryManagerInit {
    static void update(char* p, unsigned int* f) { MemoryManager::UpdateInitState(p, f); }
};

struct NiBlendAccumTransformInterpolator : NiBlendInterpolator
{
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kFirst;   // +0x04
        NiQuatTransform m_kSecond;  // +0x24
        char pad[0x50 - 0x44];
        NiMatrix3 m_kRotate;        // +0x50
        // total 0x80
        AccumArrayItem() throw();

        static void* operator new[](size_t n)
        {
            if (DAT_1438cce00 != 2)
                MemoryManagerInit::update(DAT_1438cc980, &DAT_1438cce00);
            return ((MemoryManager*)DAT_1438cc980)->Allocate(n, 0, false);
        }
    };

    NiQuatTransform m_kAccumulatedTransformValue; // +0x48
    AccumArrayItem* m_pkAccumArray;               // +0x68
    char pad6c[4];
    bool m_bReset;                                // +0x70

    virtual void LoadBinary(NiStream&);
};

// ?LoadBinary@NiBlendAccumTransformInterpolator@@UEAAXAEAVNiStream@@@Z
void NiBlendAccumTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    unsigned int count = m_ucArrayCount;
    AccumArrayItem* array = new AccumArrayItem[count];
    m_pkAccumArray = array;

    for (unsigned char j = 0; j < m_ucArrayCount; ++j)
    {
        AccumArrayItem& item = m_pkAccumArray[j];
        item.m_kFirst.LoadBinary(kStream);
        item.m_kSecond.LoadBinary(kStream);
        item.m_kRotate.LoadBinary(kStream);
    }

    m_kAccumulatedTransformValue.LoadBinary(kStream);
}
}   // namespace f4m_141c279d0

// @f4 0x141c29710
// NiBlendAccumTransformInterpolator::AccumArrayItem::operator=
namespace f4m_141c29720 {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint32_t unknown040;
    uint8_t unknown044[0xc];
    uint32_t unknown050;
    float unknown054;
    float unknown058;
    float unknown05c;
    uint32_t unknown060;
    float unknown064;
    float unknown068;
    float unknown06c;
    uint32_t unknown070;
    float unknown074;
    float unknown078;
    float unknown07c;
};

struct Entry
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint32_t unknown040;
    uint8_t unknown044[0xc];
    uint32_t unknown050;
    float unknown054;
    float unknown058;
    float unknown05c;
    uint32_t unknown060;
    float unknown064;
    float unknown068;
    float unknown06c;
    uint32_t unknown070;
    float unknown074;
    float unknown078;
    float unknown07c;
};

Object* NiBlendAccumTransformInterpolator_AccumArrayItem_op_assign(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    object->unknown004 = entry->unknown004;
    object->unknown008 = entry->unknown008;
    object->unknown00c = entry->unknown00c;
    object->unknown010 = entry->unknown010;
    object->unknown014 = entry->unknown014;
    object->unknown018 = entry->unknown018;
    object->unknown01c = entry->unknown01c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = entry->unknown024;
    object->unknown028 = entry->unknown028;
    object->unknown02c = entry->unknown02c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = entry->unknown034;
    object->unknown038 = entry->unknown038;
    object->unknown03c = entry->unknown03c;
    object->unknown040 = entry->unknown040;
    amount = entry->unknown05c;
    scale = entry->unknown058;
    factor = entry->unknown054;
    object->unknown050 = entry->unknown050;
    object->unknown054 = factor;
    object->unknown058 = scale;
    object->unknown05c = amount;
    amount = entry->unknown064;
    scale = entry->unknown068;
    factor = entry->unknown06c;
    object->unknown060 = entry->unknown060;
    object->unknown064 = amount;
    object->unknown068 = scale;
    object->unknown06c = factor;
    amount = entry->unknown074;
    scale = entry->unknown078;
    factor = entry->unknown07c;
    object->unknown070 = entry->unknown070;
    object->unknown074 = amount;
    object->unknown078 = scale;
    object->unknown07c = factor;
    return object;
}
}   // namespace f4m_141c29720

// @f4 0x142af0f50
// `dynamic initializer for 'NiBlendAccumTransformInterpolator::ms_RTTI''   niblendaccumtransforminterpolator.cpp:20
namespace f4m_142af0f60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendAccumTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendAccumTransformInterpolator type by name.  src: STRING "NiBlendAccumTransformInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendAccumTransformInterpolator_ms_RTTI, "NiBlendAccumTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0f60

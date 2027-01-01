#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <DirectXMath.h>

// @f4 0x141c436f0
// NiQuaternionInterpolator::CreateObject   niquaternioninterpolator.cpp:250
namespace f4m_141c43700 {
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
    kQuaternionInterpolator = 0x74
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

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

struct NiQuaternion
{
    float w, x, y, z;
};

extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;

class NiRotData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiQuaternionInterpolator()
        : m_kQuaternionValue(NiInterpolator_INVALID_QUATERNION), m_spQuaternionData(nullptr), m_uiLastIdx(0)
    {
    }

    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiQuaternionInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c43700
NiObject* NiQuaternionInterpolator::CreateObject()
{
    AutoMemContext context(kQuaternionInterpolator);
    return new NiQuaternionInterpolator;
}
}   // namespace f4m_141c43700

// @f4 0x141c43aa0
// NiQuaternionInterpolator::GetKeyType   niquaternioninterpolator.cpp:58
namespace f4m_141c43ab0 {
uint64_t NiQuaternionInterpolator_GetKeyType(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    return static_cast<uint64_t>(value2);
}
}   // namespace f4m_141c43ab0

// @f4 0x141c43ad0
// NiQuaternionInterpolator::GetKeyArray   niquaternioninterpolator.cpp:79
namespace f4m_141c43ae0 {
uint64_t NiQuaternionInterpolator_GetKeyArray(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    return value2;
}
}   // namespace f4m_141c43ae0

// @f4 0x141c43af0
// NiQuaternionInterpolator::GetKeyStride   niquaternioninterpolator.cpp:94
namespace f4m_141c43b00 {
uint64_t NiQuaternionInterpolator_GetKeyStride(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
    return static_cast<uint64_t>(static_cast<uint32_t>(value2));
}
}   // namespace f4m_141c43b00

// @f4 0x142af1b50
// `dynamic initializer for 'NiQuaternionInterpolator::ms_RTTI''   niquaternioninterpolator.cpp:21
namespace f4m_142af1b60 {
extern unsigned char NiQuaternionInterpolator_ms_RTTI[];  // NiKeyBasedInterpolator::ms_RTTI
extern const char DAT_142e1df80[];     // "NiQuaternionInterpolator"
extern unsigned char NiKeyBasedInterpolator_ms_RTTI[];  // NiQuaternionInterpolator::ms_RTTI

void *NiRTTI_ctor(void *thisPtr, const char *name, void *parentRTTI);

void *init_ms_RTTI(void)
{
    return NiRTTI_ctor(NiQuaternionInterpolator_ms_RTTI, DAT_142e1df80, NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af1b60

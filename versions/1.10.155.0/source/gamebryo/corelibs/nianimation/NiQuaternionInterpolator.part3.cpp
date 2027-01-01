#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c43390
// NiQuaternionInterpolator::CreateClone   niquaternioninterpolator.cpp:234
namespace f4m_141c433a0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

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

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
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
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    bool DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count != 0;
    }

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

    static void operator delete(void* memory);
};

class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = m_ptr;
        T* fresh = other.m_ptr;
        if (old != fresh)
        {
            if (fresh)
                fresh->IncRefCount();
            m_ptr = fresh;
            if (old && !old->DecRefCount())
                old->DeleteThis();
        }
        return *this;
    }

private:
    T* m_ptr;
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_padding[24 - 16];
};

struct NiQuaternion
{
    float w, x, y, z;
};

extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;

class NiRotData : public NiObject
{
};

// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiQuaternionInterpolator()
        : m_kQuaternionValue(NiInterpolator_INVALID_QUATERNION), m_spQuaternionData(), m_uiLastIdx(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiQuaternionInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c433a0
NiObject* NiQuaternionInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiQuaternionInterpolator* clone = new NiQuaternionInterpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_kQuaternionValue = m_kQuaternionValue;
    clone->m_spQuaternionData = m_spQuaternionData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace f4m_141c433a0

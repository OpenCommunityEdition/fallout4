#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c1ebd0
// NiColorInterpolator::CreateClone   nicolorinterpolator.cpp:226
namespace f4m_141c1ebe0 {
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

struct NiColorA
{
    float r, g, b, a;
};

extern const NiColorA NiInterpolator_INVALID_COLORA;

class NiColorData : public NiObject
{
};

// The clone call passes three arguments to this entry point.
extern "C" void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(NiInterpolator_INVALID_COLORA), m_spColorData(), m_uiLastIdx(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ebe0
NiObject* NiColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiColorInterpolator* clone = new NiColorInterpolator;
    NiKeyBasedInterpolator_CopyMembers(this, clone, kCloning);
    clone->m_kColorValue = m_kColorValue;
    clone->m_spColorData = m_spColorData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace f4m_141c1ebe0

// @f4 0x141c1f520
// NiColorInterpolator::GetSequenceInterpolator   nicolorinterpolator.cpp:178
namespace f4m_141c1f530 {
// src: PC_PDB_2019 0x141c1f530 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member); the assignment takes the new object, stores it, then releases the old one, as the game
// does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (base, GetSequenceData and its parameters)
class NiColorData : public NiRefObject
{
public:
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiColorData>& aspColorData);
};

// src: PDB 1.10.155 (members, the virtual destructor, GetSequenceInterpolator and its parameters)
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class NiKeyBasedInterpolator : public NiInterpolator
{
};

// src: PDB 1.10.155 (base, members, SetColorData, GetSequenceInterpolator and its parameters, the local)
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void SetColorData(NiColorData* pkColorData) { m_spColorData = pkColorData; }

    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime);

private:
    uint8_t unknown018[0x10];
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

// A copy of this interpolator for the time range from aStartTime to aEndTime, with its own copy of the colour keys in
// that range.
NiInterpolator* NiColorInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime)
{
    NiColorInterpolator* sequenceInterpolator =
        static_cast<NiColorInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spColorData && sequenceInterpolator)
    {
        NiPointer<NiColorData> spnewColorData;
        m_spColorData->GetSequenceData(aStartTime, aEndTime, spnewColorData);
        sequenceInterpolator->SetColorData(spnewColorData);
        sequenceInterpolator->m_uiLastIdx = 0;
    }

    return sequenceInterpolator;
}
}   // namespace f4m_141c1f530

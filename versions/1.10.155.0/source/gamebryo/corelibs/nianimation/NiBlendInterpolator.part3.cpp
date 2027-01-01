#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c298b0
// NiBlendInterpolator::CopyMembers   niblendinterpolator.cpp:666
namespace f4m_141c298c0 {
// src: PC_PDB_2019 0x141c298c0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiCloningProcess;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global array new over the memory manager, and its parameter)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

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

// src: PDB 1.10.155 (base, slot 26 CreateClone and its parameter); the slots this function does not call are named by
// their vtable offsets
class NiObject : public NiRefObject
{
public:
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

// src: PDB 1.10.155 (base, CopyMembers and its parameters)
class NiInterpolator : public NiObject
{
public:
    void CopyMembers(NiInterpolator* pkDest, NiCloningProcess& kCloning);

protected:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, members, the nested InterpArrayItem with its constructor and ClearValues, GetBit,
// GetManagerControlled, CopyMembers and their parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        InterpArrayItem() { ClearValues(); }

        // no interpolator, no weight or priority, no update time yet
        void ClearValues()
        {
            m_spInterpolator = 0;
            m_fWeight = 0.0f;
            m_fNormalizedWeight = 0.0f;
            m_cPriority = 0;
            m_fEaseSpinner = 0.0f;
            m_fUpdateTime = -FLT_MAX;
        }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetBit(unsigned char ucMask) const { return m_uFlags.GetBit(ucMask); }

    // the manager-controlled flag, bit 0 (the PDB names no masks)
    bool GetManagerControlled() const { return GetBit(0x01); }

    void CopyMembers(NiBlendInterpolator* pkDest, NiCloningProcess& kCloning);

private:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    uint8_t unknown028[0x8];
    float m_fWeightThreshold;
    float m_fSingleTime;
};

// Copies this blend interpolator's members into pkDest: a new item array of the same size (none for size 0) and,
// unless a controller manager drives the blend, each item with its own copy of the interpolator and the blend state.
void NiBlendInterpolator::CopyMembers(NiBlendInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_ucArraySize = m_ucArraySize;
    pkDest->m_pkInterpArray = m_ucArraySize ? new InterpArrayItem[m_ucArraySize] : 0;
    pkDest->m_fWeightThreshold = m_fWeightThreshold;

    if (!GetManagerControlled())
    {
        for (unsigned char index = 0; index < m_ucArraySize; index++)
        {
            InterpArrayItem& source = m_pkInterpArray[index];
            InterpArrayItem& destination = pkDest->m_pkInterpArray[index];
            if (source.m_spInterpolator)
            {
                destination.m_spInterpolator = static_cast<NiInterpolator*>(source.m_spInterpolator->CreateClone(kCloning));
            }
            destination.m_fWeight = source.m_fWeight;
            destination.m_fNormalizedWeight = source.m_fNormalizedWeight;
            destination.m_cPriority = source.m_cPriority;
            destination.m_fEaseSpinner = source.m_fEaseSpinner;
            destination.m_fUpdateTime = source.m_fUpdateTime;
        }

        pkDest->m_ucInterpCount = m_ucInterpCount;
        pkDest->m_ucSingleIdx = m_ucSingleIdx;
        pkDest->m_fSingleTime = m_fSingleTime;

        pkDest->m_cHighPriority = m_cHighPriority;
        pkDest->m_cNextHighPriority = m_cNextHighPriority;
    }
}
}   // namespace f4m_141c298c0

// @f4 0x141c29a80
// NiBlendInterpolator::LoadBinary   niblendinterpolator.cpp:794
namespace f4m_141c29a90 {
struct BinaryInput {
    struct Methods {
        void* unknown[5];
        size_t (*read)(BinaryInput*, void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Read(T& value) {
        position += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[8];
    uint32_t version;
    uint8_t unknown0C[0x38c];
    BinaryInput* input;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

struct NiInterpolator {
    uint8_t objectState[0x18];
};
void NiInterpolator_LoadBinary(NiInterpolator* object, NiStream& stream);

struct InterpArrayItem {
    NiInterpolator* interpolator;
    float weight, normalizedWeight;
    uint8_t priority;
    float easeSpinner, updateTime;

    InterpArrayItem() : interpolator(0), weight(0), normalizedWeight(0),
        priority(0), easeSpinner(0), updateTime(-FLT_MAX) {}
    ~InterpArrayItem();
    static void* operator new[](size_t bytes) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(bytes, 0, false);
    }
};
void NiBlendInterpolator_InterpArrayItem_LoadBinary(InterpArrayItem*, NiStream&);
NiInterpolator* NiStream_ResolveLinkID(NiStream*);

struct NiBlendInterpolator : NiInterpolator {
    uint8_t flags, arraySize, interpCount, singleIndex;
    int8_t highPriority, nextHighPriority;
    InterpArrayItem* items;
    NiInterpolator* singleInterpolator;
    float weightThreshold, singleTime, highWeightsSum, nextHighWeightsSum, highEaseSpinner;

    void LoadBinary(NiStream& stream);
};

// src: NiBlendInterpolator RTTI, serializer slot and niftools' blend field names.
void NiBlendInterpolator::LoadBinary(NiStream& stream)
{
    NiInterpolator_LoadBinary(this, stream);
    stream.input->Read(flags);
    flags &= ~4;
    stream.input->Read(arraySize);
    items = new InterpArrayItem[arraySize];
    stream.input->Read(weightThreshold);
    if (!(flags & 1)) {
        stream.input->Read(interpCount);
        stream.input->Read(singleIndex);
        stream.input->Read(highPriority);
        stream.input->Read(nextHighPriority);
        stream.input->Read(singleTime);
        stream.input->Read(highWeightsSum);
        stream.input->Read(nextHighWeightsSum);
        stream.input->Read(highEaseSpinner);
        for (uint8_t i = 0; i < arraySize; ++i)
            NiBlendInterpolator_InterpArrayItem_LoadBinary(&items[i], stream);
        singleInterpolator = NiStream_ResolveLinkID(&stream);
    }
}
}   // namespace f4m_141c29a90

// @f4 0x141c2a950
// NiBlendInterpolator::NiBlendInterpolator   niblendinterpolator.cpp:50
namespace f4m_141c2a960 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiInterpolator {
public:
    virtual ~NiInterpolator();
protected:
    NiInterpolator();
public:
    unsigned char pad08[0x10];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer();
    T* m_pObject;
};

template <class T, class TOwner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            SetField(uMask);
        else
            ClearField(uMask);
    }
    void SetField(T uMask) { m_uFlags |= uMask; }
    void ClearField(T uMask) { m_uFlags &= ~uMask; }
    T m_uFlags;
};

class NiBlendInterpolator : public NiInterpolator {
public:
    enum { MANAGER_CONTROLLED_MASK = 0x01 };
    enum { INVALID_INDEX = 0xFF };

    class InterpArrayItem {
    public:
        InterpArrayItem() : m_spInterpolator(0), m_fWeight(0.0f), m_fNormalizedWeight(0.0f), m_cPriority(0),
            m_fEaseSpinner(0.0f), m_fUpdateTime(-3.402823466e+38f) {}
        static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete[](void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual ~NiBlendInterpolator();
    void SetManagerControlled(bool bManagerControlled) { m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK); }
protected:
    NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
public:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// src: PC_PDB_2019 0x141c2a960
NiBlendInterpolator::NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize)
    : m_ucArraySize(ucArraySize), m_ucInterpCount(0), m_ucSingleIdx(INVALID_INDEX), m_cHighPriority(-128),
      m_cNextHighPriority(-128), m_pkInterpArray(0), m_pkSingleInterpolator(0), m_fWeightThreshold(fWeightThreshold),
      m_fSingleTime(-3.402823466e+38f), m_fHighSumOfWeights(-3.402823466e+38f), m_fNextHighSumOfWeights(-3.402823466e+38f),
      m_fHighEaseSpinner(-3.402823466e+38f)
{
        m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK);
    if (m_ucArraySize > 0)
        m_pkInterpArray = new InterpArrayItem[m_ucArraySize];
}
}   // namespace f4m_141c2a960

// @f4 0x141c2aaf0
// NiBlendInterpolator::ReallocateArrays   niblendinterpolator.cpp:298
namespace f4m_141c2ab00 {
// src: Gamebryo 2.6 NiBlendInterpolator.cpp:287, NiBlendInterpolator.h:93,
//      NiBlendInterpolator.inl:15, and NiSmartPointer.h:58.
// src: PC_PDB_2019 0x141c2ab00 (Fallout 4 layout and signature).

class NiMemObject
{
public:
    static void* operator new[](size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete[](void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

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

    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        T* newObject = other.m_pObject;
        if (oldObject != newObject)
        {
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

class NiInterpolator : public NiObject
{
protected:
    float m_fLastTime;
};

template <class T, class Owner>
struct NiTFlags
{
    T m_uFlags;
};

// src: PC_PDB_2019 0x141c2ab00 (array growth setting read by ReallocateArrays).
extern unsigned char NiBlendInterpolator_ms_ucArrayGrowBy;

class NiBlendInterpolator : public NiInterpolator
{
protected:
    virtual bool ReallocateArrays();

    struct InterpArrayItem : NiMemObject
    {
        InterpArrayItem()
            : m_fWeight(0.0f), m_fNormalizedWeight(0.0f), m_cPriority(0),
              m_fEaseSpinner(0.0f), m_fUpdateTime(-FLT_MAX)
        {
        }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

bool NiBlendInterpolator::ReallocateArrays()
{
    if (NiBlendInterpolator_ms_ucArrayGrowBy == 0)
        return false;

    unsigned char ucNewArraySize = m_ucArraySize + NiBlendInterpolator_ms_ucArrayGrowBy;
    if (ucNewArraySize < 4)
        ucNewArraySize = 4;

    InterpArrayItem* pkNewInterpArray = new InterpArrayItem[ucNewArraySize];
    unsigned char uc;
    for (uc = 0; uc < m_ucArraySize; uc++)
        pkNewInterpArray[uc] = m_pkInterpArray[uc];

    // Q14: Keep the explicit null check, consistent with the separate test and delete lines in the PDB.
    if (m_pkInterpArray)
        delete[] m_pkInterpArray;
    m_ucArraySize = ucNewArraySize;
    m_pkInterpArray = pkNewInterpArray;
    return true;
}
}   // namespace f4m_141c2ab00

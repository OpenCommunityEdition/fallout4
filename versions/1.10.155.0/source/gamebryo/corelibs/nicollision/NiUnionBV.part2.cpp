#include "f4_common.h"


// @f4 0x141bf2360
// NiUnionBV::Create   niunionbv.cpp:89
namespace f4m_141bf2370 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

void* NiMalloc(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(NiMalloc(sizeof(T) * count)); }
};

// Array field names are reasoned guesses: pItems, usCapacity, usCount, usFilled (non-null slots), usGrowStep.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
        : usCapacity(static_cast<unsigned short>(maxSize)), usCount(0), usFilled(0), usGrowStep(static_cast<unsigned short>(growBy))
    {
        pItems = usCapacity ? Allocator::Allocate(usCapacity) : 0;
    }
    virtual ~NiTArray();

    unsigned int GetSize() const { return usCount; }
    T GetAt(unsigned int index) const { return pItems[index]; }
    void SetSize(unsigned int size);
    void SetAt(unsigned int index, const T& element)
    {
        if (index >= usCount)
        {
            usCount = static_cast<unsigned short>(index + 1);
            if (element)
                usFilled++;
        }
        else
        {
            if (element)
            {
                if (!pItems[index])
                    usFilled++;
            }
            else
            {
                if (pItems[index])
                    usFilled--;
            }
        }
        pItems[index] = element;
    }

protected:
    T* pItems;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short usFilled;
    unsigned short usGrowStep;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int maxSize = 0, unsigned int growBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy) {}
};

class NiTransform;

class NiBoundingVolume
{
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    virtual ~NiBoundingVolume();
    // Slots 0x08-0x28 are not used here: placeholders.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual NiBoundingVolume* Create() const = 0;
};

class NiUnionBV : public NiBoundingVolume
{
public:
    NiUnionBV() : m_kBoundingVolume(2, 1), m_uiWhichObjectIntersect(0) {}

    virtual NiBoundingVolume* Create() const;

    NiTPrimitiveArray<NiBoundingVolume*> m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

// src: PC_PDB_2019 0x141bf2370
NiBoundingVolume* NiUnionBV::Create() const
{
    NiUnionBV* pUnion = new NiUnionBV;
    pUnion->m_kBoundingVolume.SetSize(m_kBoundingVolume.GetSize());
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); i++)
        pUnion->m_kBoundingVolume.SetAt(i, m_kBoundingVolume.GetAt(i)->Create());
    return pUnion;
}
}   // namespace f4m_141bf2370

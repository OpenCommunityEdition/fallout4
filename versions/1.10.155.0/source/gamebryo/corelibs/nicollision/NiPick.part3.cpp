#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141bdb800
// NiPick::NiPick   nipick.cpp:26
namespace f4m_141bdb810 {
extern const unsigned char DAT_142e1bd08[];
extern const unsigned char DAT_142e1bd28[];

extern "C" void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned int byteCount);

class NiAVObject_bdb810
{
public:
    virtual void Release() = 0;
    virtual void DeleteThis() = 0;

    long m_uiRefCount;
};

class NiPointerRoot
{
    NiAVObject_bdb810* m_pObject;

public:
    NiPointerRoot() : m_pObject(nullptr) {}

    NiPointerRoot& operator=(decltype(nullptr))
    {
        NiAVObject_bdb810* previous = m_pObject;
        if (previous != nullptr)
        {
            m_pObject = nullptr;
            if (_InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->DeleteThis();
        }
        return *this;
    }
};

struct NiPickResults
{
    const void* m_vftable;
    void* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned int m_uiValidResults;

    NiPickResults(unsigned int initialSize, unsigned int growBy);
};

inline NiPickResults::NiPickResults(unsigned int initialSize, unsigned int growBy)
{
    unsigned int count = (unsigned short)initialSize;
    m_vftable = &DAT_142e1bd08;
    m_usMaxSize = (unsigned short)initialSize;
    m_usGrowBy = (unsigned short)growBy;
    m_usSize = 0;
    m_usESize = 0;
    if ((unsigned short)initialSize != 0)
    {
        count = (unsigned short)initialSize;
        m_pBase = NiBSScrapAdapter_AllocateFromBSScrap(count + count + count + count + count + count + count + count);
    }
    else
        m_pBase = nullptr;
    m_uiValidResults = 0;
    m_vftable = &DAT_142e1bd28;
}

class NiPick
{
    int m_ePickType;
    int m_eSortType;
    int m_eIntersectType;
    int m_eCoordinateType;
    bool m_bFrontOnly;
    bool m_bObserveAppCullFlag;
    unsigned char m_pad0[6];
    NiPointerRoot m_spRoot;
    NiPickResults m_pickResults;
    void* m_pLastAddedRecord;
    bool m_bReturnTexture;
    bool m_bReturnNormal;
    bool m_bReturnSmoothNormal;
    bool m_bReturnColor;
    unsigned char m_pad1[4];

public:
    NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy);
};

// src: PC_PDB_2019 0x141bdb810
NiPick::NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy)
    : m_pickResults(uiResultsInitialSize, uiResultsGrowBy)
{
    m_ePickType = 0;
    m_eSortType = 0;
    m_eIntersectType = 1;
    m_eCoordinateType = 1;
    m_bFrontOnly = true;
    m_bObserveAppCullFlag = false;

    m_spRoot = nullptr;

    m_bReturnTexture = false;
    m_bReturnNormal = false;
    m_bReturnSmoothNormal = true;
    m_bReturnColor = false;
    m_pLastAddedRecord = nullptr;
}
}   // namespace f4m_141bdb810

// @f4 0x141bdb8f0
// NiPick::PickObjects   nipick.cpp:59
namespace f4m_141bdb900 {
// src: PC_PDB_2019 0x141bdb900 (symbol map: NiPick::PickObjects, NiCollisionTraversals::FindIntersections,
//      NiPick::Results::SortResults and FindClosest; the NiPick ctor at 0x141bdb810 gives the layout: four enums,
//      the root NiPointer at +0x18 and the Results array at +0x20 with its valid-result count at +0x38;
//      Results::ClearArray(bool) is the header inline whose out-of-line copy is at 0x141bdbfd0)

class NiPoint3;
class NiAVObject;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiPick;

namespace NiCollisionTraversals
{
    bool FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiAVObject* pkRoot);
}

class NiPick
{
public:
    enum PickType
    {
        FIND_ALL,
        FIND_FIRST
    };

    enum SortType
    {
        SORT,
        NO_SORT
    };

    enum IntersectType
    {
        BOUND_INTERSECT,
        TRIANGLE_INTERSECT
    };

    enum CoordinateType
    {
        MODEL_COORDINATES,
        WORLD_COORDINATES
    };

    class Record
    {
    public:
        ~Record();
        static void operator delete(void* pvMem);
    };

    class Results
    {
    public:
        unsigned int GetSize() const { return m_uiValidResults; }
        void RemoveAll()
        {
            for (unsigned short i = 0; i < m_usSize; i++)
            {
                m_pBase[i] = 0;
            }
            m_usSize = 0;
            m_usESize = 0;
        }

        void ClearArray(bool bDeleteRecords)
        {
            m_uiValidResults = 0;
            if (bDeleteRecords)
            {
                for (int i = 0; i < m_usSize; i++)
                {
                    delete m_pBase[i];
                }
                RemoveAll();
            }
        }

        void SortResults();
        void FindClosest();

        void* m_vtable;                // 00
        Record** m_pBase;              // 08
        unsigned short m_usMaxSize;    // 10
        unsigned short m_usSize;       // 12
        unsigned short m_usESize;      // 14
        unsigned short m_usGrowBy;     // 16
        unsigned int m_uiValidResults; // 18
    };

    bool PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend);

    PickType m_ePickType;               // 00
    SortType m_eSortType;               // 04
    IntersectType m_eIntersectType;     // 08
    CoordinateType m_eCoordinateType;   // 0C
    bool m_bFrontOnly;                  // 10
    bool m_bObserveAppCullFlag;         // 11
    NiPointer<NiAVObject> m_spRoot;     // 18
    Results m_kPickResults;             // 20
};

bool NiPick::PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend)
{
    if (!bAppend)
    {
        m_kPickResults.ClearArray(false);
    }

    bool bFound = NiCollisionTraversals::FindIntersections(kOrigin, kDir, *this, m_spRoot);
    if (bFound && m_kPickResults.GetSize() > 0)
    {
        if (m_eSortType != NO_SORT && m_eIntersectType != BOUND_INTERSECT && m_kPickResults.GetSize() > 1)
        {
            if (m_ePickType == FIND_ALL)
            {
                m_kPickResults.SortResults();
            }
            else
            {
                m_kPickResults.FindClosest();
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141bdb900

// @f4 0x141bdb980
// NiPick::Results::SortResults   nipick.cpp:99
namespace f4m_141bdb990 {
// src: PC_PDB_2019 0x141bdb990
template <class T> class NiTArray
{
public:
    virtual ~NiTArray();
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != T(0))
                m_usESize++;
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[uiIndex] == T(0))
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != T(0))
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    T* m_pBase;              // +0x08
    unsigned short m_usMaxSize; // +0x10
    unsigned short m_usSize;    // +0x12
    unsigned short m_usESize;   // +0x14
    unsigned short m_usGrowBy;  // +0x16
};

template <class T> class NiTScrapArray : public NiTArray<T> {};

class NiPick
{
public:
    class Record
    {
    public:
        char pad00[0x20];
        float m_fDistance; // +0x20
    };

    class Results : public NiTScrapArray<Record*>
    {
    public:
        void SortResults();
        unsigned int m_uiValidResults; // +0x18
    };
};

void NiPick::Results::SortResults()
{
    for (unsigned int i = 0; i < m_uiValidResults; i++)
    {
        Record* pkI = GetAt(i);
        for (unsigned int j = i + 1; j < m_uiValidResults; j++)
        {
            Record* pkJ = GetAt(j);
            if (pkI->m_fDistance > pkJ->m_fDistance)
            {
                SetAt(j, pkI);
                SetAt(i, pkJ);
                pkI = pkJ;
            }
        }
    }
}
}   // namespace f4m_141bdb990

// @f4 0x141bdbc40
// NiPick::Results::Results   nipick.inl:301
namespace f4m_141bdbc50 {
void* NiBSScrapAdapter_AllocateFromBSScrap(uint32_t size);

template<class T> class NiTScrapHeapInterface {
public:
    static __forceinline T* Allocate(uint32_t count) {
        return static_cast<T*>(NiBSScrapAdapter_AllocateFromBSScrap(count * sizeof(T)));
    }
};

template<class T, class Alloc> class NiTArray {
public:
    __forceinline NiTArray(uint32_t maxSize, uint32_t growBy) : m_usMaxSize(static_cast<uint16_t>(maxSize)), m_usSize(0), m_usESize(0), m_usGrowBy(static_cast<uint16_t>(growBy)) {
        if (m_usMaxSize > 0) {
            m_pBase = Alloc::Allocate(m_usMaxSize);
        } else {
            m_pBase = 0;
        }
    }
    virtual ~NiTArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiPick {
public:
    class Record;

    class Results : public NiTArray<Record*, NiTScrapHeapInterface<Record*> > {
    public:
        __forceinline Results(uint32_t maxSize, uint32_t growBy) : NiTArray<Record*, NiTScrapHeapInterface<Record*> >(maxSize, growBy), m_uiValidResults(0) {}
        virtual ~Results();

        Results* NiPick_Results_ctor(uint32_t maxSize, uint32_t growBy);

        uint32_t m_uiValidResults;
    };
};

// Constructs a pick result array in place.
NiPick::Results* NiPick::Results::NiPick_Results_ctor(uint32_t maxSize, uint32_t growBy) {
    this->Results::Results(maxSize, growBy);
    return this;
}
}   // namespace f4m_141bdbc50

// @f4 0x141bdbfc0
// NiPick::Results::ClearArray   nipick.inl:360
namespace f4m_141bdbfd0 {
void NiBSScrapAdapter_DeallocateFromScrap(void*);

struct RefObj
{
    virtual void vf0();
    virtual void vf1();
    volatile long refCount;
};

struct Record
{
    RefObj* first;
};

struct NiPick
{
    struct Results
    {
        void NiPick_Results_ClearArray(bool release);
    };
};

void NiPick::Results::NiPick_Results_ClearArray(bool release)
{
    *(uint32_t*)((uint8_t*)this + 0x18) = 0;
    if (!release)
        return;

    for (int i = 0; i < (int)*(uint16_t*)((uint8_t*)this + 0x12); ++i)
    {
        Record* record = (*(Record***)((uint8_t*)this + 8))[i];

        RefObj* first = record->first;
        if (first)
        {
            record->first = 0;
            long count0 = _InterlockedDecrement(&first->refCount);
            if (count0 == 0)
                first->vf1();
        }

        RefObj* second = *(RefObj**)((uint8_t*)record + 0x30);
        if (second)
        {
            *(RefObj**)((uint8_t*)record + 0x30) = 0;
            if (_InterlockedDecrement(&second->refCount) == 0)
                second->vf1();
        }

        record = (*(Record***)((uint8_t*)this + 8))[i];

        second = *(RefObj**)((uint8_t*)record + 0x30);
        if (second)
        {
            if (_InterlockedDecrement(&second->refCount) == 0)
                second->vf1();
        }

        first = record->first;
        if (first)
        {
            if (_InterlockedDecrement(&first->refCount) == 0)
                first->vf1();
        }

        NiBSScrapAdapter_DeallocateFromScrap((*(Record***)((uint8_t*)this + 8))[i]);
    }

    for (uint16_t j = 0; j < *(uint16_t*)((uint8_t*)this + 0x12); ++j)
        (*(Record***)((uint8_t*)this + 8))[j] = 0;

    *(uint32_t*)((uint8_t*)this + 0x12) = 0;
}
}   // namespace f4m_141bdbfd0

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

// @f4 0x141bdb8b0
// NiPick::~NiPick   nipick.cpp:48
namespace f4m_141bdb8c0 {
extern "C" void NiPick_Results_dtor(void* self);

struct RefCounted_141bdb8c0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_141bdb8c0 {
    uint8_t unk00[0x18];
    RefCounted_141bdb8c0* refObj;
};

extern "C" void NiPick_dtor(Cls_141bdb8c0* self)
{
    NiPick_Results_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_141bdb8c0* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            typedef void (*ReleaseFn)(RefCounted_141bdb8c0*);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(p->vtable[1]);
            fn(p);
        }
    }
}
}   // namespace f4m_141bdb8c0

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

// @f4 0x141bdbb80
// NiTArray<NiPick::Record *,NiTScrapHeapInterface<NiPick::Record *> >::NiTArray<NiPick::Record *,NiTScrapHeapInterface<NiPick::Record *> >   nitarray.inl:19
namespace f4m_141bdbb90 {
struct NiPickRecordArray {
    const void* const* vtable;
    void** data;
    uint16_t capacity;
    uint16_t firstFreeEntry;
    uint16_t effectiveSize;
    uint16_t growBy;
};

extern const void* const DAT_142e1bd08[];

extern "C" void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned int bytes);

// src: PC_PDB_2019 0x141bdbb90
NiPickRecordArray* NiTArray_ctor(NiPickRecordArray* array, unsigned int uiMaxSize, unsigned int uiGrowBy)
{
    array->capacity = static_cast<uint16_t>(uiMaxSize);
    array->vtable = DAT_142e1bd08;
    uint32_t zero = 0;
    array->growBy = static_cast<uint16_t>(uiGrowBy);
    array->firstFreeEntry = static_cast<uint16_t>(zero);
    array->effectiveSize = static_cast<uint16_t>(zero);
    if (static_cast<uint16_t>(uiMaxSize)) {
        unsigned int count = static_cast<uint16_t>(uiMaxSize);
        unsigned int bytes = count + count + count + count + count + count + count + count;
        array->data = static_cast<void**>(NiBSScrapAdapter_AllocateFromBSScrap(bytes));
    } else {
        array->data = reinterpret_cast<void**>(zero);
    }
    return array;
}
}   // namespace f4m_141bdbb90

// @f4 0x141bdbbd0
// NiTScrapArray<NiPick::Record *>::NiTScrapArray<NiPick::Record *>   nitarray.inl:478
namespace f4m_141bdbbe0 {
// src: RTTI NiTScrapArray<NiPick::Record*>; FNV capacity/growth constructor reference.
class NiPick{public:class Record;};void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned);
template<class T>class NiTScrapHeapInterface{public:static T* Allocate(unsigned count){return (T*)NiBSScrapAdapter_AllocateFromBSScrap(count*sizeof(T));}};
template<class T,class Allocator>class NiTArray{public:virtual ~NiTArray();T* data;unsigned short capacity,size,occupied,growth;NiTArray(unsigned cap,unsigned grow){capacity=(unsigned short)cap;growth=(unsigned short)grow;size=0;occupied=0;if(capacity)data=Allocator::Allocate(capacity);else data=0;}};
template<class T>class NiTScrapArray:public NiTArray<T,NiTScrapHeapInterface<T>>{public:NiTScrapArray(unsigned cap,unsigned grow);virtual ~NiTScrapArray();};
template<class T>NiTScrapArray<T>::NiTScrapArray(unsigned cap,unsigned grow):NiTArray<T,NiTScrapHeapInterface<T>>(cap,grow){}
template NiTScrapArray<NiPick::Record*>::NiTScrapArray(unsigned,unsigned);
}   // namespace f4m_141bdbbe0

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

// @f4 0x141bdbce0
// NiPick::Record::~Record
namespace f4m_141bdbcf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers, at +0 and +0x30; NiPick_Record_dtor releases both, the one at +0x30 first.
struct PointerPair_141bdbcf0
{
	NiPointer<NiRefObject> m_first;   // 00
	void* m_unk08;                    // 08
	void* m_unk10;                    // 10
	void* m_unk18;                    // 18
	void* m_unk20;                    // 20
	void* m_unk28;                    // 28
	NiPointer<NiRefObject> m_second;  // 30

	void NiPick_Record_dtor();
};

void PointerPair_141bdbcf0::NiPick_Record_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141bdbcf0

// @f4 0x141bdbd30
// NiPick::Results::~Results   nipick.inl:305
namespace f4m_141bdbd40 {
namespace NiBSScrapAdapter { void DeallocateFromScrap(void *); }
void NiPick_Results_dtor(uint8_t *self);

extern uint8_t DAT_142e1bd08;
extern uint8_t DAT_142e1bd28;

inline uint32_t decref_11(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void NiPick_Results_dtor(uint8_t *self)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint32_t v4;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142e1bd28);
    for (v4 = 0; v4 < *(uint16_t *)(self + 0x12); v4 = v4 + 1) {
        v2 = *(int64_t **)((uint64_t)v4 * 8 + *(int64_t *)(self + 8));
        v3 = (int64_t *)v2[6];
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_11(v1, v3);
        }
        v2 = (int64_t *)*v2;
        if (v2 != (int64_t *)0x0) {
            v3 = v2 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(void (**)(int64_t *))(*v2 + 8))(v2);
            }
        }
        NiBSScrapAdapter::DeallocateFromScrap((void *)(*(uint8_t **)((uint64_t)v4 * 8 + *(int64_t *)(self + 8))));
    }
    *(uint8_t ***)self = (uint8_t **)(&DAT_142e1bd08);
    NiBSScrapAdapter::DeallocateFromScrap((void *)(*(uint8_t **)(self + 8)));
    return;
}
}   // namespace f4m_141bdbd40

// @f4 0x141bdbde0
// NiTArray<NiPick::Record *,NiTScrapHeapInterface<NiPick::Record *> >::`scalar deleting destructor'
namespace f4m_141bdbdf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e1bd08[];
void NiBSScrapAdapter_DeallocateFromScrap(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e1bd08;
    NiBSScrapAdapter_DeallocateFromScrap(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bdbdf0

// @f4 0x141bdbe50
// NiTScrapArray<NiPick::Record *>::`scalar deleting destructor'
namespace f4m_141bdbe60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e1bd08[];
void NiBSScrapAdapter_DeallocateFromScrap(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiTScrapArray_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e1bd08;
    NiBSScrapAdapter_DeallocateFromScrap(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bdbe60

// @f4 0x141bdbec0
// NiPick::Record::`scalar deleting destructor'
namespace f4m_141bdbed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiPick_Record_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        long count0 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_141bdbed0

// @f4 0x141bdbf50
// NiPick::Results::`scalar deleting destructor'
namespace f4m_141bdbf60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace NiPick {
    class Results;
}

void NiPick_Results_dtor(NiPick::Results* object);  // NiPick::Results's destructor

// src: RTTI (slot 0 of NiPick::Results's vtable, .?AVResults@NiPick@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPick::Results* object, unsigned int flags)
{
    NiPick_Results_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bdbf60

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

// @f4 0x141bdc120
// NiPick::Record::Initialize   nipick.inl:192
namespace f4m_141bdc130 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141bdc130_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141bdc130_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[40];
    uint64_t field30;
};

void NiPick_Record_Initialize(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint64_t value131 = typed1->field0;
    if (!(value131 == arg2)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
        typed1->field0 = arg2;
        if (!(value131 == 0)) {
            const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value131);
                reinterpret_cast<DispatchInterface141bdc130_2f*>(value131)->Invoke();
            }
        }
    }
    const uint64_t value501 = typed1->field30;
    if (!(value501 == 0)) {
        typed1->field30 = 0;
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value501);
            reinterpret_cast<DispatchInterface141bdc130_4c*>(value501)->Invoke();
        }
    }
}
}   // namespace f4m_141bdc130

// @f4 0x141bdc1b0
// NiTArray<NiPick::Record *,NiTScrapHeapInterface<NiPick::Record *> >::SetAt   nitarray.inl:151
namespace f4m_141bdc1c0 {
// src: FNV sparse NiTArray SetAt reference; concrete template identity unknown.
struct Array{void* vptr;void** data;unsigned short capacity,size,occupied,growth;void NiTArray_SetAt(unsigned,void* const&);};
void Array::NiTArray_SetAt(unsigned index,void* const& element){if(index>=size){size=(unsigned short)(index+1);if(element)++occupied;}else if(element){if(!data[index])++occupied;}else if(data[index])--occupied;data[index]=element;}
}   // namespace f4m_141bdc1c0

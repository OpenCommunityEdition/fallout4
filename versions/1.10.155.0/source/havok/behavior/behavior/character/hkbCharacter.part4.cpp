#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14187ff30
// hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>::~hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14187ff40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14187ff40)

struct hkMemoryAllocator_14187ff40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14187ff40 {
    uint64_t f;
};

template <typename T>
struct hkArray_14187ff40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14187ff40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14187ff40<Elem_14187ff40>;
}   // namespace f4m_14187ff40

// @f4 0x14187ff90
// hkArray<hkbCharacter *,hkContainerHeapAllocator>::~hkArray<hkbCharacter *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14187ffa0 {
// src: PC_PDB_2019 0x14187ffa0
// hkArray<hkbCharacter*, hkContainerHeapAllocator>::~hkArray

class hkbCharacter;

// The allocator interface containers are released through; deallocate is the
// fifth virtual slot.
class hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytes);              // 0x00
    virtual void  BlockFree(void* p, int numBytes);      // 0x08
    virtual void* BufAlloc(int& reqNumBytesInOut);       // 0x10
    virtual void  BufFree(void* p, int numBytes);        // 0x18
    virtual void  Deallocate(void* p, int numBytes);     // 0x20
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    static hkContainerHeapAllocator& GetInstance();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // the shared container heap

inline hkContainerHeapAllocator& hkContainerHeapAllocator::GetInstance()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Alloc>
class hkArray
{
public:
    enum
    {
        DontDeallocateFlag = (int)0x80000000,
        CapacityMask       = 0x3fffffff
    };

    ~hkArray()
    {
        int flags = m_capacityAndFlags;

        m_size = 0;

        if (flags >= 0)
        {
            // Owning array: hand the backing store back to the allocator.
            int numBytes = (flags & CapacityMask) * (int)sizeof(T);
            Alloc::GetInstance().Deallocate(m_data, numBytes);
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
        else
        {
            // Borrowed memory: nothing to hand back, just clear the array.
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
    }

private:
    T*   m_data;              // 0x00
    int  m_size;              // 0x08
    int  m_capacityAndFlags;  // 0x0c
};

void hkArray_dtor(hkArray<hkbCharacter*, hkContainerHeapAllocator>* array)
{
    // hkArray's destructor is inline; it is invoked here.
    array->~hkArray();
}
}   // namespace f4m_14187ffa0

// @f4 0x141880010
// hkRefPtr<hkbCharacterControllerDriver>::~hkRefPtr<hkbCharacterControllerDriver>   hkrefptr.inl:61
namespace f4m_141880020 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880020 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880020();
};

hkRefPtr_141880020::~hkRefPtr_141880020() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880020

// @f4 0x141880070
// hkRefPtr<hkbCharacterSetup>::~hkRefPtr<hkbCharacterSetup>   hkrefptr.inl:61
namespace f4m_141880080 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880080 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880080();
};

hkRefPtr_141880080::~hkRefPtr_141880080() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880080

// @f4 0x1418800d0
// hkRefPtr<hkbDockingDriver>::~hkRefPtr<hkbDockingDriver>   hkrefptr.inl:61
namespace f4m_1418800e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418800e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418800e0();
};

hkRefPtr_1418800e0::~hkRefPtr_1418800e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418800e0

// @f4 0x141880190
// hkRefPtr<hkbFootIkDriver>::~hkRefPtr<hkbFootIkDriver>   hkrefptr.inl:61
namespace f4m_1418801a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418801a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418801a0();
};

hkRefPtr_1418801a0::~hkRefPtr_1418801a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418801a0

// @f4 0x1418801f0
// hkRefPtr<hkbHandIkDriver>::~hkRefPtr<hkbHandIkDriver>   hkrefptr.inl:61
namespace f4m_141880200 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880200 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880200();
};

hkRefPtr_141880200::~hkRefPtr_141880200() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880200

// @f4 0x141880250
// hkRefPtr<hkbProjectData>::~hkRefPtr<hkbProjectData>   hkrefptr.inl:61
namespace f4m_141880260 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141880260 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141880260();
};

hkRefPtr_141880260::~hkRefPtr_141880260() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141880260

// @f4 0x1418802b0
// hkRefPtr<hkbRagdollDriver>::~hkRefPtr<hkbRagdollDriver>   hkrefptr.inl:61
namespace f4m_1418802c0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418802c0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418802c0();
};

hkRefPtr_1418802c0::~hkRefPtr_1418802c0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418802c0

// @f4 0x141880760
// hkRefPtr<hkbCharacterControllerDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880770 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880770 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880770
template <>
void hkRefPtr<Obj_141880770>::operator=(Obj_141880770* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880770

// @f4 0x1418807f0
// hkRefPtr<hkbDockingDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880800 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880800 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880800
template <>
void hkRefPtr<Obj_141880800>::operator=(Obj_141880800* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880800

// @f4 0x141880880
// hkRefPtr<hkbFootIkDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880890 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141880890 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880890
template <>
void hkRefPtr<Obj_141880890>::operator=(Obj_141880890* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141880890

// @f4 0x141880910
// hkRefPtr<hkbHandIkDriver>::operator=   hkrefptr.inl:109
namespace f4m_141880920 {
class hkBaseObject
{
public:
	virtual ~hkBaseObject();
	virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
	virtual const void* getClassType() const;
	virtual void deleteThisReferencedObject() const;

	void addReference() const
	{
		if (m_memSize != 0)
		{
			long* p = (long*)&m_referenceCount;
			long oldValue, newValue;
			do
			{
				oldValue = *p;
				newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
			} while (_InterlockedCompareExchange(p, newValue, oldValue) != oldValue);
		}
	}

	void removeReference() const
	{
		if (m_memSize != 0)
		{
			long* p = (long*)&m_referenceCount;
			long oldValue, newValue;
			do
			{
				oldValue = *p;
				newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
			} while (_InterlockedCompareExchange(p, newValue, oldValue) != oldValue);
			if ((unsigned short)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	mutable unsigned short m_referenceCount;
	unsigned short m_memSize;
};

class hkbHandIkDriver : public hkReferencedObject
{
public:
	char m_internalHandData[0x10];
	bool m_isSetUp;
};

template <class TYPE>
class hkRefPtr
{
public:
	void operator=(TYPE* e);
	TYPE* m_pntr;
};

// src: PC_PDB_2019 0x141880920
template <class TYPE>
void hkRefPtr<TYPE>::operator=(TYPE* e)
{
	if (e)
		e->addReference();
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = e;
}

template void hkRefPtr<hkbHandIkDriver>::operator=(hkbHandIkDriver* e);
}   // namespace f4m_141880920

// @f4 0x1418809a0
// hkRefPtr<hkbRagdollDriver>::operator=   hkrefptr.inl:109
namespace f4m_1418809b0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418809b0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418809b0
template <>
void hkRefPtr<Obj_1418809b0>::operator=(Obj_1418809b0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418809b0

// @f4 0x141880d00
// hkArrayBase<hkaBoneAttachment *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141880d10 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141880d10

// @f4 0x141880d60
// hkArrayBase<hkbCharacter *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141880d70 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141880d70

// @f4 0x141880dc0
// hkArrayBase<hkaBoneAttachment *>::_pushBack   hkarray.inl:274
namespace f4m_141880dd0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141880dd0

// @f4 0x141880e10
// hkArrayBase<hkbCharacter *>::_pushBack   hkarray.inl:274
namespace f4m_141880e20 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141880e20

// @f4 0x141880e90
// hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141880ea0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141880ea0

// @f4 0x141880ef0
// hkArray<hkbCharacter *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141880f00 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141880f00

// @f4 0x141881030
// hkArray<hkaBoneAttachment *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141881040 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141881040

// @f4 0x141881090
// hkArray<hkbCharacter *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418810a0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1418810a0

// @f4 0x141881120
// hkRefPtr<hkbCharacterControllerDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141881130 {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero when untracked
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// A holder of one reference-counted pointer at +0.  src: inferred from the
// store to [rcx] and the release of the previously held pointee.
class RefHolder {
public:
    RefCountedObject* ptr;   // +0x00
};

// Drops the reference held by the old pointee, if any, and installs `value`
// in the holder.  src: reasoned name (RefHolder pointer assignment that releases the previous reference)
void AssignRefCountedPtr(RefHolder* self, RefCountedObject* value)
{
    RefCountedObject* old = self->ptr;
    if (old && old != value && old->refCount.memSizeAndFlags != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = old->refCount.value;
            newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&old->refCount.value,
                                             (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            old->Destroy();
    }
    self->ptr = value;
}
}   // namespace f4m_141881130

// @f4 0x141881190
// hkRefPtr<hkbDockingDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418811a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418811a0

// @f4 0x141881200
// hkRefPtr<hkbFootIkDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141881210 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141881210

// @f4 0x141881270
// hkRefPtr<hkbHandIkDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141881280 {
// Object whose control word at +8 packs a 16-bit count and a 16-bit flag.
struct RefObject {
    void** vtable;
    uint16_t refCount;
    uint16_t flag;
};

struct SmartPointer {
    RefObject* ptr;
};

void hkRefPtr_setAndDontIncrementRefCount_3(SmartPointer* self, RefObject* value) {
    RefObject* old = self->ptr;
    if (old != nullptr && old != value && old->flag != 0) {
        uint32_t expected, desired;
        for (;;) {
            expected = *(uint32_t*)&old->refCount;
            desired = expected ^ (((expected - 1) ^ expected) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&old->refCount,
                                            (long)desired, (long)expected) == (long)expected)
                break;
        }
        if ((uint16_t)desired == 0) {
            typedef void (__fastcall* ReleaseFn)(RefObject*);
            ((ReleaseFn)old->vtable[3])(old);
        }
    }
    self->ptr = value;
}
}   // namespace f4m_141881280

// @f4 0x1418812e0
// hkRefPtr<hkbRagdollDriver>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418812f0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_4(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418812f0

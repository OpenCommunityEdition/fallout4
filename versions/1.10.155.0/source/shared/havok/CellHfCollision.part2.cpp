#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x14005c1d0
// CellHfCollision::Kill   cellhfcollision.cpp:78
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005c1d0 {
class NiAVObject;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

extern __declspec(thread) int etMemContextS;

struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_14005c1d0;

struct RemoveFunctor_14005c1d0
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        return BSContainer::kContinue;
    }
};

// the second per-element lambda (detaches the scene object); its ForEach instance is out of line
struct DetachFunctor_14005c1d0
{
};

BSContainer::ForEachResult BSTArray_ForEach(CollisionArray_14005c1d0& arArray, DetachFunctor_14005c1d0& arFunctor);

class CellHfCollision : public NiRefObject
{
public:
    void Kill();

    CollisionArray_14005c1d0 CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c1d0
void CellHfCollision::Kill()
{
    RemoveFunctor_14005c1d0 kRemove;
    BSContainer::ForEach(CollisionA, kRemove);
    AutoMemContext kMemContext(0x36);
    DetachFunctor_14005c1d0 kDetach;
    BSTArray_ForEach(CollisionA, kDetach);
    CollisionA.clear();
}
}   // namespace f4m_14005c1d0
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >   bstarray.h:700
#pragma push_macro("NIOBJ_VSLOT")
namespace f4m_14005d190 {
class bhkWorld;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray_14005d190;

// <lambda_99ec5571844cefe39206f0680e2ecd46> (CellHfCollision::Kill's second pass): unlink each scene object from its
// collision object
struct Lambda_14005d190
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
            pSceneObject->SetCollisionObject(0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >
BSContainer::ForEachResult BSTArray_ForEach(CollisionArray_14005d190& arArray, const Lambda_14005d190& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray_14005d190::iterator itBegin = arArray.begin();
    CollisionArray_14005d190::iterator& it = itBegin;
    for (CollisionArray_14005d190::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14005d190
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d380
// hkArrayUtil::constructWithCopy<hknpBodyCinfo>   hkarrayutil.inl:33
namespace f4m_14005d380 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkBool
{
public:
    char m_bool;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkQuaternionf() {}
    hkQuaternionf(const hkQuaternionf& q) : m_vec(q.m_vec) {}
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBodyIdDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyQualityIdDiscriminant;
struct hknpMaterialIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
};

struct hknpBodyQualityId : public hkHandle<hkUint8, 255, hknpBodyQualityIdDiscriminant>
{
};

struct hknpMaterialId : public hkHandle<hkUint16, 65535, hknpMaterialIdDiscriminant>
{
};

typedef hkFlags<int, hkUint32> hknpCollisionFlags;

class hknpBody
{
public:
    enum SpuFlagsEnum
    {
    };
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUint64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, hkUint8> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy.
    // src: PC_PDB_2019 0x14005d380
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
        }
    }
};

template void hkArrayUtil::constructWithCopy<hknpBodyCinfo>(hknpBodyCinfo* t, int n, const hknpBodyCinfo& tcopy, hkTrait::TraitBool<false>);
}   // namespace f4m_14005d380

// @f4 0x14005d5b0
// hkArrayUtil::destruct<hknpBodyCinfo>   hkarrayutil.inl:66
namespace f4m_14005d5b0 {
// src: PC_PDB_2019 0x14005d5b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14005d5b0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_14005d5b0
{
public:
	hkReferencedObject* m_p;

	~RefHolder_14005d5b0()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_14005d5b0
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	RefHolder_14005d5b0 m_ref;
};

template void hkArrayUtil::destruct<Elem_14005d5b0>(Elem_14005d5b0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14005d5b0

// @f4 0x14005e140
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::~hkArray<hknpBodyCinfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14005e140 {
// src: PC_PDB_2019 0x14005e140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_14005e140
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem_14005e140()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14005e140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_14005e140, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14005e140

// @f4 0x14005f100
// hknpBodyCinfo::`scalar deleting destructor'
namespace f4m_14005f100 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkLocalFrame)
class hkLocalFrame : public hkReferencedObject
{
};

class hknpShape;

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hknpBodyCinfo, Shared/Havok/CellHfCollision.cpp)
struct hknpBodyCinfo
{
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    const hknpShape* m_shape;                      // 00
    unsigned int m_reservedBodyId;                 // 08 hknpBodyId
    unsigned int m_motionId;                       // 0c hknpMotionId
    unsigned short m_qualityId;                    // 10 hknpBodyQualityId
    unsigned short m_materialId;                   // 12 hknpMaterialId
    unsigned int m_collisionFilterInfo;            // 14
    unsigned int m_flags;                          // 18 hknpCollisionFlags
    float m_collisionLookAheadDistance;            // 1c
    hkStringPtr m_name;                            // 20
    unsigned __int64 m_userData;                   // 28
    float m_position[4];                           // 30 hkVector4f
    float m_orientation[4];                        // 40 hkQuaternionf
    unsigned char m_spuFlags;                      // 50
    hkRefPtr<hkLocalFrame> m_localFrame;           // 58
};

// src: PC_PDB_2019 0x14005f100 (hknpBodyCinfo scalar deleting destructor)
void* hknpBodyCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpBodyCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpBodyCinfo));
    return this;
}
}   // namespace f4m_14005f100

// @f4 0x14005f7f0
// hkArrayBase<hknpBodyCinfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14005f7f0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14005f7f0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned char m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpBodyCinfo
{
    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_14005f7f0

// @f4 0x14005fe90
// hkArrayBase<hknpBodyCinfo>::clear   hkarray.inl:90
namespace f4m_14005fe90 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x14005fe90
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpShape;
class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned char m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpBodyCinfo
{
    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::clear();
}   // namespace f4m_14005fe90

// @f4 0x1400602c0
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1400602c0 {
// src: PC_PDB_2019 0x1400602c0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_1400602c0
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem_1400602c0()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1400602c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_1400602c0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1400602c0

// @f4 0x1400606f0
// hkArray<hknpMaterial,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1400606f0 {
// src: PC_PDB_2019 0x1400606f0
// Grows a Havok array of physics materials by one default-constructed element
// and returns a reference to the new element.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* m_string;
};

struct hknpCollisionFlags
{
    unsigned int m_storage;
};

struct hkHalf
{
    unsigned short m_value;
};

struct hkBool
{
    unsigned char m_value;
};

struct hknpSurfaceVelocity;

class hknpMaterial
{
public:
    hkStringPtr m_name;                            // 0
    unsigned int m_isExclusive;                    // 8
    hknpCollisionFlags m_flags;                    // 12
    unsigned char m_triggerType;                   // 16
    unsigned char m_triggerManifoldTolerance;      // 17
    hkHalf m_dynamicFriction;                      // 18
    hkHalf m_staticFriction;                       // 20
    hkHalf m_restitution;                          // 22
    unsigned char m_frictionCombinePolicy;         // 24
    unsigned char m_restitutionCombinePolicy;      // 25
    hkHalf m_weldingTolerance;                     // 26
    float m_maxContactImpulse;                     // 28
    float m_fractionOfClippedImpulseToApply;       // 32
    unsigned char m_massChangerCategory;           // 36
    hkHalf m_massChangerHeavyObjectFactor;         // 38
    hkHalf m_softContactForceFactor;               // 40
    hkHalf m_softContactDampFactor;                // 42
    unsigned char m_softContactSeperationVelocity; // 44
    hknpSurfaceVelocity* m_surfaceVelocity;        // 48
    hkHalf m_disablingCollisionsBetweenCvxCvDynamicObjectsDistance;  // 56
    unsigned __int64 m_userData;                   // 64
    hkBool m_isShared;                             // 72

    hknpMaterial();
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;                        // 0
    int m_size;                       // 8
    unsigned int m_capacityAndFlags;  // 12
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne();
};

template <>
hknpMaterial& hkArray<hknpMaterial, hkContainerHeapAllocator>::expandOne()
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpMaterial>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpMaterial));
    }
    new (&this->m_data[this->m_size]) hknpMaterial();
    return this->m_data[this->m_size++];
}
}   // namespace f4m_1400606f0

// @f4 0x140060b00
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_140060b00 {
// src: PC_PDB_2019 0x140060b00
// Appends a body descriptor to a Havok array, growing the storage first when
// the array is full, and copy-constructs the new element in place.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpShape;

struct hknpBodyId
{
    unsigned int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpBodyQualityId
{
    unsigned short m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hkCollisionFlags
{
    unsigned int m_storage;
};

struct hkStringPtr
{
    const char* m_string;
};

struct hkVector4f
{
    float m_quad[4];
};

struct hkQuaternionf
{
    float m_vec[4];
};

struct hknpBodySpuFlags
{
    unsigned char m_storage;
};

struct hkLocalFrame;

template <typename T>
struct hkRefPtr
{
    T* m_ptr;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;             // 0
    hknpBodyId m_reservedBodyId;          // 8
    hknpMotionId m_motionId;              // 12
    hknpBodyQualityId m_qualityId;        // 16
    hknpMaterialId m_materialId;          // 18
    unsigned int m_collisionFilterInfo;   // 20
    hkCollisionFlags m_flags;             // 24
    float m_collisionLookAheadDistance;   // 28
    hkStringPtr m_name;                   // 32
    unsigned __int64 m_userData;          // 40
    hkVector4f m_position;                // 48
    hkQuaternionf m_orientation;          // 64
    hknpBodySpuFlags m_spuFlags;          // 80
    hkRefPtr<hkLocalFrame> m_localFrame;  // 88

    hknpBodyCinfo(const hknpBodyCinfo& other);
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;                        // 0
    int m_size;                       // 8
    unsigned int m_capacityAndFlags;  // 12
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

template <>
void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::pushBack(const hknpBodyCinfo& e)
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpBodyCinfo>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBodyCinfo));
    }
    new (&this->m_data[this->m_size]) hknpBodyCinfo(e);
    this->m_size++;
}
}   // namespace f4m_140060b00

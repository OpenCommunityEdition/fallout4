#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x1419b45a0
// hkArrayUtil::destruct<hkbAssetBundleStringData>   hkarrayutil.inl:66
namespace f4m_1419b45b0 {
// src: PC_PDB_2019 0x1419b45b0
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

// src: PC_PDB_2019 0x1419b45b0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class ArrStr_1419b45b0
{
public:
	hkStringPtr* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrStr_1419b45b0() throw()
	{
		hkStringPtr* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~hkStringPtr();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkStringPtr));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_1419b45b0
{
	hkStringPtr m_name;
	ArrStr_1419b45b0 m_items;
};

template void hkArrayUtil::destruct<Elem_1419b45b0>(Elem_1419b45b0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_1419b45b0

// @f4 0x1419b46b0
// hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair   hkbcharacterstringdata.h:45
namespace f4m_1419b46c0 {
// src: PC_PDB_2019 0x1419b46c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkbCharacterStringData {
class FileNameMeshNamePair
{
public:
    FileNameMeshNamePair(hkFinishLoadedObjectFlag);

    hkStringPtr m_fileName;   // 00
    hkStringPtr m_meshName;   // 08
};
}


hkbCharacterStringData::FileNameMeshNamePair::FileNameMeshNamePair(hkFinishLoadedObjectFlag flag)
    : m_fileName(flag), m_meshName(flag)
{
}
}   // namespace f4m_1419b46c0

// @f4 0x1419b46e0
// hkbCharacterStringData::hkbCharacterStringData   hkbcharacterstringdata.h:131
namespace f4m_1419b46f0 {
// src: PC_PDB_2019 0x1419b46f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
    hkbCharacterStringData(hkFinishLoadedObjectFlag);

    uint8_t m_skinNames[0x10];   // 10 hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>
    uint8_t m_boneAttachmentNames[0x10];   // 20 hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>
    uint8_t m_animationBundleNameData[0x10];   // 30 hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>
    uint8_t m_animationBundleFilenameData[0x10];   // 40 hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>
    uint8_t m_characterPropertyNames[0x10];   // 50 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_retargetingSkeletonMapperFilenames[0x10];   // 60 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_lodNames[0x10];   // 70 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_mirroredSyncPointSubstringsA[0x10];   // 80 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_mirroredSyncPointSubstringsB[0x10];   // 90 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkStringPtr m_name;   // A0
    hkStringPtr m_rigName;   // A8
    hkStringPtr m_ragdollName;   // B0
    hkStringPtr m_behaviorFilename;   // B8
    hkStringPtr m_luaScriptOnCharacterActivated;   // C0
    hkStringPtr m_luaScriptOnCharacterDeactivated;   // C8
    uint8_t m_luaFiles[0x10];   // D0 hkArray<hkStringPtr,hkContainerHeapAllocator>
};

hkbCharacterStringData::hkbCharacterStringData(hkFinishLoadedObjectFlag flag)
    : m_name(flag), m_rigName(flag), m_ragdollName(flag), m_behaviorFilename(flag), m_luaScriptOnCharacterActivated(flag), m_luaScriptOnCharacterDeactivated(flag)
{
}
}   // namespace f4m_1419b46f0

// @f4 0x1419b4760
// hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>::~hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419b4770 {
// src: PC_PDB_2019 0x1419b4770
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

namespace hkbCharacterStringData
{
	struct FileNameMeshNamePair
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~FileNameMeshNamePair() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b4770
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

// src: PC_PDB_2019 0x1419b4770
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419b4770

// @f4 0x1419b47f0
// hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>::~hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419b4800 {
// src: PC_PDB_2019 0x1419b4800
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

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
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
};

struct Elem_1419b4800
{
	hkStringPtr m_str;
	hkArrayIn<hkStringPtr, hkContainerHeapAllocator> m_items;
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1419b4800
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<Elem_1419b4800, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_1419b4800

// @f4 0x1419b4930
// hkbCharacterStringData::~hkbCharacterStringData
namespace f4m_1419b4940 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t unk08;
};

class hkbCharacterStringData : public hkReferencedObject {
public:
    struct FileNameMeshNamePair {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };

    struct AssetBundle {
        hkStringPtr m_name;
        hkObjArray<hkStringPtr> m_assets;
        __forceinline ~AssetBundle() {}
    };

    hkObjArray<FileNameMeshNamePair> m_deformableSkinNames;
    hkObjArray<FileNameMeshNamePair> m_rigidSkinNames;
    hkObjArray<AssetBundle> m_animationBundleNames;
    hkObjArray<AssetBundle> m_animationBundleFilenames;
    hkObjArray<hkStringPtr> m_characterPropertyNames;
    hkObjArray<hkStringPtr> m_retargetingSkeletonMapperFilenames;
    hkObjArray<hkStringPtr> m_lodNames;
    hkObjArray<hkStringPtr> m_mirroredSyncPointSubstringsA;
    hkObjArray<hkStringPtr> m_mirroredSyncPointSubstringsB;
    hkStringPtr m_name;
    hkStringPtr m_rigName;
    hkStringPtr m_ragdollName;
    hkStringPtr m_ragdollInstanceName;
    hkStringPtr m_behaviorFilename;
    hkStringPtr m_luaScriptOnCharacterActivated;
    hkObjArray<hkStringPtr> m_luaFiles;

};

// src: PC_PDB_2019 0x1419b4940
template <class T>
void instantiateDestructor(T* p) { p->T::~T(); }
template void instantiateDestructor<hkbCharacterStringData>(hkbCharacterStringData*);
}   // namespace f4m_1419b4940

// @f4 0x1419b4ff0
// hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419b5000 {
// src: PC_PDB_2019 0x1419b5000
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbCharacterStringData
{
	struct FileNameMeshNamePair
	{
		hkStringPtr m_name;
		hkStringPtr m_value;
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419b5000
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>;
}   // namespace f4m_1419b5000

// @f4 0x1419b5080
// hkArrayBase<hkbAssetBundleStringData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419b5090 {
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
    // src: PC_PDB_2019 0x1419b5090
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

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkbAssetBundleStringData
{
    hkStringPtr                                   m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template void hkArrayBase<hkbAssetBundleStringData>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1419b5090

// @f4 0x1419b5190
// hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::clear   hkarray.inl:90
namespace f4m_1419b51a0 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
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
    // src: PC_PDB_2019 0x1419b51a0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbCharacterStringData { struct FileNameMeshNamePair
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
} 

template void hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::clear();
}   // namespace f4m_1419b51a0

// @f4 0x1419b51f0
// hkArrayBase<hkbAssetBundleStringData>::clear   hkarray.inl:90
namespace f4m_1419b5200 {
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
    // src: PC_PDB_2019 0x1419b5200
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

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkbAssetBundleStringData
{
    hkStringPtr                                   m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template void hkArrayBase<hkbAssetBundleStringData>::clear();
}   // namespace f4m_1419b5200

// @f4 0x1419b52d0
// hkArray<hkbCharacterStringData::FileNameMeshNamePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419b52e0 {
// src: PC_PDB_2019 0x1419b52e0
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

namespace hkbCharacterStringData
{
	struct FileNameMeshNamePair
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~FileNameMeshNamePair() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b52e0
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

// src: PC_PDB_2019 0x1419b52e0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1419b52e0

// @f4 0x1419b5360
// hkArray<hkbAssetBundleStringData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419b5370 {
// src: PC_PDB_2019 0x1419b5370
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

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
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
};

struct Elem_1419b5370
{
	hkStringPtr m_str;
	hkArrayIn<hkStringPtr, hkContainerHeapAllocator> m_items;
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1419b5370
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<Elem_1419b5370, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace f4m_1419b5370

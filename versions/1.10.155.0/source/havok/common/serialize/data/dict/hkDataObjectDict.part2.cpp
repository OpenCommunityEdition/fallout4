#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ca5c0
// hkDataWorldDict::hkDataWorldDict   hkdataobjectdict.cpp:3222
namespace f4m_1417ca5d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator* heap() {
        return m_heap;
    }
};

class hkBaseObject {
public:
    virtual void vfn0();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
};

class hkDataWorld : public hkReferencedObject {
public:
    hkDataWorld() {}
};

class hkTypeManager {
public:
    hkTypeManager();
    uint8_t m_pad[0x100];
};

class hkDataWorldDict : public hkDataWorld {
public:
    class ObjectTracker {
    public:
        ObjectTracker(hkMemoryAllocator* allocator);
        uint8_t m_pad[0xb8];

        static void* operator new(size_t size) {
            return hkMemoryRouter::getInstance().heap()->blockAlloc(static_cast<int>(size));
        }
        static void operator delete(void*) {}
    };

    hkDataWorldDict();

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417ca5d0
hkDataWorldDict::hkDataWorldDict() {
    m_allocator = hkMemoryRouter::getInstance().heap();
    m_tracker = new ObjectTracker(m_allocator);
}
}   // namespace f4m_1417ca5d0

// @f4 0x1417ca940
// hkDataWorldDict::newArray   hkdataobjectdict.cpp:3280
namespace f4m_1417ca950 {

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject_Value;
struct hkStridedBasicArray;

// Havok 2014.1 hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type
		{
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void addReference() const
		{
			++m_count;
		}

		void removeReference() const
		{
			if (--m_count == 0)
			{
				delete this;
			}
		}

		void addExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
			addReference();
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;
		virtual const char* asString(MemberHandle handle) = 0;
		virtual hkInt64 asInt(MemberHandle handle) = 0;
		virtual hkDataObjectImpl* asObject(MemberHandle handle) = 0;
		virtual const hkReal* asVec(MemberHandle handle, int nreal) = 0;
		virtual hkReal asReal(MemberHandle handle) = 0;
		virtual void assign(MemberHandle handle, const Value& valueIn) = 0;
		virtual void assign(MemberHandle handle, hkDataObjectImpl* value) = 0;
		virtual void assign(MemberHandle handle, hkDataArrayImpl* value) = 0;
		virtual void assign(MemberHandle handle, const char* value) = 0;
		virtual void assign(MemberHandle handle, hkReal r) = 0;
		virtual void assign(MemberHandle handle, hkHalf r) = 0;
		virtual void assign(MemberHandle handle, const hkReal* r, int nreal) = 0;
		virtual void assign(MemberHandle handle, int valueIn) = 0;
		virtual void assign(MemberHandle handle, hkInt64 valueIn) = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray
{
	public:
		explicit __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataArray()
		{
			if (m_impl)
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataArrayImpl* getImplementation() { return m_impl; }

	protected:
		hkDataArrayImpl* m_impl;
};

class hkDataWorld : public hkReferencedObject
{
};

// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const;
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
// static creator of the dict array impl in hkDataObjectDict.cpp (name missing from the shared map)
hkDataArrayImpl* hkDataArrayDict_create(const hkDataWorldDict* world, const hkTypeManager::Type* type, int tupleCount);

// src: PC_PDB_2019 0x1417ca950
hkDataArrayImpl* hkDataWorldDict::newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const
{
	hkTypeManager::Type* type = minfo.m_type;
	hkDataArrayImpl* a;
	if (type->getSubType() == hkTypeManager::SUB_TYPE_TUPLE)
	{
		int tupleSize = hkTypeManager_Type_getTupleSize(type);
		a = hkDataArrayDict_create(this, type->getParent(), tupleSize);
	}
	else
	{
		a = hkDataArrayDict_create(this, type->getParent(), 0);
	}
	hkDataObjectImpl* impl = obj.getImplementation();
	hkDataArray arr(a);
	impl->assign(handle, arr.getImplementation());
	return a;
}
}   // namespace f4m_1417ca950

// @f4 0x1417cbf80
// hkDataWorldDict::ObjectTracker::ObjectTracker   hkdataobjectdict.cpp:2779
namespace f4m_1417cbf90 {
struct hkStringMapOperations {};
template<class Ops,class Allocator> class hkCachedHashMap {
public:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
    hkCachedHashMap(Ops operations);
};
template<class V,class Allocator=hkContainerHeapAllocator> class hkStringMap:public hkCachedHashMap<hkStringMapOperations,Allocator> {
public:
    hkStringMap():hkCachedHashMap<hkStringMapOperations,Allocator>(hkStringMapOperations()) {}
};
template<class K,class V,class Map=hkPointerMap<K,int> > class hkSerializeMultiMap {
public:
    struct Value { V m_value; int m_next; };
    hkArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
    hkSerializeMultiMap():m_freeChainStart(-1) {}
};
class hkDataClassDict;
class hkDataObjectDict;
class InternedStringRefCounted;
class hkDataArrayImpl;
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*,hkDataClassDict*> m_derivedFromParent;
        hkDataObjectDict* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*> m_objectsFromClass;
        hkStringMap<char*> m_interns;
        hkStringMap<InternedStringRefCounted*> m_internedClassNames;
        hkPointerMap<hkDataClassDict*,hkPointerMap<hkDataArrayImpl*,int>*> m_arraysFromClass;
        ObjectTracker(hkMemoryAllocator* allocator);
    };
};
// src: PC_PDB_2019 0x1417cbf90
hkDataWorldDict::ObjectTracker::ObjectTracker(hkMemoryAllocator* allocator)
    :m_allocator(allocator),m_topLevelObject(0) {}
}   // namespace f4m_1417cbf90

// @f4 0x1417cc030
// hkDataWorldDict::ObjectTracker::~ObjectTracker   hkdataobjectdict.cpp:2784
namespace f4m_1417cc040 {
// src: PC_PDB_2019 0x1417cc040
// Written after the Havok 2013.2.0 SDK source (Common/Serialize/Data/Dict/hkDataObjectDict.cpp) and the
// Havok 2014.1.0 SDK headers for the container, memory and ref-counted layouts.

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorld;

struct hkStringMapOperations
{
};

// hkCachedHashMap.h (the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	~hkCachedHashMap();

	Iterator getIterator() const;
	hkBool isValid(Iterator i) const;
	hkUlong getValue(Iterator i) const;
	Iterator getNext(Iterator i) const;

	int getSize() const { return m_numElems; }

protected:
	struct Elem
	{
		hkUlong hash;
		hkUlong key;
		hkUlong value;
	};

	Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	MapOps m_ops;
};

// hkStringMap.h
template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, MapAlloc>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }
	StoredData getValue(Iterator i) const { return (StoredData)m_map.getValue(i); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	int getSize() const { return m_map.getSize(); }

private:
	hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
	struct Value
	{
		ItemType value;
		int next;
	};

	void clear();
	int getFirstIndex(KeyType k) const;
	const ItemType& getValue(int i) const { return m_valueChain[i].value; }
	int getNextIndex(int i) const { return m_valueChain[i].next; }
	void removeKey(KeyType k);

	hkArray<Value> m_valueChain;
	IndexMapType m_indexMap;
	int m_freeChainStart;
};

// hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	bool wasReallocated() const { return m_localMemory != this->m_data; }

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void removeReference() const
	{
		if (--m_count == 0)
		{
			delete this;
		}
	}

	int getExternalReferenceCount() const { return m_memSizeAndExternalCount & 0xFFFF; }

	mutable hkUint32 m_memSizeAndExternalCount;
	mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
	virtual const hkDataWorld* getWorld() const = 0;
	virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
	virtual hkUint64 getHandle() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	void selfDestruct();
};

class hkDataClassDict : public hkDataClassImpl
{
};

namespace
{
	class InternedStringRefCounted : public hkReferencedObject
	{
	public:
		const char* m_cachedString;
	};
}

class hkDataWorldDict
{
public:
	class ObjectTracker
	{
	public:
		~ObjectTracker();

	private:
		typedef hkPointerMap<hkDataArrayImpl*, int, hkContainerHeapAllocator> ArrayMap;
		typedef hkPointerMap<hkDataClassDict*, ArrayMap*, hkContainerHeapAllocator> ClassToArraysMap;

		hkMemoryAllocator* m_allocator;
		hkStringMap<hkDataClassDict*> m_classes;
		hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
		hkDataObjectDict* m_topLevelObject;
		hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
		hkStringMap<char*> m_interns;
		hkStringMap<InternedStringRefCounted*> m_internedClassNames;
		ClassToArraysMap m_arraysFromClass;
	};
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at this address).
int hkSerializeMultiMap_getFirstIndex(const hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >* map, hkDataClassDict* k);

// hkError::messageWarning (the shared map has no name at this address).
int hkError_messageWarning(int id, const char* text, const char* file, int line);

// hkString::strFree (the shared map has no name at this address).
void hkString_strFree(char* s);

hkDataWorldDict::ObjectTracker::~ObjectTracker()
{
	hkLocalArray<hkDataObjectDict*> objs(m_objectsFromClass.m_valueChain.getSize());
	hkLocalArray<hkDataClassDict*> classes(m_classes.getSize());
	m_derivedFromParent.clear();
	m_topLevelObject = 0;

	for (hkStringMap<hkDataClassDict*>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
	{
		hkDataClassDict* c = m_classes.getValue(it);
		classes.pushBackUnchecked(c);
		int i = hkSerializeMultiMap_getFirstIndex(&m_objectsFromClass, c);
		if (i != -1)
		{
			for (; i != -1; i = m_objectsFromClass.getNextIndex(i))
			{
				hkDataObjectDict* obj = m_objectsFromClass.getValue(i);
				objs.pushBack(obj);
			}
			m_objectsFromClass.removeKey(c);
		}
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		hkDataObjectDict* obj = objs[i];

		if (obj->getExternalReferenceCount() > 0)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "The object of class " << obj->getClass()->getName() << " is about to be removed and all references to it will be invalid.\nHowever, the object is referenced (" << obj->getExternalReferenceCount() << ") from outside the world and it will lead to unexpected behavior or crash.";
			hkError_messageWarning(0x760d3795, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 0xafd);
		}

		obj->selfDestruct();
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		objs[i]->removeReference();
	}

	for (int i = 0; i < classes.getSize(); ++i)
	{
		classes[i]->removeReference();
	}

	for (hkStringMap<InternedStringRefCounted*>::Iterator it = m_internedClassNames.getIterator(); m_internedClassNames.isValid(it); it = m_internedClassNames.getNext(it))
	{
		m_internedClassNames.getValue(it)->removeReference();
	}

	for (hkStringMap<char*>::Iterator it = m_interns.getIterator(); m_interns.isValid(it); it = m_interns.getNext(it))
	{
		hkString_strFree(m_interns.getValue(it));
	}

	{
		ClassToArraysMap::Iterator iter = m_arraysFromClass.getIterator();
		for (; m_arraysFromClass.isValid(iter); iter = m_arraysFromClass.getNext(iter))
		{
			ArrayMap* map = m_arraysFromClass.getValue(iter);
			delete map;
		}
	}
}
}   // namespace f4m_1417cc040

// @f4 0x1417cd820
// StructArrayImplementation::StructArrayImplementation   hkdataobjectdict.cpp:2595
namespace f4m_1417cd830 {
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

struct MemberInfo_1417cd830
{
    char pad[0x20];
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    int m_pad;                          // 0x0C
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    hkDataArrayImpl() throw()
    {
        m_pad = 0;
        m_referenceCount = 0;
        m_memSizeAndFlags = 0xFFFF;
    }
};

template <class T>
struct hkArrayBase
{
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() throw() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

class hkDataClassImpl
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual int getNumMembers() const;     // 0x48
    int pad08;
    mutable int m_referenceCount;          // 0x0C
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo : MemberInfo_1417cd830 {};

    const MemberInfo& getMemberInfo(int index) const
    {
        int local = index - getNumMembers();
        const hkDataClassDict* c = this;
        do
        {
            local += c->m_memberInfo.m_size;
            if (local >= 0)
                return c->m_memberInfo.m_data[local];
            c = c->m_parent;
        } while (c);
        return m_memberInfo.m_data[-1];
    }

    char pad010[0x28 - 0x10];
    hkDataClassDict* m_parent;                     // 0x28
    char pad030[0x40 - 0x30];
    hkArrayBase<MemberInfo> m_memberInfo;          // 0x40
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* p)
    {
        if (p)
            ++p->m_referenceCount;
        m_pntr = p;
    }
    T* m_pntr;
};

class StructArrayImplementation : public hkDataArrayImpl
{
public:
    StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size);
    virtual ~StructArrayImplementation() throw();
    int _addMember(const hkDataClassDict::MemberInfo& info, int size);

    hkArrayBase<char[0x20]> m_memberData;       // 0x10
    hkRefPtr<const hkDataClassDict> m_class;    // 0x20
    hkTypeManager::Type* m_type;                // 0x28
    int m_size;                                 // 0x30
    hkDataWorldDict* m_world;                   // 0x38
};

class hkDataWorldDict
{
public:
    class ObjectTracker
    {
    public:
        void trackStructArray(hkDataArrayImpl* array);
    };

    char pad00[0x10];
    ObjectTracker* m_tracker;           // 0x10
};

// src: PC_PDB_2019 0x1417cd830
StructArrayImplementation::StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size)
    : m_class(klass), m_type(type), m_size(size), m_world(world)
{
    for (int i = 0; i < m_class.m_pntr->getNumMembers(); i++)
        _addMember(m_class.m_pntr->getMemberInfo(i), m_size);
    m_world->m_tracker->trackStructArray(this);
}
}   // namespace f4m_1417cd830

// @f4 0x1417cdbe0
// BasicArrayImplementation<float>::~BasicArrayImplementation<float>   hkdataobjectdict.cpp:1287
namespace f4m_1417cdbf0 {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);  // 20
};

template <class T>
struct hkArrayBase
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = (int)0x80000000
	};

	void _clearAndDeallocate(hkMemoryAllocator& a_alloc)
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
			a_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T*      m_data;              // 00
	int32_t m_size;              // 08
	int32_t m_capacityAndFlags;  // 0C
};

struct hkDataWorldNative
{
	uint8_t            unk00[0x18];
	hkMemoryAllocator* m_allocator;  // 18
};

class hkDataRefCounted  // src: RTTI
{
public:
	virtual ~hkDataRefCounted() {}

	uint32_t m_count;  // 08
	uint32_t pad0C;    // 0C
};

class hkDataArrayImpl : public hkDataRefCounted  // src: RTTI
{
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl  // src: RTTI
{
public:
	virtual ~BasicArrayImplementation();

	hkArrayBase<T>     m_data;   // 10
	hkDataWorldNative* m_world;  // 20
};

// src: RTTI (BasicArrayImplementation<float>) - destructor
template <>
BasicArrayImplementation<float>::~BasicArrayImplementation()
{
	m_data._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace f4m_1417cdbf0

// @f4 0x1417cdc40
// BasicArrayImplementation<char *>::~BasicArrayImplementation<char *>   hkdataobjectdict.cpp:1287
namespace f4m_1417cdc50 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkDataWorld {
    uint8_t unk_00[0x18];
    hkMemoryAllocator* allocator;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}
    uint8_t unk_08[0x08];
};

// src: RTTI
template <typename T>
class BasicArrayImplementation : public hkDataRefCounted {
public:
    virtual ~BasicArrayImplementation();

    hkArrayBase<T> m_array;
    hkDataWorld* m_world;
};

template <>
BasicArrayImplementation<char*>::~BasicArrayImplementation() {
    m_array.clearAndDeallocate(*m_world->allocator);
}
}   // namespace f4m_1417cdc50

// @f4 0x1417ce140
// hkLocalArray<hkDataClassDict *>::~hkLocalArray<hkDataClassDict *>   hklocalarray.h:54
namespace f4m_1417ce150 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataClassDict;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkDataClassDict*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_1417ce150

// @f4 0x1417ce200
// hkLocalArray<hkDataObjectDict *>::~hkLocalArray<hkDataObjectDict *>   hklocalarray.h:54
namespace f4m_1417ce210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataObjectDict;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkDataObjectDict*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_1417ce210

// @f4 0x1417ce480
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::~hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataCl
namespace f4m_1417ce490 {
// Havok serialization: the destructor of a multi-map from class dictionaries to object dictionaries. Its index map
// gives its storage back and is destroyed, then its value chain array frees its buffer through the container heap
// allocator and is left empty.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkSerializeMultiMap.h, hkPointerMap.h,
// hkMap.h, hkArray.h/.inl, hkContainerAllocators.h, hkMemoryAllocator.h); the instance and the allocator global's
// name from the PDB (src: PDB 1.10.155). The map base's member and destructor keep their placeholders (in comments);
// the global keeps its placeholder.

typedef uint64_t hkUint64;   // src: Havok 2014.1.0 SDK, hkBaseTypes.h

// src: Havok 2014.1.0 SDK, hkMemoryAllocator.h (the first slots)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

// src: Havok 2014.1.0 SDK, hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
    };

    hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc (src: PDB 1.10.155)

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, hkArray.h/.inl
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = int(0x3FFFFFFF),
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            int numBytes = getCapacity() * int(sizeof(T));
            alloc.bufFree(m_data, numBytes);
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray() { clearAndDeallocate(); }

    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator().get(this)); }
};

// src: Havok 2014.1.0 SDK, hkMap.h
template <typename KEY, typename VAL>
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    void hkMapBase_clearAndDeallocate(hkMemoryAllocator& alloc);   // clearAndDeallocate (src: PDB 1.10.155)

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

typedef hkMapBase<hkUint64, hkUint64> hkPointerMapStorageBase;

void hkMapBase_dtor(hkPointerMapStorageBase* map);   // hkMapBase's destructor (src: PDB 1.10.155)

template <typename KEY, typename VAL, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL>
{
public:
    ~hkMap()
    {
        this->hkMapBase_clearAndDeallocate(Allocator().get(this));
        hkMapBase_dtor(this);
    }
};

// src: Havok 2014.1.0 SDK, hkPointerMap.h (pointer and int keys and values share 64-bit storage)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    ~hkPointerMap() {}

    hkMap<hkUint64, hkUint64, Allocator> m_map;
};

class hkDataClassDict;    // src: RTTI
class hkDataObjectDict;   // src: RTTI

// src: Havok 2014.1.0 SDK, hkSerializeMultiMap.h
template <typename KEY, typename VALUE, typename INDEXMAPTYPE = hkPointerMap<KEY, int> >
class hkSerializeMultiMap
{
public:
    ~hkSerializeMultiMap();

    struct Value
    {
        VALUE value;
        int   next;
    };

    hkArray<Value> m_valueChain;
    INDEXMAPTYPE   m_indexMap;
    int            m_freeChainStart;
};

template <>
hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                    hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::~hkSerializeMultiMap()
{
}
}   // namespace f4m_1417ce490

// @f4 0x1417cf3d0
// BasicArrayImplementation<char *>::`scalar deleting destructor'
namespace f4m_1417cf3e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void operator delete(void* p, size_t numBytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        int size = object->m_memSize == 0xffff ? (int)numBytes : object->m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->blockFree(p, size);
    }

    uint16_t unk08;
    uint16_t m_memSize;
    int32_t m_count;
};

struct hkDataWorldDict
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkMemoryAllocator* m_allocator;
};

template <typename T>
struct hkArrayBase
{
    void _clearAndDeallocate(hkMemoryAllocator& allocator)
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation()
    {
        m_array._clearAndDeallocate(*m_world->m_allocator);
    }

    hkArrayBase<T> m_array;
    hkDataWorldDict* m_world;
    uint64_t unk28;
};

template class BasicArrayImplementation<char*>;

}   // namespace f4m_1417cf3e0

// @f4 0x1417d0060
// StructArrayImplementation::_addMember   hkdataobjectdict.cpp:2246
namespace f4m_1417d0070 {
class hkDataWorld;
class hkDataWorldDict;
class hkDataClassImpl;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataObject;
class hkDataClass;

// src: PC_PDB_2019 type symbols and member dispatch.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subType;
        Type* m_parent;

        Type* findTerminal();
    };
};

const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

// src: PC_PDB_2019 reference-counted data implementation symbols.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addReference() const { ++m_refCount; }

    void addExternalReference() const
    {
        ++m_externalRefCount;
        addReference();
    }

    void removeReference() const
    {
        if (--m_refCount == 0)
            delete this;
    }

    void removeExternalReference() const
    {
        --m_externalRefCount;
        removeReference();
    }

private:
    mutable unsigned short m_externalRefCount;
    mutable int m_refCount;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: PC_PDB_2019 array implementation symbols.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual int getSize() const = 0;
    virtual void setSize(int size) = 0;
    virtual void reserve(int size) = 0;
    virtual void clear() = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* array) = 0;
    virtual int getUnderlyingIntegerSize() const;
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual hkInt64 asInt64(int index) const;
    virtual void setInt64(int index, hkInt64 value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
};

// src: Reasoned names for the data handles and their ownership.
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    hkDataObjectImpl* getImplementation() const { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

struct hkStringMapOperations;
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong defaultValue) const;
};

// src: Reasoned layout from class lookup and allocation.
struct ClassTracker
{
    hkUlong m_worldId;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classes;

    hkDataClassImpl* findClass(const char* name) const
    {
        return name ? reinterpret_cast<hkDataClassImpl*>(
                          m_classes.getWithDefault(reinterpret_cast<hkUlong>(name), 0))
                    : 0;
    }
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual hkDataClassImpl* newClass(const void* info) = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& object, const void* member,
                                      const void* info) const = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    hkTypeManager* m_typeManager;
    ClassTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkDataClassImpl* findClass(const char* name) const { return m_tracker->findClass(name); }
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorldDict* getWorld() const = 0;
};

// src: PC_PDB_2019 member information layout.
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        const char* m_name;
        hkUint64 m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    const hkDataWorldDict* m_world;
};

hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldDict* world, hkTypeManager::Type* type, int tupleSize);

// src: PC_PDB_2019 array implementation layout.
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        MemberData() : m_name(0) {}

        const char* m_name;
        hkDataArrayImpl* m_array;
    };

    hkArrayBase<MemberData> m_memberData;
    hkRefPtr<const hkDataClassDict> m_class;
    hkTypeManager::Type* m_type;
    int m_size;
    hkDataWorldDict* m_world;

    int _addMember(const hkDataClassDict::MemberInfo& mi, int size);
};

// src: PC_PDB_2019 0x1417d0070
int StructArrayImplementation::_addMember(const hkDataClassDict::MemberInfo& mi, int size)
{
    if (mi.m_type->m_subType == hkTypeManager::SUB_TYPE_VOID)
        return -1;

    MemberData& member = m_memberData._expandOne(*m_world->m_allocator);
    member.m_name = mi.m_name;
    hkTypeManager::Type* type = mi.m_type;
    hkTypeManager::Type* terminal = type->findTerminal();
    if (terminal->m_subType == hkTypeManager::SUB_TYPE_CLASS)
        hkTypeManager_Type_getTypeName(terminal);

    member.m_array = hkDataArrayDict_create(m_world, type, 0);
    member.m_array->addReference();
    member.m_array->setSize(size);

    if (mi.m_valuePtr || type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
    {
        for (int i = 0; i < size; ++i)
        {
            if (type->m_subType == hkTypeManager::SUB_TYPE_BYTE ||
                type->m_subType == hkTypeManager::SUB_TYPE_INT)
            {
                member.m_array->setInt64(i, *static_cast<const hkInt64*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_REAL)
            {
                member.m_array->setReal(i, *static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_TUPLE)
            {
                if (type->m_parent->m_subType == hkTypeManager::SUB_TYPE_REAL)
                    member.m_array->setVec(i, static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
            {
                hkDataClass klass(m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type)));
                hkDataObject object(m_class->m_world->newObject(klass, false));
                member.m_array->setObject(i, object.getImplementation());
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CSTRING)
            {
                member.m_array->setString(i, static_cast<const char*>(mi.m_valuePtr));
            }
        }
    }

    return m_memberData.getSize() - 1;
}
}   // namespace f4m_1417d0070

// @f4 0x1417d1050
// VariableIntArrayImplementation::_reallocateArray   hkdataobjectdict.cpp:1507
namespace f4m_1417d1060 {

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: reasoned layout (the data object's reference-counted base: 16 bytes before the first PDB field)
class hkDataArrayImpl : public hkBaseObject
{
public:
    int m_count;
    int m_externalCount;
};

// src: PC_PDB_2019 (hkDataWorld, 16 bytes)
class hkDataWorld : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkDataWorldDict, the members up to the allocator)
class hkDataWorldDict : public hkDataWorld
{
public:
    struct ObjectTracker;

    ObjectTracker* m_tracker;           // 10
    hkMemoryAllocator* m_allocator;     // 18
};

// src: PC_PDB_2019 (VariableIntArrayImplementation)
struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    hkDataWorldDict* m_world;           // 10
    int m_arrayType;                    // 18
    hkArrayBase<int> m_int32Array;      // 20
    hkArrayBase<__int64> m_int64Array;  // 30
    hkBool m_assigned;                  // 40

    void _reallocateArray();
};

// src: PC_PDB_2019 0x1417d1060
void VariableIntArrayImplementation::_reallocateArray()
{
    if (m_assigned)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "Converting DataObjectArray from 32-bit to 64-bit. If this is intended, always use 64-bit values";
        hkError_messageWarning(0x3599e1ed, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 1511);
    }

    const hkArrayBase<int>& int32Array = m_int32Array;
    const int size = int32Array.getSize();
    m_int64Array._reserve(*m_world->m_allocator, size);
    m_int64Array.setSizeUnchecked(size);

    for (int i = 0; i < m_int32Array.getSize(); i++)
    {
        m_int64Array[i] = m_int32Array[i];
    }

    m_int32Array._clearAndDeallocate(*m_world->m_allocator);
    m_arrayType = 1;
}
}   // namespace f4m_1417d1060

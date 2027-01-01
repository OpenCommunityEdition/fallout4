#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x14193f580
// hkPackfileData::callDestructors   hkpackfiledata.cpp:39
namespace f4m_14193f590 {
class hkClassNameRegistry;

// Havok 2014.1 hkTypeInfo.h
class hkTypeInfo
{
	public:
		void cleanupLoadedObject(void* ptr) const;
};

// Havok 2014.1 hkStringMap.h
struct hkStringMapOperations
{
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();

		hkUlong getWithDefault(hkUlong key, hkUlong def) const;
		int getSize() const { return m_numElems; }
		void clear();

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
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:
		V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }
		int getSize() const { return m_map.getSize(); }
		void clear() { m_map.clear(); }

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkResource.h
class hkResource : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual ~hkResource() { }
		virtual void callDestructors() { }
};

// Havok 2014.1 hkPackfileData.h
class hkPackfileData : public hkResource
{
	public:
		virtual void callDestructors();

	protected:
		typedef hkPointerMap<void*, const char*> TrackedObjectMap;
		typedef hkStringMap<const hkTypeInfo*> TrackedTypeMap;

		void* m_topLevelObject;
		char* m_name;
		TrackedObjectMap m_trackedObjects;
		mutable TrackedTypeMap m_trackedTypes;
		hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;
		hkBool32 m_destructorsEnabled;
};

// src: PC_PDB_2019 0x14193f590
void hkPackfileData::callDestructors()
{
	if ( m_destructorsEnabled && m_trackedTypes.getSize() > 0 )
	{
		for ( TrackedObjectMap::Iterator it = m_trackedObjects.getIterator(); m_trackedObjects.isValid(it); it = m_trackedObjects.getNext(it) )
		{
			const hkTypeInfo* typeInfo = m_trackedTypes.getWithDefault( m_trackedObjects.getValue(it), 0 );
			if ( typeInfo )
			{
				typeInfo->cleanupLoadedObject( m_trackedObjects.getKey(it) );
			}
		}
	}
	m_topLevelObject = 0;
	m_trackedObjects.clear();
	m_trackedTypes.clear();
}
}   // namespace f4m_14193f590

// @f4 0x14193f680
// hkPackfileData::getImportsExports   hkpackfiledata.cpp:83
namespace f4m_14193f690 {
// src: PC_PDB_2019 0x14193f690
// virtual void hkPackfileData::getImportsExports(hkArray<hkResource::Import,hkContainerHeapAllocator>& impOut,
//     hkArray<hkResource::Export,hkContainerHeapAllocator>& expOut) const
// (Havok/Common/Serialize/Packfile/hkPackfileData.cpp): copies the packfile's imports and exports out.

class hkClassNameRegistry;
class hkTypeInfo;

// src: Havok SDK (hkResource)
class hkResource : public hkReferencedObject
{
public:
    struct Import
    {
        const char* name;
        void** location;
    };

    struct Export
    {
        const char* name;
        void* data;
    };

    virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const = 0;
};

// src: Havok SDK (hkPackfileData)
class hkPackfileData : public hkResource
{
public:
    struct Chunk
    {
        void* pointer;
        int numBytes;
        int allocType;
    };

    virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const;

    void* m_topLevelObject;                                 // 10
    char* m_name;                                           // 18
    hkPointerMap<void*, const char*> m_trackedObjects;      // 20
    char m_trackedTypes[0x18];                              // 30
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;   // 48
    unsigned int m_destructorsEnabled;                      // 50
    hkArray<void*> m_memory;                                // 58
    hkArray<Chunk> m_chunks;                                // 68
    hkArray<Export> m_exports;                              // 78
    hkArray<Import> m_imports;                              // 88
};

void hkPackfileData::getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const
{
    impOut = m_imports;
    expOut = m_exports;
}
}   // namespace f4m_14193f690

// @f4 0x14193f830
// hkPackfileData::setName   hkpackfiledata.cpp:77
namespace f4m_14193f840 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);
extern uint64_t hkString_strDup(uint64_t);

void hkPackfileData_setName(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  uint64_t value2;

  value2 = *(uint64_t *)(argument1 + 0x18);
  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(value2));
  value2 = hkString_strDup((uint64_t)(argument2));
  *(uint64_t *)(argument1 + 0x18) = value2;
  return;
}
}   // namespace f4m_14193f840

// @f4 0x14193fa40
// hkPackfileData::getContentsTypeName   hkpackfiledata.cpp:216
namespace f4m_14193fa50 {
struct Holder_14193fa50
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void* hkMapBase_getWithDefault(void* data, void* arg, int flags);

void* hkPackfileData_getContentsTypeName(Holder_14193fa50* holder)
{
    if (holder->unk10 != 0)
        return hkMapBase_getWithDefault(&holder->unk20, holder->unk10, 0);
    return 0;
}
}   // namespace f4m_14193fa50

// @f4 0x14193fa60
// hkPackfileData::addExport   hkpackfiledata.cpp:89
namespace f4m_14193fa70 {
struct EntryArray_14193c860;

struct PairEntry_14193fa70
{
    void* first;    
    void* second;   
};

struct PairArray_14193fa70
{
    PairEntry_14193fa70* data;  
    int32_t size;               
    uint32_t flags;             
};

struct Owner_14193fa70
{
    uint8_t unk00[0x78];        
    PairArray_14193fa70 array;  
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_14193c860*,uint32_t);

void hkPackfileData_addExport(Owner_14193fa70* owner, void* first, void* second)
{
    PairArray_14193fa70* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_14193c860*)array, 0x10);

    PairEntry_14193fa70* entry = array->data + array->size;
    array->size++;
    entry->first = first;
    entry->second = second;
}
}   // namespace f4m_14193fa70

// @f4 0x14193fad0
// hkPackfileData::removeExport   hkpackfiledata.cpp:96
namespace f4m_14193fae0 {
// src: Havok (hkMemUtil::memCpyOneAligned: copies one element of ELEMENTSIZE bytes in ALIGNMENT-sized words)
namespace hkMemUtil
{
    template <unsigned int ELEMENTSIZE, unsigned int ALIGNMENT>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        const unsigned __int64* s = static_cast<const unsigned __int64*>(src);
        unsigned __int64* d = static_cast<unsigned __int64*>(dst);
        int i = 0;
        do {
            d[i] = s[i];
        } while (++i < int(ELEMENTSIZE / ALIGNMENT));
    }
}

// src: Havok (hkArray: data, size, capacity and flags)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void removeAt(int index)
    {
        m_size--;
        if (m_size != index) {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: PC_PDB_2019 (hkPackfileData, Havok/Common/Serialize/Packfile/hkPackfileData.h; hkResource::Export)
class hkPackfileData
{
public:
    struct Export
    {
        const char* name;   // 00
        void* data;         // 08
    };

    void removeExport(void* object);

    void* m_vtable;                 // 00 (hkResource base)
    char m_unusedHere[0x70];        // 08
    hkArray<Export> m_exports;      // 78
};

// src: PC_PDB_2019 0x14193fae0
void hkPackfileData::removeExport(void* object)
{
    for (int i = m_exports.getSize() - 1; i >= 0; --i) {
        if (m_exports[i].data == object) {
            m_exports.removeAt(i);
        }
    }
}
}   // namespace f4m_14193fae0

// @f4 0x14193fb70
// hkPackfileData::addImport   hkpackfiledata.cpp:108
namespace f4m_14193fb80 {
struct EntryArray_14193c860;

struct PairEntry_14193fb80
{
    void* first;   
    void* second;  
};

struct PairArray_14193fb80
{
    PairEntry_14193fb80* data;
    int32_t size;
    uint32_t flags;
};

struct PairArrayOwner_14193fb80
{
    uint8_t unk00[0x88];
    PairArray_14193fb80 array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_14193c860*,uint32_t);

void hkPackfileData_addImport(PairArrayOwner_14193fb80* owner, void* first, void* second)
{
    PairArray_14193fb80* array = &owner->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_14193c860*)array, 0x10);

    PairEntry_14193fb80* entry = array->data + array->size++;
    entry->first = first;
    entry->second = second;
}
}   // namespace f4m_14193fb80

// @f4 0x14193fc70
// hkPackfileData::setContentsWithName   hkpackfiledata.cpp:207
namespace f4m_14193fc80 {
// src: PC_PDB_2019 0x14193fc80
class hkPackfileData {
public:
    void setContentsWithName(void *, char const *);
};

void hkPackfileData::setContentsWithName(void * arg0, char const *)
{
    *reinterpret_cast<void **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = arg0;
}
}   // namespace f4m_14193fc80

// @f4 0x14193fc80
// hkPackfileData::setPackfileClassNameRegistry   hkpackfiledata.cpp:227
namespace f4m_14193fc90 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((oldVal - 1) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkPackfileData_setPackfileClassNameRegistry(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m48 != 0)
    {
        auto t1 = apArg1->m48;
        HkRemoveReference(t1);
    }
    apArg1->m48 = apArg2;
}
}   // namespace f4m_14193fc90

// @f4 0x14193fd10
// hkPackfileData::finishedObjects   hkpackfiledata.cpp:135
namespace f4m_14193fd20 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


bool hkPackfileData_finishedObjects(Object* apArg1)
{
    return (apArg1->m38 != 0);
}
}   // namespace f4m_14193fd20

// @f4 0x14193fd20
// baseOrSameClass   hkpackfiledata.cpp:140
namespace f4m_14193fd30 {
class hkBool {
public:
    hkBool() : m_bool(0) {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
private:
    char m_bool;
};

class hkClass {
public:
    hkBool isSuperClass(const hkClass& k) const;
};

class hkClassNameRegistry {
public:
    virtual ~hkClassNameRegistry();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual const hkClass* getClassByName(const char* className) const;
};

// src: PC_PDB_2019 0x14193fd30
bool baseOrSameClass(const char* typeName, const char* topLevelClassName, const hkClassNameRegistry* classReg) {
    const hkClass* topClass = classReg->getClassByName(topLevelClassName);
    const hkClass* typeClass = classReg->getClassByName(typeName);
    return typeClass->isSuperClass(*topClass);
}
}   // namespace f4m_14193fd30

// @f4 0x14193fe20
// hkDeallocate<void>   hkmemoryrouter.h:296
namespace f4m_14193fe30 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_14193fe30

// @f4 0x14193ff30
// hkArray<hkPackfileData::Chunk,hkContainerHeapAllocator>::~hkArray<hkPackfileData::Chunk,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14193ff40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14193ff40)

struct hkMemoryAllocator_14193ff40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14193ff40 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14193ff40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14193ff40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14193ff40<Elem_14193ff40>;
}   // namespace f4m_14193ff40

// @f4 0x14193ff90
// hkArray<hkResource::Export,hkContainerHeapAllocator>::~hkArray<hkResource::Export,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14193ffa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14193ffa0)

struct hkMemoryAllocator_14193ffa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14193ffa0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14193ffa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14193ffa0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14193ffa0<Elem_14193ffa0>;
}   // namespace f4m_14193ffa0

// @f4 0x14193fff0
// hkArray<hkResource::Import,hkContainerHeapAllocator>::~hkArray<hkResource::Import,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141940000 {
// src: PC_PDB_2019 0x140060630 (twin 0x141940000)

struct hkMemoryAllocator_141940000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141940000 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141940000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141940000*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141940000<Elem_141940000>;
}   // namespace f4m_141940000

// @f4 0x141940080
// hkPointerMap<void *,char const *,hkContainerHeapAllocator>::~hkPointerMap<void *,char const *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141940090 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141940090

// @f4 0x1419400b0
// hkPackfileData::operator delete   hkpackfiledata.h:21
namespace f4m_1419400c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkPackfileData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419400c0

// @f4 0x141940100
// hkArray<hkResource::Export,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141940110 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkResource
{
struct Export
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141940110
template <>
hkArray<hkResource::Export, hkContainerHeapAllocator>&
hkArray<hkResource::Export, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkResource::Export)));
    }

    const hkResource::Export* source = a.m_data;
    hkResource::Export* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkResource::Export* source2 = a.m_data + minSize;
    hkResource::Export* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkResource::Export* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141940110

// @f4 0x1419401f0
// hkArray<hkResource::Import,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141940200 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkResource
{
struct Import
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141940200
template <>
hkArray<hkResource::Import, hkContainerHeapAllocator>&
hkArray<hkResource::Import, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkResource::Import)));
    }

    const hkResource::Import* source = a.m_data;
    hkResource::Import* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkResource::Import* source2 = a.m_data + minSize;
    hkResource::Import* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkResource::Import* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141940200

// @f4 0x141940310
// hkPackfileData::`scalar deleting destructor'
namespace f4m_141940320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPackfileData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141940320(hkObj* self, uint32_t flags) {
    hkPackfileData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141940320

// @f4 0x141940370
// hkArrayBase<hkPackfileData::Chunk>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141940380 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141940380)

struct hkMemoryAllocator_141940380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141940380 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141940380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141940380& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141940380<Elem_141940380>;
}   // namespace f4m_141940380

// @f4 0x1419403d0
// hkArrayBase<hkResource::Export>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419403e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419403e0)

struct hkMemoryAllocator_1419403e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419403e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419403e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419403e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419403e0<Elem_1419403e0>;
}   // namespace f4m_1419403e0

// @f4 0x141940430
// hkArrayBase<hkResource::Import>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141940440 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141940440)

struct hkMemoryAllocator_141940440 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141940440 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141940440 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141940440& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141940440<Elem_141940440>;
}   // namespace f4m_141940440

// @f4 0x141940490
// hkArrayBase<hkResource::Export>::_reserve   hkarray.inl:76
namespace f4m_1419404a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419404a0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419404a0
template <>
hkResult hkArrayBase<Elem_1419404a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419404a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419404a0

// @f4 0x1419404e0
// hkArrayBase<hkResource::Import>::_reserve   hkarray.inl:76
namespace f4m_1419404f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419404f0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419404f0
template <>
hkResult hkArrayBase<Elem_1419404f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419404f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419404f0

// @f4 0x141940580
// hkArray<hkPackfileData::Chunk,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141940590 {
// src: PC_PDB_2019 0x140060630 (twin 0x141940590)

struct hkMemoryAllocator_141940590 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141940590 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141940590 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141940590*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141940590<Elem_141940590>;
}   // namespace f4m_141940590

// @f4 0x1419405e0
// hkArray<hkResource::Export,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419405f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419405f0)

struct hkMemoryAllocator_1419405f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419405f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419405f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419405f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419405f0<Elem_1419405f0>;
}   // namespace f4m_1419405f0

// @f4 0x141940640
// hkArray<hkResource::Import,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141940650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141940650)

struct hkMemoryAllocator_141940650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141940650 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141940650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141940650*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141940650<Elem_141940650>;
}   // namespace f4m_141940650

// @f4 0x141940700
// hkArrayBase<hkResource::Export>::copyFromArray   hkarray.inl:137
namespace f4m_141940710 {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkTrait { template <int B> struct TraitBool {}; }

namespace hkResource {
struct Export
{
    const char* m_name;
    void* m_data;
};
}

template <class T> struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);
    static void copyArray(hkResource::Export* dst, const hkResource::Export* src, int n)
    {
        for (int i = 0; i < n; i++)
            dst[i] = src[i];
    }
    static void constructArray(hkResource::Export* dst, const hkResource::Export* src, int n)
    {
        for (int i = 0; i < n; i++)
            new (dst + i) hkResource::Export(src[i]);
    }

};

// src: PC_PDB_2019 0x141940710
template <>
hkArrayBase<hkResource::Export>& hkArrayBase<hkResource::Export>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkResource::Export>& a, hkTrait::TraitBool<0>)
{
    int n = a.m_size;
    int common = n > m_size ? m_size : n;
    int cap = getCapacity();
    if (cap < n)
    {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, sizeof(hkResource::Export));
    }
    copyArray(m_data, a.m_data, common);
    constructArray(m_data + common, a.m_data + common, n - common);
    m_size = n;
    return *this;
}
}   // namespace f4m_141940710

// @f4 0x1419407f0
// hkArrayBase<hkResource::Import>::copyFromArray   hkarray.inl:137
namespace f4m_141940800 {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkTrait { template <int B> struct TraitBool {}; }

namespace hkResource {
struct Import
{
    const char* m_identifier;
    void* m_location;
};
}

template <class T> struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141940800
template <>
hkArrayBase<hkResource::Import>& hkArrayBase<hkResource::Import>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkResource::Import>& a, hkTrait::TraitBool<0>)
{
    typedef hkResource::Import T;
    const int n = a.m_size;
    const int common = n > m_size ? m_size : n;
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = cap * 2;
        hkArrayUtil::_reserve(alloc, this, n < cap2 ? cap2 : n, sizeof(T));
    }
    const T* src = a.m_data;
    T* dst = m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i)
        new (&tail[i]) T(srcTail[i]);
    m_size = n;
    return *this;
}
}   // namespace f4m_141940800

// @f4 0x141940930
// hkPackfileData::getName   hkpackfiledata.h:35
namespace f4m_141940940 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkPackfileData_getName();
};

void* Unk142596440::hkPackfileData_getName() {
    return unk18;
}
}   // namespace f4m_141940940

// @f4 0x141940940
// hkPointerMap<void *,char const *,hkContainerHeapAllocator>::getNext   hkpointermap.h:269
namespace f4m_141940950 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_141940950

// @f4 0x141940980
// hkArrayBase<hkPackfileData::Chunk>::getSize   hkarray.inl:41
namespace f4m_141940990 {
// src: PC_PDB_2019 0x141940990  int hkArrayBase<hkResource::Import>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_141940990

// @f4 0x141940990
// hkArrayBase<hkResource::Export>::getSize   hkarray.inl:41
namespace f4m_1419409a0 {
// src: PC_PDB_2019 0x1419409a0  int hkArrayBase<hkResource::Export>::hkArrayBase_getSize_2() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_1419409a0

// @f4 0x1419409a0
// hkArrayBase<hkResource::Import>::getSize   hkarray.inl:41
namespace f4m_1419409b0 {
// src: PC_PDB_2019 0x1419409b0  int hkStringMap<hkTypeInfo const*,hkContainerHeapAllocator>::hkArrayBase_getSize_3() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_3() const;
};

int hkArrayBase::hkArrayBase_getSize_3() const
{
    return size;
}
}   // namespace f4m_1419409b0

// @f4 0x1419409b0
// hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>::getSize   hkstringmap.h:118
namespace f4m_1419409c0 {
// src: PC_PDB_2019 0x1419409c0  int hkStringMap<hkTypeInfo const*,hkContainerHeapAllocator>::hkStringMap_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkStringMap_getSize() const;
};

int hkArrayBase::hkStringMap_getSize() const
{
    return size;
}
}   // namespace f4m_1419409c0

// @f4 0x1419409c0
// hkPointerMap<void *,char const *,hkContainerHeapAllocator>::getValue   hkpointermap.h:257
namespace f4m_1419409d0 {
struct Table_1419409d0
{
    void** entries;   
};

void* hkPointerMap_getValue(Table_1419409d0* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_1419409d0

// @f4 0x1419409d0
// hkPointerMap<void *,char const *,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_1419409e0 {
void hkMapBase_getWithDefault();

void hkPointerMap_getWithDefault(void)
{
    hkMapBase_getWithDefault();
    return;
}
}   // namespace f4m_1419409e0

// @f4 0x1419409e0
// hkPointerMap<void *,char const *,hkContainerHeapAllocator>::isValid   hkpointermap.h:275
namespace f4m_1419409f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkPointerMap_isValid(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1419409f0

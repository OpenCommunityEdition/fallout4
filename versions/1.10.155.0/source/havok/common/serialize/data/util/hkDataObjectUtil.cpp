#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417db7f0
// hkDataObjectUtil::toResource   hkdataobjectutil.cpp:480
namespace f4m_1417db800 {
extern void* hkSingleton_s_instance;

void hkDataObjectUtil_toResourceWithRegistry(void* self, void* value, uint32_t index);

struct Provider_1417db800
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

void hkDataObjectUtil_toResource(void* self, uint32_t index)
{
    Provider_1417db800* provider = (Provider_1417db800*)hkSingleton_s_instance;
    void* value = provider->unk28();
    return hkDataObjectUtil_toResourceWithRegistry(self, value, index);
}
}   // namespace f4m_1417db800

// @f4 0x1417dbab0
// hkDataObjectUtil::toObject   hkdataobjectutil.cpp:469
namespace f4m_1417dbac0 {
typedef uint64_t (*Callback1R)(uint64_t);
extern int64_t * hkSingleton_s_instance;
extern void hkDataObjectUtil_toObjectWithRegistry(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataObjectUtil_toObject(uint64_t argument1,uint32_t argument2)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;

  value1 = hkSingleton_s_instance;
  value2 = ((Callback1R)(*(uint64_t *)(*hkSingleton_s_instance + 0x20)))((uint64_t)(hkSingleton_s_instance));
  value3 = ((Callback1R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1));
  hkDataObjectUtil_toObjectWithRegistry((uint64_t)(argument1), (uint64_t)(value3), (uint64_t)(value2), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1417dbac0

// @f4 0x1417dbc00
// hkDataObjectUtil::getBasicType   hkdataobjectutil.cpp:562
namespace f4m_1417dbc10 {
class hkTypeManager
{
public:
	struct Type;

	Type* makePointer(Type* type);
	Type* addClass(const char* name);
	Type* makeTuple(Type* type, int size);

	uint8_t unk00[0x10];
	Type* m_homogeneousClass;  // 10
	Type* m_builtInTypes[8];   // 18
};

class hkClassMember
{
public:
	enum Type {};
};

struct BasicTypeInfo
{
	uint8_t m_kind;       // 00
	uint8_t m_subType;    // 01
	uint8_t m_tupleSize;  // 02
	uint8_t pad03;        // 03
};

extern const BasicTypeInfo s_lut[];  // per hkClassMember::Type

class hkDataObjectUtil
{
public:
	static hkTypeManager::Type* getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName);
};

// src: PC_PDB_2019 0x1417dbc10
hkTypeManager::Type* hkDataObjectUtil::getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName)
{
	const BasicTypeInfo& info = s_lut[type];
	switch (info.m_kind) {
	case 1:
		return typeManager.m_builtInTypes[info.m_subType];
	case 4:
		{
			const unsigned subType = info.m_subType;
			const int tupleSize = info.m_tupleSize;
			return typeManager.makeTuple(typeManager.m_builtInTypes[subType], tupleSize);
		}
	case 5:
		if (typeName)
			return typeManager.makePointer(typeManager.addClass(typeName));
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	case 6:
		return typeManager.addClass(typeName);
	case 7:
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	default:
		return 0;
	}
}
}   // namespace f4m_1417dbc10

// @f4 0x1417dbcc0
// hkDataObjectUtil::getTypeFromMemberType   hkdataobjectutil.cpp:681
namespace f4m_1417dbcd0 {
class hkClass
{
public:
    const char* getName() const;
};
namespace hkClassMember
{
enum Type { TYPE_VOID };
}
class hkTypeManager
{
public:
    struct Type;
};
namespace hkDataObjectUtil
{
hkTypeManager::Type* getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* className, int count);
hkTypeManager::Type* getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count);
}
// src: PC_PDB_2019 0x1417dbcd0
hkTypeManager::Type* hkDataObjectUtil::getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count)
{
    hkTypeManager::Type* pType;
    if (klass)
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, klass->getName(), count);
    else
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, 0, count);
    return pType;
}
}   // namespace f4m_1417dbcd0

// @f4 0x1417dbe40
// hkDataObjectUtil::deepCopyWorld   hkdataobjectutil.cpp:693
namespace f4m_1417dbe50 {
extern char hkContainerHeapAllocator_s_alloc;

void* hkDataWorldCloner_ctor(void* local);
void hkDataWorldCloner_clone(void* context, void* object);
void hkMapBase_clearAndDeallocate(void* local, void* data);

void* hkDataObjectUtil_deepCopyWorld(void* object)
{
    uint8_t buffer[0x20];

    void* context = hkDataWorldCloner_ctor(&buffer[0x00]);
    hkDataWorldCloner_clone(context, object);

    hkMapBase_clearAndDeallocate(&buffer[0x10], &hkContainerHeapAllocator_s_alloc);

    return object;
}
}   // namespace f4m_1417dbe50

// @f4 0x1417dc1b0
// hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>   hkmap.h:215
namespace f4m_1417dc1c0 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve(void* self, const char* name, uint32_t length);

struct State_1417dc1c0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417dc1c0* hkMap_ctor(State_1417dc1c0* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace f4m_1417dc1c0

// @f4 0x1417dc1f0
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkConta   hkmap.h:215
namespace f4m_1417dc200 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_2(void* self, const char* name, uint32_t length);

struct State_1417dc200
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417dc200* hkMap_ctor_2(State_1417dc200* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve_2(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace f4m_1417dc200

// @f4 0x1417dc230
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkConta   hkmap.h:220
namespace f4m_1417dc240 {
void hkMapBase_ctor(void*);

void* hkMap_ctor_3(void* apArg1)
{
    hkMapBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_1417dc240

// @f4 0x1417dc260
// hkMap<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::hkMap<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle>,h   hkmap.h:215
namespace f4m_1417dc270 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_3(void* self, const char* name, uint32_t length);

struct State_1417dc270
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417dc270* hkMap_ctor_4(State_1417dc270* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve_3(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace f4m_1417dc270

// @f4 0x1417dc2d0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >   hkmap.cxx:33
namespace f4m_1417dc2e0 {
void hkMapBase_init(void*);

void* hkMapBase_ctor(void* apArg1)
{
    hkMapBase_init(apArg1);
    return apArg1;
}
}   // namespace f4m_1417dc2e0

// @f4 0x1417dc480
// hkDataObjectToNative::CopyInfoOut::CopyInfoOut   hkdataobjecttonative.h:59
namespace f4m_1417dc490 {
// src: PC_PDB_2019 0x1417dc490
// hkDataObjectToNative::CopyInfoOut::CopyInfoOut() (Havok hkDataObjectUtil.cpp): two empty temp-allocator arrays,
// with room reserved for 32 pointer fix-ups.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
    };
};

// src: Havok (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef typename Allocator::Allocator AllocatorType;

    void reserve(int n)
    {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(AllocatorType().get(this), this, newSize, sizeof(T));
        }
    }
};

class hkDataObjectToNative
{
public:
    // src: Havok (hkDataObjectToNative::PointerInfo), 32 bytes
    struct PointerInfo
    {
        void* addr;
        void* object;
        const char* className;
        bool isVariant;
    };

    // src: Havok (hkDataObjectToNative::Alloc)
    struct Alloc
    {
        void* addr;
        int size;
    };

    struct CopyInfoOut
    {
        CopyInfoOut();

        hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;   // 00
        hkArray<Alloc, hkContainerTempAllocator> allocs;              // 10
    };
};

hkDataObjectToNative::CopyInfoOut::CopyInfoOut()
{
    pointersOut.reserve(32);
}
}   // namespace f4m_1417dc490

// @f4 0x1417dc540
// hkArray<hkDataObjectToNative::Alloc,hkContainerTempAllocator>::~hkArray<hkDataObjectToNative::Alloc,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417dc550 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc550)

struct hkMemoryAllocator_1417dc550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417dc550 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dc550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc550*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc550<Elem_1417dc550>;
}   // namespace f4m_1417dc550

// @f4 0x1417dc5a0
// hkArray<hkDataObjectToNative::PointerInfo,hkContainerTempAllocator>::~hkArray<hkDataObjectToNative::PointerInfo,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417dc5b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc5b0)

struct hkMemoryAllocator_1417dc5b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417dc5b0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1417dc5b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc5b0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc5b0<Elem_1417dc5b0>;
}   // namespace f4m_1417dc5b0

// @f4 0x1417dc600
// hkArray<hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::~h   hkarray.inl:533
namespace f4m_1417dc610 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dc610)

struct hkMemoryAllocator_1417dc610 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417dc610 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417dc610 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417dc610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc610*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc610<Elem_1417dc610>;
}   // namespace f4m_1417dc610

// @f4 0x1417dc660
// hkArray<hkDataObject_Handle,hkContainerHeapAllocator>::~hkArray<hkDataObject_Handle,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417dc670 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc670)

struct hkMemoryAllocator_1417dc670 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417dc670 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dc670 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dc670*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dc670<Elem_1417dc670>;
}   // namespace f4m_1417dc670

// @f4 0x1417dc760
// hkRefPtr<hkPackfileData>::~hkRefPtr<hkPackfileData>   hkrefptr.inl:61
namespace f4m_1417dc770 {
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

struct hkRefPtr_1417dc770 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417dc770();
};

hkRefPtr_1417dc770::~hkRefPtr_1417dc770() {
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
}   // namespace f4m_1417dc770

// @f4 0x1417dc7c0
// hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::~hkSerializeMultiMap<hkDataObject_Handle,Co
namespace f4m_1417dc7d0 {
class Allocator_1417dc7d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_2(void* object, Allocator_1417dc7d0* allocator);

struct Object_1417dc7d0 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint8_t unk10[16];
};

void hkSerializeMultiMap_dtor(Object_1417dc7d0* buffer)
{
    Allocator_1417dc7d0* allocator = reinterpret_cast<Allocator_1417dc7d0*>(&hkContainerHeapAllocator_s_alloc);
    hkMapBase_clearAndDeallocate_2(&buffer->unk10, allocator);
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t masked = static_cast<uint32_t>(count) & 0x3fffffffu;
        uint32_t scaled = masked + (masked << 1);
        allocator->unk20(buffer->data, scaled << 3);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417dc7d0

// @f4 0x1417dc9b0
// hkDataObjectToNative::CopyInfoOut::~CopyInfoOut
namespace f4m_1417dc9c0 {
class Allocator_1417dc9c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern "C" {
    extern void* hkContainerTempAllocator_s_alloc;
}

struct CountCell_1417dc9c0 {
    int32_t value;                   
};

struct TailPart_1417dc9c0 {
    void* data;                      
    uint32_t unk;                    
    int32_t count;                   
};

struct HeadPart_1417dc9c0 {
    void* data;                      
    uint32_t unk;                    
    int32_t count;                   
};

struct DualBuffer_1417dc9c0 {
    HeadPart_1417dc9c0 head;         
    TailPart_1417dc9c0 tail;         
};

void hkDataObjectToNative_CopyInfoOut_dtor(DualBuffer_1417dc9c0* buffer)
{
    TailPart_1417dc9c0* tail = &buffer->tail;
    int32_t count2 = tail->count;
    tail->unk = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff) * 16;
        Allocator_1417dc9c0* allocator = reinterpret_cast<Allocator_1417dc9c0*>(&hkContainerTempAllocator_s_alloc);
        allocator->unk20(tail->data, bytes2);
    }
    tail->data = 0;
    tail->count = static_cast<int32_t>(0x80000000u);

    HeadPart_1417dc9c0* head = &buffer->head;
    int32_t count1 = head->count;
    head->unk = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        Allocator_1417dc9c0* allocator = reinterpret_cast<Allocator_1417dc9c0*>(&hkContainerTempAllocator_s_alloc);
        allocator->unk20(head->data, bytes1);
    }
    CountCell_1417dc9c0* countCell = reinterpret_cast<CountCell_1417dc9c0*>(&head->count);
    countCell->value = static_cast<int32_t>(0x80000000u);
    head->data = 0;
}
}   // namespace f4m_1417dc9c0

// @f4 0x1417dca50
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::operator new   hkmap.h:208
namespace f4m_1417dca60 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417dca60

// @f4 0x1417dca90
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::operator new   hkmap.h:57
namespace f4m_1417dcaa0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkMapBase_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417dcaa0

// @f4 0x1417dcad0
// hkObjectResource::operator new   hkobjectresource.h:20
namespace f4m_1417dcae0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkObjectResource_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417dcae0

// @f4 0x1417dcb00
// hkPackfileData::operator new   hkpackfiledata.h:21
namespace f4m_1417dcb10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkPackfileData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417dcb10

// @f4 0x1417dcb40
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::operator delete   hkmap.h:208
namespace f4m_1417dcb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMap_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417dcb50

// @f4 0x1417dcb90
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::operator delete   hkmap.h:57
namespace f4m_1417dcba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMapBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417dcba0

// @f4 0x1417dcbd0
// hkRefPtr<hkPackfileData>::operator=   hkrefptr.inl:109
namespace f4m_1417dcbe0 {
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

class Obj_1417dcbe0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417dcbe0
template <>
void hkRefPtr<Obj_1417dcbe0>::operator=(Obj_1417dcbe0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417dcbe0

// @f4 0x1417dccd0
// hkDataObject::operator[]   hkdataobject.inl:154
namespace f4m_1417dcce0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};


void* hkDataObject_op_at(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf3(apArg2);
    return apArg2;
}
}   // namespace f4m_1417dcce0

// @f4 0x1417dcd60
// hkArrayBase<hkDataObjectToNative::Alloc>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417dcd70 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcd70)

struct hkMemoryAllocator_1417dcd70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417dcd70 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417dcd70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417dcd70& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417dcd70<Elem_1417dcd70>;
}   // namespace f4m_1417dcd70

// @f4 0x1417dcdc0
// hkArrayBase<hkDataObjectToNative::PointerInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417dcdd0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcdd0)

struct hkMemoryAllocator_1417dcdd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417dcdd0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1417dcdd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417dcdd0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417dcdd0<Elem_1417dcdd0>;
}   // namespace f4m_1417dcdd0

// @f4 0x1417dce20
// hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::Value>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417dce30 {
// src: PC_PDB_2019 0x1417dce30

struct hkMemoryAllocator_1417dce30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1417dce30 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1417dce30(hkArrayBase_1417dce30* self, hkMemoryAllocator_1417dce30* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1417dce30

// @f4 0x1417dce70
// hkArrayBase<hkDataObject_Handle>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417dce80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dce80)

struct hkMemoryAllocator_1417dce80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417dce80 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1417dce80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417dce80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417dce80<Elem_1417dce80>;
}   // namespace f4m_1417dce80

// @f4 0x1417dced0
// hkArrayBase<hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::Value>::_expandOne   hkarray.inl:361
namespace f4m_1417dcee0 {
struct PointerArray_1417dd0a0;

struct Object_1417dcee0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint32_t unk10;                      
    uint32_t unk14;                      
};

struct Table_1417dcee0
{
    Object_1417dcee0* entries;            
    int32_t size;                        
    uint32_t capacityBits;               
};
void hkArrayUtil_reserveMore(void*,PointerArray_1417dd0a0*,uint32_t);

Object_1417dcee0* hkArrayBase_expandOne(Table_1417dcee0* table, void* lock)
{
    if (table->size == (int32_t)(table->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PointerArray_1417dd0a0*)table, 0x18);

    Object_1417dcee0* slot = &table->entries[table->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    return &table->entries[table->size++];
}
}   // namespace f4m_1417dcee0

// @f4 0x1417dcf30
// hkArrayBase<hkPackfileData::Chunk>::_pushBack   hkarray.inl:274
namespace f4m_1417dcf40 {
// addr: 0x1417dcf40
// src: reasoned name -- Havok array push-back for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Pair16_1417dcf40
{
    uint64_t first;
    uint64_t second;
};

struct hkArray_1417dcf40
{
    Pair16_1417dcf40* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayBase_pushBack(hkArray_1417dcf40* array, hkMemoryAllocator& allocator, const Pair16_1417dcf40* value)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Pair16_1417dcf40));

    Pair16_1417dcf40* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace f4m_1417dcf40

// @f4 0x1417dcf90
// hkArrayBase<hkDataObject_Handle>::_pushBack   hkarray.inl:274
namespace f4m_1417dcfa0 {
struct PointerArray_1417dd0a0;

struct TwoQwordEntry_1417dcfa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_1417dcfa0
{
    TwoQwordEntry_1417dcfa0* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray_1417dd0a0*,uint32_t);

void hkArrayBase_pushBack_2(TwoQwordEntryArray_1417dcfa0* array, void* lock, const TwoQwordEntry_1417dcfa0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PointerArray_1417dd0a0*)array, 0x10);

    TwoQwordEntry_1417dcfa0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417dcfa0

// @f4 0x1417dcff0
// hkArrayBase<hkDataObjectToNative::PointerInfo>::_reserve   hkarray.inl:76
namespace f4m_1417dd000 {
struct HashSlot_1417dd000
{
    uint32_t value;
};

struct HashTable_1417dd000
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1417dd000* slot, void* key, HashTable_1417dd000* table, int capacity, int mode);

HashSlot_1417dd000* hkArrayBase_reserve(HashTable_1417dd000* table, HashSlot_1417dd000* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417dd000

// @f4 0x1417dd040
// Copier::abortDeepCopy   hkdataobjectutil.cpp:329
namespace f4m_1417dd050 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkMapBase_clear(void*);
void hkSerializeMultiMap_clear(void*, void*);

void* Copier_abortDeepCopy(Object* apArg1, Object2* apArg2)
{
    hkSerializeMultiMap_clear(&apArg1->m10, apArg2);
    apArg1->m8 = 0;
    hkMapBase_clear(&apArg1->m38);
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1417dd050

// @f4 0x1417dd090
// hkPackfileData::addAllocation   hkpackfiledata.h:69
namespace f4m_1417dd0a0 {
struct PointerArray_1417dd0a0 {
    uint64_t* data;               
    uint32_t count;               
    uint32_t capacityBits;        
};

struct Owner_1417dd0a0 {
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
    PointerArray_1417dd0a0 array; 
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PointerArray_1417dd0a0* array, uint32_t allocatorTag);

void hkPackfileData_addAllocation(Owner_1417dd0a0* owner, uint64_t value)
{
    PointerArray_1417dd0a0* array = &owner->array;

    if (array->count == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->count] = value;
    array->count++;
}
}   // namespace f4m_1417dd0a0

// @f4 0x1417dd0e0
// hkPackfileData::addChunk   hkpackfiledata.h:75
namespace f4m_1417dd0f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        ::new (static_cast<void*>(m_data + m_size)) T(t);
        m_size++;
    }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
enum HK_MEMORY_CLASS { HK_MEMORY_CLASS_BASE };
class hkPackfileData {
public:
    struct Chunk {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };
    void addChunk(void* p, int n, HK_MEMORY_CLASS c);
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
    uint64_t unk58;
    uint64_t unk60;
    hkArray<Chunk, hkContainerHeapAllocator> m_memory;   // 68
};

// src: PC_PDB_2019 0x1417dd0f0
void hkPackfileData::addChunk(void* p, int n, HK_MEMORY_CLASS c) {
    m_memory._pushBack(hkContainerHeapAllocator::get(), Chunk(p, n, c));
}
}   // namespace f4m_1417dd0f0

// @f4 0x1417dd150
// hkDataObject_Value::asArray   hkdataobject.inl:215
namespace f4m_1417dd160 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataObject_Value_asArray(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417dd160

// @f4 0x1417dd1f0
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::clear   hkmap.cxx:56
namespace f4m_1417dd200 {
void hkMapBase_clear_2(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417dd200

// @f4 0x1417dd220
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::clear   hkmap.cxx:56
namespace f4m_1417dd230 {
void hkMapBase_clear_3(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x20;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417dd230

// @f4 0x1417dd250
// hkMapBase<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle> >::clear   hkmap.cxx:56
namespace f4m_1417dd260 {
void hkMapBase_clear(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x28;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417dd260

// @f4 0x1417dd280
// hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::clear   hkserializemultimap.inl:68
namespace f4m_1417dd290 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m20; // +0x20
};

void hkMapBase_clear_2(void*);

void hkSerializeMultiMap_clear(Object* apArg1)
{
    apArg1->m8 = 0;
    hkMapBase_clear_2(&apArg1->m10);
    apArg1->m20 = 0xffffffff;
}
}   // namespace f4m_1417dd290

// @f4 0x1417dd2b0
// hkArray<hkDataObjectToNative::Alloc,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417dd2c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd2c0)

struct hkMemoryAllocator_1417dd2c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417dd2c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dd2c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd2c0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd2c0<Elem_1417dd2c0>;
}   // namespace f4m_1417dd2c0

// @f4 0x1417dd310
// hkArray<hkDataObjectToNative::PointerInfo,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417dd320 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd320)

struct hkMemoryAllocator_1417dd320 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417dd320 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1417dd320 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd320*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd320<Elem_1417dd320>;
}   // namespace f4m_1417dd320

// @f4 0x1417dd370
// hkArray<hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::cl   hkarray.h:343
namespace f4m_1417dd380 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dd380)

struct hkMemoryAllocator_1417dd380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417dd380 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417dd380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417dd380() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd380*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd380<Elem_1417dd380>;
}   // namespace f4m_1417dd380

// @f4 0x1417dd3d0
// hkArray<hkDataObject_Handle,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417dd3e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd3e0)

struct hkMemoryAllocator_1417dd3e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417dd3e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417dd3e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417dd3e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417dd3e0<Elem_1417dd3e0>;
}   // namespace f4m_1417dd3e0

// @f4 0x1417dd430
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate   hkmap.cxx:67
namespace f4m_1417dd440 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h, Common/Serialize/Data/hkDataObjectDeclarations.h

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1417dd440
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clear (src: PDB 1.10.155)
void hkMapBase_clear_2(hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >* map);

// src: PC_PDB_2019 0x1417dd440 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkMapBase_clear_2(this);
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace f4m_1417dd440

// @f4 0x1417dd490
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate   hkmap.cxx:67
namespace f4m_1417dd4a0 {
struct Writer_1417dd4a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void Append(void* data, uint32_t size);
};

struct Buffer_1417dd4a0 {
    void* data;
    uint32_t flags;
    int count;
};

void hkMapBase_clear_3(Buffer_1417dd4a0* buffer);

void hkMapBase_clearAndDeallocate(Buffer_1417dd4a0* buffer, Writer_1417dd4a0* writer)
{
    hkMapBase_clear_3(buffer);

    if ((buffer->flags & 0x80000000) == 0) {
        uint32_t elementCount = (uint32_t)buffer->count;
        ++elementCount;
        writer->Append(buffer->data, elementCount << 5);
    }

    buffer->count = -1;
    buffer->data = 0;
    buffer->flags = 0;
}
}   // namespace f4m_1417dd4a0

// @f4 0x1417dd4e0
// hkMapBase<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate   hkmap.cxx:67
namespace f4m_1417dd4f0 {
struct BuilderState_1417dd4f0
{
    void* buffer;                   
    uint32_t flags;                 
    int32_t count;                  
};

struct Sink_1417dd4f0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* buffer, uint32_t bytes) = 0;
};

void hkMapBase_clear(BuilderState_1417dd4f0* state, Sink_1417dd4f0* sink);

void hkMapBase_clearAndDeallocate_3(BuilderState_1417dd4f0* state, Sink_1417dd4f0* sink)
{
    hkMapBase_clear(state, sink);

    if (!(state->flags & 0x80000000))
    {
        uint32_t bytes = ((uint32_t)state->count + 1) * 40u;
        sink->unk10(state->buffer, bytes);
    }

    state->count = -1;
    state->buffer = 0;
    state->flags = 0;
}
}   // namespace f4m_1417dd4f0

// @f4 0x1417dd8d0
// hkArray<hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::ex   hkarray.h:351
namespace f4m_1417dd8e0 {
struct PointerArray_1417dd0a0;

struct Object_1417dd8e0 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint32_t unk10;     
    uint32_t unk14;     
};

struct EntryArray_1417dd8e0 {
    Object_1417dd8e0* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PointerArray_1417dd0a0*,uint32_t);

Object_1417dd8e0* hkArray_expandOne(EntryArray_1417dd8e0* array)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PointerArray_1417dd0a0*)array, 0x18);

    Object_1417dd8e0* slot = &array->items[array->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    Object_1417dd8e0* result = &array->items[array->size];
    ++array->size;
    return result;
}
}   // namespace f4m_1417dd8e0

// @f4 0x1417dd940
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::findKey   hkmap.cxx:149
namespace f4m_1417dd950 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd950
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace f4m_1417dd950

// @f4 0x1417dd9a0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::findKey   hkmap.cxx:149
namespace f4m_1417dd9b0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace f4m_1417dd9b0

// @f4 0x1417dda00
// hkMapBase<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle> >::findKey   hkmap.cxx:149
namespace f4m_1417dda10 {
struct Slot_1417dda10 {
    uint64_t key0;      
    uint64_t key1;      
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
};

struct HashTable_1417dda10 {
    Slot_1417dda10* slots;  
    uint32_t unk08;         
    int32_t mask;           
};

struct Key_1417dda10 {
    uint64_t key0;  
    uint64_t key1;  
};

int64_t hkMapBase_findKey(HashTable_1417dda10* table, const Key_1417dda10* key)
{
    int32_t mask = table->mask;
    if (mask > 0) {
        uint64_t first = key->key0;
        Slot_1417dda10* slots = table->slots;
        uint32_t index = (uint32_t)(first >> 4) * 0x9E3779B1u & (uint32_t)mask;
        while (slots[index].key0 != (uint64_t)-1) {
            Slot_1417dda10* slot = &slots[index];
            if (slot->key0 == first && slot->key1 == key->key1)
                return index;
            index = (index + 1) & (uint32_t)mask;
        }
    }
    return mask + 1;
}
}   // namespace f4m_1417dda10

// @f4 0x1417dda60
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::findOrInsertKey   hkmap.h:248
namespace f4m_1417dda70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataObject_Handle
{
    uint64_t data[2];
};

class hkMemoryAllocator;
class Dummy;
struct hkContainerHeapAllocator;

template <typename Key>
struct hkMapOperations;

template <typename Key, typename Value, typename Operations>
class hkMapBase
{
public:
    Dummy* findOrInsertKey(hkMemoryAllocator& allocator, hkDataObject_Handle key, hkDataObject_Handle def);
};

template <typename Key, typename Value, typename Operations, typename Allocator>
class hkMap : public hkMapBase<Key, Value, Operations>
{
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

Dummy* hkMap_findOrInsertKey(hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>* const object, hkDataObject_Handle key, hkDataObject_Handle def)
{
    hkDataObject_Handle keyCopy = key;
    hkDataObject_Handle defCopy = def;
    return object->hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey((hkMemoryAllocator&)hkContainerHeapAllocator_s_alloc, keyCopy, defCopy);
}
}   // namespace f4m_1417dda70

// @f4 0x1417dda90
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::findOrInsertKey   hkmap.cxx:167
namespace f4m_1417ddaa0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ddaa0
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle def);
}   // namespace f4m_1417ddaa0

// @f4 0x1417dde30
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::get   hkmap.cxx:200
namespace f4m_1417dde40 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417dde40
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::get(hkDataObject_Handle key, hkDataObject_Handle* out) const;
}   // namespace f4m_1417dde40

// @f4 0x1417ddf10
// hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::getFirstIndex   hkserializemultimap.inl:27
namespace f4m_1417ddf20 {
// src: PC_PDB_2019 0x1417ddf20

struct hkDataObject_Handle
{
    void* p0; // 0x00
    void* p1; // 0x08
};

class hkMap
{
public:
    void* m_table[2]; // 0x00
};

class hkSerializeMultiMap
{
public:
    void* m_valueChain[2]; // 0x00
    hkMap m_indexMap;      // 0x10
};

extern "C" int hkMapBase_getWithDefault(const void*, hkDataObject_Handle, int);

extern "C" int hkSerializeMultiMap_getFirstIndex(const hkSerializeMultiMap* self, hkDataObject_Handle k)
{
    return hkMapBase_getWithDefault(&self->m_indexMap, k, -1);
}
}   // namespace f4m_1417ddf20

// @f4 0x1417ddf40
// hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417ddf50 {
class hkMemoryAllocator;

// The container heap allocator object.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hkDataObject_Handle {
    void* p0;
};

namespace Copier {
    struct PointerPatch {
        void* p0;
    };
}

template <class K>
struct hkMapOperations {
};

struct hkContainerHeapAllocator {
};

template <class K, class V, class Ops, class Allocator>
class hkMap {
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class T>
class hkContainerArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
};

template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        K key;
        V value;
        int next;

        Value() : next(-1) {}
    };

protected:
    int getFreeIndex();

public:
    hkContainerArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
};

// Takes a value slot from the free chain, or appends a new empty one.
// src: PC_PDB_2019 0x1417ddf50
template <>
int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain.m_data[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    if (index == m_valueChain.getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &m_valueChain, sizeof(Value));
    new (m_valueChain.m_data + m_valueChain.m_size) Value();
    m_valueChain.m_size++;
    return index;
}
}   // namespace f4m_1417ddf50

// @f4 0x1417de1f0
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::getWithDefault   hkmap.cxx:212
namespace f4m_1417de200 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1417de200
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::getWithDefault(
    hkDataObject_Handle key, int def) const;
}   // namespace f4m_1417de200

// @f4 0x1417de280
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::getWithDefault   hkmap.cxx:212
namespace f4m_1417de290 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1417de290
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkDataObject_Handle hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::getWithDefault(
    hkDataObject_Handle key, hkDataObject_Handle def) const;
}   // namespace f4m_1417de290

// @f4 0x1417de340
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::hasKey   hkmap.h:125
namespace f4m_1417de350 {
struct QueryContext_1417de350
{
    uint64_t unk00;        
    uint32_t unk08;        
    int32_t limit;         
};

extern "C" int hkMapBase_findKey_2(QueryContext_1417de350* context, void* data);

bool* hkMapBase_hasKey(QueryContext_1417de350* context, bool* output, const void* data)
{
    __m128 scratch = _mm_loadu_ps((const float*)data);
    int value = hkMapBase_findKey_2(context, &scratch);
    *output = value <= context->limit;
    return output;
}
}   // namespace f4m_1417de350

// @f4 0x1417de3e0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::init   hkmap.cxx:39
namespace f4m_1417de3f0 {
struct Slot_1417de3f0 {
    uint64_t unk00;             
    uint8_t unk08[0x18];        
};

struct Table_1417de3f0 {
    Slot_1417de3f0* slots;      
    uint32_t unk08;             
    uint32_t unk0c;             
};

void hkMapBase_init(Table_1417de3f0* table, Slot_1417de3f0* slots, uint32_t byteSize)
{
    uint32_t count = byteSize >> 5;
    table->slots = slots;
    table->unk08 = 0x80000000;
    uint64_t remaining = count;
    table->unk0c = count - 1;
    if ((int32_t)count > 0)
    {
        uint64_t index = 0;
        do {
            table->slots[index].unk00 = ~0ull;
            ++index;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_1417de3f0

// @f4 0x1417de430
// hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::insert   hkmap.h:237
namespace f4m_1417de440 {
// src: PC_PDB_2019 0x1417de440

struct hkDataObject_Handle
{
    void* p0; // 0x00
    void* p1; // 0x08
};

extern char hkContainerHeapAllocator_s_alloc;

extern "C" unsigned int hkMapBase_insert(const void*, void*, hkDataObject_Handle, int);

extern "C" unsigned int hkMap_insert(const void* self, hkDataObject_Handle key, int val)
{
    return hkMapBase_insert(self, &hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace f4m_1417de440

// @f4 0x1417de460
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::insert   hkmap.h:237
namespace f4m_1417de470 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};


template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // Inserts or overwrites key; true when key was new.
    // src: PC_PDB_2019 0x1417de470
    hkBool32 insert(KEY key, VAL val)
    {
        return ParentType::insert(Allocator::get(this), key, val);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::insert(hkDataObject_Handle key, hkDataObject_Handle val);
}   // namespace f4m_1417de470

// @f4 0x1417de490
// hkMap<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::insert   hkmap.h:237
namespace f4m_1417de4a0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator {
public:
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename K> struct hkMapOperations {};

struct hkVariant { void* m_object; void* m_class; };
struct hkDataObject_Handle { void* p0; void* p1; };
namespace Copier {
struct LiveObjectInfo { hkVariant m_variant; int m_refCount; int m_size; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K, typename V, typename Ops, typename A>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    unsigned int insert(K key, V val);
};

// src: PC_PDB_2019 0x1417de4a0
template <>
unsigned int hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::insert(hkDataObject_Handle key, Copier::LiveObjectInfo val)
{
    return hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::insert(hkContainerHeapAllocator::get(), key, val);
}
}   // namespace f4m_1417de4a0

// @f4 0x1417de4d0
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::insert   hkmap.cxx:87
namespace f4m_1417de4e0 {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename T> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);


public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de4e0
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace f4m_1417de4e0

// @f4 0x1417de5b0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::insert   hkmap.cxx:87
namespace f4m_1417de5c0 {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename T> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);


public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de5c0
template <>
unsigned int hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace f4m_1417de5c0

// @f4 0x1417de690
// hkMapBase<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle> >::insert   hkmap.cxx:87
namespace f4m_1417de6a0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

class hkClass;

class Copier
{
public:
    struct LiveObjectInfo
    {
        void* m_object;
        const hkClass* m_class;
        hkUlong m_userData;
    };
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Inserts or overwrites key; returns whether the key was new.
    // src: PC_PDB_2019 0x1417de6a0
    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        hkBool32 isNewKey = true;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                isNewKey = false;
                break;
            }
        }

        m_numElems += isNewKey;

        m_elem[i].key = key;
        m_elem[i].val = val;
        return isNewKey;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkUint32 hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, Copier::LiveObjectInfo val);
}   // namespace f4m_1417de6a0

// @f4 0x1417de7a0
// hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417de7b0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417de7b0
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkBool
{
public:
    char m_bool;
};

class Copier
{
public:
    struct PointerPatch
    {
        void*  m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
};

template hkBool32 hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::insert(hkDataObject_Handle k, const Copier::PointerPatch& v);
}   // namespace f4m_1417de7b0

// @f4 0x1417de860
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::isOk   hkmap.cxx:371
namespace f4m_1417de870 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x1417de870
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
                while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                {
                    j = (j + 1) & m_hashMod;
                }
            }
        }
        return true;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::isOk() const;
}   // namespace f4m_1417de870

// @f4 0x1417de8f0
// Copier::isReferencedObject   hkdataobjectutil.cpp:115
namespace f4m_1417de900 {
extern uint8_t hkReferencedObjectClass_f[];
extern uint64_t hkClass_isSuperClass(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClass_hasVtable(uint64_t, uint64_t);

uint64_t Copier_isReferencedObject(uint64_t argument1,uint64_t argument2)
{
  char *value1;
  uint8_t buffer18 [8];
  uint8_t buffer20 [8];

  value1 = (char *)hkClass_hasVtable((uint64_t)(argument2), (uint64_t)(buffer18));
  if (*value1 != '\0') {
    value1 = (char *)hkClass_isSuperClass((uint64_t)(hkReferencedObjectClass_f), (uint64_t)(buffer20), (uint64_t)(argument2));
    if (*value1 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_1417de900

// @f4 0x1417deac0
// Copier::postFinishObjects   hkdataobjectutil.cpp:284
namespace f4m_1417dead0 {
typedef void (*Callback1V)(uint64_t);
extern uint64_t hkClass_getAttribute(uint64_t, uint64_t);

void Copier_postFinishObjects(int64_t argument1)
{
  uint64_t value1;
  uint64_t *value2;
  uint64_t *value3;

  value3 = *(uint64_t **)(argument1 + 0x58);
  if (value3 < value3 + (int64_t)*(int *)(argument1 + 0x60) * 2) {
    do {
      value1 = *value3;
      value2 = (uint64_t *)hkClass_getAttribute((uint64_t)(value3[1]), (uint64_t)("hk.PostFinish"));
      ((Callback1V)(*(uint64_t *)*value2))((uint64_t)(value1));
      value3 = value3 + 2;
    } while (value3 < (uint64_t *)
                      ((int64_t)*(int *)(argument1 + 0x60) * 0x10 + *(int64_t *)(argument1 + 0x58)));
  }
  return;
}
}   // namespace f4m_1417dead0

// @f4 0x1417deb30
// Copier::processPointersAndAllocations   hkdataobjectutil.cpp:300
namespace f4m_1417deb40 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Util/hkDataObjectUtil.cpp

class hkClassNameRegistry;
class hkPackfileData;

// hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
    hkBool32 operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    hkBool32 operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

template <>
struct hkMapOperations<hkDataObject_Handle>
{
    inline static unsigned hash(hkDataObject_Handle key, unsigned mod) { return unsigned(((hkUlong(key.p0) >> 4) * 2654435761U) & (unsigned)(-1)) & mod; }
    inline static void invalidate(hkDataObject_Handle& key) { key.p0 = (void*)(hkUlong)(-1); key.p1 = (void*)(hkUlong)(-1); }
    inline static hkBool32 isValid(hkDataObject_Handle key) { return key.p0 != (void*)(hkUlong)(-1); }
    inline static hkBool32 equal(hkDataObject_Handle key0, hkDataObject_Handle key1) { return key0 == key1; }
};

// hkSerializeMultiMap.h (declarations only)
template <typename KeyType, typename ItemType, typename IndexMapType>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkCachedHashMap.h, hkStringMap.h (declarations only)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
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

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkResource.h, hkPackfileData.h (the members this function touches)
class hkResource : public hkReferencedObject
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
    };
};

class hkPackfileData : public hkResource
{
public:
    void addAllocation(void* p) { m_memory.pushBack(p); }
    void addChunk(void* p, int n, HK_MEMORY_CLASS c) { m_chunks.pushBack(Chunk(p, n, c)); }

protected:
    struct Chunk
    {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        Chunk() {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };

    typedef hkPointerMap<void*, const char*> TrackedObjectMap;
    typedef hkStringMap<const void*> TrackedTypeMap;

    void* m_topLevelObject;
    char* m_name;
    TrackedObjectMap m_trackedObjects;
    mutable TrackedTypeMap m_trackedTypes;
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;
    hkBool32 m_destructorsEnabled;
    hkArray<void*> m_memory;
    hkArray<Chunk> m_chunks;
    hkArray<Export> m_exports;
    hkArray<Import> m_imports;
    hkArray<hkVariant> m_postFinishObjects;
};

// hkDataObjectToNative.h
class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject_Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;
    };

    struct CopyInfoOut
    {
        hkArray<PointerInfo>::Temp pointersOut;
        hkArray<Alloc>::Temp allocs;
    };
};

struct Copier
{
    struct LiveObjectInfo
    {
        hkVariant m_variant;
        int m_refCount;
        int m_size;
    };

    struct PointerPatch
    {
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    typedef hkMap<hkDataObject_Handle, int> IndexMapType;
    typedef hkMap<hkDataObject_Handle, LiveObjectInfo> LiveObjectInfoFromHandle;

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch, IndexMapType> m_pointerPatchesFromHandle;
    LiveObjectInfoFromHandle m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;

    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    hkBool32 m_allocatedOnHeap;
    hkBool32 m_destroyOnCopy;

    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& infoOut);
};

hkResult Copier::processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& infoOut)
{
    // remember any allocations
    for (int i = 0; i < infoOut.allocs.getSize(); ++i)
    {
        const hkDataObjectToNative::Alloc& alloc = infoOut.allocs[i];
        if (alloc.m_size != -1)
        {
            m_trackedData->addChunk(alloc.m_addr, alloc.m_size, HK_MEMORY_CLASS_SERIALIZE);
        }
        else
        {
            m_trackedData->addAllocation(alloc.m_addr);
        }
    }

    // handle any pointers
    for (int i = 0; i < infoOut.pointersOut.getSize(); ++i)
    {
        const hkDataObjectToNative::PointerInfo& info = infoOut.pointersOut[i];
        PointerPatch patch = { info.m_addr, info.m_isVariant, info.m_isOwning };
        if (resolvePointer(patch, info.m_handle) == HK_FAILURE)
        {
            return HK_FAILURE; // circular ref
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417deb40

// @f4 0x1417dec90
// hkArray<void *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417deca0 {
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
}   // namespace f4m_1417deca0

// @f4 0x1417decf0
// hkArray<hkPackfileData::Chunk,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417ded00 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_pushBack_2(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_1417ded00

// @f4 0x1417ded50
// hkArray<hkDataObject_Handle,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417ded60 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_pushBack_3(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_1417ded60

// @f4 0x1417dedb0
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::remove   hkmap.cxx:236
namespace f4m_1417dedc0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417dedc0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::remove(Dummy* it);
}   // namespace f4m_1417dedc0

// @f4 0x1417deed0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::remove   hkmap.cxx:304
namespace f4m_1417deee0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h, Common/Serialize/Data/hkDataObjectDeclarations.h

typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    typedef class Dummy* Iterator;

    hkBool isValid(Iterator it) const;
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const;
    // src: PC_PDB_2019 0x1417def40
    void remove(Iterator it);
    // src: PC_PDB_2019 0x1417deee0
    hkResult remove(KEY key);

protected:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <typename KEY, typename VAL, typename OPS>
inline hkBool hkMapBase<KEY, VAL, OPS>::isValid(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return i <= m_hashMod;
}

// src: PC_PDB_2019 0x1417deee0 (function name)
template <typename KEY, typename VAL, typename OPS>
hkResult hkMapBase<KEY, VAL, OPS>::remove(KEY key)
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::remove(
    hkDataObject_Handle key);
}   // namespace f4m_1417deee0

// @f4 0x1417def30
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::remove   hkmap.cxx:236
namespace f4m_1417def40 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417def40
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::remove(Dummy* it);
}   // namespace f4m_1417def40

// @f4 0x1417df050
// hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator> >::removeKey   hkserializemultimap.inl:147
namespace f4m_1417df060 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef Dummy* Iterator;

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef typename hkMapBase<KEY, VAL, OPS>::Iterator Iterator;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Removes key and every value chained to it; the chain goes onto the free list.
    // src: PC_PDB_2019 0x1417df060
    void removeKey(K key)
    {
        typename M::Iterator it = m_indexMap.findKey(key);
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_valueChain[last].next != -1)
            {
                last = m_valueChain[last].next;
            }
            m_valueChain[last].next = m_freeChainStart;
            m_freeChainStart = index;
        }
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkBool
{
public:
    char m_bool;
};

class Copier
{
public:
    struct PointerPatch
    {
        void*  m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
};

template void hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::removeKey(hkDataObject_Handle key);
}   // namespace f4m_1417df060

// @f4 0x1417df0f0
// hkArray<hkDataObjectToNative::PointerInfo,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1417df100 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417df100 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_1417df100 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417df100
template <>
hkResult hkArray<Elem_1417df100, Alloc_1417df100>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417df100::get(), this, newCap, static_cast<int>(sizeof(Elem_1417df100)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417df100

// @f4 0x1417df180
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::reserve   hkmap.cxx:316
namespace f4m_1417df190 {
// src: PC_PDB_2019 0x1417df190
// Reserves map space by doubling a starting capacity of eight until it covers twice
// the requested element count, then resizes the table through the helper.

struct Allocator
{
    char unused[8];
};

struct Map
{
    char unused[16];
};

extern void hkMapBase_resizeTable(Map* self, int* result, Allocator* alloc, int capacity);

void hkMapBase_reserve(Map* self, Allocator* alloc, int numElements)
{
    int wanted = numElements + numElements;
    int capacity = 8;
    if (wanted > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < wanted);
    }
    int result;
    hkMapBase_resizeTable(self, &result, alloc, capacity);
}
}   // namespace f4m_1417df190

// @f4 0x1417df1b0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::reserve   hkmap.cxx:316
namespace f4m_1417df1c0 {
// hkMapBase: open-addressing hash map; reserve grows the table so that it can hold the
// requested number of elements without rehashing.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void  blockFree(void* p) = 0;
};

struct hkResult
{
    enum Result { RESULT_SUCCESS = 0, RESULT_FAILURE = 1 };

    int m_result;
};

struct hkDataObject_Handle
{
    void* m_object;
    void* m_owner;
};

template <typename T>
struct hkMapOperations
{
    static unsigned int hash(const T& key);
    static bool equal(const T& a, const T& b);
};

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    struct Pair
    {
        KEY   m_key;
        VALUE m_value;
    };

    void reserve(hkMemoryAllocator& alloc, int numElements);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newSize);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

// src: PC_PDB_2019 0x1417df1c0
template <typename KEY, typename VALUE, typename OPS>
void hkMapBase<KEY, VALUE, OPS>::reserve(hkMemoryAllocator& alloc, int numElements)
{
    numElements *= 2;

    int newSize = 8;
    while (newSize < numElements)
        newSize *= 2;

    resizeTable(alloc, newSize);
}

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle,
                        hkMapOperations<hkDataObject_Handle> >::reserve(hkMemoryAllocator&, int);
}   // namespace f4m_1417df1c0

// @f4 0x1417df1e0
// hkMapBase<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle> >::reserve   hkmap.cxx:316
namespace f4m_1417df1f0 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkDataObject_Handle { void* p0; void* p1; };
namespace Copier { struct LiveObjectInfo; }
template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
class hkMapBase {
public:
    enum { s_minimumCapacity = 8 };
    void reserve(hkMemoryAllocator& alloc, int numElements);
protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);
};
typedef hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> > LiveMap;

// src: PC_PDB_2019 0x1417df1f0
template <>
void LiveMap::reserve(hkMemoryAllocator& alloc, int numElements) {
    int minCap = numElements * 2;
    int cap = s_minimumCapacity;
    while (cap < minCap)
        cap *= 2;
    resizeTable(alloc, cap);
}
}   // namespace f4m_1417df1f0

// @f4 0x1417df210
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::resizeTable   hkmap.cxx:328
namespace f4m_1417df220 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df220
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1417df220

// @f4 0x1417df330
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::resizeTable   hkmap.cxx:328
namespace f4m_1417df340 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df340
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1417df340

// @f4 0x1417df450
// hkMapBase<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle> >::resizeTable   hkmap.cxx:328
namespace f4m_1417df460 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

class hkClass;

class Copier
{
public:
    struct LiveObjectInfo
    {
        void* m_object;
        const hkClass* m_class;
        hkUlong m_userData;
    };
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df460
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1417df460

// @f4 0x1417df590
// Copier::resolvePointer   hkdataobjectutil.cpp:153
namespace f4m_1417df5a0 {
struct hkDataObject_Handle {
    void *p0, *p1;
    bool operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
};
class Dummy;
extern Dummy* hkMapBase_findKey(void*, hkDataObject_Handle);
extern int hkSerializeMultiMap_getFirstIndex(void*, hkDataObject_Handle);
extern unsigned hkSerializeMultiMap_insert(void*, hkDataObject_Handle, const void*);
struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    void* m_classReg;
    void* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
};

// src: PC_PDB_2019 0x1417df5a0
hkResult Copier::resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle) {
    if (m_allocatedOnHeap && patch.m_isOwning && m_copyStack.indexOf(handle) != -1) return HK_FAILURE;
    int index = int(hkLong(hkMapBase_findKey(&m_liveInfoFromHandle, handle)));
    if (index <= m_liveInfoFromHandle.mask) {
        LiveObjectInfo info = m_liveInfoFromHandle.entries[index].value;
        hkVariant* dest = static_cast<hkVariant*>(patch.m_addr);
        if (patch.m_isVariant) *dest = info.m_variant;
        else *static_cast<void**>(patch.m_addr) = info.m_variant.m_object;
        info.m_refCount += patch.m_isOwning;
        m_liveInfoFromHandle.entries[index].value = info;
    } else {
        if (hkSerializeMultiMap_getFirstIndex(&m_pointerPatchesFromHandle, handle) == -1) {
            if (patch.m_isOwning) m_todos.pushBack(handle);
        } else if (patch.m_isOwning) {
            int i = hkSerializeMultiMap_getFirstIndex(&m_pointerPatchesFromHandle, handle);
            for (; i != -1; i=m_pointerPatchesFromHandle.nodes[i].next)
                if (m_pointerPatchesFromHandle.nodes[i].value.m_isOwning) break;
            if (i == -1) m_todos.pushBack(handle);
        }
        hkSerializeMultiMap_insert(&m_pointerPatchesFromHandle, handle, &patch);
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417df5a0

// @f4 0x1417df7c0
// hkRefPtr<hkPackfileData>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1417df7d0 {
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

struct Obj_1417df7d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417df7d0
template <>
void hkRefPtr<Obj_1417df7d0>::setAndDontIncrementRefCount(Obj_1417df7d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417df7d0

// @f4 0x1417df900
// Copier::toObject   hkdataobjectutil.cpp:418
namespace f4m_1417df910 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct Allocator_1417df910 {
    virtual void* unk00_1417df910();
    virtual void* allocate_1417df910(uint32_t size);
};

struct ThreadData_1417df910 {
    uint8_t unk00[0x58];              
    Allocator_1417df910* allocator;   
};

struct CountedObject_1417df910 {
    virtual void unk00_1417df910();
    virtual void unk08_1417df910();
    virtual void unk10_1417df910();
    virtual void release_1417df910();

    union {
        uint32_t value;               
        struct {
            uint16_t strong;          
            uint16_t weak;            
        };
    } refCount;                       
    uint8_t unk0c[0x44];              
    uint32_t unk50;                   
    uint8_t unk54[0x0c];              
    uint32_t unk60;                   
    uint8_t unk64[0x0c];              
    uint32_t unk70;                   
};

struct Variant_1417df910 {
    void* object;                     
    void* klass;                      
};

struct Copier_1417df910 {
    uint8_t unk00[0x68];              
    const void* classReg;             
    CountedObject_1417df910* trackedData; 
    uint32_t allocatedOnHeap;         
    uint32_t destroyOnCopy;           
};

struct ObjectResource_1417df910;

CountedObject_1417df910* hkPackfileData_ctor(void* memory, const void* registry);
void Copier_deepCopyToNative(Copier_1417df910* copier, Variant_1417df910* result, const void* obj);
void Copier_finishAndRefcountLiveObjects(Copier_1417df910* copier, const void* typeReg);
void Copier_postFinishObjects(Copier_1417df910* copier);
ObjectResource_1417df910* hkObjectResource_ctor(void* memory, const Variant_1417df910* variant);
void hkObjectResource_setClassNameRegistry(ObjectResource_1417df910* resource, const void* classReg);
void hkObjectResource_setTypeInfoRegistry(ObjectResource_1417df910* resource, const void* typeReg);

static inline void* AllocateMemory_1417df910(uint32_t size)
{
    ThreadData_1417df910* threadData = (ThreadData_1417df910*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return threadData->allocator->allocate_1417df910(size);
}

static inline void ReleaseRef_1417df910(CountedObject_1417df910* object)
{
    uint32_t newValue;
    for (;;) {
        uint32_t oldValue = object->refCount.value;
        uint32_t diff = (oldValue - 1) ^ oldValue;
        newValue = (diff & 0xffffu) ^ oldValue;
        if (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }
    if ((newValue & 0xffffu) == 0)
        object->release_1417df910();
}

// src: PC_PDB_2019 0x1417df910
ObjectResource_1417df910* Copier_toObject(Copier_1417df910* copier, const void* obj, const void* typeReg)
{
    void* memory = AllocateMemory_1417df910(0xa8);
    CountedObject_1417df910* data = memory ? hkPackfileData_ctor(memory, 0) : 0;

    CountedObject_1417df910* oldData = copier->trackedData;
    if (oldData != 0 && oldData != data && oldData->refCount.weak != 0)
        ReleaseRef_1417df910(oldData);

    copier->trackedData = data;

    Variant_1417df910 result;
    Copier_deepCopyToNative(copier, &result, obj);

    if (result.object == 0) {
        copier->trackedData->unk50 = 0;
        CountedObject_1417df910* old = copier->trackedData;
        if (old != 0 && old->refCount.weak != 0)
            ReleaseRef_1417df910(old);
        copier->trackedData = 0;
        return 0;
    }

    Copier_finishAndRefcountLiveObjects(copier, typeReg);
    Copier_postFinishObjects(copier);

    void* resourceMemory = AllocateMemory_1417df910(0x30);
    ObjectResource_1417df910* resource = resourceMemory ? hkObjectResource_ctor(resourceMemory, &result) : 0;

    hkObjectResource_setClassNameRegistry(resource, copier->classReg);
    hkObjectResource_setTypeInfoRegistry(resource, typeReg);

    CountedObject_1417df910* tracked = copier->trackedData;
    tracked->unk50 = 0;
    tracked->unk60 = 0;
    tracked->unk70 = 0;
    oldData = copier->trackedData;
    if (oldData != 0 && oldData->refCount.weak != 0)
        ReleaseRef_1417df910(oldData);

    copier->trackedData = 0;
    return resource;
}
}   // namespace f4m_1417df910

// @f4 0x1417dfcb0
// hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkContainerHeapAllocator>::tryInsert   hkmap.h:243
namespace f4m_1417dfcc0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};


template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // Inserts or overwrites key, reporting allocation failure in res.
    // src: PC_PDB_2019 0x1417dfcc0
    hkBool32 tryInsert(KEY key, VAL val, hkResult& res)
    {
        return ParentType::tryInsert(Allocator::get(this), key, val, res);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace f4m_1417dfcc0

// @f4 0x1417dfcf0
// hkMapBase<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle> >::tryInsert   hkmap.cxx:124
namespace f4m_1417dfd00 {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x1417dfd00
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace f4m_1417dfd00

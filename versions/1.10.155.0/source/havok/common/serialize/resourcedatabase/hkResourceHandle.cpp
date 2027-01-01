#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <time.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141ef7930
// hkResourceContainer::findAllResourceRecursively   hkresourcehandle.cpp:224
namespace f4m_141ef7940 {
class hkStringBuf;
class hkResourceMap;
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
public:
	enum Type
	{
		TYPE_RESOURCE,
		TYPE_CONTAINER
	};

	virtual Type getType() const = 0;
	virtual const char* getName(hkStringBuf& buffer) const = 0;
};

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7940
void hkResourceContainer::findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut)
{
	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllResourceRecursively(resourcesOut);
	}

	for (hkResourceHandle* handle = findResourceByName(nullptr); handle; handle = findResourceByName(nullptr, nullptr, handle))
	{
		resourcesOut.pushBack(handle);
	}
}
}   // namespace f4m_141ef7940

// @f4 0x141ef7a00
// hkResourceContainer::findAllContainersRecursively   hkresourcehandle.cpp:237
namespace f4m_141ef7a10 {
class hkStringBuf;
class hkResourceMap;
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
public:
	enum Type
	{
		TYPE_RESOURCE,
		TYPE_CONTAINER
	};

	virtual Type getType() const = 0;
	virtual const char* getName(hkStringBuf& buffer) const = 0;
};

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7a10
void hkResourceContainer::findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut)
{
	resourcesOut.pushBack(this);

	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllContainersRecursively(resourcesOut);
	}
}
}   // namespace f4m_141ef7a10

// @f4 0x141ef7aa0
// hkResourceContainer::getPath   hkresourcehandle.cpp:209
namespace f4m_141ef7ab0 {
struct Object_141ef7ab0
{
    uint8_t unk00[0x80];                
};

struct Request_141ef7ab0
{
    Object_141ef7ab0* buffer;           
    uint32_t count;                     
    uint32_t flags;                     
    Object_141ef7ab0 data;              
};

struct Node_141ef7ab0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28(Request_141ef7ab0* request);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Node_141ef7ab0* unk50();
};

struct VTable_141ef7ab0
{
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    void (*unk20)(void* self, Object_141ef7ab0* buffer, uint32_t flags);  
};

struct Dispatch_141ef7ab0
{
    VTable_141ef7ab0* vtable;           
};

extern uint8_t DAT_142d38368;
extern Dispatch_141ef7ab0 hkContainerTempAllocator_s_alloc;

void hkStringBuf_op_add(void* target, void* value);

void hkResourceContainer_getPath(Node_141ef7ab0* node, void* target)
{
    Node_141ef7ab0* child = node->unk50();
    if (child != 0)
        hkResourceContainer_getPath(child, target);

    Request_141ef7ab0 request;
    request.buffer = &request.data;
    request.flags = 0x80000080;
    request.count = 1;
    request.data.unk00[0] = 0;

    void* result = node->unk28(&request);

    hkStringBuf_op_add(target, &DAT_142d38368);
    hkStringBuf_op_add(target, result);

    uint32_t flags = request.flags;
    request.count = 0;
    if ((int32_t)flags >= 0)
    {
        VTable_141ef7ab0* vtable = hkContainerTempAllocator_s_alloc.vtable;
        vtable->unk20(&hkContainerTempAllocator_s_alloc, request.buffer, flags & 0x3fffffff);
    }
}
}   // namespace f4m_141ef7ab0

// @f4 0x141ef7b60
// hkResourceContainer::tryToResolveLinks   hkresourcehandle.cpp:198
namespace f4m_141ef7b70 {
class Allocator_141ef7b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Element_141ef7b70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70(void* arg);
};

struct Object_141ef7b70 {
    Element_141ef7b70** data;   
    uint32_t size;              
    uint32_t capacity;          
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkResourceContainer_findAllResourceRecursively(void* source, Object_141ef7b70* array);

void hkResourceContainer_tryToResolveLinks(void* source, void* arg)
{
    Object_141ef7b70 array;
    array.data = 0;
    array.size = 0;
    array.capacity = 0x80000000;

    hkResourceContainer_findAllResourceRecursively(source, &array);

    for (int index = 0; index < (int)array.size; ++index) {
        Element_141ef7b70* element = array.data[index];
        element->unk70(arg);
    }

    uint32_t capacity = array.capacity;
    array.size = 0;
    if ((int)capacity >= 0) {
        Allocator_141ef7b70* allocator = reinterpret_cast<Allocator_141ef7b70*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(array.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace f4m_141ef7b70

// @f4 0x141ef7c20
// hkMemoryResourceHandle::hkMemoryResourceHandle   hkresourcehandle.cpp:15
namespace f4m_141ef7c30 {
extern uint8_t DAT_142ea13e8[];
extern void hkStringPtr_ctor(uint64_t);

uint64_t * hkMemoryResourceHandle_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea13e8);
  argument1[2] = 0;
  hkStringPtr_ctor((uint64_t)(argument1 + 3));
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141ef7c30

// @f4 0x141ef7d90
// hkMemoryResourceHandle::getName   hkresourcehandle.cpp:37
namespace f4m_141ef7da0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkStringBuf;

class hkMemoryResourceHandle
{
public:
    uint8_t unknown008[0x10];
    uint64_t unknown018;
    virtual char const* getName(hkStringBuf& string) const;
};

char const* hkMemoryResourceHandle_getName(hkMemoryResourceHandle const* object, hkStringBuf& string)
{
    uint64_t name = object->unknown018 & 0xfffffffffffffffeull;
    if (name != 0)
        return (char const*)name;
    return "null";
}
}   // namespace f4m_141ef7da0

// @f4 0x141ef7db0
// hkMemoryResourceHandle::setName   hkresourcehandle.cpp:47
namespace f4m_141ef7dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkStringPtr_op_assign(void*);

void hkMemoryResourceHandle_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m18);
}
}   // namespace f4m_141ef7dc0

// @f4 0x141ef7dc0
// hkMemoryResourceHandle::getObject   hkresourcehandle.cpp:53
namespace f4m_141ef7dd0 {
// hkMemoryResourceHandle_getObject: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkMemoryResourceHandle_getObject(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141ef7dd0

// @f4 0x141ef7dd0
// hkMemoryResourceHandle::getClass   hkresourcehandle.cpp:59
namespace f4m_141ef7de0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkRefVariant_getClass(void*);

void hkMemoryResourceHandle_getClass(Object* apArg1)
{
    hkRefVariant_getClass(&apArg1->m10);
}
}   // namespace f4m_141ef7de0

// @f4 0x141ef7de0
// hkMemoryResourceHandle::setObject   hkresourcehandle.cpp:65
namespace f4m_141ef7df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkRefVariant_set(void*);

void hkMemoryResourceHandle_setObject(Object* apArg1)
{
    hkRefVariant_set(&apArg1->m10);
}
}   // namespace f4m_141ef7df0

// @f4 0x141ef7df0
// hkMemoryResourceHandle::addExternalLink   hkresourcehandle.cpp:71
namespace f4m_141ef7e00 {
struct PairEntryArray_141efa740;

struct PairEntry_141ef7e00
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_141ef7e00
{
    PairEntry_141ef7e00* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner_141ef7e00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PairArray_141ef7e00 array;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PairEntryArray_141efa740*,uint32_t);
void hkStringPtr_ctor(void* dst);
void hkStringPtr_op_assign(void*,const char*);

void hkMemoryResourceHandle_addExternalLink(Owner_141ef7e00* owner, const void* first, const void* second)
{
    PairArray_141ef7e00* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PairEntryArray_141efa740*)array, 0x10);

    PairEntry_141ef7e00* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor(&slot->unk00);
        hkStringPtr_ctor(&slot->unk08);
    }

    PairEntry_141ef7e00* entry = array->data + array->size;
    array->size++;
    hkStringPtr_op_assign(&entry->unk00, (const char*)first);
    hkStringPtr_op_assign(&entry->unk08, (const char*)second);
}
}   // namespace f4m_141ef7e00

// @f4 0x141ef82a0
// hkMemoryResourceContainer::hkMemoryResourceContainer   hkresourcehandle.cpp:248
namespace f4m_141ef82b0 {
extern uint8_t DAT_142ea1468[];
extern void hkStringPtr_ctor_2(uint64_t);

uint64_t * hkMemoryResourceContainer_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea1468);
  hkStringPtr_ctor_2((uint64_t)(argument1 + 2));
  argument1[3] = 0;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = 0x80000000;
  argument1[6] = 0;
  *(uint32_t *)(argument1 + 7) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x3c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141ef82b0

// @f4 0x141ef84e0
// hkMemoryResourceContainer::getName   hkresourcehandle.cpp:336
namespace f4m_141ef84f0 {
struct UnkObject_141ef84f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryResourceContainer_getName(UnkObject_141ef84f0* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_141ef84f0

// @f4 0x141ef88b0
// hkMemoryResourceContainer::destroyResource   hkresourcehandle.cpp:326
namespace f4m_141ef88c0 {
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h, only what this function uses
class hkResourceBase : public hkReferencedObject
{
	public:

		enum Type
		{
			TYPE_RESOURCE,
			TYPE_CONTAINER
		};

		virtual Type getType() const = 0;
		virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkResourceHandle : public hkResourceBase
{
};

class hkMemoryResourceHandle : public hkResourceHandle
{
};

class hkResourceContainer : public hkResourceBase
{
	public:

		virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
		virtual void destroyResource( hkResourceHandle* handle ) = 0;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
	public:

		void destroyResource(hkResourceHandle* resourceHandle);

	protected:

		hkStringPtr m_name;
		hkMemoryResourceContainer* m_parent;
		hkArray< hkRefPtr<hkMemoryResourceHandle> > m_resourceHandles;
		hkArray< hkRefPtr<hkMemoryResourceContainer> > m_children;
};

// src: PC_PDB_2019 0x141ef88c0
void hkMemoryResourceContainer::destroyResource(hkResourceHandle* resourceHandle)
{
	int index = m_resourceHandles.indexOf( static_cast<hkMemoryResourceHandle*>(resourceHandle) );
	if ( index > -1 )
	{
		m_resourceHandles.removeAtAndCopy(index);
	}
}
}   // namespace f4m_141ef88c0

// @f4 0x141ef8b80
// hkMemoryResourceContainer::destroyContainer   hkresourcehandle.cpp:359
namespace f4m_141ef8b90 {
class hkResourceContainer : public hkReferencedObject
{
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    virtual void hkMemoryResourceContainer_destroyContainer(hkResourceContainer* container2);

    void* m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

void hkMemoryResourceContainer::hkMemoryResourceContainer_destroyContainer(hkResourceContainer* container2)
{
    int idx = m_children.indexOf(static_cast<hkMemoryResourceContainer*>(container2));
    if (idx > -1)
    {
        m_children.removeAt(idx);
    }
}
}   // namespace f4m_141ef8b90

// @f4 0x141ef8cb0
// hkMemoryResourceContainer::getNumContainers   hkresourcehandle.cpp:369
namespace f4m_141ef8cc0 {
// src: PC_PDB_2019 0x141ef8cc0
class hkMemoryResourceContainer {
public:
    virtual int getNumContainers();
};

int hkMemoryResourceContainer::getNumContainers()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_141ef8cc0

// @f4 0x141ef9000
// hkMemoryResourceContainer::findContainerByName   hkresourcehandle.cpp:374
namespace f4m_141ef9010 {
// src: PC_PDB_2019 0x141ef9010
namespace hkString { int strCmp(const char* string1, const char* string2); }

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    const char* cString() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~(unsigned __int64)1); }
};

template <class T> class hkRefPtr
{
public:
    T* m_pntr;
    T* val() const { return m_pntr; }
    bool operator!=(const void* p) const { return m_pntr != p; }
};

class hkResourceContainer
{
public:
    virtual ~hkResourceContainer();
    unsigned int m_memSizeAndRefCount;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer) const;
    hkStringPtr m_name;                          // +0x10
    char pad18[0x18];
    hkRefPtr<hkMemoryResourceContainer>* m_childrenData;  // +0x30
    int m_childrenSize;                          // +0x38
};

hkResourceContainer* hkMemoryResourceContainer::findContainerByName(const char* containerName, const hkResourceContainer* prevContainer) const
{
    int i = 0;
    while (prevContainer && i < m_childrenSize && m_childrenData[i++] != prevContainer)
    {
    }
    for (; i < m_childrenSize; i++)
    {
        hkMemoryResourceContainer* container = m_childrenData[i].val();
        if (!containerName || hkString::strCmp(containerName, container->m_name.cString()) == 0)
            return container;
    }
    return 0;
}
}   // namespace f4m_141ef9010

// @f4 0x141ef9220
// hkContainerResourceMap::findObjectByName   hkresourcehandle.cpp:445
namespace f4m_141ef9230 {
struct Result_141ef9230
{
    virtual ~Result_141ef9230();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
    virtual void* unk40();
};

struct Source_141ef9230
{
    uint64_t unk00;
};

extern "C" Result_141ef9230* hkCachedHashMap_getWithDefault(Source_141ef9230* source, void* arg, uint32_t flags);

void* hkContainerResourceMap_findObjectByName(Source_141ef9230* source, void* arg, void** outValue)
{
    if (outValue)
        *outValue = 0;

    Result_141ef9230* result = hkCachedHashMap_getWithDefault(source + 1, arg, 0);
    if (!result)
        return 0;

    if (outValue)
        *outValue = result->unk40();

    return result->unk38();
}
}   // namespace f4m_141ef9230

// @f4 0x141ef9280
// hkArrayUtil::construct<hkMemoryResourceHandle::ExternalLink>   hkarrayutil.inl:15
namespace f4m_141ef9290 {
extern void hkStringPtr_ctor(uint64_t);

void hkArrayUtil_construct(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkStringPtr_ctor((uint64_t)(argument1));
        hkStringPtr_ctor((uint64_t)(argument1 + 8));
      }
      argument1 = argument1 + 0x10;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_141ef9290

// @f4 0x141ef9460
// hkArrayUtil::destruct<hkRefPtr<hkMemoryResourceContainer> >   hkarrayutil.inl:66
namespace f4m_141ef9470 {
// hkArrayUtil_destruct: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141ef9470

// @f4 0x141ef94e0
// hkArrayUtil::destruct<hkRefPtr<hkMemoryResourceHandle> >   hkarrayutil.inl:66
namespace f4m_141ef94f0 {
// hkArrayUtil_destruct_2: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_2(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_2<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141ef94f0

// @f4 0x141ef9840
// hkStringMap<hkResourceHandle *,hkContainerHeapAllocator>::hkStringMap<hkResourceHandle *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_141ef9850 {
// src: PC_PDB_2019 0x141ef9850

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkResourceHandle
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkResourceHandle *, hkContainerHeapAllocator>;
}   // namespace f4m_141ef9850

// @f4 0x141ef9860
// hkMemoryResourceHandle::ExternalLink::ExternalLink   hkresourcehandle.h:262
namespace f4m_141ef9870 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkMemoryResourceHandle_ExternalLink_ctor(Object* apArg1)
{
    hkStringPtr_ctor(apArg1);
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141ef9870

// @f4 0x141ef9940
// hkArray<hkResourceHandle *,hkContainerHeapAllocator>::~hkArray<hkResourceHandle *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ef9950 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef9950)

struct hkMemoryAllocator_141ef9950 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ef9950 {
    uint64_t f;
};

template <typename T>
struct hkArray_141ef9950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ef9950*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ef9950<Elem_141ef9950>;
}   // namespace f4m_141ef9950

// @f4 0x141ef9a30
// hkArray<hkResourceHandle::Link,hkContainerHeapAllocator>::~hkArray<hkResourceHandle::Link,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ef9a40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef9a40)

struct hkMemoryAllocator_141ef9a40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ef9a40 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141ef9a40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ef9a40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ef9a40<Elem_141ef9a40>;
}   // namespace f4m_141ef9a40

// @f4 0x141ef9a90
// hkArray<hkRefPtr<hkMemoryResourceContainer>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkMemoryResourceContainer>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ef9aa0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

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

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryResourceContainer : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ef9aa0
template <>
hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141ef9aa0

// @f4 0x141ef9b60
// hkArray<hkRefPtr<hkMemoryResourceHandle>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkMemoryResourceHandle>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ef9b70 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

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

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryResourceHandle : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ef9b70
template <>
hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141ef9b70

// @f4 0x141ef9c80
// hkRefPtr<hkMemoryResourceContainer>::~hkRefPtr<hkMemoryResourceContainer>   hkrefptr.inl:61
namespace f4m_141ef9c90 {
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

struct hkRefPtr_141ef9c90 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141ef9c90();
};

hkRefPtr_141ef9c90::~hkRefPtr_141ef9c90() {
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
}   // namespace f4m_141ef9c90

// @f4 0x141ef9ce0
// hkRefPtr<hkMemoryResourceHandle>::~hkRefPtr<hkMemoryResourceHandle>   hkrefptr.inl:61
namespace f4m_141ef9cf0 {
// src: reasoned - Havok-style reference counted object (count in the low half of +8,
// memory size in the high half; size 0 = not heap owned, never released).
class hkReferencedObject
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};

class hkMemoryResourceHandle : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x141ef9cf0
template <>
hkRefPtr<hkMemoryResourceHandle>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace f4m_141ef9cf0

// @f4 0x141ef9d50
// hkContainerResourceMap::~hkContainerResourceMap
namespace f4m_141ef9d60 {
extern uint8_t DAT_142ea13c8[];
extern void hkCachedHashMap_dtor(uint64_t);

void hkContainerResourceMap_dtor(uint64_t *argument1)
{
  hkCachedHashMap_dtor((uint64_t)(argument1 + 1));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea13c8);
  return;
}
}   // namespace f4m_141ef9d60

// @f4 0x141ef9dc0
// hkMemoryResourceContainer::operator new   hkresourcehandle.h:318
namespace f4m_141ef9dd0 {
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

void hkMemoryResourceContainer_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef9dd0

// @f4 0x141ef9df0
// hkMemoryResourceHandle::operator new   hkresourcehandle.h:243
namespace f4m_141ef9e00 {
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

void hkMemoryResourceHandle_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef9e00

// @f4 0x141ef9e40
// hkContainerResourceMap::operator delete   hkresourcehandle.h:364
namespace f4m_141ef9e50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerResourceMap_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141ef9e50

// @f4 0x141ef9e80
// hkMemoryResourceContainer::operator delete   hkresourcehandle.h:318
namespace f4m_141ef9e90 {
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

void hkMemoryResourceContainer_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef9e90

// @f4 0x141ef9ed0
// hkMemoryResourceHandle::operator delete   hkresourcehandle.h:243
namespace f4m_141ef9ee0 {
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

void hkMemoryResourceHandle_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef9ee0

// @f4 0x141ef9f20
// hkResourceBase::operator delete   hkresourcehandle.h:39
namespace f4m_141ef9f30 {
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

void hkResourceBase_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef9f30

// @f4 0x141ef9f70
// hkResourceContainer::operator delete   hkresourcehandle.h:132
namespace f4m_141ef9f80 {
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

void hkResourceContainer_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef9f80

// @f4 0x141ef9fc0
// hkResourceHandle::operator delete   hkresourcehandle.h:68
namespace f4m_141ef9fd0 {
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

void hkResourceHandle_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef9fd0

// @f4 0x141efa010
// hkResourceMap::operator delete   hkresourcehandle.h:218
namespace f4m_141efa020 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkResourceMap_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141efa020

// @f4 0x141efa0e0
// hkRefPtr<hkMemoryResourceContainer>::`scalar deleting destructor'
namespace f4m_141efa0f0 {
// src: PC_PDB_2019 0x141efa0f0

struct hkRefObj_141efa0f0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141efa0f0 {
    hkRefObj_141efa0f0* m_pntr;
};

hkRefPtr_141efa0f0* target_141efa0f0(hkRefPtr_141efa0f0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141efa0f0

// @f4 0x141efa150
// hkRefPtr<hkMemoryResourceHandle>::`scalar deleting destructor'
namespace f4m_141efa160 {
// src: PC_PDB_2019 0x141efa160

struct hkRefObj_141efa160 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141efa160 {
    hkRefObj_141efa160* m_pntr;
};

hkRefPtr_141efa160* target_141efa160(hkRefPtr_141efa160* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141efa160

// @f4 0x141efa1c0
// hkContainerResourceMap::`scalar deleting destructor'
namespace f4m_141efa1d0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* DAT_142ea13c8;
extern void* (__stdcall *imp_TlsGetValue)(uint32_t index);

void hkCachedHashMap_dtor(void* allocator);

struct ThreadContext_141efa1d0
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
    void* handler;
};

struct HandlerVtable_141efa1d0
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* context, void* resource, uint32_t size);
};

struct ResourceMap_141efa1d0
{
    void* vtable;
    void* allocator;
};

void* hkContainerResourceMap_scalar_deleting_destructor(ResourceMap_141efa1d0* resourceMap, uint32_t flags)
{
    hkCachedHashMap_dtor(&resourceMap->allocator);
    resourceMap->vtable = &DAT_142ea13c8;

    if (flags & 1) {
        void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext_141efa1d0* context = (ThreadContext_141efa1d0*)tls;
        void* handler = context->handler;
        HandlerVtable_141efa1d0* handlerVtable = *(HandlerVtable_141efa1d0**)handler;
        handlerVtable->unk10(handler, resourceMap, 0x20);
    }

    return resourceMap;
}
}   // namespace f4m_141efa1d0

// @f4 0x141efa220
// hkMemoryResourceContainer::`scalar deleting destructor'
namespace f4m_141efa230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryResourceContainer_dtor(void* self);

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

hkObj* target_141efa230(hkObj* self, uint32_t flags) {
    hkMemoryResourceContainer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141efa230

// @f4 0x141efa280
// hkMemoryResourceHandle::`scalar deleting destructor'
namespace f4m_141efa290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryResourceHandle_dtor(void* self);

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

hkObj* target_141efa290(hkObj* self, uint32_t flags) {
    hkMemoryResourceHandle_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141efa290

// @f4 0x141efa2e0
// hkResourceBase::`scalar deleting destructor'
namespace f4m_141efa2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141efa2f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141efa2f0

// @f4 0x141efa340
// hkResourceContainer::`scalar deleting destructor'
namespace f4m_141efa350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141efa350(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141efa350

// @f4 0x141efa3a0
// hkResourceHandle::`scalar deleting destructor'
namespace f4m_141efa3b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141efa3b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141efa3b0

// @f4 0x141efa400
// hkResourceMap::`scalar deleting destructor'
namespace f4m_141efa410 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142ea13c8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkResourceMap_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea13c8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141efa410

// @f4 0x141efa440
// hkArrayBase<hkResourceHandle *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141efa450 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141efa450

// @f4 0x141efa530
// hkArrayBase<hkResourceHandle::Link>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141efa540 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141efa540)

struct hkMemoryAllocator_141efa540 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141efa540 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141efa540 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141efa540& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141efa540<Elem_141efa540>;
}   // namespace f4m_141efa540

// @f4 0x141efa590
// hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141efa5a0 {
struct hkReferencedObject_141efa5a0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141efa5a0 {
    const hkReferencedObject_141efa5a0* m_pntr;
    ~hkRefPtr_141efa5a0() {
        const hkReferencedObject_141efa5a0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141efa5a0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141efa5a0 {
    hkRefPtr_141efa5a0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141efa5a0& alloc);
};

// src: PC_PDB_2019 0x141efa5a0
void hkArrayBase_141efa5a0::_clearAndDeallocate(hkMemoryAllocator_141efa5a0& alloc) {
    hkRefPtr_141efa5a0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141efa5a0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141efa5a0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141efa5a0

// @f4 0x141efa660
// hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141efa670 {
struct hkReferencedObject_141efa670 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141efa670 {
    const hkReferencedObject_141efa670* m_pntr;
    ~hkRefPtr_141efa670() {
        const hkReferencedObject_141efa670* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141efa670 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141efa670 {
    hkRefPtr_141efa670* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141efa670& alloc);
};

// src: PC_PDB_2019 0x141efa670
void hkArrayBase_141efa670::_clearAndDeallocate(hkMemoryAllocator_141efa670& alloc) {
    hkRefPtr_141efa670* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141efa670();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141efa670));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141efa670

// @f4 0x141efa730
// hkArrayBase<hkMemoryResourceHandle::ExternalLink>::_expandOne   hkarray.inl:361
namespace f4m_141efa740 {
struct PairEntry_141efa740
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairEntryArray_141efa740
{
    PairEntry_141efa740* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, PairEntryArray_141efa740* array, uint32_t count);
void hkStringPtr_ctor(void* item);

PairEntry_141efa740* hkArrayBase_expandOne(PairEntryArray_141efa740* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    PairEntry_141efa740* entry = array->data + array->size;
    if (entry != 0)
    {
        hkStringPtr_ctor(&entry->unk00);
        hkStringPtr_ctor(&entry->unk08);
    }

    return array->data + array->size++;
}
}   // namespace f4m_141efa740

// @f4 0x141efa7a0
// hkArrayBase<hkResourceContainer *>::_pushBack   hkarray.inl:274
namespace f4m_141efa7b0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkResourceContainer;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141efa7b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkResourceContainer*>::_pushBack(hkMemoryAllocator& alloc, hkResourceContainer* const& t);
}   // namespace f4m_141efa7b0

// @f4 0x141efa7f0
// hkArrayBase<hkResourceHandle *>::_pushBack   hkarray.inl:274
namespace f4m_141efa800 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkResourceHandle;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141efa800
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkResourceHandle*>::_pushBack(hkMemoryAllocator& alloc, hkResourceHandle* const& t);
}   // namespace f4m_141efa800

// @f4 0x141efa840
// hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::_pushBack   hkarray.inl:274
namespace f4m_141efa850 {
// src: PC_PDB_2019 0x141efa850
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryResourceContainer : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>;
}   // namespace f4m_141efa850

// @f4 0x141efa8d0
// hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::_pushBack   hkarray.inl:274
namespace f4m_141efa8e0 {
// src: PC_PDB_2019 0x141efa8e0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkReferencedObject
{
public:
	void* m_vtable;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryResourceHandle : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>;
}   // namespace f4m_141efa8e0

// @f4 0x141efa960
// hkArrayBase<hkResourceHandle::Link>::_reserve   hkarray.inl:76
namespace f4m_141efa970 {
struct HashSlot_141ef5840;
struct HashTable_141ef5840;

struct HashSlot_141efa970
{
    uint32_t value;
};

struct HashTable_141efa970
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ef5840*,void*,HashTable_141ef5840*,int,int);

HashSlot_141efa970* hkArrayBase_reserve(HashTable_141efa970* table, HashSlot_141efa970* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ef5840*)slot, key, (HashTable_141ef5840*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141efa970

// @f4 0x141efaa30
// hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::clear   hkarray.inl:90
namespace f4m_141efaa40 {
struct hkReferencedObject_141efaa40 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141efaa40 {
    const hkReferencedObject_141efaa40* m_pntr;
    ~hkRefPtr_141efaa40() {
        const hkReferencedObject_141efaa40* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141efaa40 {
    hkRefPtr_141efaa40* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141efaa40
void hkArrayBase_141efaa40::clear() {
    hkRefPtr_141efaa40* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141efaa40();
    }
    m_size = 0;
}
}   // namespace f4m_141efaa40

// @f4 0x141efaae0
// hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::clear   hkarray.inl:90
namespace f4m_141efaaf0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryResourceHandle : public hkReferencedObject {};

// src: PC_PDB_2019 0x141efaaf0
template <>
void hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::clear() {
    destruct(m_data, m_size);
    m_size = 0;
}
}   // namespace f4m_141efaaf0

// @f4 0x141efab90
// hkArray<hkResourceHandle *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141efaba0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141efaba0)

struct hkMemoryAllocator_141efaba0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141efaba0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141efaba0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141efaba0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141efaba0<Elem_141efaba0>;
}   // namespace f4m_141efaba0

// @f4 0x141efac80
// hkArray<hkResourceHandle::Link,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141efac90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141efac90)

struct hkMemoryAllocator_141efac90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141efac90 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141efac90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141efac90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141efac90<Elem_141efac90>;
}   // namespace f4m_141efac90

// @f4 0x141eface0
// hkArray<hkRefPtr<hkMemoryResourceContainer>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141efacf0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkMemoryResourceContainer : public hkReferencedObject
{
};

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

struct hkContainerHeapAllocator {};

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clearAndDeallocate();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141efacf0
template <>
void hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkRefPtr<hkMemoryResourceContainer>* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkMemoryResourceContainer>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141efacf0

// @f4 0x141efadb0
// hkArray<hkRefPtr<hkMemoryResourceHandle>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141efadc0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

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

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryResourceHandle : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141efadc0
template <>
void hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkMemoryResourceHandle>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141efadc0

// @f4 0x141efaea0
// hkArray<hkMemoryResourceHandle::ExternalLink,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141efaeb0 {
struct PairEntryArray_141efa740;

struct PairEntry_141efaeb0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairEntryArray_141efaeb0
{
    PairEntry_141efaeb0* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PairEntryArray_141efa740*,uint32_t);
void hkStringPtr_ctor(void* item);

PairEntry_141efaeb0* hkArray_expandOne(PairEntryArray_141efaeb0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PairEntryArray_141efa740*)array, 0x10);

    PairEntry_141efaeb0* entry = array->data + array->size;
    if (entry != 0)
    {
        hkStringPtr_ctor(&entry->unk00);
        hkStringPtr_ctor(&entry->unk08);
    }

    return array->data + array->size++;
}
}   // namespace f4m_141efaeb0

// @f4 0x141efaf70
// hkMemoryResourceContainer::getNumResources   hkresourcehandle.h:331
namespace f4m_141efaf80 {
struct Obj_141efaf80
{
    char pad[40];
    int f;
};

int hkMemoryResourceContainer_getNumResources(Obj_141efaf80* p)
{
    return p->f;
}
}   // namespace f4m_141efaf80

// @f4 0x141efaf80
// hkMemoryResourceContainer::getParent   hkresourcehandle.h:337
namespace f4m_141efaf90 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkMemoryResourceContainer_getParent();
};

void* Unk142596440::hkMemoryResourceContainer_getParent() {
    return unk18;
}
}   // namespace f4m_141efaf90

// @f4 0x141efaf90
// hkArrayBase<hkResourceHandle *>::getSize   hkarray.inl:41
namespace f4m_141efafa0 {
struct Obj_141efafa0
{
    char pad[8];
    int f;
    int hkArrayBase_getSize();
};

int Obj_141efafa0::hkArrayBase_getSize()
{
    return f;
}
}   // namespace f4m_141efafa0

// @f4 0x141efafa0
// hkArrayBase<hkMemoryResourceHandle::ExternalLink>::getSize   hkarray.inl:41
namespace f4m_141efafb0 {
struct Obj_141efafb0
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_2();
};

int Obj_141efafb0::hkArrayBase_getSize_2()
{
    return f;
}
}   // namespace f4m_141efafb0

// @f4 0x141efafb0
// hkArrayBase<hkResourceHandle::Link>::getSize   hkarray.inl:41
namespace f4m_141efafc0 {
struct Obj_141efafc0
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_3();
};

int Obj_141efafc0::hkArrayBase_getSize_3()
{
    return f;
}
}   // namespace f4m_141efafc0

// @f4 0x141efafc0
// hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::getSize   hkarray.inl:41
namespace f4m_141efafd0 {
struct Obj_141efafd0
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_4();
};

int Obj_141efafd0::hkArrayBase_getSize_4()
{
    return f;
}
}   // namespace f4m_141efafd0

// @f4 0x141efafd0
// hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::getSize   hkarray.inl:41
namespace f4m_141efafe0 {
struct Obj_141efafe0
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_5();
};

int Obj_141efafe0::hkArrayBase_getSize_5()
{
    return f;
}
}   // namespace f4m_141efafe0

// @f4 0x141efafe0
// hkResourceContainer::getType   hkresourcehandle.h:135
namespace f4m_141efaff0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkResourceContainer_getType();
};

int BGSActionData::hkResourceContainer_getType() {
    return 0;
}
}   // namespace f4m_141efaff0

// @f4 0x141efaff0
// hkResourceHandle::getType   hkresourcehandle.h:70
namespace f4m_141efb000 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkResourceHandle_getType();
};

int BGSActionData::hkResourceHandle_getType() {
    return 0;
}
}   // namespace f4m_141efb000

// @f4 0x141efb000
// hkStringMap<hkResourceHandle *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_141efb010 {
void hkCachedHashMap_getWithDefault();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault();
    return;
}
}   // namespace f4m_141efb010

// @f4 0x141efb010
// hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::indexOf   hkarray.inl:236
namespace f4m_141efb020 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& value, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_141efb020

// @f4 0x141efb050
// hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::indexOf   hkarray.inl:236
namespace f4m_141efb060 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_indexOf_2(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& value, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_141efb060

// @f4 0x141efb090
// hkStringMap<hkResourceHandle *,hkContainerHeapAllocator>::insert   hkstringmap.h:56
namespace f4m_141efb0a0 {
void hkCachedHashMap_insert();

void hkStringMap_insert(void)
{
    hkCachedHashMap_insert();
    return;
}
}   // namespace f4m_141efb0a0

// @f4 0x141efb0a0
// hkArrayBase<hkResourceHandle::Link>::popBack   hkarray.inl:266
namespace f4m_141efb0b0 {
struct Obj_141efb0b0
{
    char pad[8];
    int f;
    void hkArrayBase_popBack(int v);
};

void Obj_141efb0b0::hkArrayBase_popBack(int v)
{
    f -= v;
}
}   // namespace f4m_141efb0b0

// @f4 0x141efb0b0
// hkArray<hkResourceContainer *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141efb0c0 {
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
}   // namespace f4m_141efb0c0

// @f4 0x141efb110
// hkArray<hkResourceHandle *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141efb120 {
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
}   // namespace f4m_141efb120

// @f4 0x141efb170
// hkArray<hkRefPtr<hkMemoryResourceContainer>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141efb180 {
// src: PC_PDB_2019 0x141efb180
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

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkMemoryResourceContainer : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141efb180
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>;
}   // namespace f4m_141efb180

// @f4 0x141efb200
// hkArray<hkRefPtr<hkMemoryResourceHandle>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141efb210 {
// src: PC_PDB_2019 0x141efb210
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

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkMemoryResourceHandle : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141efb210
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>;
}   // namespace f4m_141efb210

// @f4 0x141efb320
// hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::removeAt   hkarray.inl:202
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141efb330 {
#define HK_FORCE_INLINE __forceinline

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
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

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hkMemoryResourceContainer)
class hkMemoryResourceContainer : public hkReferencedObject
{
};

// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <typename T>
    HK_FORCE_INLINE void destruct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            t[i].~T();
    }
}

// src: Havok (hkMemUtil::memCpyOneAligned: copy one element in aligned words)
namespace hkMemUtil
{
    template <int ELEMENTSIZE, int ALIGNMENT>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src)
    {
        int i = 0;
        do {
            reinterpret_cast<__int64*>(dst)[i] = reinterpret_cast<const __int64*>(src)[i];
        } while (++i < int(ELEMENTSIZE / sizeof(__int64)));
    }
}

// src: PC_PDB_2019 (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    void removeAt(int index);

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141efb330
template <typename T>
void hkArrayBase<T>::removeAt(int index)
{
    hkArrayUtil::destruct<T>(m_data + index, 1);
    m_size--;
    if (m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
}

template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::removeAt(int index);
}   // namespace f4m_141efb330
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141efb480
// hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::removeAtAndCopy   hkarray.inl:215
namespace f4m_141efb490 {
class hkMemoryResourceHandle;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_referenceCount)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_memSizeAndFlags;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndFlags, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_memSizeAndFlags;     // 0x08
    uint16_t m_referenceCount;      // 0x0a
};

template <class T>
struct hkRefPtr
{
    ~hkRefPtr() throw()
    {
        if (m_pntr)
            m_pntr->removeReference();
    }
    hkReferencedObject* m_pntr;
};

template <class T>
class hkArrayBase
{
public:
    void removeAtAndCopy(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141efb490
template <>
void hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::removeAtAndCopy(int index)
{
    hkRefPtr<hkMemoryResourceHandle>* data = m_data;
    data[index].~hkRefPtr();
    data[index].m_pntr = 0;
    --m_size;
    const uint64_t* src = (const uint64_t*)(m_data + index + 1);
    uint64_t* dst = (uint64_t*)(m_data + index);
    int i = 0;
    for (int n = (m_size - index) * 8; n > 0; n -= 8)
    {
        dst[i] = src[i];
        ++i;
    }
}
}   // namespace f4m_141efb490

// @f4 0x141efb540
// hkArray<hkResourceHandle::Link,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141efb550 {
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
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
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
class hkResourceHandle { public: struct Link { uint64_t a, b, c, d; }; };

// src: PC_PDB_2019 0x141efb550
template <>
hkResult hkArray<hkResourceHandle::Link, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace f4m_141efb550

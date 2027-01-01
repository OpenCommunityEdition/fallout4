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

#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3990
// finishLoadedObjecthkaMeshBindingMapping   hkameshbindingreflection.cpp:69
namespace f4m_1419b39a0 {
void finishLoadedObjecthkaMeshBindingMapping_f()
{
}
}   // namespace f4m_1419b39a0

// @f4 0x1419b39a0
// cleanupLoadedObjecthkaMeshBindingMapping   hkameshbindingreflection.cpp:75
namespace f4m_1419b39b0 {
// src: PC_PDB_2019 0x1419b39b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed_1419b39b0;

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

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_1419b39b0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1419b39b0

// @f4 0x1419b3a10
// finishLoadedObjecthkaMeshBinding   hkameshbindingreflection.cpp:128
namespace f4m_1419b3a20 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaMeshBinding_ctor(void* apThis);

void finishLoadedObjecthkaMeshBinding_f(void* apThis)
{
	if (apThis)
		hkaMeshBinding_ctor(apThis);
}
}   // namespace f4m_1419b3a20

// @f4 0x1419b3a30
// cleanupLoadedObjecthkaMeshBinding   hkameshbindingreflection.cpp:134
namespace f4m_1419b3a40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaMeshBinding_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b3a40

// @f4 0x1419b3a40
// getVtablehkaMeshBinding   hkameshbindingreflection.cpp:138
namespace f4m_1419b3a50 {
extern "C" void* hkaMeshBinding_ctor(void* object, int flags);  // src: PC_PDB_2019 0x141a69cc0

void* getVtablehkaMeshBinding()  // src: PC_PDB_2019 0x1419b3a50
{
    struct MeshBindingBuffer
    {
        void* vtablePtr;
        char reserved[0x40];
    };

    MeshBindingBuffer instance;
    hkaMeshBinding_ctor(&instance, 0);
    return instance.vtablePtr;
}
}   // namespace f4m_1419b3a50

// @f4 0x142ae4aa0
// `dynamic initializer for 'hkaMeshBindingClass''   hkameshbindingreflection.cpp:118
namespace f4m_142ae4ab0 {
extern unsigned char hkaMeshBindingClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaMeshBindingClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaMeshBindingClass()
{
    hkClass_ctor(hkaMeshBindingClass_f, "hkaMeshBinding", hkReferencedObjectClass_f, 80, 0, 0, 0, 0, hkaMeshBindingClass_Members, 6, 0, 0, 0, 3);
}
}   // namespace f4m_142ae4ab0

// @f4 0x142ae4b10
// `dynamic initializer for 'hkaMeshBindingMappingClass''   hkameshbindingreflection.cpp:59
namespace f4m_142ae4b20 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaMeshBindingMappingClass_f;
extern hkClassMember const hkaMeshBinding_MappingClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaMeshBindingMapping"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaMeshBindingMapping()
{
    hkClass_ctor(&hkaMeshBindingMappingClass_f, "hkaMeshBindingMapping", 0, 0x10, 0, 0, 0, 0, hkaMeshBinding_MappingClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae4b20

// @f4 0x142ae4b70
// `dynamic initializer for 'hkaMeshBindingTypeInfo''   hkameshbindingreflection.cpp:160
namespace f4m_142ae4b80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaMeshBinding_f();
void finishLoadedObjecthkaMeshBinding_f();
void cleanupLoadedObjecthkaMeshBinding_f();

extern const char* hkaMeshBindingTypeInfo_f;
extern const char* DAT_145b08e68;
extern void (*DAT_145b08e70)();
extern void (*DAT_145b08e78)();
extern void* DAT_145b08e80;
extern uint64_t DAT_145b08e88;

void init_hkaMeshBindingTypeInfo()
{
    void* parent = getVtablehkaMeshBinding_f();
    DAT_145b08e88 = 0x50;
    hkaMeshBindingTypeInfo_f = "hkaMeshBinding";
    DAT_145b08e68 = "!hkaMeshBinding";
    DAT_145b08e70 = finishLoadedObjecthkaMeshBinding_f;
    DAT_145b08e78 = cleanupLoadedObjecthkaMeshBinding_f;
    DAT_145b08e80 = parent;
}
}   // namespace f4m_142ae4b80

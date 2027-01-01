#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141a99100
// finishLoadedObjecthkIndexedTransformSet   hkindexedtransformsetreflection.cpp:77
namespace f4m_141a99110 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkIndexedTransformSet_ctor(void* apThis);

void finishLoadedObjecthkIndexedTransformSet_f(void* apThis)
{
	if (apThis)
		hkIndexedTransformSet_ctor(apThis);
}
}   // namespace f4m_141a99110

// @f4 0x141a99120
// cleanupLoadedObjecthkIndexedTransformSet   hkindexedtransformsetreflection.cpp:83
namespace f4m_141a99130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkIndexedTransformSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a99130

// @f4 0x141a99130
// getVtablehkIndexedTransformSet   hkindexedtransformsetreflection.cpp:87
namespace f4m_141a99140 {
// src: PC_PDB_2019 0x141a99140

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkIndexedTransformSet
{
public:
    hkIndexedTransformSet(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkIndexedTransformSet()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkIndexedTransformSet shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141a99140

// @f4 0x141a99160
// finishLoadedObjecthkMeshBoneIndexMapping   hkindexedtransformsetreflection.cpp:143
namespace f4m_141a99170 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMeshBoneIndexMapping_f() {
}
}   // namespace f4m_141a99170

// @f4 0x141a99170
// cleanupLoadedObjecthkMeshBoneIndexMapping   hkindexedtransformsetreflection.cpp:149
namespace f4m_141a99180 {
// src: PC_PDB_2019 0x141a99180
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

class Unnamed_141a99180;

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

// src: PC_PDB_2019 0x141a99180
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

// src: PC_PDB_2019 0x141a99180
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

template void hkArray<Unnamed_141a99180, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141a99180

// @f4 0x142aea030
// `dynamic initializer for 'hkIndexedTransformSetClass''   hkindexedtransformsetreflection.cpp:67
namespace f4m_142aea040 {
extern unsigned char hkIndexedTransformSetClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkIndexedTransformSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkIndexedTransformSetClass()
{
    hkClass_ctor(hkIndexedTransformSetClass_f, "hkIndexedTransformSet", hkReferencedObjectClass_f, 104, 0, 0, 0, 0, hkIndexedTransformSetClass_Members, 6, 0, 0, 0, 2);
}
}   // namespace f4m_142aea040

// @f4 0x142aea0a0
// `dynamic initializer for 'hkIndexedTransformSetTypeInfo''   hkindexedtransformsetreflection.cpp:109
namespace f4m_142aea0b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkIndexedTransformSet_f();
void finishLoadedObjecthkIndexedTransformSet_f();
void cleanupLoadedObjecthkIndexedTransformSet_f();

extern const char* hkIndexedTransformSetTypeInfo_f;
extern const char* DAT_145b0c578;
extern void (*DAT_145b0c580)();
extern void (*DAT_145b0c588)();
extern void* DAT_145b0c590;
extern uint64_t DAT_145b0c598;

void init_hkIndexedTransformSetTypeInfo()
{
    void* parent = getVtablehkIndexedTransformSet_f();
    DAT_145b0c598 = 0x68;
    hkIndexedTransformSetTypeInfo_f = "hkIndexedTransformSet";
    DAT_145b0c578 = "!hkIndexedTransformSet";
    DAT_145b0c580 = finishLoadedObjecthkIndexedTransformSet_f;
    DAT_145b0c588 = cleanupLoadedObjecthkIndexedTransformSet_f;
    DAT_145b0c590 = parent;
}
}   // namespace f4m_142aea0b0

// @f4 0x142aea100
// `dynamic initializer for 'hkMeshBoneIndexMappingClass''   hkindexedtransformsetreflection.cpp:133
namespace f4m_142aea110 {
extern unsigned char hkMeshBoneIndexMappingClass_Members[];
extern unsigned char hkMeshBoneIndexMappingClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMeshBoneIndexMappingClass()
{
    hkClass_ctor(hkMeshBoneIndexMappingClass_f, "hkMeshBoneIndexMapping", 0, 16, 0, 0, 0, 0, hkMeshBoneIndexMappingClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea110

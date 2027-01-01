#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f56dd0
// hkSkinnedMeshShape::BoneSection::BoneSection   hkskinnedmeshshape.cpp:44
namespace f4m_141f56de0 {
// src: PC_PDB_2019 0x141f56de0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkRefPtr_hkMeshShape
{
    hkRefPtr_hkMeshShape() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0
{
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0() : unk00((uint16_t)0xffff) {}

    uint16_t unk00;   // 00
};

namespace hkSkinnedMeshShape {
class BoneSection
{
public:
    BoneSection();

    hkRefPtr_hkMeshShape m_meshBuffer;   // 00 hkRefPtr<hkMeshShape>
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0 m_startBoneSetId;   // 08 hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>
    short m_numBoneSets;   // 0A
};
}


hkSkinnedMeshShape::BoneSection::BoneSection()
    : m_meshBuffer(), m_startBoneSetId(), m_numBoneSets(0)
{
}
}   // namespace f4m_141f56de0

// @f4 0x141f56df0
// hkSkinnedMeshShape::BoneSection::BoneSection   hkskinnedmeshshape.cpp:51
namespace f4m_141f56e00 {
// src: PC_PDB_2019 0x141f56e00
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hkSkinnedMeshShape {
class BoneSection {
public:
    BoneSection(class hkFinishLoadedObjectFlag);
};
}

hkSkinnedMeshShape::BoneSection::BoneSection(class hkFinishLoadedObjectFlag)
{
}
}   // namespace f4m_141f56e00

// @f4 0x141f56e00
// hkSkinnedMeshShape::hkSkinnedMeshShape   hkskinnedmeshshape.cpp:22
namespace f4m_141f56e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142ea3658[];

Object* hkSkinnedMeshShape_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142ea3658;
    return apArg1;
}
}   // namespace f4m_141f56e10

// @f4 0x141f56e20
// hkSkinnedMeshShape::hkSkinnedMeshShape   hkskinnedmeshshape.cpp:29
namespace f4m_141f56e30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea3658[];

Object* hkSkinnedMeshShape_ctor_2(Object* apArg1)
{
    apArg1->m0 = DAT_142ea3658;
    return apArg1;
}
}   // namespace f4m_141f56e30

// @f4 0x141f56e40
// hkSkinnedMeshShape::~hkSkinnedMeshShape   hkskinnedmeshshape.cpp:35
namespace f4m_141f56e50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkSkinnedMeshShape_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f56e50

// @f4 0x141f57e30
// hkStorageSkinnedMeshShape::hkStorageSkinnedMeshShape   hkskinnedmeshshape.cpp:301
namespace f4m_141f57e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142ea36e8[];
void hkStringPtr_ctor(void*, int);
void hkSkinnedMeshShape_ctor_2(void*, int);

void* hkStorageSkinnedMeshShape_ctor(Object* apArg1, int apArg2)
{
    hkSkinnedMeshShape_ctor_2(apArg1, apArg2);
    apArg1->m0 = DAT_142ea36e8;
    hkStringPtr_ctor(&apArg1->m50, apArg2);
    return apArg1;
}
}   // namespace f4m_141f57e40

// @f4 0x141f57e70
// hkStorageSkinnedMeshShape::getNumBoneSections   hkskinnedmeshshape.cpp:307
namespace f4m_141f57e80 {
// src: PC_PDB_2019 0x141f57e80
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumBoneSections() const;
};

int hkStorageSkinnedMeshShape::getNumBoneSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_141f57e80

// @f4 0x141f57e80
// hkStorageSkinnedMeshShape::getBoneSection   hkskinnedmeshshape.cpp:315
namespace f4m_141f57e90 {
extern void hkSkinnedMeshShape_BoneSection_op_assign(uint64_t, uint64_t);

void hkStorageSkinnedMeshShape_getBoneSection(int64_t argument1,int argument2,uint64_t argument3)
{
  hkSkinnedMeshShape_BoneSection_op_assign((uint64_t)(argument3), (uint64_t)((int64_t)argument2 * 0x10 + *(int64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_141f57e90

// @f4 0x141f57ea0
// hkStorageSkinnedMeshShape::getBoneSet   hkskinnedmeshshape.cpp:323
namespace f4m_141f57eb0 {
// src: PC_PDB_2019 0x141f57eb0

class hkStringPtr
{
public:
    void* m_stringAndFlag;
};

template <typename T>
class hkArray
{
public:
    T& operator[](int index) const { return m_data[index]; }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int MaxValue, typename Discriminant>
struct hkHandle
{
    T m_value;
};

class hkSkinnedMeshShape
{
public:
    struct BoneSet
    {
        unsigned short m_boneBufferOffset;
        unsigned short m_numBones;
    };

    struct BoneSetIdDiscriminant
    {
    };

    struct BoneSection
    {
    };

    struct Part
    {
    };

    virtual ~hkSkinnedMeshShape();

private:
    unsigned __int64 m_reserved;
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    virtual void getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                            BoneSet& boneSetOut) const;

private:
    hkArray<short> m_bonesBuffer;
    hkArray<BoneSet> m_boneSets;
    hkArray<BoneSection> m_boneSections;
    hkArray<Part> m_parts;
    hkStringPtr m_name;
};

void hkStorageSkinnedMeshShape::getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                                           BoneSet& boneSetOut) const
{
    boneSetOut = m_boneSets[boneSetId.m_value];
}
}   // namespace f4m_141f57eb0

// @f4 0x141f57ec0
// hkStorageSkinnedMeshShape::getBoneSetBones   hkskinnedmeshshape.cpp:331
namespace f4m_141f57ed0 {
class hkMeshShape;

// Havok 2014.1 hkSkinnedMeshShape.h
class hkSkinnedMeshShape : public hkReferencedObject
{
	public:

		struct BoneSetIdDiscriminant;
		typedef hkHandle<hkUint16, 0xFFFF, BoneSetIdDiscriminant> BoneSetId;

		struct BoneSet
		{
			hkUint16 m_boneBufferOffset;
			hkUint16 m_numBones;
		};

		struct BoneSection
		{
			hkRefPtr<hkMeshShape> m_meshBuffer;
			BoneSetId m_startBoneSetId;
			hkInt16 m_numBoneSets;
		};

		struct Part
		{
			int m_startVertex;
			int m_numVertices;
			int m_startIndex;
			int m_numIndices;
			BoneSetId m_boneSetId;
			hkUint16 m_meshSectionIndex;
			hkVector4 m_boundingSphere;
		};

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
};

// Havok 2014.1 hkSkinnedMeshShape.h
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
	public:

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const;

	protected:

		hkArray<hkInt16> m_bonesBuffer;
		hkArray<BoneSet> m_boneSets;
		hkArray<BoneSection> m_boneSections;
		hkArray<Part> m_parts;
};

// src: PC_PDB_2019 0x141f57ed0
void hkStorageSkinnedMeshShape::getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const
{
	const BoneSet& boneSet = m_boneSets[boneSetId.value()];
	bonesOut.setSize(0);
	bonesOut.append(&m_bonesBuffer[boneSet.m_boneBufferOffset], boneSet.m_numBones);
}
}   // namespace f4m_141f57ed0

// @f4 0x141f57f50
// hkStorageSkinnedMeshShape::getNumParts   hkskinnedmeshshape.cpp:342
namespace f4m_141f57f60 {
// src: PC_PDB_2019 0x141f57f60
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumParts() const;
};

int hkStorageSkinnedMeshShape::getNumParts() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace f4m_141f57f60

// @f4 0x141f57f60
// hkStorageSkinnedMeshShape::getPart   hkskinnedmeshshape.cpp:350
namespace f4m_141f57f70 {
struct Object_141f57f70
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint16_t unk10;      
    uint16_t unk12;      
    uint8_t unk14;       
    uint8_t unk15;       
    uint8_t unk16;       
    uint8_t unk17;       
    uint8_t unk18;       
    uint8_t unk19;       
    uint8_t unk1a;       
    uint8_t unk1b;       
    uint8_t unk1c;       
    uint8_t unk1d;       
    uint8_t unk1e;       
    uint8_t unk1f;       
    uint8_t unk20[16];   
};

struct Container_141f57f70
{
    uint8_t unk00[0x40];
    Object_141f57f70* entries;   
};

void hkStorageSkinnedMeshShape_getPart(Container_141f57f70* container, int index, Object_141f57f70* out)
{
    Object_141f57f70* entry = &container->entries[index];
    out->unk00 = entry->unk00;
    out->unk04 = entry->unk04;
    out->unk08 = entry->unk08;
    out->unk0c = entry->unk0c;
    out->unk10 = entry->unk10;
    out->unk12 = entry->unk12;
    __m128 vec = _mm_load_ps((const float*)&entry->unk20[0]);
    _mm_store_ps((float*)&out->unk20[0], vec);
}
}   // namespace f4m_141f57f70

// @f4 0x141f57fb0
// hkStorageSkinnedMeshShape::sortParts   hkskinnedmeshshape.cpp:358
namespace f4m_141f57fc0 {
struct Container_141f57fc0
{
    uint8_t unk00[0x40];
    void* items;        
    int32_t count;      
};

void hkAlgorithm_quickSortRecursive(void* items, int32_t index, int32_t count, void* callback);

void hkSkinnedMeshShape_Part_less();

void hkStorageSkinnedMeshShape_sortParts(Container_141f57fc0* container)
{
    int32_t count = container->count;
    if (count <= 1)
        return;

    hkAlgorithm_quickSortRecursive(container->items, 0, count - 1, (void*)&hkSkinnedMeshShape_Part_less);
}
}   // namespace f4m_141f57fc0

// @f4 0x141f57fe0
// hkStorageSkinnedMeshShape::addBoneSection   hkskinnedmeshshape.cpp:374
namespace f4m_141f57ff0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numBytes);
};

extern char hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator
{
public:
    static hkMemoryAllocator& getInstance()
    {
        return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
    }
};

template <class T, class Allocator>
class hkArray
{
public:
    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    T* data() const
    {
        return m_data;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshShape
{
public:
    virtual ~hkMeshShape();

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void deleteThisReferencedObject() const
    {
        void** vtbl = *(void***)this;
        ((void(__cdecl*)(const hkMeshShape*))vtbl[3])(this);
    }
};

struct hkHandle1402d9650
{
    uint16_t m_value;
};

struct BoneSection
{
    hkMeshShape* m_shape;
    uint16_t m_startBoneSetId;
    uint16_t m_numBoneSets;
};

void hkSkinnedMeshShape_BoneSection_ctor(BoneSection* section);

class hkStorageSkinnedMeshShape
{
public:
    char pad00[0x28];
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;
    char pad3c[4];

    // src: PC_PDB_2019 0x141f57ff0
    virtual void addBoneSection(hkMeshShape* meshShape, hkHandle1402d9650 startBoneSetId, short numBoneSets);
};

// src: PC_PDB_2019 0x141f57ff0
void hkStorageSkinnedMeshShape::addBoneSection(hkMeshShape* meshShape, hkHandle1402d9650 startBoneSetId, short numBoneSets)
{
    hkArray<BoneSection, hkContainerHeapAllocator>& sections = m_boneSections;
    int capacity = sections.getCapacity();

    if (sections.m_size == capacity)
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::getInstance(), &sections, sizeof(BoneSection));

    if (sections.data() + sections.m_size)
        hkSkinnedMeshShape_BoneSection_ctor(sections.data() + sections.m_size);
    BoneSection* section = sections.data() + sections.m_size;
    sections.m_size = sections.m_size + 1;

    if (meshShape)
        meshShape->addReference();

    hkMeshShape* previous = section->m_shape;
    if (previous)
        previous->removeReference();

    section->m_shape = meshShape;
    uint16_t* p = &section->m_startBoneSetId;
    *p++ = startBoneSetId.m_value;
    *p = (uint16_t)numBoneSets;
}
}   // namespace f4m_141f57ff0

// @f4 0x141f580f0
// hkStorageSkinnedMeshShape::addPart   hkskinnedmeshshape.cpp:387
namespace f4m_141f58100 {
struct IntArray_141f59770;

struct Object_141f58100
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray_141f58100
{
    Object_141f58100* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner_141f58100
{
    uint8_t unk00[0x40];
    EntryArray_141f58100 array;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_141f59770*,uint32_t);

void hkStorageSkinnedMeshShape_addPart(Owner_141f58100* owner, const Object_141f58100* entry)
{
    EntryArray_141f58100* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_141f59770*)array, 0x30);

    Object_141f58100* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}
}   // namespace f4m_141f58100

// @f4 0x141f58160
// hkStorageSkinnedMeshShape::getClassType   hkskinnedmeshshape.cpp:366
namespace f4m_141f58170 {
extern unsigned char hkStorageSkinnedMeshShapeClass[];

void* hkStorageSkinnedMeshShape_getClassType()
{
    return hkStorageSkinnedMeshShapeClass;
}
}   // namespace f4m_141f58170

// @f4 0x141f58170
// hkStorageSkinnedMeshShape::getName   hkskinnedmeshshape.cpp:396
namespace f4m_141f58180 {
// src: RTTI 0x141f58180 (hkStorageSkinnedMeshShape, vtable slot 11)

// A Havok string handle: the low bit of the pointer marks the copy that the
// handle itself owns. The shared headers do not describe it.
struct hkStringPtr
{
    const char* c_str() const
    {
        return (const char*)(m_stringAndFlag & ~(unsigned long long)1);
    }

    unsigned long long m_stringAndFlag;
};

class hkStorageSkinnedMeshShape
{
public:
    virtual const char* getName() const;
};

// The shape keeps its name string at this offset; the class layout itself is not
// part of the shared headers.
const char* hkStorageSkinnedMeshShape::getName() const
{
    const hkStringPtr* name = (const hkStringPtr*)((const char*)this + 0x50);
    return name->c_str();
}
}   // namespace f4m_141f58180

// @f4 0x141f58180
// hkStorageSkinnedMeshShape::setName   hkskinnedmeshshape.cpp:404
namespace f4m_141f58190 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void hkStringPtr_op_assign(void*);

void hkStorageSkinnedMeshShape_setName(Object* apArg1)
{
    hkStringPtr_op_assign(&apArg1->m50);
}
}   // namespace f4m_141f58190

// @f4 0x141f58190
// hkStorageSkinnedMeshShape::addBoneSet   hkskinnedmeshshape.cpp:412
namespace f4m_141f581a0 {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    void _append(hkMemoryAllocator& alloc, const T* a, int numElem);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne() { return this->_expandOne(Allocator::get()); }
    void append(const T* a, int numElem) { this->_append(Allocator::get(), a, numElem); }
};

// src: PC_PDB_2019 (hkSkinnedMeshShape)
class hkSkinnedMeshShape
{
public:
    struct BoneSetIdDiscriminant;

    struct BoneSet
    {
        unsigned short m_boneBufferOffset;   // 00
        unsigned short m_numBones;           // 02
    };

    struct BoneSection;
    struct Part;

    virtual ~hkSkinnedMeshShape();

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: Havok (hkHandle)
template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    hkHandle(T v) : m_value(v) {}
    T m_value;
};

// src: PC_PDB_2019 (hkStorageSkinnedMeshShape)
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    typedef hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> BoneSetId;

    BoneSetId addBoneSet(const short* boneIndices, int numBones);

    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;      // 10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;       // 20
};

// src: PC_PDB_2019 0x141f581a0
hkStorageSkinnedMeshShape::BoneSetId hkStorageSkinnedMeshShape::addBoneSet(const short* boneIndices, int numBones)
{
    const BoneSetId boneSetId((unsigned short)m_boneSets.getSize());
    BoneSet& boneSet = m_boneSets.expandOne();
    boneSet.m_boneBufferOffset = (unsigned short)m_bonesBuffer.getSize();
    boneSet.m_numBones = (unsigned short)numBones;
    m_bonesBuffer.append(boneIndices, numBones);
    return boneSetId;
}
}   // namespace f4m_141f581a0

// @f4 0x141f583e0
// hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part,bool (__cdecl*)(hkSkinnedMeshShape::Part const &,hkSkinnedMeshShape::Part const &)>   hksort.inl:92
namespace f4m_141f583f0 {
// src: PC_PDB_2019 0x141f583f0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

class hkSkinnedMeshShape { public: struct BoneSetIdDiscriminant {};
struct Part { int m_startVertex; int m_numVertices; int m_startIndex; int m_numIndices; hkHandle<uint16_t, 65535, BoneSetIdDiscriminant> m_boneSetId; uint16_t m_meshSectionIndex; hkVector4f m_boundingSphere; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef bool (*CmpFn_t)(const hkSkinnedMeshShape::Part&, const hkSkinnedMeshShape::Part&);
template <>
void hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part, CmpFn_t>(hkSkinnedMeshShape::Part* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkSkinnedMeshShape::Part str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkSkinnedMeshShape::Part* pi = pArr + i;
                hkSkinnedMeshShape::Part* pj = pArr + j;
                __declspec(align(16)) hkSkinnedMeshShape::Part zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141f583f0

// @f4 0x141f58ab0
// hkStorageSkinnedMeshShape::~hkStorageSkinnedMeshShape
namespace f4m_141f58ac0 {
// Reference-counted mesh object: the low half of m_memSizeAndRefCount is the count.
class MeshReferenced
{
public:
    virtual ~MeshReferenced();
    virtual void firstVirtual();
    virtual void secondVirtual();
    virtual void deleteThisReferencedObject();

    unsigned int m_memSizeAndRefCount; // +8
};

// A bone section owns a reference to the mesh buffer it points at.
struct BoneSection
{
    ~BoneSection()
    {
        MeshReferenced* mesh = m_meshBuffer;
        if (mesh != nullptr && (unsigned short)(mesh->m_memSizeAndRefCount >> 16) != 0) {
            unsigned int oldCount;
            unsigned int newCount;
            do {
                oldCount = mesh->m_memSizeAndRefCount;
                newCount = (oldCount & 0xffff0000u) | (((oldCount & 0xffffu) - 1u) & 0xffffu);
            } while (!hkAtomic::compareAndSwap<hkUint32>(&mesh->m_memSizeAndRefCount, oldCount, newCount));
            if ((unsigned short)newCount == 0)
                mesh->deleteThisReferencedObject();
        }
        m_meshBuffer = nullptr;
    }

    MeshReferenced* m_meshBuffer; // +0
    unsigned __int64 m_reserved;  // +8
};

struct BoneSet
{
    unsigned int m_id;
};

struct Part
{
    unsigned __int64 m_data[6];
};

struct StorageMeshShape
{
    unsigned __int64 m_baseData[2];                              // +0x00
    hkArray<short, hkContainerHeapAllocator> m_bonesBuffer;       // +0x10
    hkArray<BoneSet, hkContainerHeapAllocator> m_boneSets;        // +0x20
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;// +0x30
    hkArray<Part, hkContainerHeapAllocator> m_parts;              // +0x40
    hkStringPtr m_name;                                           // +0x50
};

void hkStringPtr_dtor(hkStringPtr* name);
void hkSkinnedMeshShape_dtor(StorageMeshShape* shape);

void hkStorageSkinnedMeshShape_dtor(StorageMeshShape* shape) // src: PC_PDB_2019 0x141f58ac0
{
    hkStringPtr_dtor(&shape->m_name);
    shape->m_parts.clearAndDeallocate();
    shape->m_boneSections.clearAndDeallocate();
    shape->m_boneSets.clearAndDeallocate();
    shape->m_bonesBuffer.clearAndDeallocate();
    hkSkinnedMeshShape_dtor(shape);
}
}   // namespace f4m_141f58ac0

// @f4 0x141f58e10
// hkSkinnedMeshShape::BoneSection::operator=
namespace f4m_141f58e20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    unsigned short ma; // +0xa
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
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
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkSkinnedMeshShape_BoneSection_op_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->ma = apArg2->ma;
    return apArg1;
}
}   // namespace f4m_141f58e20

// @f4 0x141f58fe0
// hkStorageSkinnedMeshShape::`scalar deleting destructor'
namespace f4m_141f58ff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStorageSkinnedMeshShape_dtor(void* self);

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

hkObj* target_141f58ff0(hkObj* self, uint32_t flags) {
    hkStorageSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f58ff0

// @f4 0x141f593f0
// hkSkinnedMeshShape::addBoneSection   hkskinnedmeshshape.h:140
namespace f4m_141f59400 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_addBoneSection() {
}
}   // namespace f4m_141f59400

// @f4 0x141f59400
// hkSkinnedMeshShape::addBoneSet   hkskinnedmeshshape.h:149
namespace f4m_141f59410 {
uint16_t& hkSkinnedMeshShape_addBoneSet(void* location, uint16_t& value)
{
    value = 0xffff;
    return value;
}
}   // namespace f4m_141f59410

// @f4 0x141f59410
// hkSkinnedMeshShape::addPart   hkskinnedmeshshape.h:143
namespace f4m_141f59420 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_addPart() {
}
}   // namespace f4m_141f59420

// @f4 0x141f597f0
// hkSkinnedMeshShape::getName   hkskinnedmeshshape.h:121
namespace f4m_141f59800 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkSkinnedMeshShape_getName();
};

int BGSActionData::hkSkinnedMeshShape_getName() {
    return 0;
}
}   // namespace f4m_141f59800

// @f4 0x141f59840
// hkSkinnedMeshShape::Part::less   hkskinnedmeshshape.h:72
namespace f4m_141f59850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};


bool hkSkinnedMeshShape_Part_less(Object2* apArg1, Object* apArg2)
{
    return (apArg1->m10 < apArg2->m10);
}
}   // namespace f4m_141f59850

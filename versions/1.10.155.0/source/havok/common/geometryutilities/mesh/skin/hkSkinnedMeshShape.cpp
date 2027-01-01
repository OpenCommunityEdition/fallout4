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

// @f4 0x141f58280
// hkArrayUtil::construct<hkSkinnedMeshShape::BoneSection>   hkarrayutil.inl:15
namespace f4m_141f58290 {
struct Item16_141f58290
{
    uint8_t unk00[0x10];
};

void hkSkinnedMeshShape_BoneSection_ctor(Item16_141f58290* item);

void hkArrayUtil_construct(Item16_141f58290* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141f58290* current = items;
    do
    {
        if (current != 0)
            hkSkinnedMeshShape_BoneSection_ctor(current);
        current = (Item16_141f58290*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141f58290

// @f4 0x141f58310
// hkArrayUtil::destruct<hkSkinnedMeshShape::BoneSection>   hkarrayutil.inl:66
namespace f4m_141f58320 {
// hkArrayUtil_destruct: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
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

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct<Entry>(Entry* t, int n);
}   // namespace f4m_141f58320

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

// @f4 0x141f58880
// hkArray<hkMeshShape const *,hkContainerHeapAllocator>::~hkArray<hkMeshShape const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f58890 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f58890)

struct hkMemoryAllocator_141f58890 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f58890 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f58890 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f58890*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f58890<Elem_141f58890>;
}   // namespace f4m_141f58890

// @f4 0x141f588e0
// hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>::~hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f588f0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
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

struct hkContainerHeapAllocator {};

struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        hkReferencedObject* m_startBoneIndex;   // 0x00
        int m_numBones;                         // 0x08
        int m_pad;

        ~BoneSection()
        {
            if (m_startBoneIndex)
                m_startBoneIndex->removeReference();
            m_startBoneIndex = 0;
        }
    };
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f588f0
template <>
hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::~hkArray()
{
    hkSkinnedMeshShape::BoneSection* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~BoneSection();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkSkinnedMeshShape::BoneSection));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141f588f0

// @f4 0x141f589b0
// hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>::~hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f589c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f589c0

// @f4 0x141f58a10
// hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>::~hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f58a20 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f58a20)

struct hkMemoryAllocator_141f58a20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f58a20 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141f58a20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f58a20() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f58a20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f58a20<Elem_141f58a20>;
}   // namespace f4m_141f58a20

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

// @f4 0x141f58c30
// hkSkinnedMeshShape::operator delete   hkskinnedmeshshape.h:26
namespace f4m_141f58c40 {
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

void hkSkinnedMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f58c40

// @f4 0x141f58c80
// hkStorageSkinnedMeshShape::operator delete   hkskinnedmeshshape.h:158
namespace f4m_141f58c90 {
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

void hkStorageSkinnedMeshShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f58c90

// @f4 0x141f58ce0
// hkRefPtr<hkMeshShape>::operator=   hkrefptr.inl:73
namespace f4m_141f58cf0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f58cf0)

struct hkRefObj_141f58cf0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f58cf0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f58cf0 {
    const hkRefObj_141f58cf0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_141f58cf0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f58cf0(hkRefPtr_141f58cf0* a, const hkRefPtr_141f58cf0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_141f58cf0

// @f4 0x141f58d80
// hkRefPtr<hkMeshShape>::operator=   hkrefptr.inl:109
namespace f4m_141f58d90 {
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

class Obj_141f58d90 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f58d90
template <>
void hkRefPtr<Obj_141f58d90>::operator=(Obj_141f58d90* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f58d90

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

// @f4 0x141f58f80
// hkSkinnedMeshShape::`scalar deleting destructor'
namespace f4m_141f58f90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSkinnedMeshShape_dtor(void* self);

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

hkObj* target_141f58f90(hkObj* self, uint32_t flags) {
    hkSkinnedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f58f90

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

// @f4 0x141f59040
// hkArrayBase<hkMeshShape const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f59050 {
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
}   // namespace f4m_141f59050

// @f4 0x141f590a0
// hkArrayBase<hkSkinnedMeshShape::BoneSection>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f590b0 {
// hkArrayBase_clearAndDeallocate_2: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::hkArrayBase_clearAndDeallocate_2(hkMemoryAllocator& alloc);
}   // namespace f4m_141f590b0

// @f4 0x141f59170
// hkArrayBase<hkSkinnedMeshShape::BoneSet>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f59180 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f59180)

struct hkMemoryAllocator_141f59180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f59180 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141f59180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f59180& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f59180<Elem_141f59180>;
}   // namespace f4m_141f59180

// @f4 0x141f591d0
// hkArrayBase<hkSkinnedMeshShape::Part>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f591e0 {
// src: PC_PDB_2019 0x141f591e0

struct hkMemoryAllocator_141f591e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f591e0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141f591e0(hkArrayBase_141f591e0* self, hkMemoryAllocator_141f591e0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141f591e0

// @f4 0x141f59280
// hkArrayBase<hkSkinnedMeshShape::BoneSet>::_expandOne   hkarray.inl:361
namespace f4m_141f59290 {
struct IntArray_141f59770;

struct IntArray_141f59290
{
    int32_t* data;      
    int32_t size;       
    uint32_t flags;     
};
void hkArrayUtil_reserveMore(void*,IntArray_141f59770*,uint32_t);

int32_t* hkArrayBase_expandOne(IntArray_141f59290* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_141f59770*)array, 4);

    return array->data + array->size++;
}
}   // namespace f4m_141f59290

// @f4 0x141f59340
// hkArrayBase<hkMeshShape const *>::_reserve   hkarray.inl:76
namespace f4m_141f59350 {
struct HashSlot_141f544f0;
struct HashTable_141f544f0;

struct HashSlot_141f59350
{
    uint32_t value;
};

struct HashTable_141f59350
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f544f0*,void*,HashTable_141f544f0*,int,int);

HashSlot_141f59350* hkArrayBase_reserve(HashTable_141f59350* table, HashSlot_141f59350* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f544f0*)slot, key, (HashTable_141f544f0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f59350

// @f4 0x141f59390
// hkArrayBase<hkMeshShape const *>::_setSize   hkarray.inl:310
namespace f4m_141f593a0 {
// src: PC_PDB_2019 0x141f593a0


class hkMeshShape;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
};

struct hkResult
{
	enum Result
	{
		RESULT_OK = 0,
		RESULT_FAILURE = 1
	};

	hkResult(Result r = RESULT_OK) : m_result(r) {}
	hkResult(const hkResult& other) : m_result(other.m_result) {}

	Result m_result;
};

class hkArrayUtil
{
public:
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	void _setSize(hkMemoryAllocator& alloc, int n);

	int getAllocatedSize() const { return m_capacityAndFlags & 0x3fffffff; }

private:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkMeshShape const*>::_setSize(hkMemoryAllocator& alloc, int n)
{
	const int capacity = getAllocatedSize();
	if (capacity < n)
	{
		int newCapacity = n;
		if (newCapacity < capacity * 2)
			newCapacity = capacity * 2;
		hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkMeshShape const*));
	}
	m_size = n;
}
}   // namespace f4m_141f593a0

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

// @f4 0x141f59420
// hkArrayBase<hkSkinnedMeshShape::Part>::begin   hkarray.inl:468
namespace f4m_141f59430 {
struct Obj_141f59430
{
    void* f;
    void* hkArrayBase_begin();
};

void* Obj_141f59430::hkArrayBase_begin()
{
    return f;
}
}   // namespace f4m_141f59430

// @f4 0x141f59430
// hkArrayBase<hkMeshShape const *>::clear   hkarray.inl:90
namespace f4m_141f59440 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141f59440

// @f4 0x141f59440
// hkArrayBase<hkSkinnedMeshShape::BoneSection>::clear   hkarray.inl:90
namespace f4m_141f59450 {
// src: PC_PDB_2019 0x141f59450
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

namespace hkSkinnedMeshShape
{
	struct BoneSection
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~BoneSection()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f59450
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkSkinnedMeshShape::BoneSection>;
}   // namespace f4m_141f59450

// @f4 0x141f59510
// hkArray<hkMeshShape const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f59520 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59520)

struct hkMemoryAllocator_141f59520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f59520 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f59520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f59520*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f59520<Elem_141f59520>;
}   // namespace f4m_141f59520

// @f4 0x141f59570
// hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f59580 {
// src: PC_PDB_2019 0x141f59580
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

struct Elem_141f59580
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem_141f59580()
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

// src: PC_PDB_2019 0x141f59580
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
template hkArray<Elem_141f59580, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141f59580

// @f4 0x141f59640
// hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f59650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59650)

struct hkMemoryAllocator_141f59650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f59650 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f59650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f59650*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f59650<Elem_141f59650>;
}   // namespace f4m_141f59650

// @f4 0x141f596a0
// hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f596b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f596b0)

struct hkMemoryAllocator_141f596b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f596b0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141f596b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f596b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f596b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f596b0<Elem_141f596b0>;
}   // namespace f4m_141f596b0

// @f4 0x141f59760
// hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141f59770 {
struct IntArray_141f59770
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_141f59770* array, uint32_t allocatorTag);

int32_t* hkArray_expandOne(IntArray_141f59770* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace f4m_141f59770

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

// @f4 0x141f59800
// hkArrayBase<hkSkinnedMeshShape::BoneSection>::getSize   hkarray.inl:41
namespace f4m_141f59810 {
struct Obj_141f59810
{
    char pad[8];
    int f;
    int hkArrayBase_getSize();
};

int Obj_141f59810::hkArrayBase_getSize()
{
    return f;
}
}   // namespace f4m_141f59810

// @f4 0x141f59810
// hkArrayBase<hkSkinnedMeshShape::BoneSet>::getSize   hkarray.inl:41
namespace f4m_141f59820 {
struct Obj_141f59820
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_2();
};

int Obj_141f59820::hkArrayBase_getSize_2()
{
    return f;
}
}   // namespace f4m_141f59820

// @f4 0x141f59820
// hkArrayBase<hkSkinnedMeshShape::Part>::getSize   hkarray.inl:41
namespace f4m_141f59830 {
struct Obj_141f59830
{
    char pad[8];
    int f;
    int hkArrayBase_getSize_3();
};

int Obj_141f59830::hkArrayBase_getSize_3()
{
    return f;
}
}   // namespace f4m_141f59830

// @f4 0x141f59830
// hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>::invalid   hkhandle.h:78
namespace f4m_141f59840 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    return apArg1;
}
}   // namespace f4m_141f59840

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

// @f4 0x141f59850
// hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141f59860 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkSkinnedMeshShape
{
public:
    __declspec(align(16)) struct Part
    {
        uint8_t m_data[0x30];
    };
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f59860
template <>
void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::pushBack(const hkSkinnedMeshShape::Part& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkSkinnedMeshShape::Part));
    }
    new (m_data + m_size) hkSkinnedMeshShape::Part(e);
    ++m_size;
}
}   // namespace f4m_141f59860

// @f4 0x141f598c0
// hkSkinnedMeshShape::setName   hkskinnedmeshshape.h:124
namespace f4m_141f598d0 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_setName() {
}
}   // namespace f4m_141f598d0

// @f4 0x141f598d0
// hkArray<hkMeshShape const *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141f598e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f598e0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141f598e0 {
    uint8_t unk00[8];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f598e0
template <>
void hkArray<Elem_141f598e0, Alloc_141f598e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f598e0::get(), this, newCap, static_cast<int>(sizeof(Elem_141f598e0)));
    }
    m_size = n;
}
}   // namespace f4m_141f598e0

// @f4 0x141f59930
// hkSkinnedMeshShape::sortParts   hkskinnedmeshshape.h:146
namespace f4m_141f59940 {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_sortParts() {
}
}   // namespace f4m_141f59940

// @f4 0x141f59940
// hkRefPtr<hkMeshShape>::val   hkrefptr.inl:127
namespace f4m_141f59950 {
struct Obj_141f59950
{
    __int64 f;
    __int64 hkRefPtr_val();
};

__int64 Obj_141f59950::hkRefPtr_val()
{
    return f;
}
}   // namespace f4m_141f59950

// @f4 0x141f59950
// hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>::value   hkhandle.h:67
namespace f4m_141f59960 {
struct Obj_141f59960
{
    unsigned short f;
    unsigned short hkHandle_value();
};

unsigned short Obj_141f59960::hkHandle_value()
{
    return f;
}
}   // namespace f4m_141f59960

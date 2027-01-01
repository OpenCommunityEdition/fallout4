#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14283a420
// BSDismember::BSShaderDismembermentExtraData::BSShaderDismembermentExtraData   bsshaderdismembermentdata.cpp:29
namespace f4m_14283a430 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1430978d8[];
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
void* BSTArrayBase_ctor(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);
void* NiExtraData_ctor(void*, void*);
void* NiExtraData_SetName(void*, void*);
void* BSTArray_ConstructItems(Object2*, int, int, void*);

void* BSDismember_BSShaderDismembermentExtraData_ctor(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    NiExtraData_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_1430978d8;
    BSTArrayHeapAllocator_ctor(&apArg1->m18);
    Object2* sub = (Object2*)&apArg1->m18;
    BSTArrayBase_ctor(&sub->m10);
    apArg1->m30 = 0;
    NiExtraData_SetName(apArg1, BSDismember_BSShaderDismembermentExtraData_sTag);
    int value6 = sub->m8;
    tmp.m8 = sub;
    tmp.m0 = DAT_142c4a948;
    int result5 = BSTArrayBase_AddUninitialized(&sub->m10, &tmp, value6, 0xe0);
    if (result5 != -1)
    {
        BSTArray_ConstructItems(sub, result5, 1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14283a430

// @f4 0x14283a4d0
// BSDismember::BSShaderDismembermentExtraData::~BSShaderDismembermentExtraData   bsshaderdismembermentdata.cpp:35
namespace f4m_14283a4e0 {
struct ShaderPartition;
struct ExtraData;

struct PartitionStorage
{
    ShaderPartition* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern const void* const DAT_1430978d8[];

void BSTArrayHeapAllocator_Deallocate(PartitionStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(PartitionStorage* storage);
void NiExtraData_dtor(ExtraData* data);

struct PartitionArray
{
    PartitionStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
    }

    void Release()
    {
        Clear();
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ExtraData
{
    const void* dispatch;
    uint32_t referenceCount;
    const char* name;
};

struct ShaderDismembermentExtraData : ExtraData
{
    PartitionArray partitions;

    void BSDismember_BSShaderDismembermentExtraData_dtor();
};

void ShaderDismembermentExtraData::BSDismember_BSShaderDismembermentExtraData_dtor()
{
    dispatch = DAT_1430978d8;
    partitions.Clear();
    partitions.Release();
    NiExtraData_dtor(this);
}
}   // namespace f4m_14283a4e0

// @f4 0x14283a540
// BSDismember::BSShaderDismembermentExtraData::AddHitData   bsshaderdismembermentdata.cpp:40
namespace f4m_14283a550 {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];

// BSDismember::Blade  // src: PDB 1.10.155
struct Blade;

// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BladeArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::ConstructItems<BSDismember::Blade const &>  // src: PDB 1.10.155
void BSTArray_ConstructItems(BladeArray* array, uint32_t index, uint32_t count, const Blade* items);

// BSDismember::BSShaderDismembermentExtraData  // src: PDB 1.10.155
struct ShaderDismembermentExtraData
{
    char reserved[0x18];  // 0x00
    BladeArray kHitData;  // 0x18
};

// BSDismember::BSShaderDismembermentExtraData::AddHitData  // src: PDB 1.10.155
void BSDismember_BSShaderDismembermentExtraData_AddHitData(ShaderDismembermentExtraData* self, const Blade* arHitData)
{
    BladeArray* pArray = &self->kHitData;
    uint32_t capacity = pArray->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
    uint32_t index = pArray->base.AddUninitialized(functor, capacity, 0xE0u);
    if (index != 0xFFFFFFFFu)
        BSTArray_ConstructItems(pArray, index, 1u, arHitData);
}
}   // namespace f4m_14283a550

// @f4 0x14283a5b0
// BSDismember::BSShaderDismembermentExtraData::ChangeHitBone   bsshaderdismembermentdata.cpp:45
namespace f4m_14283a5c0 {
struct Entry_14283a5c0 {
    char pad00[0xc0];
    void* value;  // C0
    char padc8[0x18];
};
struct Object_14283a5c0 {
    char pad00[0x18];
    Entry_14283a5c0* entries;  // 18
};

// Stores the value in entry index (0xe0 bytes each) at +0xc0.
void BSDismember_BSShaderDismembermentExtraData_ChangeHitBone(Object_14283a5c0* object, uint32_t index, void* value)
{
    object->entries[index].value = value;
}
}   // namespace f4m_14283a5c0

// @f4 0x14283a5d0
// <lambda_add382bf29c4d1925a29d0e50b8aa114>::<lambda_add382bf29c4d1925a29d0e50b8aa114>   bsqueuedresourcecollection.h:216
namespace f4m_14283a5e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_add382bf_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14283a5e0

// @f4 0x14283a5e0
// <lambda_add382bf29c4d1925a29d0e50b8aa114>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14283a5f0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_add382bf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14283a5f0

// @f4 0x14283a670
// <lambda_b4b30a1e1b88833644f7016e46c74544>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14283a680 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b4b30a1e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14283a680

// @f4 0x14283a690
// <lambda_b4b30a1e1b88833644f7016e46c74544>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14283a6a0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_b4b30a1e(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14283a6a0

// @f4 0x14283a6c0
// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::ConstructItems<BSDismember::Blade const &>   bstarray.inl:1352
namespace f4m_14283a6d0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(rows[0], _mm_load_ps(rhs.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(rhs.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(rhs.rows[2]));
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    union {
        struct { float x, y, z, scale; };
        float translationAndScale[4];
    };
    NiTransform(const NiTransform& rhs) : rotate(rhs.rotate), scale(1.0f) {
        _mm_store_ps(translationAndScale, _mm_load_ps(rhs.translationAndScale));
    }
};
class NiAVObject;
namespace BSDismember {
struct Blade {
    NiTransform localTransform, worldTransform;
    NiPoint3 origin, direction, normal, start, end;
    NiAVObject* object;
    NiPoint3 dimensions;
    bool active;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x14283a6d0
void BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::ConstructItems<const BSDismember::Blade&>(
    unsigned aiStartIndex, unsigned aiCount, const BSDismember::Blade& aP0)
{
    BSDismember::Blade* next = static_cast<BSDismember::Blade*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSDismember::Blade(aP0);
}
}   // namespace f4m_14283a6d0

// @f4 0x14283a820
// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14283a830 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14283a830

// @f4 0x14283a990
// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::~BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14283a9a0 {
struct BSDismember_Blade;  // BSDismember::Blade
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_BladeArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14283a9a0

// @f4 0x14283a9e0
// BSDismember::BSShaderDismembermentExtraData::`scalar deleting destructor'
namespace f4m_14283a9f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDismember_BSShaderDismembermentExtraData_dtor(void*, int);

void* BSDismember_BSShaderDismembermentExtraData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSDismember_BSShaderDismembermentExtraData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14283a9f0

// @f4 0x14283aa40
// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14283aa50 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeE0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xe0);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14283aa50

// @f4 0x14283aab0
// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14283aac0 {
struct BSDismember_Blade;  // BSDismember::Blade

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_BladeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 224  /* sizeof(BSDismember::Blade) */);
}
}   // namespace f4m_14283aac0

// @f4 0x14283aaf0
// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14283ab00 {
struct BSDismember_Blade;  // BSDismember::Blade

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_BladeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14283ab00

// @f4 0x14283ab30
// BSDismember::BSShaderDismembermentExtraData::GetRTTI   bsshaderdismembermentdata.h:56
namespace f4m_14283ab40 {
extern char BSDismember_BSShaderDismembermentExtraData_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* BSDismember_BSShaderDismembermentExtraData_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::BSDismember_BSShaderDismembermentExtraData_GetRTTI() const
{
    return &BSDismember_BSShaderDismembermentExtraData_ms_RTTI;
}
}   // namespace f4m_14283ab40

// @f4 0x142b4bdb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bdc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bdc0

// @f4 0x142b4bdc0
// `dynamic initializer for 'BSDismember::BSShaderDismembermentExtraData::ms_RTTI''   bsshaderdismembermentdata.cpp:20
namespace f4m_142b4bdd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDismember_BSShaderDismembermentExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderDismembermentExtraData type by name.  src: STRING "BSShaderDismembermentExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDismember_BSShaderDismembermentExtraData_ms_RTTI, "BSShaderDismembermentExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142b4bdd0

// @f4 0x142b4bde0
// `dynamic initializer for 'BSDismember::BSShaderDismembermentExtraData::sTag''   bsshaderdismembermentdata.cpp:21
namespace f4m_142b4bdf0 {
class BSFixedString;

extern BSFixedString BSDismember_BSShaderDismembermentExtraData_sTag;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sTag();

// src: The initializer's string literal supplies the name.
void InitializeDISFixedString()
{
    BSFixedString_ctor(&BSDismember_BSShaderDismembermentExtraData_sTag, "DIS");
    atexit_f(destroy_sTag);
}
}   // namespace f4m_142b4bdf0

// @f4 0x142c09480
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c09490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c09490

// @f4 0x142c09490
// `dynamic atexit destructor for 'BSDismember::BSShaderDismembermentExtraData::sTag''
namespace f4m_142c094a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismember_BSShaderDismembermentExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag() { BSFixedString_dtor(&BSDismember_BSShaderDismembermentExtraData_sTag); }
}   // namespace f4m_142c094a0

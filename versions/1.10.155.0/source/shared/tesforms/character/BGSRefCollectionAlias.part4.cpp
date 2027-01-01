#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1402abc40
// BGSRefCollectionAlias::BGSRefCollectionAlias   bgsrefcollectionalias.cpp:26
namespace f4m_1402abc50 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142c6ae18[];
void BGSRefAlias_ctor(Object* apThis);

Object* BGSRefCollectionAlias_ctor(Object* apThis)
{
	BGSRefAlias_ctor(apThis);
	apThis->pVtable = DAT_142c6ae18;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1402abc50

// @f4 0x1402abc70
// BGSRefCollectionAlias::BGSRefCollectionAlias   bgsrefcollectionalias.cpp:33
namespace f4m_1402abc80 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142c6ae18[];
void BGSRefAlias_ctor_2(Object* apThis);

Object* BGSRefCollectionAlias_ctor_2(Object* apThis)
{
	BGSRefAlias_ctor_2(apThis);
	apThis->pVtable = DAT_142c6ae18;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1402abc80

// @f4 0x1402abca0
// BGSRefCollectionAlias::BGSRefCollectionAlias   bgsrefcollectionalias.cpp:40
namespace f4m_1402abcb0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142c6ae18[];
void BGSRefAlias_ctor_3(Object* apThis);

Object* BGSRefCollectionAlias_ctor_3(Object* apThis)
{
	BGSRefAlias_ctor_3(apThis);
	apThis->pVtable = DAT_142c6ae18;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1402abcb0

// @f4 0x1402abcf0
// BGSRefCollectionAlias::Load   bgsrefcollectionalias.cpp:52
namespace f4m_1402abd00 {
struct RecordReader;
struct AliasRecord
{
    uint8_t aliasState[0x48];
    uint8_t limit;

    bool BGSRefCollectionAlias_Load(RecordReader* reader);
};

uint32_t TESFile_GetTESChunk(RecordReader* reader);
bool TESFile_NextChunk(RecordReader* reader);
bool TESFile_GetChunkData(RecordReader* reader, void* destination, uint32_t bytes);
bool BGSRefAlias_Load(AliasRecord* alias, RecordReader* reader);

bool AliasRecord::BGSRefCollectionAlias_Load(RecordReader* reader)
{
    bool advanced;
    if (TESFile_GetTESChunk(reader) != 'SCLA')
        goto invalidTag;
    advanced = TESFile_NextChunk(reader);
    if (!advanced)
        goto finished;
    if (TESFile_GetTESChunk(reader) != 'IMLA')
        goto invalidTag;
    TESFile_GetChunkData(reader, &limit, sizeof(limit));
    advanced = TESFile_NextChunk(reader);
    if (!advanced)
        goto finished;
    if (TESFile_GetTESChunk(reader) == 'TSLA')
        return BGSRefAlias_Load(this, reader);

invalidTag:
    advanced = false;
finished:
    return advanced;
}
}   // namespace f4m_1402abd00

// @f4 0x1402ac0d0
// <lambda_d437f942aed14826807fea2d95989038>::operator()   bgsrefcollectionalias.cpp:106
namespace f4m_1402ac0e0 {
// The scrap-heap array: heap, data, capacity and the element count.
struct ScrapArray
{
    void* heap;              // 0x00
    void* data;              // 0x08
    uint32_t capacity;       // 0x10
    uint32_t pad14;          // 0x14
    BSTArrayBase base;       // 0x18
};

// The object that owns the array.
struct Holder
{
    ScrapArray* array;       // 0x00
};

// The allocator functor passed to AddUninitialized.
struct Functor
{
    void* vtable;            // 0x00
    void* allocator;         // 0x08
};

extern "C" void* DAT_142c49db8[];
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

// Appends a copy of the value and returns whether it worked.
extern "C" uint32_t lambda_d437f942_op_call(Holder* self, uint32_t* value)
{
    ScrapArray* array = self->array;
    uint32_t capacity = array->capacity;

    Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = array;

    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, capacity, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = &((uint32_t*)array->data)[index];
        if (slot != 0)
            *slot = *value;
    }
    return 1;
}
}   // namespace f4m_1402ac0e0

// @f4 0x1402ac300
// <lambda_adbc509b500ee896c19cb03bc9c31e29>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402ac310 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_adbc509b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402ac310

// @f4 0x1402ac460
// <lambda_5d6c2aef9fe868e7ca344c11d3bc891d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402ac470 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_5d6c2aef_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402ac470

// @f4 0x1402ac480
// <lambda_5d6c2aef9fe868e7ca344c11d3bc891d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402ac490 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5d6c2aef(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402ac490

// @f4 0x1402ac550
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::ForEach<<lambda_1a7bc838b5939b7a77752ed2eebda932> >   bstarray.h:712
namespace f4m_1402ac560 {
int lambda_1a7bc838_op_call( void* target, const uint32_t* item );

struct SmallUIntArray  // src: reasoned
{
	uint32_t flags;
	uint32_t unk04;
	union
	{
		uint32_t inlineItems[2];
		uint32_t* heapItems;
	};
	uint32_t count;

	uint32_t* begin()
	{
		if ( !count )
		{
			return nullptr;
		}
		if ( flags & 0x80000000 )
		{
			return inlineItems;
		}
		return heapItems;
	}
	uint32_t* end() { return count ? ( ( ( flags & 0x80000000 ) ? inlineItems : heapItems ) + count ) : nullptr; }

	int BSTArray_ForEach( void* target );  // src: reasoned
};

int SmallUIntArray::BSTArray_ForEach( void* target )
{
	uint32_t* it = begin();
	uint32_t* stop = end();
	int status = 1;
	while ( it != stop )
	{
		uint32_t value = *it;
		status = lambda_1a7bc838_op_call( target, &value );
		if ( status != 1 )
		{
			break;
		}
		++it;
	}
	return status;
}
}   // namespace f4m_1402ac560

// @f4 0x1402ac5f0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmallArrayHeapAllocator<4> >::ForEach<<lambda_d437f942aed14826807fea2d95989038> >   bstarray.h:712
namespace f4m_1402ac600 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402ac600Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class Unknown1402ac600Handle {
public:
    Unknown1402ac600Handle(const Unknown1402ac600Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSScrapArray<BSPointerHandle<TESObjectREFR> >.
class Unknown1402ac600ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1402ac600Handle& item)
    {
        Unknown1402ac600Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1402ac600Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1402ac600Handle*>(data) + index) Unknown1402ac600Handle(item);
        }
    }
};

// The lambda visited on every handle: copies it into a scrap array.
struct Unknown1402ac600Lambda {
    Unknown1402ac600ScrapArray* pArray;

    BSContainer::ForEachResult operator()(Unknown1402ac600Handle hRef) const
    {
        pArray->Add(hRef);
        return BSContainer::kContinue;
    }
};

// The allocator of a BSTSmallArray with room for 4 handles in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator<4>)
struct Unknown1402ac600Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint32_t localData[1];
    };
};

// A position in the array.
class Unknown1402ac600Iterator {
public:
    explicit Unknown1402ac600Iterator(const Unknown1402ac600Handle* item) : item(item) {}
    const Unknown1402ac600Handle*& Get() { return item; }
    const Unknown1402ac600Handle& operator*() const { return *item; }
    Unknown1402ac600Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1402ac600Iterator& other) const { return item != other.item; }

    const Unknown1402ac600Handle* item;
};

// A BSTSmallArray<BSPointerHandle<TESObjectREFR>, 4>.  src: PC_PDB_2019 0x1402ac600
class Unknown1402ac600Array {
public:
    const Unknown1402ac600Handle* Data() const
    {
        const void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<const Unknown1402ac600Handle*>(items);
    }
    Unknown1402ac600Iterator begin() const
    {
        const Unknown1402ac600Handle* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown1402ac600Iterator(first);
    }
    Unknown1402ac600Iterator end() const
    {
        const Unknown1402ac600Handle* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1402ac600Iterator(last);
    }

    // Visits every handle with the copying lambda.  src: PC_PDB_2019 0x1402ac600
    BSContainer::ForEachResult BSTArray_ForEach_2(const Unknown1402ac600Lambda& functor) const;

    Unknown1402ac600Allocator allocator;
    BSTArrayBase base;
};

BSContainer::ForEachResult Unknown1402ac600Array::BSTArray_ForEach_2(const Unknown1402ac600Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const Unknown1402ac600Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402ac600

// @f4 0x1402ac6d0
// TESQuest::ForEachRefInCollection<<lambda_1a7bc838b5939b7a77752ed2eebda932> >   tesquest.h:876
namespace f4m_1402ac6e0 {
struct Object;
struct Type1_70;
class Elem2_0;
struct Result1;

struct Object
{
	char pad00[0x70];
	Type1_70* p70;
	char pad78[0x40];
	unsigned __int64 ub8;
};

struct Type1_70
{
	Elem2_0* a0[1];
};

class Elem2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result1* V3();
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 BGSRefAlias_CollType;
unsigned int TESQuest_GetAliasIndex(Object*, unsigned int);
void BSTArray_ForEach(unsigned __int64, unsigned __int64);

void TESQuest_ForEachRefInCollection(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned int r0 = TESQuest_GetAliasIndex(apThis, (unsigned int)auiArg2);
	if ((unsigned int)r0 != 0xffffffff)
	{
	unsigned int v0 = (unsigned int)r0;
	Elem2_0* v1 = apThis->p70->a0[(unsigned __int64)(v0)];
	if (v1)
	{
	Result1* r1 = v1->V3();
	if (r1->u0 == BGSRefAlias_CollType)
	{
	BSTArray_ForEach(apThis->ub8 + (((unsigned __int64)v0 * 3) * 8), auiArg1);
	}
	}
	}
}
}   // namespace f4m_1402ac6e0

// @f4 0x1402ac740
// TESQuest::ForEachRefInCollection<<lambda_d437f942aed14826807fea2d95989038> >   tesquest.h:876
namespace f4m_1402ac750 {
struct Object;
struct Type1_70;
class Elem2_0;
struct Result1;

struct Object
{
	char pad00[0x70];
	Type1_70* p70;
	char pad78[0x40];
	unsigned __int64 ub8;
};

struct Type1_70
{
	Elem2_0* a0[1];
};

class Elem2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result1* V3();
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 BGSRefAlias_CollType;
unsigned int TESQuest_GetAliasIndex(Object*, unsigned int);
void BSTArray_ForEach_2(unsigned __int64, unsigned __int64);

void TESQuest_ForEachRefInCollection_2(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned int r0 = TESQuest_GetAliasIndex(apThis, (unsigned int)auiArg2);
	if ((unsigned int)r0 != 0xffffffff)
	{
	unsigned int v0 = (unsigned int)r0;
	Elem2_0* v1 = apThis->p70->a0[(unsigned __int64)(v0)];
	if (v1)
	{
	Result1* r1 = v1->V3();
	if (r1->u0 == BGSRefAlias_CollType)
	{
	BSTArray_ForEach_2(apThis->ub8 + (((unsigned __int64)v0 * 3) * 8), auiArg1);
	}
	}
	}
}
}   // namespace f4m_1402ac750

// @f4 0x1402ac8c0
// BGSRefCollectionAlias::`scalar deleting destructor'
namespace f4m_1402ac8d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSRefAlias_dtor(void* object);

// src: RTTI (BGSRefCollectionAlias, vtable slot 0 is its scalar deleting destructor)
class BGSRefCollectionAlias
{
public:
	virtual ~BGSRefCollectionAlias() { BGSRefAlias_dtor(this); }

	void* BGSRefCollectionAlias_scalar_deleting_destructor(unsigned int flags);
};

void* BGSRefCollectionAlias::BGSRefCollectionAlias_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSRefCollectionAlias::~BGSRefCollectionAlias();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402ac8d0

// @f4 0x1402ac980
// BGSRefCollectionAlias::IsRefCollectionAlias   bgsrefcollectionalias.h:36
namespace f4m_1402ac990 {
extern "C" void* BGSRefAlias_CollType;

struct VTable_1402ac990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*getType)(void*);
};

struct Object_1402ac990 {
    VTable_1402ac990* vtable;
};

extern "C" void* BGSRefCollectionAlias_IsRefCollectionAlias(Object_1402ac990* obj)
{
    void* result = nullptr;
    if (obj != nullptr) {
        void* type = obj->vtable->getType(obj);
        if (*reinterpret_cast<void**>(type) == BGSRefAlias_CollType) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_1402ac990

// @f4 0x1429bfa30
// `dynamic initializer for 'BGSRefAlias::CollType''   bgsrefcollectionalias.cpp:20
namespace f4m_1429bfa40 {
class BSFixedString;

extern BSFixedString BGSRefAlias_CollType;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_CollType();
extern int atexit_f(void (*cleanup)());

void init_CollType()
{
    BSFixedString_ctor(&BGSRefAlias_CollType, "RefColl");
    atexit_f(destroy_CollType);
}
}   // namespace f4m_1429bfa40

// @f4 0x142b61ea0
// `dynamic atexit destructor for 'BGSRefAlias::CollType''
namespace f4m_142b61eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_CollType;
void BSFixedString_dtor(void *object);

void destroy_CollType() { BSFixedString_dtor(&BGSRefAlias_CollType); }
}   // namespace f4m_142b61eb0

// @f4 0x142b61eb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b61ec0 {
class BSHandleRefObject142b61ec0 {
public:
    virtual ~BSHandleRefObject142b61ec0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b61ec0 {
    BSHandleRefObject142b61ec0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b61ec0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b61ec0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b61ec0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b61ec0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b61ec0

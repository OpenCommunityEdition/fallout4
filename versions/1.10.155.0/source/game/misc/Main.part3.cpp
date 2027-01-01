#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d35b50
// <lambda_2ccfc5223c2222a1d6c5fdfe4d7417dd>::operator()   aiprocess.h:1380
namespace f4m_140d35b60 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2ccfc522_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140d35b60

// @f4 0x140d35b80
// <lambda_99f846e7e2df8e77870b74d90e47ed16>::operator()   aiprocess.h:1395
namespace f4m_140d35b90 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_99f846e7_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140d35b90

// @f4 0x140d35ba0
// <lambda_f5be4cdff182c6b207c794ff430e216c>::operator()   bgsbasealias.h:166
namespace f4m_140d35bb0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_f5be4cdf_op_call: notify the optional object, then report success.
int lambda_f5be4cdf_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140d35bb0

// @f4 0x140d35bd0
// <lambda_f5be4cdff182c6b207c794ff430e216c>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140d35be0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f5be4cdf(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140d35be0

// @f4 0x140d42640
// <lambda_27bec282a8b983c03e42e348e2d810ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42650 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27bec282_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42650

// @f4 0x140d426c0
// <lambda_c2a5c3a41cac73323cd2de3c243e8062>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d426d0 {
extern unsigned char* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c2a5c3a4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d426d0

// @f4 0x140d42740
// <lambda_f1fa02b40732e3e77df6d92c74d4463c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42750 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f1fa02b4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42750

// @f4 0x140d427c0
// <lambda_15a9bc91d8f94cb100097aa612c55f31>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d427d0 {
extern unsigned char* DAT_1458d08a8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_15a9bc91_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d427d0

// @f4 0x140d42840
// <lambda_7349a79bfbcd45c0f1ae0493e52c0df5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42850 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_6(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7349a79b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_6(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42850

// @f4 0x140d428c0
// <lambda_da074075c29b4d63d28928c6c793b89d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d428d0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_7(void* apList, void* apObject, unsigned int auiValue);

bool lambda_da074075_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_7(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d428d0

// @f4 0x140d42a20
// <lambda_39a1ae92319441b60930946d9c21a64e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42a30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_39a1ae92_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d42a30

// @f4 0x140d42a40
// <lambda_39a1ae92319441b60930946d9c21a64e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42a50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_39a1ae92(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d42a50

// @f4 0x140d42b50
// <lambda_80c0d8a5418adb93ac1d5b66c7e772d0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80c0d8a5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42b60

// @f4 0x140d42ba0
// <lambda_80c0d8a5418adb93ac1d5b66c7e772d0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80c0d8a5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42bb0

// @f4 0x140d42c20
// <lambda_c3d5019208b773353995dcbe9e6c9842>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42c30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42c30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42c30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42c30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d42c30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c3d50192_op_call(void* context, Entry140d42c30** item)
{
    EntryManager140d42c30* manager = DAT_1458cd0a0;
    Entry140d42c30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42c30

// @f4 0x140d42cf0
// <lambda_4f38cc69d14495c5c569784fe5da64c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42d00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42d00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42d00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42d00* DAT_1458d08a8;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_4(void* list, Entry140d42d00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4f38cc69_op_call(void* context, Entry140d42d00** item)
{
    EntryManager140d42d00* manager = DAT_1458d08a8;
    Entry140d42d00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_4(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42d00

// @f4 0x140d42d40
// <lambda_4f38cc69d14495c5c569784fe5da64c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_4(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f38cc69(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_4(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d42d50

// @f4 0x140d42dc0
// <lambda_175850e747ecb0ca07a57ea7f0c2b8c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42dd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_175850e7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140d42dd0

// @f4 0x140d42de0
// <lambda_175850e747ecb0ca07a57ea7f0c2b8c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42df0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_175850e7(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140d42df0

// @f4 0x140d42e10
// <lambda_4dd279542019435e59d7487989670ffb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_4dd27954_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d42e20

// @f4 0x140d42e30
// <lambda_4dd279542019435e59d7487989670ffb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42e40 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_4dd27954(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d42e40

// @f4 0x140d42e80
// <lambda_108ae921c5ebca26a1483249e16ca95a>::operator()   aiprocess.h:1441
namespace f4m_140d42e90 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_108ae921_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d42e90

// @f4 0x140d42ec0
// <lambda_af76e864a5bb5d9087d47fe586dea777>::operator()   aiprocess.h:1453
namespace f4m_140d42ed0 {
void BSTArray_Add_2(void* apArg1);

int lambda_af76e864_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140d42ed0

// @f4 0x140d42f00
// <lambda_466bf4bc601b366f8520f6164ba77f56>::operator()   aiprocess.h:1441
namespace f4m_140d42f10 {
struct Form_140d42f10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d42f10
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140d42f10** form);

struct Functor_140d42f10
{
    const uint8_t* formType;
    Collector_140d42f10** collector;

    uint32_t operator()(Form_140d42f10** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_466bf4bc_op_call(Functor_140d42f10* self, Form_140d42f10** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d42f10

// @f4 0x140d42f30
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::Add<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarray.inl:641
namespace f4m_140d42f40 {
// src: PC_PDB_2019 0x140d42f40

class Actor;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x140d42f40
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator>::Add<float, BSPointerHandle<Actor> >(float aP0, BSPointerHandle<Actor> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<float, BSPointerHandle<Actor> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<float, BSPointerHandle<Actor> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_140d42f40

// @f4 0x140d42fa0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Add<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstobjectarena.h:207
namespace f4m_140d42fb0 {
struct Arg2;
struct Result0;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	float f0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_Reserve();

unsigned int BSTObjectArena_Add(Object* apThis, float afArg1, Arg2* apArg2)
{
	Result0* r0 = BSTObjectArena_Reserve();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = apArg2->u0;
	v0->f0 = afArg1;
	v0->u4 = v1;
	}
	return apThis->u38 - 1;
}
}   // namespace f4m_140d42fb0

// @f4 0x140d42fe0
// AddUnique<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140d42ff0 {
template <class T>
class BSTPoint2Base
{
public:
    T x;
    T y;
};

template <class T>
class BSTPointDefaultOps
{
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
public:
    bool operator==(const BSTPoint2& arOther) const { return this->x == arOther.x && this->y == arOther.y; }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;      // 0x00
    void* pBuffer;              // 0x08
    uint32_t uiBufferSize;      // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)this->pBuffer)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)this->pBuffer)[auiIndex]; }
    unsigned int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = auiStart; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

typedef BSTPoint2<int, BSTPointDefaultOps<int> > BSTPoint2Int;

// src: PC_PDB_2019 0x140d42ff0
template <>
unsigned int AddUnique<BSTPoint2Int, BSScrapArrayAllocator>(BSTArray<BSTPoint2Int, BSScrapArrayAllocator>& arArray, const BSTPoint2Int& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == (unsigned int)-1)
        uiIndex = arArray.Add(arValue);
    return uiIndex;
}
}   // namespace f4m_140d42ff0

// @f4 0x140d43160
// ArrayQuickSortRecursive<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,TupleUtils::FirstObjectSortingFunctor<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArra   bstarrayalg.inl:75
namespace f4m_140d43170 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140d43170

// @f4 0x140d43430
// BSTSingletonSDMOpStaticBuffer<PlayerRegionState>::Create<NiPointer<PlayerCharacter> >   bstsingleton.h:220
namespace f4m_140d43440 {
extern "C" void* PlayerRegionState_ctor(void* a, void* b);
extern "C" char DAT_145ac6370;

struct Cls_140d43440 {
    void* unk00;
};

struct RefCounted_140d43440 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* BSTSingletonSDMOpStaticBuffer_Create_3(Cls_140d43440* self)
{
    void* rax = self->unk00;
    void* rdx;
    if (rax != nullptr) {
        rdx = reinterpret_cast<uint8_t*>(rax) + 0x4c8;
    } else {
        rdx = nullptr;
    }
    void* rbx = PlayerRegionState_ctor(&DAT_145ac6370, rdx);
    void* rcx = self->unk00;
    if (rcx != nullptr) {
        RefCounted_140d43440* rc = reinterpret_cast<RefCounted_140d43440*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return rbx;
}
}   // namespace f4m_140d43440

// @f4 0x140d434c0
// Find<BSTEventSink<BGSFootstepEvent> *,ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *,BSTEventSink<BGSFootstepEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:197
namespace f4m_140d434d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d434d0

// @f4 0x140d43510
// Find<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:220
namespace f4m_140d43520 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d43520

// @f4 0x140d43560
// Find<BSTEventSink<MainStatus::StageEvent> *,ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *,BSTEventSink<MainStatus::StageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEvent>    bstarrayalg.h:197
namespace f4m_140d43570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d43570

// @f4 0x140d435b0
// Find<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEvent> *>   bstarrayalg.h:220
namespace f4m_140d435c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d435c0

// @f4 0x140d43600
// Find<BSTPoint2<int,BSTPointDefaultOps<int> >,ArrayEqualFunctor<BSTPoint2<int,BSTPointDefaultOps<int> >,BSTPoint2<int,BSTPointDefaultOps<int> > >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaultOps<   bstarrayalg.h:197
namespace f4m_140d43610 {
struct KeyPair {
    uint32_t first;
    uint32_t second;
};

struct KeyCollection {
    char prefix[8];
    const KeyPair* keys;
    char state[8];
    uint32_t count;
};

int Find_5(const KeyCollection* collection, const KeyPair* key, uint32_t start)
{
    int result = -1;
    for (uint32_t i = start; i < collection->count && result == -1; ++i) {
        const KeyPair& candidate = collection->keys[i];
        if (candidate.first == key->first && candidate.second == key->second)
            result = i;
    }
    return result;
}
}   // namespace f4m_140d43610

// @f4 0x140d43660
// Find<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaultOps<int> > >   bstarrayalg.h:220
namespace f4m_140d43670 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_6(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_140d43670

// @f4 0x140d439e0
// ProcessLists::ForHighProcessArray<PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor>   processlists.h:413
namespace f4m_140d439f0 {
class Sink
{
public:
    virtual bool unknown000(uint32_t* value);
};

struct Source
{
    uint8_t unknown000[0x40];
    uint32_t* values;
    uint8_t unknown048[0x8];
    uint32_t count;
};

void ProcessLists_ForHighProcessArray(Source* object, Sink* sink)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
    {
        uint32_t value = object->values[index];
        keepGoing = sink->unknown000(&value);
    }
}
}   // namespace f4m_140d439f0

// @f4 0x140d43ae0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState,BSTSingletonSDMOpStaticBuffer<PlayerRegionState> > >::InitSDM<NiPointer<PlayerCharacter> >   bstsingleton.h:111
namespace f4m_140d43af0 {
struct HandleRef_140d43af0
{
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Object_140d43af0
{
    char pad00[0x20];
    HandleRef_140d43af0 handleRef;      // 0x20
};

struct Smart_140d43af0
{
    Object_140d43af0* ptr;
};

extern void* DAT_1458d3300;

void* BSTSingletonSDMOpStaticBuffer_Create_3(Smart_140d43af0* arg);

void BSTSingletonSDMBase_InitSDM(Smart_140d43af0* self)
{
    if (!DAT_1458d3300)
    {
        Object_140d43af0* obj = self->ptr;
        if (obj)
            _InterlockedIncrement(&obj->handleRef.refCount);
        Smart_140d43af0 copy;
        copy.ptr = obj;
        DAT_1458d3300 = BSTSingletonSDMOpStaticBuffer_Create_3(&copy);
    }
    Object_140d43af0* obj = self->ptr;
    if (obj)
    {
        HandleRef_140d43af0* ref = &obj->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140d43af0

// @f4 0x140d43b50
// BSTSingletonSDM<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer>::InitSDM<enum THREAD_STAGE_INDEX>   bstsingleton.h:186
namespace f4m_140d43b60 {
extern unsigned char DAT_145ac61d0[];
extern void* DAT_145a6bda0;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDM_InitSDM(int apArg1)
{
    if (DAT_145a6bda0 == 0)
    {
        DAT_145a6bda0 = BSThreadStagesManager_ctor(DAT_145ac61d0, apArg1);
    }
}
}   // namespace f4m_140d43b60

// @f4 0x140d43b80
// BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager> > >::InitSDM<enum THREAD_STAGE_INDEX>   bstsingleton.h:111
namespace f4m_140d43b90 {
extern unsigned char DAT_145ac61d0[];
extern void* DAT_145a6bda0;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDMBase_InitSDM_2(int apArg1)
{
    if (DAT_145a6bda0 == 0)
    {
        DAT_145a6bda0 = BSThreadStagesManager_ctor(DAT_145ac61d0, apArg1);
    }
}
}   // namespace f4m_140d43b90

// @f4 0x140d43bb0
// BSTSingletonSDM<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer>::InitSDM<bool>   bstsingleton.h:186
namespace f4m_140d43bc0 {
extern void* DAT_1458d0780;
extern unsigned char DAT_145ac61f0[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDM_InitSDM_2(uint8_t value)
{
    if (DAT_1458d0780 == 0) {
        DAT_1458d0780 = BSInputEnableManager_ctor(DAT_145ac61f0, value);
    }
}
}   // namespace f4m_140d43bc0

// @f4 0x140d43be0
// BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer<BSInputEnableManager> > >::InitSDM<bool>   bstsingleton.h:111
namespace f4m_140d43bf0 {
extern void* DAT_1458d0780;
extern unsigned char DAT_145ac61f0[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDMBase_InitSDM_3(uint8_t value)
{
    if (DAT_1458d0780 == 0) {
        DAT_1458d0780 = BSInputEnableManager_ctor(DAT_145ac61f0, value);
    }
}
}   // namespace f4m_140d43bf0

// @f4 0x140d43c10
// IsInArray<BSTEventSink<BGSFootstepEvent> *,ArrayEqualFunctor<BSTEventSink<BGSFootstepEvent> *,BSTEventSink<BGSFootstepEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:305
namespace f4m_140d43c20 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140d43c20

// @f4 0x140d43c70
// IsInArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator,BSTEventSink<BGSFootstepEvent> *>   bstarrayalg.h:310
namespace f4m_140d43c80 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSFootstepEventPtrArray& array, BSTEventSinkBGSFootstepEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSFootstepEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43c80

// @f4 0x140d43cd0
// IsInArray<BSTEventSink<MainStatus::StageEvent> *,ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent> *,BSTEventSink<MainStatus::StageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEv   bstarrayalg.h:305
namespace f4m_140d43ce0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent>*, BSTEventSink<MainStatus::StageEvent>*>: tells whether two items are the same.
struct BSTEventSinkMainStatus_StageEventEqualFunctor {
    bool operator()(const BSTEventSinkMainStatus_StageEvent* a, const BSTEventSinkMainStatus_StageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key, BSTEventSinkMainStatus_StageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43ce0

// @f4 0x140d43d30
// IsInArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator,BSTEventSink<MainStatus::StageEvent> *>   bstarrayalg.h:310
namespace f4m_140d43d40 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d43d40

// @f4 0x140d43d90
// IsInArray<BSTPoint2<int,BSTPointDefaultOps<int> >,ArrayEqualFunctor<BSTPoint2<int,BSTPointDefaultOps<int> >,BSTPoint2<int,BSTPointDefaultOps<int> > >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaul   bstarrayalg.h:305
namespace f4m_140d43da0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_2(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140d43da0

// @f4 0x140d43df0
// IsInArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator,BSTPoint2<int,BSTPointDefaultOps<int> > >   bstarrayalg.h:310
namespace f4m_140d43e00 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_3(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140d43e00

// @f4 0x140d43e50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:962
namespace f4m_140d43e60 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d43e60

// @f4 0x140d43f10
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:962
namespace f4m_140d43f20 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_2(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d43f20

// @f4 0x140d43fd0
// BSTGlobalEvent::Notify<DoBeforeNewOrLoadCompletedEvent>   bstglobalevent.h:86
namespace f4m_140d43fe0 {
struct Manager140d43fe0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140d43fe0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140d43fe0* DAT_145a642f8;
extern Source140d43fe0* DAT_1458cec18;
extern char DAT_145a64400[];
Manager140d43fe0* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140d43fe0* manager = DAT_145a642f8;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64400, DAT_1458cec18->data);
        DAT_145a642f8 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140d43fe0

// @f4 0x140d44020
// BSTGlobalEvent::Notify<PlayerUpdateEvent>   bstglobalevent.h:86
namespace f4m_140d44030 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a697b0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a697c0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a697b0)
        DAT_145a697b0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a697c0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a697b0->part, item);
}
}   // namespace f4m_140d44030

// @f4 0x140d44070
// BSTGlobalEvent::Notify<HUDSubtitleDisplayEvent>   bstglobalevent.h:86
namespace f4m_140d44080 {
struct Manager140d44080 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140d44080 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140d44080* DAT_145a66968;
extern Source140d44080* DAT_1458cec18;
extern char DAT_145a669e0[];
Manager140d44080* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify_4(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140d44080* manager = DAT_145a66968;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a669e0, DAT_1458cec18->data);
        DAT_145a66968 = manager;
    }
    BSTEventSource_Notify_4(manager->items, item);
}
}   // namespace f4m_140d44080

// @f4 0x140d440c0
// QuickSort<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,TupleUtils::FirstObjectSortingFunctor<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator   bstarrayalg.inl:99
namespace f4m_140d440d0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140d440d0

// @f4 0x140d441b0
// BSScrapArray<BSTPoint2<int,BSTPointDefaultOps<int> > >::BSScrapArray<BSTPoint2<int,BSTPointDefaultOps<int> > >   bsscraparray.inl:23
namespace f4m_140d441c0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d441c0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140d441c0* BSScrapArray_ctor(UnkObject_140d441c0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d441c0

// @f4 0x140d441e0
// BSScrapHeapQueueElem<BSPackedTask>::BSScrapHeapQueueElem<BSPackedTask>   bstmessagequeue.h:542
namespace f4m_140d441f0 {
void memset_f(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScrapHeapQueueElem_ctor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    memset_f((arg0 + 0x8), 0, 0x80);
    return arg0;
}
}   // namespace f4m_140d441f0

// @f4 0x140d44210
// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44220 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44220

// @f4 0x140d44230
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44240 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44240

// @f4 0x140d44250
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44260 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44260

// @f4 0x140d44270
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44280 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44280

// @f4 0x140d44290
// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d442a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d442a0

// @f4 0x140d442b0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d442c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d442c0

// @f4 0x140d442d0
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAlloca   bstarray.inl:43
namespace f4m_140d442e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d442e0

// @f4 0x140d442f0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44300 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44300

// @f4 0x140d44310
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44320 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44320

// @f4 0x140d44330
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::BSTArray<SubtitleInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44340 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44340

// @f4 0x140d44350
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44360 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44360

// @f4 0x140d44370
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44380 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44380

// @f4 0x140d44390
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140d443a0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d443a0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject_140d443a0* BSTArray_ctor_13(UnkObject_140d443a0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d443a0

// @f4 0x140d443c0
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d443d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d443d0

// @f4 0x140d443e0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d443f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_15(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d443f0

// @f4 0x140d445b0
// BSTEventSource<InventoryInterface::CountChangedEvent>::BSTEventSource<InventoryInterface::CountChangedEvent>   bstevent.h:126
namespace f4m_140d445c0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D445C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D445C0();
};

// Starts unlocked with empty lists.
LockedLists140D445C0::LockedLists140D445C0() : flag(false)
{
}
}   // namespace f4m_140d445c0

// @f4 0x140d44620
// BSTEventSource<ActorEquipManagerEvent::Event>::BSTEventSource<ActorEquipManagerEvent::Event>   bstevent.h:126
namespace f4m_140d44630 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44630();
};

// Starts unlocked with empty lists.
LockedLists140D44630::LockedLists140D44630() : flag(false)
{
}
}   // namespace f4m_140d44630

// @f4 0x140d44690
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::BSTEventSource<InventoryInterface::FavoriteChangedEvent>   bstevent.h:126
namespace f4m_140d446a0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D446A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D446A0();
};

// Starts unlocked with empty lists.
LockedLists140D446A0::LockedLists140D446A0() : flag(false)
{
}
}   // namespace f4m_140d446a0

// @f4 0x140d44700
// BSTEventSource<MainStatus::StageEvent>::BSTEventSource<MainStatus::StageEvent>   bstevent.h:126
namespace f4m_140d44710 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44710();
};

// Starts unlocked with empty lists.
LockedLists140D44710::LockedLists140D44710() : flag(false)
{
}
}   // namespace f4m_140d44710

// @f4 0x140d44770
// BSTEventSource<TESDataHandlerPostBuildFileListEvent>::BSTEventSource<TESDataHandlerPostBuildFileListEvent>   bstevent.h:126
namespace f4m_140d44780 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44780();
};

// Starts unlocked with empty lists.
LockedLists140D44780::LockedLists140D44780() : flag(false)
{
}
}   // namespace f4m_140d44780

// @f4 0x140d447e0
// BSTEventSource<LooksMenuEvent>::BSTEventSource<LooksMenuEvent>   bstevent.h:126
namespace f4m_140d447f0 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140d447f0 {
    Array_140d447f0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_140d447f0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140d447f0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140d447f0 {
    Object_140d447f0* BSTEventSource_ctor();

    Lock_140d447f0  lock;    // 00
    Array_140d447f0 first;   // 08
    Array_140d447f0 second;  // 20
    Array_140d447f0 third;   // 38
    bool            flag;    // 50
};

Object_140d447f0* Object_140d447f0::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140d447f0::Array_140d447f0();
    second.Array_140d447f0::Array_140d447f0();
    third.Array_140d447f0::Array_140d447f0();
    flag = false;
    return this;
}
}   // namespace f4m_140d447f0

// @f4 0x140d44940
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140d44950 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140d44950

// @f4 0x140d44980
// BSTOptional<HUDSubtitleDisplayData>::BSTOptional<HUDSubtitleDisplayData>   bstoptional.h:155
namespace f4m_140d44990 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* BSTOptional_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d44990

// @f4 0x140d44f10
// BSTValueEvent<HUDSubtitleDisplayData>::BSTValueEvent<HUDSubtitleDisplayData>   bstvalueevent.h:133
namespace f4m_140d44f20 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* BSTValueEvent_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d44f20

// @f4 0x140d44f60
// BSTValueEventSource<HUDSubtitleDisplayEvent>::BSTValueEventSource<HUDSubtitleDisplayEvent>   bstvalueevent.h:323
namespace f4m_140d44f70 {
extern "C" void* DAT_142d3bb60[];
extern "C" uint8_t* DAT_145a66960;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a66970[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_4(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_4(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140d44f70 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140d44f70() : owningThread(0), lockCount(0) {}
};

struct PadBase_140d44f70 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_140d44f70() { flag = 0; }
};

struct EventSink_140d44f70 {
    void* vtbl;
    EventSink_140d44f70() { vtbl = DAT_142d3bb60; }
};

struct EventSource_140d44f70 : EventSink_140d44f70, PadBase_140d44f70 {
    uint8_t pad_mid[0x7];
    LockFields_140d44f70 lock;
    EventSource_140d44f70();
};

// Constructs the 7_BSTValueEventSource_VHUDSubtitleDisplayEvent_6 value event source and registers it with its manager.
// src: reasoned name
EventSource_140d44f70::EventSource_140d44f70()
{
    if (!DAT_145a66960) {
        DAT_145a66960 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a66970, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_4(DAT_145a66960 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140d44f70

// @f4 0x140d45130
// ActorEquipManager::ActorEquipManager
namespace f4m_140d45140 {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* DAT_1459d75c8;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace ActorEquipManagerEvent { class Event {}; }

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_1459d75c8 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45140
class ActorEquipManager :
    public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<ActorEquipManagerEvent::Event>
{
public:
    ActorEquipManager();
};

ActorEquipManager::ActorEquipManager() {}
}   // namespace f4m_140d45140

// @f4 0x140d45270
// BGSInventoryInterface::BGSInventoryInterface   bgsinventoryinterface.h:127
namespace f4m_140d45280 {
extern unsigned __int64 DAT_1458d4980;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array holds its heap allocator first, then its element-count base.  src: PDB 1.10.155
struct EventArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EventArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// The lock of one event source starts out clear.  src: PDB 1.10.155
struct EventLock {
    BSSpinLock lock;

    EventLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lock;
    }
};

// One event source: a clear lock, three listener arrays and a notification flag.  src: PDB 1.10.155
struct EventSource : EventLock {
    EventArray sinks;
    EventArray pendingRegisters;
    EventArray pendingUnregisters;
    uint8_t notifying;

    EventSource() { notifying = 0; }
};

// The singleton base publishes the instance pointer.  src: PDB 1.10.155
struct SingletonBase {
    uint64_t reserved;

    SingletonBase() { DAT_1458d4980 = (unsigned __int64)this; }
};

// BGSInventoryInterface  // src: PC_PDB_2019 0x140d45280
struct BGSInventoryInterface : SingletonBase {
    EventSource countChanged;      // src: PDB 1.10.155
    EventSource favoriteChanged;   // src: PDB 1.10.155
    EventArray agentArray;         // src: PDB 1.10.155

    BGSInventoryInterface(); // src: PC_PDB_2019 0x140d45280
};

BGSInventoryInterface::BGSInventoryInterface() {} // src: PC_PDB_2019 0x140d45280
}   // namespace f4m_140d45280

// @f4 0x140d45350
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton
namespace f4m_140d45360 {
// src: PC_PDB_2019 0x140d45360
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton (Game/Misc/Main.cpp): registers the singleton, then
// constructs the maps lock and the two empty handle -> follower/leader info maps.

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;   // 00
    volatile unsigned int uiLock;  // 04
};

class Actor;
struct RangeFollowerInfo;
struct RangeLeaderInfo;

// src: PC_PDB_2019 (BSPointerHandle<Actor>, reduced)
class ActorHandle
{
public:
    unsigned int uiHandle;
};

extern const unsigned int DAT_14378f314;   // 0xdeadbeef: end-of-chain sentinel of the follower map type
extern const unsigned int DAT_14378f318;   // 0xdeadbeef: end-of-chain sentinel of the leader map type

// the per-type sentinel of a BSTScatterTable instantiation
template <class V>
struct ScatterTableSentinel;

template <>
struct ScatterTableSentinel<RangeFollowerInfo*>
{
    static const void* Get() { return &DAT_14378f314; }
};

template <>
struct ScatterTableSentinel<RangeLeaderInfo*>
{
    static const void* Get() { return &DAT_14378f318; }
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(ScatterTableSentinel<V>::Get()), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

class BGSRangeFormationsSingleton;
extern BGSRangeFormationsSingleton* DAT_1458ceb20;   // BSTSingletonSDM<BGSRangeFormationsSingleton>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_1458ceb20 = static_cast<T*>(this); }

    char bInitialized;   // 00
};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton>
{
public:
    BGSRangeFormationsSingleton();

    BSReadWriteLock MapsLock;                                // 04
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

BGSRangeFormationsSingleton::BGSRangeFormationsSingleton()
{
}
}   // namespace f4m_140d45360

// @f4 0x140d453b0
// BGSSceneFillerSingleton::BGSSceneFillerSingleton
namespace f4m_140d453c0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class BGSSceneFillerSingleton;
// The one BGSSceneFillerSingleton.  src: reasoned (.data)
extern BGSSceneFillerSingleton* DAT_145a057e0;

// Keeps the actors chosen to fill scenes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, &DAT_145a057e0> {
public:
    BGSSceneFillerSingleton();

    uint64_t unknown00;
    BSTArray fillers;
};

// src: modding community (Buffout 4 PDB)
BGSSceneFillerSingleton::BGSSceneFillerSingleton()
{
}
}   // namespace f4m_140d453c0

// @f4 0x140d45410
// BSAudioInit::BSAudioInit   bsaudiodefines.h:87
namespace f4m_140d45420 {
void BSFixedString_ctor(char*);
extern char BSAudioCallbacks_DoNothingPostProcessFunc[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAudioInit_ctor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = BSAudioCallbacks_DoNothingPostProcessFunc;
    *reinterpret_cast<char**>(arg0) = 0;
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    BSFixedString_ctor((arg0 + 0x18));
    BSFixedString_ctor((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = 0x3F800000;
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x4A)) = static_cast<uint8_t>(0);
    return arg0;
}
}   // namespace f4m_140d45420

// @f4 0x140d455c0
// BSPackedTask::BSPackedTask   bspackedtaskqueue.h:48
namespace f4m_140d455d0 {
void memset_f(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSPackedTask_ctor(char* arg0)
{
    memset_f(arg0, 0, 0x80);
    return arg0;
}
}   // namespace f4m_140d455d0

// @f4 0x140d456f0
// HUDSubtitleDisplayEvent::HUDSubtitleDisplayEvent   subtitlemanager.h:42
namespace f4m_140d45700 {
extern "C" void BSFixedStringCS_ctor(void* self, void* other);

struct FUN_140a6ac60_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" FUN_140a6ac60_Struct* HUDSubtitleDisplayEvent_ctor(FUN_140a6ac60_Struct* self, FUN_140a6ac60_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor(self, other);
    BSFixedStringCS_ctor(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace f4m_140d45700

// @f4 0x140d45740
// HelpMessageManager::HelpMessageManager   helpmessagemanager.h:43
namespace f4m_140d45750 {
// addr: 0x140d45750
// src: reasoned; PC_PDB_2019 0x140d45750 (HelpMessageManager constructor)

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern class Mid_140d45750* DAT_1459da118;
extern void* DAT_142d3bb20[];
extern void* DAT_142d3bb30[];

struct BSTArray_140d45750 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140d45750() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

struct SpinLock_140d45750 {
    BSSpinLock lock;
    SpinLock_140d45750() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

template <class T>
struct Singleton_140d45750 {
    void* pad18;
    Singleton_140d45750() throw() {
        DAT_1459da118 = static_cast<T*>(this);
    }
};

struct Receiver_140d45750 {
    void* vtable;
    int field08;
    int pad0c;
    void* sinkVtable;
};

class Mid_140d45750 : public Receiver_140d45750, public Singleton_140d45750<Mid_140d45750> {
public:
    Mid_140d45750() throw() {
        field08 = -1;
        vtable = DAT_142d3bb20;
        sinkVtable = DAT_142d3bb30;
    }
};

class HMM_140d45750 : public Mid_140d45750 {
public:
    HMM_140d45750() throw();

    BSTArray_140d45750 messages;  // +0x20
    int currentIndex;             // +0x38
    int currentGroup;             // +0x3c
    SpinLock_140d45750 arrayLock; // +0x40
    bool queueRefresh;            // +0x48
};

HMM_140d45750::HMM_140d45750() throw() : currentIndex(-1), currentGroup(0) {
    queueRefresh = false;
}
}   // namespace f4m_140d45750

// @f4 0x140d457f0
// BGSImpactManager::ImpactDebugDataManager::ImpactDebugDataManager   bgsimpactmanager.h:193
namespace f4m_140d45800 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace BGSImpactManager {
// Keeps impact data for debugging.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ImpactDebugDataManager {
public:
    ImpactDebugDataManager();

    BSTArray impacts;
    BSReadWriteLock lock;
    uint32_t count;
    uint32_t nextID;
    bool enabled;
    bool paused;
};

// src: modding community (Buffout 4 PDB)
ImpactDebugDataManager::ImpactDebugDataManager() : count(0), nextID(1), enabled(false), paused(false)
{
}
}
}   // namespace f4m_140d45800

// @f4 0x140d45910
// LooksMenuEventHelper::LooksMenuEventHelper
namespace f4m_140d45920 {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* DAT_145a675a0;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

class LooksMenuEvent {};

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        DAT_145a675a0 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45920
class LooksMenuEventHelper :
    public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<LooksMenuEvent>
{
public:
    LooksMenuEventHelper();
};

LooksMenuEventHelper::LooksMenuEventHelper() {}
}   // namespace f4m_140d45920

// @f4 0x140d459d0
// Explosion::Manager::Manager   explosion.h:224
namespace f4m_140d459e0 {
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

struct HandleLock {
    HandleLock() : owner(0), count(0) {}

    volatile uint32_t owner;
    volatile uint32_t count;
};

struct HandleManager;
extern HandleManager* DAT_145a6ad70;

struct HandleArray {
    HandleArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct HandleManager;
struct HandleManagerSingleton {
    HandleManagerSingleton();

    uint32_t unk00;
};

struct HandleManager : HandleManagerSingleton {
    HandleManager();

    HandleLock lock;
    HandleArray active;
    HandleArray freed;
};

inline HandleManagerSingleton::HandleManagerSingleton() {
    DAT_145a6ad70 = static_cast<HandleManager*>(this);
}

HandleManager::HandleManager() {
}
}   // namespace f4m_140d459e0

// @f4 0x140d45a30
// Hazard::Manager::Manager   hazard.h:81
namespace f4m_140d45a40 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace Hazard {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* DAT_145a6bd90;

// Keeps the hazards in the world.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &DAT_145a6bd90> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray hazards;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace f4m_140d45a40

// @f4 0x140d45ae0
// MovementControllerSetDescriptions::MovementControllerSetDescriptions
namespace f4m_140d45af0 {
void LoadedSetForHighActorDescription_ctor(char*);
void LoadedSetForHighActorWithFlightDescription_ctor(char*);
void LoadedSetForLowActorDescription_ctor(char*);
void LoadedSetForLowActorWithFlightDescription_ctor(char*);
void ActiveSetForMotionDrivenActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor(char*);
void ActiveSetForNodeFollowingActorDescription_ctor(char*);
void ActiveSetForDirectControlActorDescription_ctor(char*);
void ActiveSetForPlannerDirectControlActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForMotionDrivenLandLowActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightLowActorDescription_ctor(char*);
void ActiveSetForStaticPathDescription_ctor(char*);
extern char* DAT_145aa4728;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MovementControllerSetDescriptions_ctor(char* arg0)
{
    DAT_145aa4728 = arg0;
    LoadedSetForHighActorDescription_ctor((arg0 + 0x8));
    LoadedSetForHighActorWithFlightDescription_ctor((arg0 + 0x168));
    LoadedSetForLowActorDescription_ctor((arg0 + 0x2C8));
    LoadedSetForLowActorWithFlightDescription_ctor((arg0 + 0x428));
    ActiveSetForMotionDrivenActorDescription_ctor((arg0 + 0x588));
    ActiveSetForMotionDrivenFlightActorDescription_ctor((arg0 + 0xBD0));
    ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor((arg0 + 0x11F0));
    ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor((arg0 + 0x1830));
    ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor((arg0 + 0x1E70));
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor((arg0 + 0x24A8));
    ActiveSetForNodeFollowingActorDescription_ctor((arg0 + 0x2AD0));
    ActiveSetForDirectControlActorDescription_ctor((arg0 + 0x30F0));
    ActiveSetForPlannerDirectControlActorDescription_ctor((arg0 + 0x3710));
    ActiveSetForMotionDrivenControlsActorDescription_ctor((arg0 + 0x3D40));
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor((arg0 + 0x4368));
    ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4990));
    ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4FD8));
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5620));
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5C48));
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6270));
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6890));
    ActiveSetForMotionDrivenLandLowActorDescription_ctor((arg0 + 0x6EB0));
    ActiveSetForMotionDrivenFlightLowActorDescription_ctor((arg0 + 0x73D0));
    ActiveSetForStaticPathDescription_ctor((arg0 + 0x78F0));
    return arg0;
}
}   // namespace f4m_140d45af0

// @f4 0x140d45d40
// `anonymous namespace'::StageEventSource::StageEventSource
namespace f4m_140d45d50 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D45D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D45D50();
};

// Starts unlocked with empty lists.
LockedLists140D45D50::LockedLists140D45D50() : flag(false)
{
}
}   // namespace f4m_140d45d50

// @f4 0x140d45db0
// SubtitleManager::SubtitleManager   subtitlemanager.h:64
namespace f4m_140d45dc0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class SubtitleManager;
// The one SubtitleManager.  src: reasoned (.data)
extern SubtitleManager* DAT_1458d0ae0;

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_hNull) {}

    uint32_t handle;
};

// The events this manager sends.  src: reasoned
class EventSource_140d44f70 {
public:
    EventSource_140d44f70();

    void* unknown00[10];
};

// Keeps the subtitles shown on screen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, &DAT_1458d0ae0> {
public:
    SubtitleManager();

    uint64_t unknown00;
    BSTArray subtitles;
    ObjectRefHandle speaker;
    EventSource_140d44f70 events;
};

// src: modding community (Buffout 4 PDB)
SubtitleManager::SubtitleManager()
{
}
}   // namespace f4m_140d45dc0

// @f4 0x140d45ec0
// UISaveLoadManager::UISaveLoadManager   uisaveloadmanager.h:47
namespace f4m_140d45ed0 {
extern "C" void* DAT_142d3bb78;
extern "C" void* DAT_1459da208;
extern "C" void BSScaleformExternalTexture_ctor(void* self);

struct UISaveLoadManager_140d45ed0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    uint32_t unk58;
};

extern "C" UISaveLoadManager_140d45ed0* UISaveLoadManager_ctor(UISaveLoadManager_140d45ed0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rax = p + 8;
    if (rax != nullptr) {
        DAT_1459da208 = rax - 8;
    } else {
        DAT_1459da208 = nullptr;
    }
    self->vtable = &DAT_142d3bb78;
    BSScaleformExternalTexture_ctor(p + 0x10);
    self->unk28 = nullptr;
    (&self->unk30)[0] = 0;
    self->unk48 = 0;
    self->unk50 = nullptr;
    self->unk58 = 0;
    return self;
}
}   // namespace f4m_140d45ed0

// @f4 0x140d45fa0
// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d45fb0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d45fb0

// @f4 0x140d45fe0
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d45ff0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d45ff0

// @f4 0x140d46020
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46030 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46030

// @f4 0x140d46060
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46070 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMainStatus_StageEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46070

// @f4 0x140d460a0
// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d460b0 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d460b0

// @f4 0x140d460e0
// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d460f0 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d460f0

// @f4 0x140d46120
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46130 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLooksMenuEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46130

// @f4 0x140d46160
// BSTArray<BSTEventSink<OtherEventEnabledEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<OtherEventEnabledEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46170 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOtherEventEnabledEventPtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46170

// @f4 0x140d461a0
// BSTArray<BSTEventSink<UserEventEnabledEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<UserEventEnabledEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d461b0 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUserEventEnabledEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d461b0

// @f4 0x140d461e0
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAlloc   bstarray.inl:155
namespace f4m_140d461f0 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d461f0

// @f4 0x140d46220
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::~BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46230 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInventoryInterface_AgentArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46230

// @f4 0x140d46260
// BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>::~BSTArray<BGSImpactManagerDebugDatum,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46270 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_13();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManagerDebugDatumArray::BSTArray_dtor_13()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46270

// @f4 0x140d463c0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::~BSTArray<SubtitleInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d463d0 {
struct EntryName {
    void BSFixedStringCS_dtor();

    void* data;
};

struct Entry {
    uint64_t unk00;
    EntryName name;
    uint64_t unk10;
    uint64_t unk18;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();
};

// Destroys the array.
void EntryArray::BSTArray_dtor() {
    if (data) {
        uint32_t count = size;
        if (count) {
            Entry* current = static_cast<Entry*>(data);
            size_t remaining = count;
            do {
                current->name.BSFixedStringCS_dtor();
                ++current;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d463d0

// @f4 0x140d46430
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::~BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46440 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_14();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_Manager_TransientRefDataArray::BSTArray_dtor_14()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46440

// @f4 0x140d46470
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::~BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46480 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_15();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::BSTArray_dtor_15()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46480

// @f4 0x140d464b0
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::~BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140d464c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_16();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_16()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140d464c0

// @f4 0x140d464e0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_140d464f0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_17(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140d464f0

// @f4 0x140d46510
// BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>::~BSTArray<BGSSceneFillerData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46520 {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_18();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneFillerDataArray::BSTArray_dtor_18()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46520

// @f4 0x140d46550
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >   bstarray.inl:155
namespace f4m_140d46560 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140d46560_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140d46560 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[256];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140d46560();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140d46560::Clear_140d46560() {
    if (Data()) {
        uint32_t n = size;
        _140d46560_Elem* p = (_140d46560_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_140d46560

// @f4 0x140d465d0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:155
namespace f4m_140d465e0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls_140d465e0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x38];
    uint32_t count;
};

extern "C" void BSTArray_dtor_19(Cls_140d465e0* self)
{
    uint32_t flag = self->flags >> 31;
    void* ptr;
    if (flag != 0) {
        ptr = &self->data;
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        uint32_t count = self->count;
        void** items;
        if (flag != 0) {
            items = &self->data;
        } else {
            items = static_cast<void**>(self->data);
        }
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(items);
                ++items;
                --n;
            } while (n != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace f4m_140d465e0

// @f4 0x140d46650
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::~BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46660 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_20(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140d46660

// @f4 0x140d466d0
// BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>::~BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d466e0 {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_21();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEnableManager_EnableLayerArray::BSTArray_dtor_21()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d466e0

// @f4 0x140d467c0
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::~BSTCommonScrapHeapMessageQueue<BSPackedTask>   bstmessagequeue.h:616
namespace f4m_140d467d0 {
// One packed task (the queue element).
struct BSPackedTask
{
    uint8_t bytes[0x80];
};

// The message queue.
struct Self
{
    void** vtable;            // 0x00
    volatile long lock;       // 0x08
};

extern "C" void* DAT_142d3bc88[];
extern "C" void* DAT_142d3bc18[];

// Drains the queue through the derived process virtual.
extern "C" void BSTCommonScrapHeapMessageQueue_dtor(Self* self)
{
    self->vtable = DAT_142d3bc88;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));

    long zero = 0;
    bool more;
    do
    {
        bool acquired = _InterlockedCompareExchange((long*)(void*)&self->lock, 1, zero) == 0;
        if (!acquired)
            break;

        _mm_mfence();
        more = ((bool (*)(Self*, BSPackedTask*))self->vtable[6])(self, &task);
        _mm_mfence();
        _InterlockedCompareExchange((long*)(void*)&self->lock, zero, 1);
    }
    while (more);

    self->vtable = DAT_142d3bc18;
}
}   // namespace f4m_140d467d0

// @f4 0x140d468f0
// BSTEventSource<InventoryInterface::CountChangedEvent>::~BSTEventSource<InventoryInterface::CountChangedEvent>
namespace f4m_140d46900 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46900

// @f4 0x140d46990
// BSTEventSource<ActorEquipManagerEvent::Event>::~BSTEventSource<ActorEquipManagerEvent::Event>
namespace f4m_140d469a0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d469a0

// @f4 0x140d46a30
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::~BSTEventSource<InventoryInterface::FavoriteChangedEvent>
namespace f4m_140d46a40 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46a40

// @f4 0x140d46ad0
// BSTEventSource<MainStatus::StageEvent>::~BSTEventSource<MainStatus::StageEvent>
namespace f4m_140d46ae0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_5(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46ae0

// @f4 0x140d46c10
// BSTEventSource<InputEnableLayerDestroyedEvent>::~BSTEventSource<InputEnableLayerDestroyedEvent>
namespace f4m_140d46c20 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_7(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46c20

// @f4 0x140d46cb0
// BSTEventSource<LooksMenuEvent>::~BSTEventSource<LooksMenuEvent>
namespace f4m_140d46cc0 {
// Releases the three guarded arrays held by the owner, from last to first.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

struct GuardedArray {
    BSTArrayHeapAllocator allocator; // 0x0
    BSSpinLock lock;                 // 0x10
};

struct Owner {
    uint64_t reserved;               // 0x0
    GuardedArray arrays[3];          // 0x8, 0x20, 0x38
};

void BSTEventSource_dtor(Owner* self)
{
    GuardedArray* a2 = &self->arrays[2];
    if (a2->allocator.data) {
        a2->allocator.Deallocate();
        a2->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a2->lock);
    BSTArrayHeapAllocator_dtor(&a2->allocator);

    GuardedArray* a1 = &self->arrays[1];
    if (a1->allocator.data) {
        a1->allocator.Deallocate();
        a1->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a1->lock);
    BSTArrayHeapAllocator_dtor(&a1->allocator);

    GuardedArray* a0 = &self->arrays[0];
    if (a0->allocator.data) {
        a0->allocator.Deallocate();
        a0->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a0->lock);
    BSTArrayHeapAllocator_dtor(&a0->allocator);
}
}   // namespace f4m_140d46cc0

// @f4 0x140d46d50
// BSTEventSource<OtherEventEnabledEvent>::~BSTEventSource<OtherEventEnabledEvent>
namespace f4m_140d46d60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_8(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46d60

// @f4 0x140d46df0
// BSTEventSource<UserEventEnabledEvent>::~BSTEventSource<UserEventEnabledEvent>
namespace f4m_140d46e00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_9(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46e00

// @f4 0x140d46ed0
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::~BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>   bstlist.inl:138
namespace f4m_140d46ee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTList_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor(void* apArg1)
{
    BSTList_Clear(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140d46ee0

// @f4 0x140d46f40
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointer   bstobjectarena.h:149
namespace f4m_140d46f50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140d46f50

// @f4 0x140d47060
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140d47070 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_140d47070 {
    uint32_t items[32];
    Page_140d47070* next;
};

struct ChunkQueue_140d47070 {
    uint64_t unk00;
    Page_140d47070* head;
    Page_140d47070** tailNext;
    Page_140d47070* tail;
    Page_140d47070* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_140d47070* cur, Page_140d47070* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_140d47070();
};

// Drains remaining uint32 items and releases all active and free-list pages.
// src: reasoned name
ChunkQueue_140d47070::~ChunkQueue_140d47070() {
    while (count != 0) {
        Page_140d47070* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_140d47070* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140d47070

// @f4 0x140d471a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1024
namespace f4m_140d471b0 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140d471b0

// @f4 0x140d47270
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1024
namespace f4m_140d47280 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_2(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_2(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140d47280

// @f4 0x140d47870
// BSTValueEvent<HUDSubtitleDisplayData>::~BSTValueEvent<HUDSubtitleDisplayData>
namespace f4m_140d47880 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d47880

// @f4 0x140d47970
// ActiveSetForAnimationDrivenAllowControlsRotationActorDescription::~ActiveSetForAnimationDrivenAllowControlsRotationActorDescription
namespace f4m_140d47980 {
extern void* DAT_145ac6198;

void BSTArray_dtor_22(uint8_t* field);
void BSTArray_dtor_23(void* object);

struct Object
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor(Object* object)
{
    DAT_145ac6198 = 0;
    BSTArray_dtor_22(&object->unknown110);
    BSTArray_dtor_23(object);
}
}   // namespace f4m_140d47980

// @f4 0x140d479a0
// ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription::~ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription
namespace f4m_140d479b0 {
extern uint64_t DAT_145ac61a8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d479b0

// @f4 0x140d479d0
// ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription::~ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription
namespace f4m_140d479e0 {
extern uint64_t DAT_145ac6188;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6188 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d479e0

// @f4 0x140d47a00
// ActiveSetForDirectControlActorDescription::~ActiveSetForDirectControlActorDescription
namespace f4m_140d47a10 {
extern uint64_t DAT_145ac6168;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6168 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a10

// @f4 0x140d47a30
// ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription::~ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription
namespace f4m_140d47a40 {
extern uint64_t DAT_145ac6158;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6158 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a40

// @f4 0x140d47a60
// ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription
namespace f4m_140d47a70 {
extern uint64_t DAT_145ac61a0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61a0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47a70

// @f4 0x140d47a90
// ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription
namespace f4m_140d47aa0 {
extern uint64_t DAT_145ac61b0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47aa0

// @f4 0x140d47ac0
// ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription::~ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription
namespace f4m_140d47ad0 {
extern uint64_t DAT_145ac6190;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6190 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47ad0

// @f4 0x140d47af0
// ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription::~ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription
namespace f4m_140d47b00 {
extern uint64_t DAT_145ac6150;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6150 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b00

// @f4 0x140d47b20
// ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription::~ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription
namespace f4m_140d47b30 {
extern uint64_t DAT_145ac6140;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6140 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b30

// @f4 0x140d47b50
// ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription::~ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription
namespace f4m_140d47b60 {
struct RuntimeState {
    unsigned char ownerState[0x110];
    void* activeTask;
};

extern "C" {
    extern RuntimeState* DAT_145ac6148;
    void BSTArray_dtor_22(void**);
    void BSTArray_dtor_23(RuntimeState*);
}

void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor(RuntimeState* state)
{
    DAT_145ac6148 = 0;
    BSTArray_dtor_22(&state->activeTask);
    BSTArray_dtor_23(state);
}
}   // namespace f4m_140d47b60

// @f4 0x140d47b80
// ActiveSetForMotionDrivenActorDescription::~ActiveSetForMotionDrivenActorDescription
namespace f4m_140d47b90 {
extern uint64_t DAT_145ac6130;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6130 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47b90

// @f4 0x140d47bb0
// ActiveSetForMotionDrivenControlsActorDescription::~ActiveSetForMotionDrivenControlsActorDescription
namespace f4m_140d47bc0 {
extern uint64_t DAT_145ac6178;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenControlsActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6178 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47bc0

// @f4 0x140d47be0
// ActiveSetForMotionDrivenControlsWithTweenerActorDescription::~ActiveSetForMotionDrivenControlsWithTweenerActorDescription
namespace f4m_140d47bf0 {
extern uint64_t DAT_145ac6180;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6180 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47bf0

// @f4 0x140d47c10
// ActiveSetForMotionDrivenFlightActorDescription::~ActiveSetForMotionDrivenFlightActorDescription
namespace f4m_140d47c20 {
struct CachedRecord
{
    const char* name;
    const char* source;
    uint64_t payload[2];
};

template<size_t Capacity>
struct InlineRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        CachedRecord* heapRecords;
        CachedRecord inlineRecords[Capacity];
    };
    uint32_t count;
};

struct RecordCache
{
    InlineRecordArray<8> primaryRecords;
    InlineRecordArray<32> secondaryRecords;

    void ActiveSetForMotionDrivenFlightActorDescription_dtor();
};

extern RecordCache* DAT_145ac6138;
void BSTArray_dtor_23(InlineRecordArray<8>* records);
void BSTArray_dtor_22(InlineRecordArray<32>* records);

void RecordCache::ActiveSetForMotionDrivenFlightActorDescription_dtor()
{
    DAT_145ac6138 = 0;
    BSTArray_dtor_22(&secondaryRecords);
    BSTArray_dtor_23(&primaryRecords);
}
}   // namespace f4m_140d47c20

// @f4 0x140d47c40
// ActiveSetForMotionDrivenFlightLowActorDescription::~ActiveSetForMotionDrivenFlightLowActorDescription
namespace f4m_140d47c50 {
extern uint64_t DAT_145ac61c0;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenFlightLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c0 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47c50

// @f4 0x140d47c70
// ActiveSetForMotionDrivenLandLowActorDescription::~ActiveSetForMotionDrivenLandLowActorDescription
namespace f4m_140d47c80 {
extern uint64_t DAT_145ac61b8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForMotionDrivenLandLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61b8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47c80

// @f4 0x140d47ca0
// ActiveSetForNodeFollowingActorDescription::~ActiveSetForNodeFollowingActorDescription
namespace f4m_140d47cb0 {
extern uint64_t DAT_145ac6160;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForNodeFollowingActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6160 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47cb0

// @f4 0x140d47cd0
// ActiveSetForPlannerDirectControlActorDescription::~ActiveSetForPlannerDirectControlActorDescription
namespace f4m_140d47ce0 {
extern uint64_t DAT_145ac6170;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForPlannerDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac6170 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47ce0

// @f4 0x140d47d00
// ActiveSetForStaticPathDescription::~ActiveSetForStaticPathDescription
namespace f4m_140d47d10 {
extern uint64_t DAT_145ac61c8;

void BSTArray_dtor_23(void*);
void BSTArray_dtor_22(void*);

void ActiveSetForStaticPathDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    DAT_145ac61c8 = 0;
    BSTArray_dtor_22(adjustedPtr);
    BSTArray_dtor_23(apArg1);
}
}   // namespace f4m_140d47d10

// @f4 0x140d47d30
// ActorEquipManager::~ActorEquipManager
namespace f4m_140d47d40 {
extern "C" void BSTEventSource_dtor_3(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void ActorEquipManager_dtor(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor_3((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d47d40

// @f4 0x140d47d70
// BGSImpactManager::~BGSImpactManager
namespace f4m_140d47d80 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d47d80 : BSTArrayHeapAllocator {
    BSTArrayBase items;           // 0x10

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct SoundSinks_140d47d80 {
    void* footstepVtable;         // 0x00
    void* combatImpactVtable;     // 0x08
    void* collisionSoundVtable;   // 0x10
    uint8_t unk18[8];
    void* unk20;                  // 0x20
    ItemArray_140d47d80 items;    // 0x28
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1459da120;
extern void* DAT_142d3bb88[];
extern void* DAT_142d3bba0[];
extern void* DAT_142d3bbb8[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTList_Clear(void** slot);

void BGSImpactManager_dtor(SoundSinks_140d47d80* sinks)
{
    sinks->items.Destroy();
    BSTList_Clear(&sinks->unk20);
    void* block = sinks->unk20;
    if (block) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        sinks->unk20 = 0;
    }
    DAT_1459da120 = 0;
    sinks->collisionSoundVtable = DAT_142d3bbb8;
    sinks->combatImpactVtable = DAT_142d3bba0;
    sinks->footstepVtable = DAT_142d3bb88;
}
}   // namespace f4m_140d47d80

// @f4 0x140d47e30
// BGSInventoryInterface::~BGSInventoryInterface
namespace f4m_140d47e40 {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_dtor_24), then the singleton base clears the instance pointer (DAT_1458d4980).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager140d47e40;
extern Manager140d47e40* DAT_1458d4980;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase140d47e40
{
    ~SingletonBase140d47e40() throw() { DAT_1458d4980 = 0; }
};

struct FirstPart140d47e40
{
    ~FirstPart140d47e40() throw() { BSTEventSource_dtor_2(); }
    void BSTEventSource_dtor_2() throw();

    char unk00[0x58];
};

struct SecondPart140d47e40
{
    ~SecondPart140d47e40() throw() { BSTEventSource_dtor_4(); }
    void BSTEventSource_dtor_4() throw();

    char unk00[0x58];
};

struct PodArray140d47e40
{
    ~PodArray140d47e40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager140d47e40 : SingletonBase140d47e40
{
    ~Manager140d47e40();

    void* unk00;                  // 00
    FirstPart140d47e40 first;     // 08
    SecondPart140d47e40 second;   // 60
    PodArray140d47e40 items;      // b8
};

Manager140d47e40::~Manager140d47e40()
{
}
}   // namespace f4m_140d47e40

// @f4 0x140d47ea0
// BGSRangeFormationsSingleton::~BGSRangeFormationsSingleton
namespace f4m_140d47eb0 {
struct Part18_140d47eb0 { char data[0x30]; };
struct Part48_140d47eb0 { char data[8]; };

void BSTScatterTableBase_dtor_2(Part48_140d47eb0* part) throw();
void BSTScatterTableBase_dtor(Part18_140d47eb0* part) throw();

struct Manager_140d47eb0
{
    void BGSRangeFormationsSingleton_dtor();

    char pad00[0x18];
    Part18_140d47eb0 part18;    // 0x18
    Part48_140d47eb0 part48;    // 0x48
};

extern Manager_140d47eb0* DAT_1458ceb20;

// Shuts the manager down and clears the global instance pointer.
void Manager_140d47eb0::BGSRangeFormationsSingleton_dtor()
{
    BSTScatterTableBase_dtor_2(&part48);
    BSTScatterTableBase_dtor(&part18);
    DAT_1458ceb20 = 0;
}
}   // namespace f4m_140d47eb0

// @f4 0x140d47ed0
// BGSSceneFillerSingleton::~BGSSceneFillerSingleton
namespace f4m_140d47ee0 {
struct Array_140d47ee0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct ArrayOwner_140d47ee0
{
    void* unknown00;                    // 0x00
    Array_140d47ee0 items;              // 0x08
};

extern void* DAT_145a057e0;

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

// Tears down the owner's array and clears the singleton pointer DAT_145a057e0.
void BGSSceneFillerSingleton_dtor(ArrayOwner_140d47ee0* owner)
{
    Array_140d47ee0* items = &owner->items;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d47ee0

// @f4 0x140d47f20
// BSAudioInit::~BSAudioInit
namespace f4m_140d47f30 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x18 and +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    First first;
    char unknown019[0x7];
    Second second;

    void BSAudioInit_dtor();
};

void BSFixedString_dtor(Second* second);
void BSFixedString_dtor(First* first);

// Tears the members down, last first.
void Owner::BSAudioInit_dtor()
{
    BSFixedString_dtor(&second);
    BSFixedString_dtor(&first);
}
}   // namespace f4m_140d47f30

// @f4 0x140d47f50
// BSInputEnableManager::~BSInputEnableManager
namespace f4m_140d47f60 {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class FixedStringArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~FixedStringArray_140d47f60() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                BSFixedString* e = (BSFixedString*)data;
                uint64_t i = n;
                do {
                    e->~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class PlainArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~PlainArray_140d47f60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class CustomArray_140d47f60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void BSTArray_Clear(bool flag) throw();
    ~CustomArray_140d47f60() throw()
    {
        BSTArray_Clear(true);
    }
};

struct PartA_140d47f60 { ~PartA_140d47f60() throw(); };
struct PartB_140d47f60 { ~PartB_140d47f60() throw(); };
struct PartC_140d47f60 { ~PartC_140d47f60() throw(); };

extern void* DAT_1458d0780;

void BSTEventSource_dtor_7(void* p) throw();
void BSTEventSource_dtor_8(void* p) throw();
void BSTEventSource_dtor_9(void* p) throw();

struct Mgr_140d47f60
{
    char pad00[8];
    char partC[0x58];                       // 0x08
    char partB[0x58];                       // 0x60
    char partA[0x78];                       // 0xb8
    PlainArray_140d47f60 plain;             // 0x130
    CustomArray_140d47f60 custom;           // 0x148
    FixedStringArray_140d47f60 names;       // 0x160

    void BSInputEnableManager_dtor();
};

void Mgr_140d47f60::BSInputEnableManager_dtor()
{
    names.~FixedStringArray_140d47f60();
    custom.~CustomArray_140d47f60();
    plain.~PlainArray_140d47f60();
    BSTEventSource_dtor_7(partA);
    BSTEventSource_dtor_8(partB);
    BSTEventSource_dtor_9(partC);
    DAT_1458d0780 = 0;
}
}   // namespace f4m_140d47f60

// @f4 0x140d48050
// BSPackedTaskQueue::~BSPackedTaskQueue   bspackedtaskqueue.h:134
namespace f4m_140d48060 {
void* memset_f(void* destination, int value, size_t size); // memset (the statically linked CRT copy)

struct Reader_140d48060;
void BSTCommonScrapHeapMessageQueue_dtor(Reader_140d48060* reader);

struct Reader_140d48060
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool ReadLine(char* buffer); // slot 4

    void BSPackedTaskQueue_dtor(); // skip to the end
};

void Reader_140d48060::BSPackedTaskQueue_dtor()
{
    {
        char buffer[0x80];
        memset_f(buffer, 0, sizeof(buffer));
        while (ReadLine(buffer))
        {
        }
    }
    BSTCommonScrapHeapMessageQueue_dtor(this);
}
}   // namespace f4m_140d48060

// @f4 0x140d480c0
// ConsoleLog::~ConsoleLog
namespace f4m_140d480d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char* DAT_1458e0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleLog_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
        DAT_1458e0ae0 = 0;
        return;
    }
    DAT_1458e0ae0 = 0;
}
}   // namespace f4m_140d480d0

// @f4 0x140d48130
// HelpMessageManager::Data::~Data
namespace f4m_140d48140 {
void BSFixedString_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_Data_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x18));
    BSFixedString_dtor((arg0 + 0x10));
    BSFixedString_dtor((arg0 + 0x8));
}
}   // namespace f4m_140d48140

// @f4 0x140d48160
// MovementControllerActiveSetDescription::Description::~Description
namespace f4m_140d48170 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void MovementControllerActiveSetDescription_Description_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_140d48170

// @f4 0x140d481a0
// HUDSubtitleDisplayEvent::~HUDSubtitleDisplayEvent
namespace f4m_140d481b0 {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDSubtitleDisplayEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140d481b0

// @f4 0x140d481d0
// HelpMessageManager::~HelpMessageManager
namespace f4m_140d481e0 {
void BSTArray_dtor_20(char*);
extern char DAT_142d18578[];
extern char* DAT_1459da118;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_dtor(char* arg0)
{
    BSTArray_dtor_20((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d18578;
    DAT_1459da118 = 0;
}
}   // namespace f4m_140d481e0

// @f4 0x140d48210
// BGSImpactManager::ImpactDebugDataManager::~ImpactDebugDataManager
namespace f4m_140d48220 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_ImpactDebugDataManager_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140d48220

// @f4 0x140d48270
// LoadedSetForHighActorDescription::~LoadedSetForHighActorDescription
namespace f4m_140d48280 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6110;

void LoadedSetForHighActorDescription_dtor(void* param) {
    DAT_145ac6110 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d48280

// @f4 0x140d482a0
// LoadedSetForHighActorWithFlightDescription::~LoadedSetForHighActorWithFlightDescription
namespace f4m_140d482b0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6118;

void LoadedSetForHighActorWithFlightDescription_dtor(void* param) {
    DAT_145ac6118 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d482b0

// @f4 0x140d482d0
// LoadedSetForLowActorDescription::~LoadedSetForLowActorDescription
namespace f4m_140d482e0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6120;

void LoadedSetForLowActorDescription_dtor(void* param) {
    DAT_145ac6120 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d482e0

// @f4 0x140d48300
// LoadedSetForLowActorWithFlightDescription::~LoadedSetForLowActorWithFlightDescription
namespace f4m_140d48310 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

extern "C" uint64_t DAT_145ac6128;

void LoadedSetForLowActorWithFlightDescription_dtor(void* param) {
    DAT_145ac6128 = 0;
    BSTArray_dtor_25((uint8_t*)param + 0x50);
    BSTArray_dtor_19(param);
}
}   // namespace f4m_140d48310

// @f4 0x140d48330
// LooksMenuEventHelper::~LooksMenuEventHelper
namespace f4m_140d48340 {
extern "C" void BSTEventSource_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void LooksMenuEventHelper_dtor(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d48340

// @f4 0x140d48370
// Explosion::Manager::~Manager   explosion.h:225
namespace f4m_140d48380 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Manager {
    uint8_t pad0[0x10];
    PtrArr listData;
    PtrArr TransientRefA;
};

extern void* DAT_145a6ad70;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor((BSTArrayBase*)a);
    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)a);
}

void Explosion_Manager_dtor(Manager* apArg1)
{
    DestroyArr(&apArg1->TransientRefA);
    DestroyArr(&apArg1->listData);
    DAT_145a6ad70 = 0;
}
}   // namespace f4m_140d48380

// @f4 0x140d483f0
// Hazard::Manager::~Manager   hazard.h:82
namespace f4m_140d48400 {
// Hazard_Manager_dtor: tears down the given object, the one DAT_145a6bd90 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6bd90;

void Hazard_Manager_dtor(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6bd90 = 0;
}
}   // namespace f4m_140d48400

// @f4 0x140d48440
// NonActorMagicCaster::Manager::~Manager   nonactormagiccaster.h:64
namespace f4m_140d48450 {
// NonActorMagicCaster_Manager_dtor: tears down the given object, the one DAT_145a6ab60 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void NonActorMagicCaster_Manager_dtor(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6ab60 = 0;
}
}   // namespace f4m_140d48450

// @f4 0x140d484b0
// MovementControllerActiveSetDescription::~MovementControllerActiveSetDescription
namespace f4m_140d484c0 {
// MovementControllerActiveSetDescription_dtor: runs BSTArray_dtor_22 on its part at +0x110, then BSTArray_dtor_23 on itself.
// src: reasoned (name unknown)
struct Inner_140d484c0 {
    uint64_t unk00;  // 00

    void BSTArray_dtor_22();
};

struct Object_140d484c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    Inner_140d484c0 part;  // 110

    void BSTArray_dtor_23();
    void MovementControllerActiveSetDescription_dtor();
};

void Object_140d484c0::MovementControllerActiveSetDescription_dtor()
{
    part.BSTArray_dtor_22();
    BSTArray_dtor_23();
}
}   // namespace f4m_140d484c0

// @f4 0x140d484e0
// MovementControllerLoadedSetDescription::~MovementControllerLoadedSetDescription
namespace f4m_140d484f0 {
extern "C" {
    void BSTArray_dtor_25(void* param);
    void BSTArray_dtor_19(void* param);
}

void MovementControllerLoadedSetDescription_dtor(void* self) {
    BSTArray_dtor_25((uint8_t*)self + 0x50);
    BSTArray_dtor_19(self);
}
}   // namespace f4m_140d484f0

// @f4 0x140d48a20
// NiPointer<SceneGraph>::operator=   nismartpointer.h:155
namespace f4m_140d48a30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d48a30

// @f4 0x140d48f40
// BSScrapHeapQueueElem<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScrapHeapQueueElem_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140d48f50

// @f4 0x140d48f90
// BSTCommonMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48fa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTCommonMessageQueue_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTCommonMessageQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d48fa0

// @f4 0x140d48fe0
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d48ff0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTCommonScrapHeapMessageQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonScrapHeapMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTCommonScrapHeapMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d48ff0

// @f4 0x140d49040
// BSTEventSink<BGSCollisionSoundEvent>::`scalar deleting destructor'
namespace f4m_140d49050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCollisionSoundEvent;

// src: RTTI (BSTEventSink<BGSCollisionSoundEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49050

// @f4 0x140d49090
// BSTEventSink<BGSCombatImpactEvent>::`scalar deleting destructor'
namespace f4m_140d490a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCombatImpactEvent;

// src: RTTI (BSTEventSink<BGSCombatImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCombatImpactEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490a0

// @f4 0x140d490e0
// BSTEventSink<BGSFootstepEvent>::`scalar deleting destructor'
namespace f4m_140d490f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSFootstepEvent;

// src: RTTI (BSTEventSink<BGSFootstepEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<BGSFootstepEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d490f0

// @f4 0x140d49130
// BSTEventSink<TESSleepStartEvent>::`scalar deleting destructor'
namespace f4m_140d49140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStartEvent;

// src: RTTI (BSTEventSink<TESSleepStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStartEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49140

// @f4 0x140d49180
// BSTEventSink<TESSleepStopEvent>::`scalar deleting destructor'
namespace f4m_140d49190 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStopEvent;

// src: RTTI (BSTEventSink<TESSleepStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStopEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49190

// @f4 0x140d491d0
// BSTEventSink<TESWaitStartEvent>::`scalar deleting destructor'
namespace f4m_140d491e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStartEvent;

// src: RTTI (BSTEventSink<TESWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStartEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d491e0

// @f4 0x140d49220
// BSTEventSink<TESWaitStopEvent>::`scalar deleting destructor'
namespace f4m_140d49230 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStopEvent;

// src: RTTI (BSTEventSink<TESWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStopEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d49230

// @f4 0x140d49270
// BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140d49280 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class HUDSubtitleDisplayEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VHUDSubtitleDisplayEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d49280

// @f4 0x140d492c0
// BSTMessageQueue<BSPackedTask>::`scalar deleting destructor'
namespace f4m_140d492d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTMessageQueue_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTMessageQueue_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d492d0

// @f4 0x140d493b0
// BSTValueEventSource<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
namespace f4m_140d493c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d493c0

// @f4 0x140d49490
// ActorEquipManager::`scalar deleting destructor'
namespace f4m_140d494a0 {
extern "C" void BSTEventSource_dtor_3(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_1459d75c8;

extern "C" void* ActorEquipManager_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTEventSource_dtor_3(static_cast<uint8_t*>(self) + 8);
    DAT_1459d75c8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d494a0

// @f4 0x140d49500
// AnimationObjects::`scalar deleting destructor'
namespace f4m_140d49510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AnimationObjects_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationObjects_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AnimationObjects_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49510

// @f4 0x140d49560
// AttractionObjectLOSManager::`scalar deleting destructor'
namespace f4m_140d49570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AttractionObjectLOSManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AttractionObjectLOSManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AttractionObjectLOSManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49570

// @f4 0x140d495c0
// BGSAIOperationsMeter::`scalar deleting destructor'
namespace f4m_140d495d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a01710;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSAIOperationsMeter_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145a01710 = 0;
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
}   // namespace f4m_140d495d0

// @f4 0x140d49610
// BGSDecalManager::`scalar deleting destructor'
namespace f4m_140d49620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDecalManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDecalManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49620

// @f4 0x140d49670
// BGSDismembermentManager::`scalar deleting destructor'
namespace f4m_140d49680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDismembermentManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDismembermentManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDismembermentManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49680

// @f4 0x140d496d0
// BGSGrassManager::`scalar deleting destructor'
namespace f4m_140d496e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSGrassManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSGrassManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSGrassManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d496e0

// @f4 0x140d49730
// BGSImpactManager::`scalar deleting destructor'
namespace f4m_140d49740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSImpactManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSImpactManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSImpactManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49740

// @f4 0x140d49790
// BGSInventoryInterface::`scalar deleting destructor'
namespace f4m_140d497a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSInventoryInterface_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInventoryInterface_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSInventoryInterface_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d497a0

// @f4 0x140d497f0
// BGSRangeFormationsSingleton::`scalar deleting destructor'
namespace f4m_140d49800 {
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_1458ceb20;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* BGSRangeFormationsSingleton_scalar_deleting_destructor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_2(p + 0x48);
    BSTScatterTableBase_dtor(p + 0x18);
    DAT_1458ceb20 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d49800

// @f4 0x140d49860
// BGSSceneFillerSingleton::`scalar deleting destructor'
namespace f4m_140d49870 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d49870 : BSTArrayHeapAllocator {
    BSTArrayBase items;               

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct TargetObject_140d49870 {
    void* unk00;                      
    ItemArray_140d49870 items;        
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a057e0;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

TargetObject_140d49870* BGSSceneFillerSingleton_scalar_deleting_destructor(TargetObject_140d49870* object, int flags)
{
    object->items.Destroy();
    DAT_145a057e0 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d49870

// @f4 0x140d498f0
// BSFaceGenManager::`scalar deleting destructor'
namespace f4m_140d49900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSFaceGenManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFaceGenManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49900

// @f4 0x140d49950
// BSGFxEventBuffer::`scalar deleting destructor'
namespace f4m_140d49960 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145aa46f8;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSGFxEventBuffer_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    DAT_145aa46f8 = 0;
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
}   // namespace f4m_140d49960

// @f4 0x140d499a0
// BSInputDeviceManager::`scalar deleting destructor'
namespace f4m_140d499b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputDeviceManager_dtor(void*, int);

void* BSInputDeviceManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputDeviceManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d499b0

// @f4 0x140d49a00
// BSInputEnableManager::`scalar deleting destructor'
namespace f4m_140d49a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSInputEnableManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSInputEnableManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSInputEnableManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49a10

// @f4 0x140d49a60
// BSMaterialManager::`scalar deleting destructor'
namespace f4m_140d49a70 {
struct MemoryManager;
struct PhysicsObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSMaterialManager_dtor(PhysicsObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PhysicsObject
{
    PhysicsObject* BSMaterialManager_scalar_deleting_destructor(uint32_t flags);
};

PhysicsObject* PhysicsObject::BSMaterialManager_scalar_deleting_destructor(uint32_t flags)
{
    BSMaterialManager_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140d49a70

// @f4 0x140d49ac0
// BSResourceReloadManager::`scalar deleting destructor'
namespace f4m_140d49ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResourceReloadManager_dtor(void*, int);

void* BSResourceReloadManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResourceReloadManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49ad0

// @f4 0x140d49b20
// BSThreadStagesManager::`scalar deleting destructor'
namespace f4m_140d49b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThreadStagesManager_dtor(void*, int);

void* BSThreadStagesManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSThreadStagesManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49b30

// @f4 0x140d49b80
// BSTreeManager::`scalar deleting destructor'
namespace f4m_140d49b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTreeManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTreeManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTreeManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49b90

// @f4 0x140d49be0
// BackgroundScreenModel::`scalar deleting destructor'
namespace f4m_140d49bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BackgroundScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BackgroundScreenModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49bf0

// @f4 0x140d49c40
// Calendar::`scalar deleting destructor'
namespace f4m_140d49c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Calendar_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Calendar_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Calendar_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49c50

// @f4 0x140d49cf0
// CombatManager::`scalar deleting destructor'
namespace f4m_140d49d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49d00

// @f4 0x140d49d50
// ConsoleLog::`scalar deleting destructor'
namespace f4m_140d49d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ConsoleLog_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleLog_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ConsoleLog_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49d60

// @f4 0x140d49db0
// ControlMap::`scalar deleting destructor'
namespace f4m_140d49dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_dtor(void*, int);

void* ControlMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ControlMap_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49dc0

// @f4 0x140d49e10
// HelpMessageManager::Data::`scalar deleting destructor'
namespace f4m_140d49e20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* HelpMessageManager_Data_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_140d49e20

// @f4 0x140d49e80
// MovementControllerActiveSetDescription::Description::`scalar deleting destructor'
namespace f4m_140d49e90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementControllerActiveSetDescription_Description_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d49e90

// @f4 0x140d49f40
// DynamicNavmesh::`scalar deleting destructor'
namespace f4m_140d49f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_dtor(void*, int);

void* DynamicNavmesh_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DynamicNavmesh_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49f50

// @f4 0x140d49fa0
// FileFinder::`scalar deleting destructor'
namespace f4m_140d49fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*, int);

void* FileFinder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FileFinder_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49fb0

// @f4 0x140d4a000
// HelpMessageManager::`scalar deleting destructor'
namespace f4m_140d4a010 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d18578[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459da118;
void* BSTArray_dtor_20(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* HelpMessageManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTArray_dtor_20(&apArg1->m20, apArg2);
    apArg1->m10 = DAT_142d18578;
    DAT_1459da118 = 0;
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
}   // namespace f4m_140d4a010

// @f4 0x140d4a190
// LooksMenuEventHelper::`scalar deleting destructor'
namespace f4m_140d4a1a0 {
extern "C" void BSTEventSource_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint64_t DAT_145a675a0;

extern "C" void* LooksMenuEventHelper_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTEventSource_dtor(static_cast<uint8_t*>(self) + 8);
    DAT_145a675a0 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140d4a1a0

// @f4 0x140d4a2c0
// Explosion::Manager::`scalar deleting destructor'
namespace f4m_140d4a2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Explosion_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Explosion_Manager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Explosion_Manager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a2d0

// @f4 0x140d4a320
// Hazard::Manager::`scalar deleting destructor'
namespace f4m_140d4a330 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140d4a330 : BSTArrayHeapAllocator {
    BSTArrayBase items;           

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Object_140d4a330 {
    uint64_t unk00;               
    ItemArray_140d4a330 array;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t DAT_145a6bd90;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

Object_140d4a330* Hazard_Manager_scalar_deleting_destructor(Object_140d4a330* object, int flags)
{
    object->array.Destroy();
    DAT_145a6bd90 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140d4a330

// @f4 0x140d4a3b0
// NonActorMagicCaster::Manager::`scalar deleting destructor'
namespace f4m_140d4a3c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a6ab60;

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct ArrayHolder_140d4a3c0 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner_140d4a3c0 {
    void* unk00;
    ArrayHolder_140d4a3c0 array;
};

Owner_140d4a3c0* NonActorMagicCaster_Manager_scalar_deleting_destructor(Owner_140d4a3c0* owner, int flags)
{
    owner->array.Destroy();

    DAT_145a6ab60 = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(owner, false);
    }

    return owner;
}
}   // namespace f4m_140d4a3c0

// @f4 0x140d4a440
// Projectile::Manager::`scalar deleting destructor'
namespace f4m_140d4a450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Projectile_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Projectile_Manager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Projectile_Manager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a450

// @f4 0x140d4a4a0
// MenuControls::`scalar deleting destructor'
namespace f4m_140d4a4b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MenuControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MenuControls_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MenuControls_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a4b0

// @f4 0x140d4a550
// MessageMenuManager::`scalar deleting destructor'
namespace f4m_140d4a560 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MessageMenuManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageMenuManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MessageMenuManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a560

// @f4 0x140d4a600
// MovementAvoidBoxManager::`scalar deleting destructor'
namespace f4m_140d4a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAvoidBoxManager_dtor(void*, int);

void* MovementAvoidBoxManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementAvoidBoxManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a610

// @f4 0x140d4a660
// MovementControllerSetDescriptions::`scalar deleting destructor'
namespace f4m_140d4a670 {
extern void MovementControllerSetDescriptions_dtor(void *thisPtr);                          // MovementControllerSetDescriptions::~MovementControllerSetDescriptions  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];   // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // MemoryManager initFence

// MovementControllerSetDescriptions::`scalar deleting destructor'  // src: PDB 1.10.155
void *MovementControllerSetDescriptions_scalar_deleting_destructor(void *thisPtr, int shouldDeallocate)
{
    MovementControllerSetDescriptions_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace f4m_140d4a670

// @f4 0x140d4a6c0
// MovementNavmeshBoundsManager::`scalar deleting destructor'
namespace f4m_140d4a6d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementNavmeshBoundsManager_dtor(void*, int);

void* MovementNavmeshBoundsManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementNavmeshBoundsManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a6d0

// @f4 0x140d4a720
// NavMeshObstacleManager::`scalar deleting destructor'
namespace f4m_140d4a730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void NavMeshObstacleManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshObstacleManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a730

// @f4 0x140d4a800
// PipboyDataManager::`scalar deleting destructor'
namespace f4m_140d4a810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyDataManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyDataManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4a810

// @f4 0x140d4a940
// SubtitleInfo::`scalar deleting destructor'
namespace f4m_140d4a950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* SubtitleInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140d4a950

// @f4 0x140d4a9a0
// SubtitleManager::`scalar deleting destructor'
namespace f4m_140d4a9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0ae0;
void* BSTArray_dtor(void*);
void* BSTValueEventSource_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubtitleManager_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(&apArg1->m28, apArg2);
    BSTArray_dtor(&apArg1->m8);
    DAT_1458d0ae0 = 0;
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
}   // namespace f4m_140d4a9b0

// @f4 0x140d4aad0
// UI3DSceneManager::`scalar deleting destructor'
namespace f4m_140d4aae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void UI3DSceneManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UI3DSceneManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UI3DSceneManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4aae0

// @f4 0x140d4ab30
// UIMessageQueue::`scalar deleting destructor'
namespace f4m_140d4ab40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessageQueue_dtor(void*, int);

void* UIMessageQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UIMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d4ab40

// @f4 0x140d4ab90
// UISaveLoadManager::`scalar deleting destructor'
namespace f4m_140d4aba0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d3bb78[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSScaleformExternalTexture
{
public:
    ~BSScaleformExternalTexture();

private:
    uint64_t textureState[3];
};

class UISaveLoadManager;
extern UISaveLoadManager* DAT_1459da208;

class UISaveLoadManager
{
public:
    void* Destroy(unsigned int flags);

private:
    const void* const* managerVtable;
    uint64_t singletonBase;
    BSScaleformExternalTexture ScreenshotTexture;
    Scaleform::GFx::Value SaveLoadEntryList;
};

// src: PC_PDB_2019 0x140d4aba0 (UISaveLoadManager scalar deleting destructor)
void* UISaveLoadManager::Destroy(unsigned int flags)
{
    managerVtable = DAT_142d3bb78;
    SaveLoadEntryList.Reset();
    ScreenshotTexture.~BSScaleformExternalTexture();
    DAT_1459da208 = 0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140d4aba0

// @f4 0x140d4acd0
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d4ace0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d4ace0

// @f4 0x140d4ad30
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140d4ad40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d4ad40

// @f4 0x140d4ad90
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140d4ada0 {
// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::Add(const BSTPoint2IntBSTPointDefaultOpsInt& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(item);
    }
    return index;
}
}   // namespace f4m_140d4ada0

// @f4 0x140d4ae00
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_140d4ae10 {
void* BSTObjectArena_Reserve_2(void*, void*);

int BSTObjectArena_Add_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140d4ae10

// @f4 0x140d4ae30
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140d4ae40 {
void* BSTObjectArena_Reserve_2(void*, void*);

int BSTObjectArena_Add_3(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140d4ae40

// @f4 0x140d4ae80
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4ae90 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSFootstepEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace f4m_140d4ae90

// @f4 0x140d4aec0
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4aed0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMainStatus_StageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace f4m_140d4aed0

// @f4 0x140d4af00
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4af10 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace f4m_140d4af10

// @f4 0x140d4af40
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d4af50 {
struct BSTPoint2IntBSTPointDefaultOpsInt;  // BSTPoint2<int,BSTPointDefaultOps<int>>
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTPoint2<int,BSTPointDefaultOps<int>>) */);
}
}   // namespace f4m_140d4af50

// @f4 0x140d4af80
// BSFlattenedBoneTree::AdjustBonesWorldTranslate   bsflattenedbonetree.h:1110
namespace f4m_140d4af90 {
struct Vec3_140d4af90 {
    float x, y, z;
    void Add(const float* d) {
        x += d[0];
        y += d[1];
        z += d[2];
    }
};

struct Elem_140d4af90 {
    char pad[0x70];
    Vec3_140d4af90 pos;
    char pad2[0xa0 - 0x7c];
};

struct Owner_140d4af90 {
    char pad[0x140];
    int count;
    int pad2;
    Elem_140d4af90* elems;

    void BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta);
};

void Owner_140d4af90::BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta) {
    for (int i = 0; i < count; ++i) {
        Elem_140d4af90* e = &elems[i];
        e->pos.Add(delta);
    }
}
}   // namespace f4m_140d4af90

// @f4 0x140d4b060
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140d4b070 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140d4b070

// @f4 0x140d4b0d0
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140d4b0e0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140d4b0e0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140d4b0e0

// @f4 0x140d4b140
// BSTValueEventSource<HUDSubtitleDisplayEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140d4b150 {
extern "C" {
    void __fastcall BSFixedStringCS_ctor(void* dst, const void* src); // BSFixedStringCS copy ctor
    void __fastcall BSFixedStringCS_dtor(void* s); // BSFixedStringCS dtor
    void* __fastcall BSTGlobalEvent_EventSource_ctor_3(void* mem, void* arg); // EventSource<HUDSubtitleDisplayEvent> ctor
    void __fastcall BSTEventSource_Notify_4(void* src, const void* ev); // Notify

    extern void* DAT_145a66968;
    extern uint8_t* DAT_1458cec18;
    extern uint8_t DAT_145a669e0[];
}

struct BSFixedStringCS {
    const char* data;
    inline BSFixedStringCS(const BSFixedStringCS& o) { BSFixedStringCS_ctor(this, &o); }
    inline ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct SubtitleData {
    BSFixedStringCS s1;
    BSFixedStringCS s2;
};

struct OptionalSubtitle {
    uint8_t buf[sizeof(SubtitleData)];
    bool bSet;
    uint8_t unk[7];

    inline SubtitleData* ptr() { return reinterpret_cast<SubtitleData*>(buf); }
    inline ~OptionalSubtitle() {
        if (bSet) {
            ptr()->~SubtitleData();
        }
    }
};

struct SubtitleSource_140d4b150 {
    uint64_t unk0;
    SubtitleData m_08;
    uint8_t m_18;
    uint8_t unk1[7];
    BSSpinLock m_20;

    inline void* GetEventSource() {
        if (!DAT_145a66968) {
            DAT_145a66968 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a669e0, DAT_1458cec18 + 0x10);
        }
        return DAT_145a66968;
    }

    void BroadcastEvent();
};

// src: PC_PDB_2019 0x140d4b150
void SubtitleSource_140d4b150::BroadcastEvent() {
    BSAutoLock<BSSpinLock> guard(m_20);
    if (m_18) {
        OptionalSubtitle ev;
        ev.bSet = false;
        new (ev.ptr()) SubtitleData(m_08);
        ev.bSet = true;
        void* src = GetEventSource();
        BSTEventSource_Notify_4(static_cast<uint8_t*>(src) + 0x10, &ev);
    } else {
        OptionalSubtitle ev;
        ev.bSet = false;
        void* src = GetEventSource();
        BSTEventSource_Notify_4(static_cast<uint8_t*>(src) + 0x10, &ev);
    }
}
}   // namespace f4m_140d4b150

// @f4 0x140d4b2b0
// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b2c0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b2c0

// @f4 0x140d4b2e0
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b2f0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMainStatus_StageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b2f0

// @f4 0x140d4b310
// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b320 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b320

// @f4 0x140d4b340
// BSTArray<BSTEventSink<OtherEventEnabledEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b350 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOtherEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b350

// @f4 0x140d4b370
// BSTArray<BSTEventSink<UserEventEnabledEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b380 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUserEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b380

// @f4 0x140d4b3a0
// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b3b0 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b3b0

// @f4 0x140d4b3d0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_140d4b3e0 {
struct BSFixedString_FUN_141b41e60
{
	~BSFixedString_FUN_141b41e60() throw();
	const char* data;
};

struct Pair_140d4b3e0
{
	BSFixedString_FUN_141b41e60 first;      // 0x00
	BSFixedString_FUN_141b41e60 second;     // 0x08
	char pad[0x10];
};

// Heap block or inline storage for 8 elements (bit 31 of the capacity word = inline).
struct SmallAllocator_140d4b3e0
{
	void* GetData() { return (capacity >> 31) ? (void*)&storage : storage.heap; }

	uint32_t capacity;                      // 0x00
	uint32_t pad04;
	union {
		void* heap;                         // 0x08
		char local[0x100];
	} storage;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator_140d4b3e0* self) throw();

template <class T>
struct SmallArray_140d4b3e0 : public SmallAllocator_140d4b3e0, public BSTArrayBase
{
	T* data() { return (T*)GetData(); }
	void BSTArray_Clear_2(bool freeStorage);
};

template <class T>
void SmallArray_140d4b3e0<T>::BSTArray_Clear_2(bool freeStorage)
{
	if (data())
	{
		uint32_t count = size;
		T* items = data();
		for (uint32_t i = 0; i < count; ++i)
			items[i].~T();
		if (freeStorage)
			BSTSmallArrayHeapAllocatorCore_Deallocate(this);
		size = 0;
	}
}

template struct SmallArray_140d4b3e0<Pair_140d4b3e0>;
}   // namespace f4m_140d4b3e0

// @f4 0x140d4b4f0
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b500 {
extern "C" void BSFixedStringCS_dtor(void* member);

struct _140d4b500_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x18];
    ~_140d4b500_Elem() { BSFixedStringCS_dtor(member); }
};

struct _ElementArray_140d4b500 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140d4b500_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140d4b500_Elem();
            ++p;
        }
    }

    void ClearElements_140d4b500(bool dealloc);
};

// Destroys all array elements via BSFixedStringCS_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140d4b500::ClearElements_140d4b500(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140d4b500_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b500

// @f4 0x140d4b560
// BSTArray<Explosion::Manager::TransientRefData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b570 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_Manager_TransientRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b570

// @f4 0x140d4b590
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b5a0 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b5a0

// @f4 0x140d4b5c0
// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b5d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140d4b5d0

// @f4 0x140d4b5f0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b600 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint32_t BSInputEnableLayer_DecRef(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  int64_t *value3;
  uint64_t value4;

  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if ((value1 != 0) && (value2 = BSInputEnableLayer_DecRef((uint64_t)(value1)), value2 == 0)) {
          if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
        }
        value3 = value3 + 1;
        value4 = value4 - 1;
      } while (value4 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b600

// @f4 0x140d4b6a0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::Clear   bstarray.inl:1188
namespace f4m_140d4b6b0 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140d4b6b0 {
    uint8_t raw[0x8];
    ~_Elem_140d4b6b0() { BSFixedString_dtor(this); }
};

struct _SmallArr_140d4b6b0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x100];
    };
    uint32_t size;

    _Elem_140d4b6b0* Data() {
        return local ? (_Elem_140d4b6b0*)inlineBuf : (_Elem_140d4b6b0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d4b6b0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d4b6b0();
            ++p;
        }
    }

    void ClearElements_140d4b6b0(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d4b6b0::ClearElements_140d4b6b0(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d4b6b0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b6b0

// @f4 0x140d4b730
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140d4b740 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct SmallArray_140d4b740
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_FUN_141b41e60* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x48 - 0x10];
    uint32_t size;                  // 0x48

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_Clear_4(bool freeMemory) throw();
};

void SmallArray_140d4b740::BSTArray_Clear_4(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_FUN_141b41e60* first = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        BSFixedString_FUN_141b41e60* it = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_FUN_141b41e60();
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140d4b740

// @f4 0x140d4b7b0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b7c0 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_5(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b7c0

// @f4 0x140d4b830
// BSTArray<BSInputEnableManager::EnableLayer,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d4b840 {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEnableManager_EnableLayerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b840

// @f4 0x140d4b860
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,Setting *,BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0> > >::Clear   bsthashmap.h:283
namespace f4m_140d4b870 {
// src: reasoned name — releases the embedded block and frees the tracked node list.
// Stand-in for a node of the linked list owned by the block.
struct DisposeNode {
    char reserved[0x40];
    DisposeNode* next;   // +0x40
};

// Stand-in for the block embedded in the owner at offset +8.
struct DisposeBlock {
    uint32_t count;          // +0
    uint32_t reserved04;
    void* recycler;          // +8, in/out pointer consumed by the release helper
    DisposeNode* head;       // +0x10, head of the node list
};

struct DisposeOwner {
    uint32_t reserved0;
    DisposeBlock block;      // +8
};

void BSTBTreePolicy_ClearNode(void* context, void** inOut, void* state, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(void* context, void* node);

void ReleaseDisposeBlock(DisposeOwner* owner, bool flag)
{
    DisposeBlock* block = &owner->block;
    uint32_t state;
    BSTBTreePolicy_ClearNode(block, &block->recycler, &state, flag);
    if (flag) {
        DisposeNode* node = block->head;
        while (node) {
            DisposeNode* old = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(block, old);
        }
    }
    block->count = 0;
}
}   // namespace f4m_140d4b870

// @f4 0x140d4b8d0
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::Clear   bstlist.inl:970
namespace f4m_140d4b8e0 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void BSTList_Clear(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_140d4b8e0

// @f4 0x140d4b950
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140d4b960 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140d4b960

// @f4 0x140d4baa0
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140d4bab0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140d4bab0

// @f4 0x140d4bbf0
// SettingCollectionMap<Setting>::Clear   setting.h:584
namespace f4m_140d4bc00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    uint8_t m120;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x20];
    uint32_t m68;
};

void BSTBTreePolicy_ClearNode(Object2*, void*, void*, int);
void BSFixedString_dtor(Object3*);

void SettingCollectionMap_Clear(Object* apArg1)
{
    void* allocatorUD;
    Object2* tree = (Object2*)((uint8_t*)apArg1 + 0x120);
    Object3* root = tree->m8;
    if (root != 0)
    {
        uint32_t count = root->m68;
        if (count != 0)
        {
            void** child = (void**)((uint8_t*)root + 0x40);
            Object3* key = root;
            do
            {
                BSTBTreePolicy_ClearNode(tree, child, &allocatorUD, 0);
                BSFixedString_dtor(key);
                key = (Object3*)((uint8_t*)key + 0x10);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(tree, child, &allocatorUD, 0);
        }
        root->m40 = tree->m10;
        root->m68 = 0;
        tree->m10 = root;
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
    else
    {
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
}
}   // namespace f4m_140d4bc00

// @f4 0x140d4be70
// FileFinder::Close   filefinder.h:160
namespace f4m_140d4be80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* FileFinder_pFinder;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*);

void FileFinder_Close()
{
    void* value = FileFinder_pFinder;
    if (value != 0) {
        FileFinder_dtor(value);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
}
}   // namespace f4m_140d4be80

// @f4 0x140d4bfa0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create   bstsingleton.h:217
namespace f4m_140d4bfb0 {
// src: PC_PDB_2019 0x140d4bfb0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create: builds the range-formations singleton in its
// static buffer (a lock and two empty handle-keyed maps) and records it as the instance.

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    volatile int iWriterThread;
    volatile int iLockCount;
};

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    explicit BSTHashMap(const uint32_t* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    Entry* pEntries;

};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static T* Create();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM
{
    static T* pSingleton;
};

extern const uint32_t DAT_14378f314;  // deadbeef sentinel
extern const uint32_t DAT_14378f318;  // deadbeef sentinel

struct RangeFollowerInfo;
struct RangeLeaderInfo;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t pad00;
    BSReadWriteLock MapsLock;
    BSTHashMap<uint32_t, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<uint32_t, RangeLeaderInfo*> LeaderInfoMap;

    BGSRangeFormationsSingleton() : FollowerInfoMap(&DAT_14378f314), LeaderInfoMap(&DAT_14378f318) {}
};

extern char DAT_145aa52d0[sizeof(BGSRangeFormationsSingleton)];  // cBuffer
extern BGSRangeFormationsSingleton* DAT_1458ceb20;  // pinstanceS

template <>
BGSRangeFormationsSingleton* BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create()
{
    BGSRangeFormationsSingleton* pSingleton = (BGSRangeFormationsSingleton*)DAT_145aa52d0;
    DAT_1458ceb20 = pSingleton;
    new (pSingleton) BGSRangeFormationsSingleton;
    return pSingleton;
}
}   // namespace f4m_140d4bfb0

// @f4 0x140d4c020
// BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::Create   bstsingleton.h:217
namespace f4m_140d4c030 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_4()
{
    DAT_145a057e0 = DAT_145aa5340;
    BSTArrayHeapAllocator_ctor(DAT_145aa5348);
    BSTArrayBase_ctor(DAT_145aa5358);
    return DAT_145aa5340;
}
}   // namespace f4m_140d4c030

// @f4 0x140d4c230
// BSTSingletonSDMOpStaticBuffer<Explosion::Manager>::Create   bstsingleton.h:217
namespace f4m_140d4c240 {
extern unsigned char DAT_145ab3ab0[];
union LockStorage {
    volatile uint64_t whole;
    volatile uint32_t parts[2];
};
extern LockStorage DAT_145ab3ab4;
extern volatile uint32_t DAT_145ab3ab8;
extern unsigned char DAT_145ab3ac0[];
extern unsigned char DAT_145ab3ad0[];
extern unsigned char DAT_145ab3ad8[];
extern unsigned char DAT_145ab3ae8[];
extern volatile void* DAT_145a6ad70;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_2(void)
{
    uint8_t* buffer = (uint8_t*)DAT_145ab3ab0;
    DAT_145ab3ab4.parts[0] = 0;
    DAT_145a6ad70 = buffer;
    DAT_145ab3ab8 = 0;
    (void)DAT_145ab3ab4.whole;
    BSTArrayHeapAllocator_ctor((void*)DAT_145ab3ac0);
    BSTArrayBase_ctor((void*)DAT_145ab3ad0);
    BSTArrayHeapAllocator_ctor((void*)DAT_145ab3ad8);
    BSTArrayBase_ctor((void*)DAT_145ab3ae8);
    return buffer;
}
}   // namespace f4m_140d4c240

// @f4 0x140d4c2a0
// BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::Create   bstsingleton.h:217
namespace f4m_140d4c2b0 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_5()
{
    DAT_145a6bd90 = DAT_145ab3af0;
    BSTArrayHeapAllocator_ctor(DAT_145ab3af8);
    BSTArrayBase_ctor(DAT_145ab3b08);
    return DAT_145ab3af0;
}
}   // namespace f4m_140d4c2b0

// @f4 0x140d4c3f0
// BSTSingletonSDMOpStaticBuffer<SubtitleManager>::Create   bstsingleton.h:217
namespace f4m_140d4c400 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void BSTValueEventSource_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_Create_6()
{
    DAT_1458d0ae0 = DAT_145abd6d0;
    BSTArrayHeapAllocator_ctor(DAT_145abd6d8);
    BSTArrayBase_ctor(DAT_145abd6e8);
    DAT_145abd6f0 = BSUntypedPointerHandle_hNull;
    BSTValueEventSource_ctor(DAT_145abd6f8);
    return DAT_145abd6d0;
}
}   // namespace f4m_140d4c400

// @f4 0x140d4c480
// BGSTerrainManager::DeallocateStaticNodes   bgsterrainmanager.h:76
namespace f4m_140d4c490 {
// A reference-counted engine object: the vtable, then the shared count.
// src: reasoned name (??_7NiRefObject@@6B@: deleting destructor, DeleteThis)
struct NiRefObject {
    virtual void Unknown0();
    virtual void Release();
    long refCount;  // 0x08
};

// The module singletons cleared at shutdown.  src: reasoned name
extern "C" NiRefObject* BGSTerrainManager_spTreeNode;
extern "C" NiRefObject* BGSTerrainManager_spLODLandRoot;
extern "C" NiRefObject* BGSTerrainManager_spLODObjectRoot;
extern "C" NiRefObject* BGSTerrainManager_spWaterNode;

// Drops the global's reference and clears the slot.  src: reasoned name
static inline void ReleaseSlot(NiRefObject*& slot)
{
    NiRefObject* object = slot;
    if (object != NULL) {
        slot = NULL;
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}

void BGSTerrainManager_DeallocateStaticNodes()
{
    ReleaseSlot(BGSTerrainManager_spTreeNode);
    ReleaseSlot(BGSTerrainManager_spLODLandRoot);
    ReleaseSlot(BGSTerrainManager_spLODObjectRoot);
    ReleaseSlot(BGSTerrainManager_spWaterNode);
}
}   // namespace f4m_140d4c490

// @f4 0x140d4c520
// Sky::DeleteInstance   sky.h:441
namespace f4m_140d4c530 {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Child {virtual ~Child();};extern Child* Sky_pInstance;
void Sky_DeleteInstance(){delete Sky_pInstance;Sky_pInstance=0;}
}   // namespace f4m_140d4c530

// @f4 0x140d4c560
// BSTSingletonSDMOpStaticBuffer<ActorEquipManager>::Destroy   bstsingleton.h:225
namespace f4m_140d4c570 {
extern "C" void BSTEventSource_dtor_3(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor_3((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d4c570

// @f4 0x140d4c620
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Destroy   bstsingleton.h:225
namespace f4m_140d4c630 {
void BSTScatterTableBase_dtor(char*);
void BSTScatterTableBase_dtor_2(char*);
extern char* DAT_1458ceb20;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMOpStaticBuffer_Destroy_2(char* arg0)
{
    BSTScatterTableBase_dtor_2((arg0 + 0x48));
    BSTScatterTableBase_dtor((arg0 + 0x18));
    DAT_1458ceb20 = 0;
}
}   // namespace f4m_140d4c630

// @f4 0x140d4c650
// BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton>::Destroy   bstsingleton.h:225
namespace f4m_140d4c660 {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" uint64_t DAT_145a057e0;

struct SubObj {
    BSTArrayHeapAllocator alloc;     // 0x00
    uint32_t lock;                   // 0x10
};

struct AllocatorPool {
    char pad0[8];                    // 0x00
    SubObj sub;                      // 0x08
};

void BSTSingletonSDMOpStaticBuffer_Destroy_3(AllocatorPool* pool) {
    SubObj* s = &pool->sub;
    if (s->alloc.data != nullptr) {
        s->alloc.Deallocate();
        s->lock = 0;
    }
    BSTArrayBase_dtor(&s->lock);
    BSTArrayHeapAllocator_dtor(&s->alloc);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d4c660

// @f4 0x140d4c860
// BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper>::Destroy   bstsingleton.h:225
namespace f4m_140d4c870 {
extern "C" void BSTEventSource_dtor(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy_4(void* self)
{
    
    
    
    
    
    BSTEventSource_dtor((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d4c870

// @f4 0x140d4c8a0
// BSTSingletonSDMOpStaticBuffer<Hazard::Manager>::Destroy   bstsingleton.h:225
namespace f4m_140d4c8b0 {
// Resets the array's size field.  src: reasoned name
void BSTArrayBase_dtor(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void BSTArrayHeapAllocator_dtor(void* array);

// Global array pointer cleared when the array is released.  src: reasoned name
extern "C" void* DAT_145a6bd90;

// Heap array of pointers.  src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Object holding the array at +8.  src: reasoned name
struct ArrayOwner {
    char pad000[8];
    PointerArray array;     // +8
};

// Releases the object's array and clears the global.  src: reasoned name
void BSTSingletonSDMOpStaticBuffer_Destroy_5(ArrayOwner* self)
{
    PointerArray* array = &self->array;
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
    DAT_145a6bd90 = 0;
}
}   // namespace f4m_140d4c8b0

// @f4 0x140d4c8f0
// BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::Destroy   bstsingleton.h:225
namespace f4m_140d4c900 {
// BSTSingletonSDMOpStaticBuffer_Destroy_6: tears down the given object, the one DAT_145a6ab60 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void BSTSingletonSDMOpStaticBuffer_Destroy_6(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6ab60 = 0;
}
}   // namespace f4m_140d4c900

// @f4 0x140d4ca40
// BSTSingletonSDMOpStaticBuffer<SubtitleManager>::Destroy   bstsingleton.h:225
namespace f4m_140d4ca50 {
struct SubtitleEntry;

struct SubtitleArray
{
    SubtitleEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct SubtitleDisplayEventSource
{
    const void* dispatch;
};

struct SubtitleManager
{
    const void* dispatch;
    SubtitleArray subtitles;
    void* displayContext;
    SubtitleDisplayEventSource displayEvents;
};

extern SubtitleManager* DAT_1458d0ae0;
void BSTValueEventSource_dtor(SubtitleDisplayEventSource* events);
void BSTArray_dtor(SubtitleArray* subtitles);

void BSTSingletonSDMOpStaticBuffer_Destroy_7(SubtitleManager* manager)
{
    BSTValueEventSource_dtor(&manager->displayEvents);
    BSTArray_dtor(&manager->subtitles);
    DAT_1458d0ae0 = 0;
}
}   // namespace f4m_140d4ca50

// @f4 0x140d4caf0
// BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>::DestroyList   bstlist.inl:1077
namespace f4m_140d4cb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140d4cb00

// @f4 0x140d4cba0
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<256> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cbb0 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cbb0
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4cbb0

// @f4 0x140d4cc00
// BSTArray<MovementControllerActiveSetDescription::Description,BSTSmallArrayHeapAllocator<1024> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cc10 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cc10
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4cc10

// @f4 0x140d4cc60
// BSTArray<SubtitleInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4cc70 {
void BSFixedStringCS_dtor(void* str); // destroys a fixed string

// src: reasoned (a 32-byte entry named at 0x08)
struct Entry_140d4cc70
{
    uint64_t key;     // 0x00
    uint8_t  name[8]; // 0x08
    uint64_t unk10[2];
};

// src: reasoned
struct EntryArray_140d4cc70
{
    void BSTArray_DestructItems(uint32_t start, uint32_t count);

    Entry_140d4cc70* data; // 0x00
};

// Destroys the names of count entries from the start index.
void EntryArray_140d4cc70::BSTArray_DestructItems(uint32_t start, uint32_t count)
{
    Entry_140d4cc70* entry = &data[start];
    for (uint32_t i = 0; i < count; ++i, ++entry)
    {
        BSFixedStringCS_dtor(entry->name);
    }
}
}   // namespace f4m_140d4cc70

// @f4 0x140d4ccd0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4cce0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class BSInputEnableLayer {
public:
    unsigned BSInputEnableLayer_DecRef();

    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->BSInputEnableLayer_DecRef() == 0)
            delete previous;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <class T, class Allocator>
// src: PC_PDB_2019 0x140d4cce0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>,
                       BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140d4cce0

// @f4 0x140d4cd50
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<256> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cd60 {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_DestructItems_2(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_DestructItems_2(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d4cd60

// @f4 0x140d4cda0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140d4cdb0 {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_DestructItems_3(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_DestructItems_3(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d4cdb0

// @f4 0x140d4cdf0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d4ce00 {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
private:
    const char* data;
};

class HelpMessageManager {
public:
    class Data {
        unsigned char prefix[8];
        BSFixedString firstString;
        BSFixedString secondString;
        BSFixedString thirdString;
        unsigned char suffix[32];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4ce00
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef HelpMessageManager::Data Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4ce00

// @f4 0x140d4ce60
// BSAudioCallbacks::DoNothingPostProcessFunc   bsaudiodefines.h:46
namespace f4m_140d4ce70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSAudioCallbacks_DoNothingPostProcessFunc_2()
{
}
}   // namespace f4m_140d4ce70

// @f4 0x140d4ce70
// BSTCommonMessageQueue<BSPackedTask>::DoTryPop   bstmessagequeue.h:85
namespace f4m_140d4ce80 {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 6 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_DoTryPop(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace f4m_140d4ce80

// @f4 0x140d4ce80
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop   bstmessagequeue.h:655
namespace f4m_140d4ce90 {
class ScrapHeap
{
public:
    void ScrapHeap_Deallocate(void* memory);
};

struct BSPackedTask
{
    uint64_t data[16];
};

struct BSPackedTaskNode
{
    BSPackedTaskNode* next;  // 00
    BSPackedTask value;      // 08
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message);
    virtual bool TryPush(const T& message);
    virtual bool Pop(T& message);
    virtual bool TryPop(T& message);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    BSSpinLock lock;  // 08
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    ScrapHeap* scrapHeap;     // 10
    BSPackedTaskNode* head;   // 18
};

// Takes the first queued task, if any, and returns its node to the scrap heap.
// src: RTTI (vtable slot 6 of BSTCommonScrapHeapMessageQueue<BSPackedTask>); DoTryPop is a reasoned name, the
// non-locking pop that TryPop forwards to.
template <>
bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask& message)
{
    BSPackedTaskNode* node = head;
    if (node) {
        message = node->value;
        head = node->next;
        scrapHeap->ScrapHeap_Deallocate(node);
        return true;
    }
    return false;
}
}   // namespace f4m_140d4ce90

// @f4 0x140d4cf40
// BSTCommonMessageQueue<BSPackedTask>::DoTryPush   bstmessagequeue.h:84
namespace f4m_140d4cf50 {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 5 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool BSTCommonMessageQueue_DoTryPush(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace f4m_140d4cf50

// @f4 0x140d4cf50
// BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPush   bstmessagequeue.h:630
namespace f4m_140d4cf60 {
extern "C" void* ScrapHeap_Allocate(void* self, uint32_t size, uint32_t align);
extern "C" void* memset_f(void* dst, int val, size_t size);

struct Cls_140d4cf60 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Node_140d4cf60 {
    Node_140d4cf60* next;
    uint8_t data[0x80];
};

extern "C" bool BSTCommonScrapHeapMessageQueue_DoTryPush(Cls_140d4cf60* self, const void* src)
{
    Node_140d4cf60* node = static_cast<Node_140d4cf60*>(ScrapHeap_Allocate(self->unk10, 0x88, 8));
    if (node != nullptr) {
        node->next = nullptr;
        memset_f(node->data, 0, 0x80);
    }
    memcpy(node->data, src, 0x80);
    if (self->unk18 == nullptr) {
        self->unk20 = &self->unk18;
    }
    void** tail = static_cast<void**>(self->unk20);
    *tail = node;
    node->next = nullptr;
    self->unk20 = node;
    return true;
}
}   // namespace f4m_140d4cf60

// @f4 0x140d4d100
// BSParticleSystemManager::FreeMasterParticleSystemManager   bsparticlesystemmanager.h:93
namespace f4m_140d4d110 {
class RefCounted_140d4d110
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;                  // 0x08
};

extern RefCounted_140d4d110* BSParticleSystemManager_spInstance;

void NiAVObject_AttachParent(RefCounted_140d4d110* object, void* arg);

void BSParticleSystemManager_FreeMasterParticleSystemManager()
{
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    RefCounted_140d4d110* old = BSParticleSystemManager_spInstance;
    if (old)
    {
        BSParticleSystemManager_spInstance = 0;
        old->DecRef();
    }
}
}   // namespace f4m_140d4d110

// @f4 0x140d4d170
// ScreenSplatter::GetCamera   screensplatter.h:137
namespace f4m_140d4d180 {
extern void* ScreenSplatter_spCamera;

void* ScreenSplatter_GetCamera()
{
    return ScreenSplatter_spCamera;
}
}   // namespace f4m_140d4d180

// @f4 0x140d4d180
// BSPathingRequest::GetCenter   bspathingrequest.h:161
namespace f4m_140d4d190 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_GetCenter(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_140d4d190

// @f4 0x140d4d190
// Sun::GetCloudSunLight   sun.h:102
namespace f4m_140d4d1a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* Sun_GetCloudSunLight(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140d4d1a0

// @f4 0x140d4d1a0
// BSSceneGraph::GetCullingProcess   bsscenegraph.h:78
namespace f4m_140d4d1b0 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* BSSceneGraph_GetCullingProcess(Obj* self) { return self->m_value; }
}   // namespace f4m_140d4d1b0

// @f4 0x140d4d1b0
// TESImageSpaceModifier::GetEnable   tesimagespacemodifier.h:383
namespace f4m_140d4d1c0 {
extern uint8_t TESImageSpaceModifier_bEnable;

uint32_t TESImageSpaceModifier_GetEnable()
{
    return TESImageSpaceModifier_bEnable;
}
}   // namespace f4m_140d4d1c0

// @f4 0x140d4d1c0
// Main::GetFreezeNextFrame   main.h:309
namespace f4m_140d4d1d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int Main_GetFreezeNextFrame(UnkObject* self) {
    return self->unk2B;
}
}   // namespace f4m_140d4d1d0

// @f4 0x140d4d1d0
// IAnimationGraphManagerHolder::GetGraphVariable   ianimationgraphmanagerholder.h:77
namespace f4m_140d4d1e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void IAnimationGraphManagerHolder_GetGraphVariable(Object* apArg1)
{
    apArg1->vf17();
}
}   // namespace f4m_140d4d1e0

// @f4 0x140d4d1e0
// IOManager::GetPaused   iomanager.h:319
namespace f4m_140d4d1f0 {
// movzx eax, byte ptr [rcx + 0x1438]. // src: reasoned name

unsigned char IOManager_GetPaused(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1438);
}
}   // namespace f4m_140d4d1f0

// @f4 0x140d4d1f0
// MenuCursor::GetShouldForceOSCursor   menucursor.h:59
namespace f4m_140d4d200 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t MenuCursor_GetShouldForceOSCursor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x54));
    *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 0x0;
    return value1;
}
}   // namespace f4m_140d4d200

// @f4 0x140d4d200
// TESObjectCELL::GetSkyLightShadows   tesobjectcell.h:701
namespace f4m_140d4d210 {
// TESObjectCELL_GetSkyLightShadows: tests two status bits packed into the 16-bit word at offset 0x40.
// src: reasoned name (the word holds flag bits 8 and 11 of the object's status).
bool TESObjectCELL_GetSkyLightShadows(const void* object) {
    uint16_t flags = *reinterpret_cast<const uint16_t*>(
        static_cast<const char*>(object) + 0x40);

    uint8_t first = static_cast<uint8_t>(flags >> 8);
    uint8_t second = static_cast<uint8_t>(flags >> 11);
    return (first & 1) && (second & 1);
}
}   // namespace f4m_140d4d210

// @f4 0x140d4d220
// Sun::GetSunQueryGeo   sun.h:110
namespace f4m_140d4d230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* Sun_GetSunQueryGeo(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_140d4d230

// @f4 0x140d4d260
// BSFadeNode::IncFadeCounter   bsfadenode.h:233
namespace f4m_140d4d270 {
extern unsigned int BSFadeNode_iFadeCounter;
void BSFadeNode_IncFadeCounter()
{
    ++BSFadeNode_iFadeCounter;
}
}   // namespace f4m_140d4d270

// @f4 0x140d4d270
// BSSearchPath::InitCallback   bssearchpath.h:62
namespace f4m_140d4d280 {
extern char BSSearchPath_GetBSSearchPath_2[];
extern char* NiSearchPath_spSearchPathCreateCallback;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSSearchPath_InitCallback()
{
    NiSearchPath_spSearchPathCreateCallback = BSSearchPath_GetBSSearchPath_2;
}
}   // namespace f4m_140d4d280

// @f4 0x140d4d310
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::InitSDM   bspointerhandlemanager.h:124
namespace f4m_140d4d320 {
extern uint32_t BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleEntries[];
void memset_f(uint64_t, uint64_t, uint64_t);

void BSPointerHandleManager_InitSDM(void)

{
  uint32_t value1;
  uint32_t value2;
  uint32_t *destination3;
  
  BSPointerHandleManager_iFreeListHead = 0;
  memset_f((uint64_t)(reinterpret_cast<uintptr_t>(BSPointerHandleManager_HandleEntries)),(uint64_t)(0),(uint64_t)(0x2000000));
  destination3 = (uint32_t *)reinterpret_cast<uintptr_t>(BSPointerHandleManager_HandleEntries);
  value2 = 0;
  do {
    value1 = value2 + 1;
    if (value1 < 0x200000) {
      value2 = value1;
    }
    *destination3 = *destination3 & 0xffe00000;
    *destination3 = *destination3 | value2 & 0x1fffff;
    destination3 = destination3 + 4;
    value2 = value1;
  } while (value1 < 0x200000);
  BSPointerHandleManager_iFreeListTail = 0x1fffff;
  return;
}
}   // namespace f4m_140d4d320

// @f4 0x140d4d380
// BSTSingletonSDM<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4728;
extern SingletonSource DAT_145ab3e50;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_145aa4728)
        DAT_145aa4728 = MovementControllerSetDescriptions_ctor(&DAT_145ab3e50);
}
}   // namespace f4m_140d4d390

// @f4 0x140d4d3b0
// BSTSingletonSDM<ActorEquipManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d3c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c8;
extern SingletonSource DAT_145ab38d0;
Singleton* ActorEquipManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_1459d75c8)
        DAT_1459d75c8 = ActorEquipManager_ctor(&DAT_145ab38d0);
}
}   // namespace f4m_140d4d3c0

// @f4 0x140d4d3e0
// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d3f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4710;
extern SingletonSource DAT_145ab3930;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145aa4710)
        DAT_145aa4710 = ActorMediator_ctor(&DAT_145ab3930);
}
}   // namespace f4m_140d4d3f0

// @f4 0x140d4d410
// BSTSingletonSDM<AnimationObjects,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c0;
extern SingletonSource DAT_145ab3950;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_6()
{
    if (!DAT_1459d75c0)
        DAT_1459d75c0 = AnimationObjects_ctor(&DAT_145ab3950);
}
}   // namespace f4m_140d4d420

// @f4 0x140d4d440
// BSTSingletonSDM<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59110;
extern SingletonSource DAT_145ab3980;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_7()
{
    if (!DAT_145a59110)
        DAT_145a59110 = AttractionObjectLOSManager_ctor(&DAT_145ab3980);
}
}   // namespace f4m_140d4d450

// @f4 0x140d4d470
// BSTSingletonSDM<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a01710;
extern SingletonSource DAT_145aa5280;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_8()
{
    if (!DAT_145a01710)
        DAT_145a01710 = BGSAIOperationsMeter_ctor(&DAT_145aa5280);
}
}   // namespace f4m_140d4d480

// @f4 0x140d4d4a0
// BSTSingletonSDM<BGSCreatedObjectManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0788;
extern SingletonSource DAT_145abc280;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_9()
{
    if (!DAT_1458d0788)
        DAT_1458d0788 = BGSCreatedObjectManager_ctor(&DAT_145abc280);
}
}   // namespace f4m_140d4d4b0

// @f4 0x140d4d4d0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_10()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4d4e0

// @f4 0x140d4d500
// BSTSingletonSDM<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_11()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = BGSDismembermentManager_ctor(&DAT_145aaac60);
}
}   // namespace f4m_140d4d510

// @f4 0x140d4d530
// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4718;
extern SingletonSource DAT_145ab39e0;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_12()
{
    if (!DAT_145aa4718)
        DAT_145aa4718 = BGSFootstepManager_ctor(&DAT_145ab39e0);
}
}   // namespace f4m_140d4d540

// @f4 0x140d4d560
// BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d570 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_13()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor(&DAT_145ab30e0);
}
}   // namespace f4m_140d4d570

// @f4 0x140d4d590
// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d5a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da120;
extern SingletonSource DAT_145ac60a0;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_14()
{
    if (!DAT_1459da120)
        DAT_1459da120 = BGSImpactManager_ctor(&DAT_145ac60a0);
}
}   // namespace f4m_140d4d5a0

// @f4 0x140d4d5c0
// BSTSingletonSDM<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_15()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
}
}   // namespace f4m_140d4d5d0

// @f4 0x140d4d5f0
// BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d600 {
extern void* DAT_1458ceb20;
void* BSTSingletonSDMOpStaticBuffer_Create();

void BSTSingletonSDM_InitSDM_16()
{
    if (DAT_1458ceb20 == 0)
    {
        DAT_1458ceb20 = BSTSingletonSDMOpStaticBuffer_Create();
    }
}
}   // namespace f4m_140d4d600

// @f4 0x140d4d610
// BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d620 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_17()
{
    if (DAT_145a057e0 == 0)
    {
        DAT_145a057e0 = DAT_145aa5340;
        BSTArrayHeapAllocator_ctor(DAT_145aa5348);
        BSTArrayBase_ctor(DAT_145aa5358);
        DAT_145a057e0 = DAT_145aa5340;
    }
}
}   // namespace f4m_140d4d620

// @f4 0x140d4d660
// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d670 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f8;
extern SingletonSource DAT_145ab35e0;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_18()
{
    if (!DAT_1458d32f8)
        DAT_1458d32f8 = BGSStoryManager_ctor(&DAT_145ab35e0);
}
}   // namespace f4m_140d4d670

// @f4 0x140d4d690
// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d6a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0778;
extern SingletonSource DAT_145ab3640;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_19()
{
    if (!DAT_1458d0778)
        DAT_1458d0778 = BGSStoryTeller_ctor(&DAT_145ab3640);
}
}   // namespace f4m_140d4d6a0

// @f4 0x140d4d6c0
// BSTSingletonSDM<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d6d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0880;
extern SingletonSource DAT_145aa5360;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_20()
{
    if (!DAT_1458d0880)
        DAT_1458d0880 = BSFaceGenManager_ctor(&DAT_145aa5360);
}
}   // namespace f4m_140d4d6d0

// @f4 0x140d4d6f0
// BSTSingletonSDM<BSGFxEventBuffer,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d700 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa46f8;
extern SingletonSource DAT_145aa48d0;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_21()
{
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = BSGFxEventBuffer_ctor(&DAT_145aa48d0);
}
}   // namespace f4m_140d4d700

// @f4 0x140d4d720
// BSTSingletonSDM<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d730 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59238;
extern SingletonSource DAT_145abc080;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_22()
{
    if (!DAT_145a59238)
        DAT_145a59238 = BSIdleInputWatcher_ctor(&DAT_145abc080);
}
}   // namespace f4m_140d4d730

// @f4 0x140d4d750
// BSTSingletonSDM<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d760 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f668;
extern SingletonSource DAT_145aa4740;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_23()
{
    if (!DAT_145a5f668)
        DAT_145a5f668 = BSInputDeviceManager_ctor(&DAT_145aa4740);
}
}   // namespace f4m_140d4d760

// @f4 0x140d4d780
// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d790 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4700;
extern SingletonSource DAT_145aa5150;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_24()
{
    if (!DAT_145aa4700)
        DAT_145aa4700 = BSPathEventManager_ctor(&DAT_145aa5150);
}
}   // namespace f4m_140d4d790

// @f4 0x140d4d7b0
// BSTSingletonSDM<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d7c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4708;
extern SingletonSource DAT_145aa5250;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_25()
{
    if (!DAT_145aa4708)
        DAT_145aa4708 = BSResourceReloadManager_ctor(&DAT_145aa5250);
}
}   // namespace f4m_140d4d7c0

// @f4 0x140d4d7e0
// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d7f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458de410;
extern SingletonSource DAT_145aa5010;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_26()
{
    if (!DAT_1458de410)
        DAT_1458de410 = BSScaleformManager_ctor(&DAT_145aa5010);
}
}   // namespace f4m_140d4d7f0

// @f4 0x140d4d810
// BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d820 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0890;
extern SingletonSource DAT_145ab3750;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_27()
{
    if (!DAT_1458d0890)
        DAT_1458d0890 = BSTreeManager_ctor(&DAT_145ab3750);
}
}   // namespace f4m_140d4d820

// @f4 0x140d4d840
// BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_28()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
}
}   // namespace f4m_140d4d850

// @f4 0x140d4d870
// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d880 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4720;
extern SingletonSource DAT_145ab3e10;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_29()
{
    if (!DAT_145aa4720)
        DAT_145aa4720 = CharacterCollisionHandler_ctor(&DAT_145ab3e10);
}
}   // namespace f4m_140d4d880

// @f4 0x140d4d8a0
// BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d8b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dc8;
extern SingletonSource DAT_145ab3a50;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_30()
{
    if (!DAT_1459d9dc8)
        DAT_1459d9dc8 = CombatManager_ctor(&DAT_145ab3a50);
}
}   // namespace f4m_140d4d8b0

// @f4 0x140d4d900
// BSTSingletonSDM<ControlMap,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d910 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da210;
extern SingletonSource DAT_145aa4780;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_31()
{
    if (!DAT_1459da210)
        DAT_1459da210 = ControlMap_ctor(&DAT_145aa4780);
}
}   // namespace f4m_140d4d910

// @f4 0x140d4d930
// BSTSingletonSDM<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d940 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e0ae8;
extern SingletonSource DAT_145aa50b0;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_32()
{
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = DynamicNavmesh_ctor(&DAT_145aa50b0);
}
}   // namespace f4m_140d4d940

// @f4 0x140d4d960
// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad0;
extern SingletonSource DAT_145aa8930;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_33()
{
    if (!DAT_1458d0ad0)
        DAT_1458d0ad0 = FOCollisionListener_ctor(&DAT_145aa8930);
}
}   // namespace f4m_140d4d970

// @f4 0x140d4d990
// BSTSingletonSDM<FavoritesManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d9a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5fc90;
extern SingletonSource DAT_145abc3e0;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_34()
{
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FavoritesManager_ctor(&DAT_145abc3e0);
}
}   // namespace f4m_140d4d9a0

// @f4 0x140d4d9c0
// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d9d0 {
extern unsigned char DAT_145abc140[];
extern void* DAT_145a600f0;
void* FlatScreenModel_ctor(void*);

void BSTSingletonSDM_InitSDM_35()
{
    if (DAT_145a600f0 == 0)
    {
        DAT_145a600f0 = FlatScreenModel_ctor(DAT_145abc140);
    }
}
}   // namespace f4m_140d4d9d0

// @f4 0x140d4d9f0
// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da00 {
struct GameUIModel;

extern GameUIModel* DAT_145a62f40;
extern GameUIModel DAT_145abc1b0;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDM_InitSDM_36()
{
    if (DAT_145a62f40 == 0)
    {
        DAT_145a62f40 = GameUIModel_ctor(&DAT_145abc1b0);
    }
}
}   // namespace f4m_140d4da00

// @f4 0x140d4da20
// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d3308;
extern SingletonSource DAT_145abd8f0;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_37()
{
    if (!DAT_1458d3308)
        DAT_1458d3308 = GameVM_ctor(&DAT_145abd8f0);
}
}   // namespace f4m_140d4da30

// @f4 0x140d4da50
// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_38()
{
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
}
}   // namespace f4m_140d4da60

// @f4 0x140d4da80
// BSTSingletonSDM<HelpMessageManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da90 {
// BSTSingletonSDM_InitSDM_39: lazily creates the cached singleton the first time it is needed.

struct SingletonStorage
{
    unsigned char pad00[0x8];
};

extern SingletonStorage DAT_145abc160;
extern void* DAT_1459da118;

void* HelpMessageManager_ctor(SingletonStorage* a_storage);

void BSTSingletonSDM_InitSDM_39()
{
    if (!DAT_1459da118) {
        DAT_1459da118 = HelpMessageManager_ctor(&DAT_145abc160);
    }
}
}   // namespace f4m_140d4da90

// @f4 0x140d4dab0
// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67e60;
extern SingletonSource DAT_145abc6b0;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_40()
{
    if (!DAT_145a67e60)
        DAT_145a67e60 = HolotapeDataManager_ctor(&DAT_145abc6b0);
}
}   // namespace f4m_140d4dac0

// @f4 0x140d4dae0
// BSTSingletonSDM<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4daf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a675a0;
extern SingletonSource DAT_145abc6e0;
Singleton* LooksMenuEventHelper_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_41()
{
    if (!DAT_145a675a0)
        DAT_145a675a0 = LooksMenuEventHelper_ctor(&DAT_145abc6e0);
}
}   // namespace f4m_140d4daf0

// @f4 0x140d4db40
// BSTSingletonSDM<Explosion::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4db50 {
extern void* DAT_145a6ad70;
void* BSTSingletonSDMOpStaticBuffer_Create_2();

void BSTSingletonSDM_InitSDM_42()
{
    if (DAT_145a6ad70 == 0)
    {
        DAT_145a6ad70 = BSTSingletonSDMOpStaticBuffer_Create_2();
    }
}
}   // namespace f4m_140d4db50

// @f4 0x140d4db60
// BSTSingletonSDM<Hazard::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4db70 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_43()
{
    if (DAT_145a6bd90 == 0)
    {
        DAT_145a6bd90 = DAT_145ab3af0;
        BSTArrayHeapAllocator_ctor(DAT_145ab3af8);
        BSTArrayBase_ctor(DAT_145ab3b08);
        DAT_145a6bd90 = DAT_145ab3af0;
    }
}
}   // namespace f4m_140d4db70

// @f4 0x140d4dbb0
// BSTSingletonSDM<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dbc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6ab60;
extern SingletonSource DAT_145abd8d0;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_44()
{
    if (!DAT_145a6ab60)
        DAT_145a6ab60 = NonActorMagicCaster_Manager_ctor(&DAT_145abd8d0);
}
}   // namespace f4m_140d4dbc0

// @f4 0x140d4dbe0
// BSTSingletonSDM<Projectile::Manager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dbf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f0;
extern SingletonSource DAT_145ab3170;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_45()
{
    if (!DAT_1458d32f0)
        DAT_1458d32f0 = Projectile_Manager_ctor(&DAT_145ab3170);
}
}   // namespace f4m_140d4dbf0

// @f4 0x140d4dc10
// BSTSingletonSDM<MenuControls,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dc20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad8;
extern SingletonSource DAT_145abc350;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_46()
{
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = MenuControls_ctor(&DAT_145abc350);
}
}   // namespace f4m_140d4dc20

// @f4 0x140d4dc40
// BSTSingletonSDM<MenuCursor,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dc50 {
// One-time initializer for the MenuCursor singleton: constructs it into the
// static buffer on first use.  // src: PDB 1.10.155
// MenuCursor::MenuCursor(buffer)  // src: PDB 1.10.155

extern unsigned __int64 DAT_145a67210;
extern unsigned char DAT_145aa5050[];
extern unsigned char* MenuCursor_ctor(unsigned char* buffer);

void BSTSingletonSDM_InitSDM_47()
{
	if (DAT_145a67210 == 0)
		DAT_145a67210 = (unsigned __int64)MenuCursor_ctor(DAT_145aa5050);
}
}   // namespace f4m_140d4dc50

// @f4 0x140d4dc70
// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dc80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb30;
extern SingletonSource DAT_145abc020;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_48()
{
    if (!DAT_1458ceb30)
        DAT_1458ceb30 = MenuTopicManager_ctor(&DAT_145abc020);
}
}   // namespace f4m_140d4dc80

// @f4 0x140d4dca0
// BSTSingletonSDM<MessageMenuManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dcb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ae8;
extern SingletonSource DAT_145abc740;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_49()
{
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = MessageMenuManager_ctor(&DAT_145abc740);
}
}   // namespace f4m_140d4dcb0

// @f4 0x140d4dcd0
// BSTSingletonSDM<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dce0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bda8;
extern SingletonSource DAT_145aa51f0;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_50()
{
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = MovementAvoidBoxManager_ctor(&DAT_145aa51f0);
}
}   // namespace f4m_140d4dce0

// @f4 0x140d4dd00
// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dd10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd98;
extern SingletonSource DAT_145ab3e20;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_51()
{
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = MovementAvoidanceManager_ctor(&DAT_145ab3e20);
}
}   // namespace f4m_140d4dd10

// @f4 0x140d4dd30
// BSTSingletonSDM<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dd40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bdb0;
extern SingletonSource DAT_145aa5220;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_52()
{
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = MovementNavmeshBoundsManager_ctor(&DAT_145aa5220);
}
}   // namespace f4m_140d4dd40

// @f4 0x140d4dd60
// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dd70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a65b00;
extern SingletonSource DAT_145ab37e0;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_53()
{
    if (!DAT_145a65b00)
        DAT_145a65b00 = MultiActivateManager_ctor(&DAT_145ab37e0);
}
}   // namespace f4m_140d4dd70

// @f4 0x140d4dd90
// BSTSingletonSDM<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dda0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af8;
extern SingletonSource DAT_145ab3240;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_54()
{
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = NavMeshObstacleManager_ctor(&DAT_145ab3240);
}
}   // namespace f4m_140d4dda0

// @f4 0x140d4ddc0
// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4ddd0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cd038;
extern SingletonSource DAT_145ab3500;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_55()
{
    if (!DAT_1458cd038)
        DAT_1458cd038 = Pathing_ctor(&DAT_145ab3500);
}
}   // namespace f4m_140d4ddd0

// @f4 0x140d4ddf0
// BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_56()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
}
}   // namespace f4m_140d4de00

// @f4 0x140d4de20
// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_57()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
}
}   // namespace f4m_140d4de30

// @f4 0x140d4de50
// BSTSingletonSDM<PlayerControls,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da218;
extern SingletonSource DAT_145abbd70;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_58()
{
    if (!DAT_1459da218)
        DAT_1459da218 = PlayerControls_ctor(&DAT_145abbd70);
}
}   // namespace f4m_140d4de60

// @f4 0x140d4de80
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_59()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4de90

// @f4 0x140d4deb0
// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dec0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5cd60;
extern SingletonSource DAT_145abbfd0;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_60()
{
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = StaticAvoidNodeManager_ctor(&DAT_145abbfd0);
}
}   // namespace f4m_140d4dec0

// @f4 0x140d4dee0
// BSTSingletonSDM<SubtitleManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4def0 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void BSTValueEventSource_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDM_InitSDM_61()
{
    if (DAT_1458d0ae0 == 0)
    {
        DAT_1458d0ae0 = DAT_145abd6d0;
        BSTArrayHeapAllocator_ctor(DAT_145abd6d8);
        BSTArrayBase_ctor(DAT_145abd6e8);
        DAT_145abd6f0 = BSUntypedPointerHandle_hNull;
        BSTValueEventSource_ctor(DAT_145abd6f8);
        DAT_1458d0ae0 = DAT_145abd6d0;
    }
}
}   // namespace f4m_140d4def0

// @f4 0x140d4df50
// BSTSingletonSDM<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4df60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4730;
extern SingletonSource DAT_145abd720;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_62()
{
    if (!DAT_145aa4730)
        DAT_145aa4730 = UI3DSceneManager_ctor(&DAT_145abd720);
}
}   // namespace f4m_140d4df60

// @f4 0x140d4df80
// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4df90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73648;
extern SingletonSource DAT_145abd840;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_63()
{
    if (!DAT_145a73648)
        DAT_145a73648 = UIBlurManager_ctor(&DAT_145abd840);
}
}   // namespace f4m_140d4df90

// @f4 0x140d4dfb0
// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dfc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da208;
extern SingletonSource DAT_145abd870;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_64()
{
    if (!DAT_1459da208)
        DAT_1459da208 = UISaveLoadManager_ctor(&DAT_145abd870);
}
}   // namespace f4m_140d4dfc0

// @f4 0x140d4dfe0
// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4dff0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_65()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
}
}   // namespace f4m_140d4dff0

// @f4 0x140d4e010
// BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e020 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4728;
extern SingletonSource DAT_145ab3e50;
Singleton* MovementControllerSetDescriptions_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_145aa4728)
        DAT_145aa4728 = MovementControllerSetDescriptions_ctor(&DAT_145ab3e50);
}
}   // namespace f4m_140d4e020

// @f4 0x140d4e040
// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager,BSTSingletonSDMOpStaticBuffer<ActorEquipManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e050 {
extern unsigned __int64 DAT_1459d75c8;
extern unsigned char DAT_145ab38d0[];

// Constructs the singleton object in the supplied static buffer, returning it.
extern unsigned __int64 ActorEquipManager_ctor(unsigned char* buffer);

// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager, ...> >::InitSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_InitSDM_5()
{
    if (DAT_1459d75c8 == 0)
        DAT_1459d75c8 = ActorEquipManager_ctor(DAT_145ab38d0);
}
}   // namespace f4m_140d4e050

// @f4 0x140d4e070
// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e080 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4710;
extern SingletonSource DAT_145ab3930;
Singleton* ActorMediator_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145aa4710)
        DAT_145aa4710 = ActorMediator_ctor(&DAT_145ab3930);
}
}   // namespace f4m_140d4e080

// @f4 0x140d4e0a0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects,BSTSingletonSDMOpStaticBuffer<AnimationObjects> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e0b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c0;
extern SingletonSource DAT_145ab3950;
Singleton* AnimationObjects_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_7()
{
    if (!DAT_1459d75c0)
        DAT_1459d75c0 = AnimationObjects_ctor(&DAT_145ab3950);
}
}   // namespace f4m_140d4e0b0

// @f4 0x140d4e0d0
// BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e0e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59110;
extern SingletonSource DAT_145ab3980;
Singleton* AttractionObjectLOSManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_8()
{
    if (!DAT_145a59110)
        DAT_145a59110 = AttractionObjectLOSManager_ctor(&DAT_145ab3980);
}
}   // namespace f4m_140d4e0e0

// @f4 0x140d4e100
// BSTSingletonSDMBase<BSTSDMTraits<BGSAIOperationsMeter,BSTSingletonSDMOpStaticBuffer<BGSAIOperationsMeter> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e110 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a01710;
extern SingletonSource DAT_145aa5280;
Singleton* BGSAIOperationsMeter_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_9()
{
    if (!DAT_145a01710)
        DAT_145a01710 = BGSAIOperationsMeter_ctor(&DAT_145aa5280);
}
}   // namespace f4m_140d4e110

// @f4 0x140d4e130
// BSTSingletonSDMBase<BSTSDMTraits<BGSCreatedObjectManager,BSTSingletonSDMOpStaticBuffer<BGSCreatedObjectManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e140 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0788;
extern SingletonSource DAT_145abc280;
Singleton* BGSCreatedObjectManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_10()
{
    if (!DAT_1458d0788)
        DAT_1458d0788 = BGSCreatedObjectManager_ctor(&DAT_145abc280);
}
}   // namespace f4m_140d4e140

// @f4 0x140d4e160
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e170 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_11()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4e170

// @f4 0x140d4e190
// BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e1a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_12()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = BGSDismembermentManager_ctor(&DAT_145aaac60);
}
}   // namespace f4m_140d4e1a0

// @f4 0x140d4e1c0
// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e1d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4718;
extern SingletonSource DAT_145ab39e0;
Singleton* BGSFootstepManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_13()
{
    if (!DAT_145aa4718)
        DAT_145aa4718 = BGSFootstepManager_ctor(&DAT_145ab39e0);
}
}   // namespace f4m_140d4e1d0

// @f4 0x140d4e1f0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager,BSTSingletonSDMOpStaticBuffer<BGSGrassManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e200 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_14()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor(&DAT_145ab30e0);
}
}   // namespace f4m_140d4e200

// @f4 0x140d4e220
// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e230 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da120;
extern SingletonSource DAT_145ac60a0;
Singleton* BGSImpactManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_15()
{
    if (!DAT_1459da120)
        DAT_1459da120 = BGSImpactManager_ctor(&DAT_145ac60a0);
}
}   // namespace f4m_140d4e230

// @f4 0x140d4e250
// BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e260 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_16()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
}
}   // namespace f4m_140d4e260

// @f4 0x140d4e280
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e290 {
extern void* DAT_1458ceb20;
void* BSTSingletonSDMOpStaticBuffer_Create();

void BSTSingletonSDMBase_InitSDM_17()
{
    if (DAT_1458ceb20 == 0)
    {
        DAT_1458ceb20 = BSTSingletonSDMOpStaticBuffer_Create();
    }
}
}   // namespace f4m_140d4e290

// @f4 0x140d4e2a0
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e2b0 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_18()
{
    if (DAT_145a057e0 == 0)
    {
        DAT_145a057e0 = DAT_145aa5340;
        BSTArrayHeapAllocator_ctor(DAT_145aa5348);
        BSTArrayBase_ctor(DAT_145aa5358);
        DAT_145a057e0 = DAT_145aa5340;
    }
}
}   // namespace f4m_140d4e2b0

// @f4 0x140d4e2f0
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e300 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f8;
extern SingletonSource DAT_145ab35e0;
Singleton* BGSStoryManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_19()
{
    if (!DAT_1458d32f8)
        DAT_1458d32f8 = BGSStoryManager_ctor(&DAT_145ab35e0);
}
}   // namespace f4m_140d4e300

// @f4 0x140d4e320
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e330 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0778;
extern SingletonSource DAT_145ab3640;
Singleton* BGSStoryTeller_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_20()
{
    if (!DAT_1458d0778)
        DAT_1458d0778 = BGSStoryTeller_ctor(&DAT_145ab3640);
}
}   // namespace f4m_140d4e330

// @f4 0x140d4e350
// BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer<BSFaceGenManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e360 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0880;
extern SingletonSource DAT_145aa5360;
Singleton* BSFaceGenManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_21()
{
    if (!DAT_1458d0880)
        DAT_1458d0880 = BSFaceGenManager_ctor(&DAT_145aa5360);
}
}   // namespace f4m_140d4e360

// @f4 0x140d4e380
// BSTSingletonSDMBase<BSTSDMTraits<BSGFxEventBuffer,BSTSingletonSDMOpStaticBuffer<BSGFxEventBuffer> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa46f8;
extern SingletonSource DAT_145aa48d0;
Singleton* BSGFxEventBuffer_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_22()
{
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = BSGFxEventBuffer_ctor(&DAT_145aa48d0);
}
}   // namespace f4m_140d4e390

// @f4 0x140d4e3b0
// BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e3c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59238;
extern SingletonSource DAT_145abc080;
Singleton* BSIdleInputWatcher_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_23()
{
    if (!DAT_145a59238)
        DAT_145a59238 = BSIdleInputWatcher_ctor(&DAT_145abc080);
}
}   // namespace f4m_140d4e3c0

// @f4 0x140d4e3e0
// BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e3f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f668;
extern SingletonSource DAT_145aa4740;
Singleton* BSInputDeviceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_24()
{
    if (!DAT_145a5f668)
        DAT_145a5f668 = BSInputDeviceManager_ctor(&DAT_145aa4740);
}
}   // namespace f4m_140d4e3f0

// @f4 0x140d4e410
// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4700;
extern SingletonSource DAT_145aa5150;
Singleton* BSPathEventManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_25()
{
    if (!DAT_145aa4700)
        DAT_145aa4700 = BSPathEventManager_ctor(&DAT_145aa5150);
}
}   // namespace f4m_140d4e420

// @f4 0x140d4e440
// BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4708;
extern SingletonSource DAT_145aa5250;
Singleton* BSResourceReloadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_26()
{
    if (!DAT_145aa4708)
        DAT_145aa4708 = BSResourceReloadManager_ctor(&DAT_145aa5250);
}
}   // namespace f4m_140d4e450

// @f4 0x140d4e470
// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458de410;
extern SingletonSource DAT_145aa5010;
Singleton* BSScaleformManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_27()
{
    if (!DAT_1458de410)
        DAT_1458de410 = BSScaleformManager_ctor(&DAT_145aa5010);
}
}   // namespace f4m_140d4e480

// @f4 0x140d4e4a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager,BSTSingletonSDMOpStaticBuffer<BSTreeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0890;
extern SingletonSource DAT_145ab3750;
Singleton* BSTreeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_28()
{
    if (!DAT_1458d0890)
        DAT_1458d0890 = BSTreeManager_ctor(&DAT_145ab3750);
}
}   // namespace f4m_140d4e4b0

// @f4 0x140d4e4d0
// BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_29()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
}
}   // namespace f4m_140d4e4e0

// @f4 0x140d4e500
// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4720;
extern SingletonSource DAT_145ab3e10;
Singleton* CharacterCollisionHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_30()
{
    if (!DAT_145aa4720)
        DAT_145aa4720 = CharacterCollisionHandler_ctor(&DAT_145ab3e10);
}
}   // namespace f4m_140d4e510

// @f4 0x140d4e530
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dc8;
extern SingletonSource DAT_145ab3a50;
Singleton* CombatManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_31()
{
    if (!DAT_1459d9dc8)
        DAT_1459d9dc8 = CombatManager_ctor(&DAT_145ab3a50);
}
}   // namespace f4m_140d4e540

// @f4 0x140d4e590
// BSTSingletonSDMBase<BSTSDMTraits<ControlMap,BSTSingletonSDMOpStaticBuffer<ControlMap> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e5a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da210;
extern SingletonSource DAT_145aa4780;
Singleton* ControlMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_32()
{
    if (!DAT_1459da210)
        DAT_1459da210 = ControlMap_ctor(&DAT_145aa4780);
}
}   // namespace f4m_140d4e5a0

// @f4 0x140d4e5c0
// BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer<DynamicNavmesh> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e0ae8;
extern SingletonSource DAT_145aa50b0;
Singleton* DynamicNavmesh_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_33()
{
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = DynamicNavmesh_ctor(&DAT_145aa50b0);
}
}   // namespace f4m_140d4e5d0

// @f4 0x140d4e5f0
// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e600 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad0;
extern SingletonSource DAT_145aa8930;
Singleton* FOCollisionListener_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_34()
{
    if (!DAT_1458d0ad0)
        DAT_1458d0ad0 = FOCollisionListener_ctor(&DAT_145aa8930);
}
}   // namespace f4m_140d4e600

// @f4 0x140d4e620
// BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager,BSTSingletonSDMOpStaticBuffer<FavoritesManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5fc90;
extern SingletonSource DAT_145abc3e0;
Singleton* FavoritesManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_35()
{
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FavoritesManager_ctor(&DAT_145abc3e0);
}
}   // namespace f4m_140d4e630

// @f4 0x140d4e650
// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e660 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a600f0;
extern SingletonSource DAT_145abc140;
Singleton* FlatScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_36()
{
    if (!DAT_145a600f0)
        DAT_145a600f0 = FlatScreenModel_ctor(&DAT_145abc140);
}
}   // namespace f4m_140d4e660

// @f4 0x140d4e680
// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e690 {
struct GameUIModel;

extern GameUIModel* DAT_145a62f40;
extern GameUIModel DAT_145abc1b0;
GameUIModel* GameUIModel_ctor(GameUIModel* storage);

void BSTSingletonSDMBase_InitSDM_37()
{
    if (DAT_145a62f40 == 0)
    {
        DAT_145a62f40 = GameUIModel_ctor(&DAT_145abc1b0);
    }
}
}   // namespace f4m_140d4e690

// @f4 0x140d4e6b0
// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e6c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d3308;
extern SingletonSource DAT_145abd8f0;
Singleton* GameVM_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_38()
{
    if (!DAT_1458d3308)
        DAT_1458d3308 = GameVM_ctor(&DAT_145abd8f0);
}
}   // namespace f4m_140d4e6c0

// @f4 0x140d4e6e0
// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e6f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_39()
{
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
}
}   // namespace f4m_140d4e6f0

// @f4 0x140d4e710
// BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager,BSTSingletonSDMOpStaticBuffer<HelpMessageManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e720 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da118;
extern SingletonSource DAT_145abc160;
Singleton* HelpMessageManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_40()
{
    if (!DAT_1459da118)
        DAT_1459da118 = HelpMessageManager_ctor(&DAT_145abc160);
}
}   // namespace f4m_140d4e720

// @f4 0x140d4e740
// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e750 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67e60;
extern SingletonSource DAT_145abc6b0;
Singleton* HolotapeDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_41()
{
    if (!DAT_145a67e60)
        DAT_145a67e60 = HolotapeDataManager_ctor(&DAT_145abc6b0);
}
}   // namespace f4m_140d4e750

// @f4 0x140d4e770
// BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e780 {
struct LookupTable;
struct LookupEntry;

extern LookupEntry* DAT_145a675a0;
extern LookupTable DAT_145abc6e0;

LookupEntry* LooksMenuEventHelper_ctor(LookupTable* table);

// Fetches the cached entry from the table the first time it is needed.
void BSTSingletonSDMBase_InitSDM_42()
{
    if (!DAT_145a675a0)
        DAT_145a675a0 = LooksMenuEventHelper_ctor(&DAT_145abc6e0);
}
}   // namespace f4m_140d4e780

// @f4 0x140d4e7d0
// BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager,BSTSingletonSDMOpStaticBuffer<Explosion::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e7e0 {
extern void* DAT_145a6ad70;
void* BSTSingletonSDMOpStaticBuffer_Create_2();

void BSTSingletonSDMBase_InitSDM_43()
{
    if (DAT_145a6ad70 == 0)
    {
        DAT_145a6ad70 = BSTSingletonSDMOpStaticBuffer_Create_2();
    }
}
}   // namespace f4m_140d4e7e0

// @f4 0x140d4e7f0
// BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager,BSTSingletonSDMOpStaticBuffer<Hazard::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e800 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_44()
{
    if (DAT_145a6bd90 == 0)
    {
        DAT_145a6bd90 = DAT_145ab3af0;
        BSTArrayHeapAllocator_ctor(DAT_145ab3af8);
        BSTArrayBase_ctor(DAT_145ab3b08);
        DAT_145a6bd90 = DAT_145ab3af0;
    }
}
}   // namespace f4m_140d4e800

// @f4 0x140d4e840
// BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6ab60;
extern SingletonSource DAT_145abd8d0;
Singleton* NonActorMagicCaster_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_45()
{
    if (!DAT_145a6ab60)
        DAT_145a6ab60 = NonActorMagicCaster_Manager_ctor(&DAT_145abd8d0);
}
}   // namespace f4m_140d4e850

// @f4 0x140d4e870
// BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager,BSTSingletonSDMOpStaticBuffer<Projectile::Manager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e880 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f0;
extern SingletonSource DAT_145ab3170;
Singleton* Projectile_Manager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_46()
{
    if (!DAT_1458d32f0)
        DAT_1458d32f0 = Projectile_Manager_ctor(&DAT_145ab3170);
}
}   // namespace f4m_140d4e880

// @f4 0x140d4e8a0
// BSTSingletonSDMBase<BSTSDMTraits<MenuControls,BSTSingletonSDMOpStaticBuffer<MenuControls> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e8b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad8;
extern SingletonSource DAT_145abc350;
Singleton* MenuControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_47()
{
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = MenuControls_ctor(&DAT_145abc350);
}
}   // namespace f4m_140d4e8b0

// @f4 0x140d4e8d0
// BSTSingletonSDMBase<BSTSDMTraits<MenuCursor,BSTSingletonSDMOpStaticBuffer<MenuCursor> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e8e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67210;
extern SingletonSource DAT_145aa5050;
Singleton* MenuCursor_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_48()
{
    if (!DAT_145a67210)
        DAT_145a67210 = MenuCursor_ctor(&DAT_145aa5050);
}
}   // namespace f4m_140d4e8e0

// @f4 0x140d4e900
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e910 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb30;
extern SingletonSource DAT_145abc020;
Singleton* MenuTopicManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_49()
{
    if (!DAT_1458ceb30)
        DAT_1458ceb30 = MenuTopicManager_ctor(&DAT_145abc020);
}
}   // namespace f4m_140d4e910

// @f4 0x140d4e930
// BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager,BSTSingletonSDMOpStaticBuffer<MessageMenuManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e940 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ae8;
extern SingletonSource DAT_145abc740;
Singleton* MessageMenuManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_50()
{
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = MessageMenuManager_ctor(&DAT_145abc740);
}
}   // namespace f4m_140d4e940

// @f4 0x140d4e960
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bda8;
extern SingletonSource DAT_145aa51f0;
Singleton* MovementAvoidBoxManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_51()
{
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = MovementAvoidBoxManager_ctor(&DAT_145aa51f0);
}
}   // namespace f4m_140d4e970

// @f4 0x140d4e990
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e9a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd98;
extern SingletonSource DAT_145ab3e20;
Singleton* MovementAvoidanceManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_52()
{
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = MovementAvoidanceManager_ctor(&DAT_145ab3e20);
}
}   // namespace f4m_140d4e9a0

// @f4 0x140d4e9c0
// BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e9d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bdb0;
extern SingletonSource DAT_145aa5220;
Singleton* MovementNavmeshBoundsManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_53()
{
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = MovementNavmeshBoundsManager_ctor(&DAT_145aa5220);
}
}   // namespace f4m_140d4e9d0

// @f4 0x140d4e9f0
// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a65b00;
extern SingletonSource DAT_145ab37e0;
Singleton* MultiActivateManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_54()
{
    if (!DAT_145a65b00)
        DAT_145a65b00 = MultiActivateManager_ctor(&DAT_145ab37e0);
}
}   // namespace f4m_140d4ea00

// @f4 0x140d4ea20
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af8;
extern SingletonSource DAT_145ab3240;
Singleton* NavMeshObstacleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_55()
{
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = NavMeshObstacleManager_ctor(&DAT_145ab3240);
}
}   // namespace f4m_140d4ea30

// @f4 0x140d4ea50
// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cd038;
extern SingletonSource DAT_145ab3500;
Singleton* Pathing_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_56()
{
    if (!DAT_1458cd038)
        DAT_1458cd038 = Pathing_ctor(&DAT_145ab3500);
}
}   // namespace f4m_140d4ea60

// @f4 0x140d4ea80
// BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager,BSTSingletonSDMOpStaticBuffer<PipboyDataManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_57()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
}
}   // namespace f4m_140d4ea90

// @f4 0x140d4eab0
// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_58()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
}
}   // namespace f4m_140d4eac0

// @f4 0x140d4eae0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerControls,BSTSingletonSDMOpStaticBuffer<PlayerControls> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eaf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da218;
extern SingletonSource DAT_145abbd70;
Singleton* PlayerControls_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_59()
{
    if (!DAT_1459da218)
        DAT_1459da218 = PlayerControls_ctor(&DAT_145abbd70);
}
}   // namespace f4m_140d4eaf0

// @f4 0x140d4eb10
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* ProcessLists_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_60()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = ProcessLists_ctor(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4eb20

// @f4 0x140d4eb40
// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5cd60;
extern SingletonSource DAT_145abbfd0;
Singleton* StaticAvoidNodeManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_61()
{
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = StaticAvoidNodeManager_ctor(&DAT_145abbfd0);
}
}   // namespace f4m_140d4eb50

// @f4 0x140d4eb70
// BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager,BSTSingletonSDMOpStaticBuffer<SubtitleManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eb80 {
extern int BSUntypedPointerHandle_hNull;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void BSTValueEventSource_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void BSTSingletonSDMBase_InitSDM_62()
{
    if (DAT_1458d0ae0 == 0)
    {
        DAT_1458d0ae0 = DAT_145abd6d0;
        BSTArrayHeapAllocator_ctor(DAT_145abd6d8);
        BSTArrayBase_ctor(DAT_145abd6e8);
        DAT_145abd6f0 = BSUntypedPointerHandle_hNull;
        BSTValueEventSource_ctor(DAT_145abd6f8);
        DAT_1458d0ae0 = DAT_145abd6d0;
    }
}
}   // namespace f4m_140d4eb80

// @f4 0x140d4ebe0
// BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer<UI3DSceneManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ebf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4730;
extern SingletonSource DAT_145abd720;
Singleton* UI3DSceneManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_63()
{
    if (!DAT_145aa4730)
        DAT_145aa4730 = UI3DSceneManager_ctor(&DAT_145abd720);
}
}   // namespace f4m_140d4ebf0

// @f4 0x140d4ec10
// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73648;
extern SingletonSource DAT_145abd840;
Singleton* UIBlurManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_64()
{
    if (!DAT_145a73648)
        DAT_145a73648 = UIBlurManager_ctor(&DAT_145abd840);
}
}   // namespace f4m_140d4ec20

// @f4 0x140d4ec40
// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da208;
extern SingletonSource DAT_145abd870;
Singleton* UISaveLoadManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_65()
{
    if (!DAT_1459da208)
        DAT_1459da208 = UISaveLoadManager_ctor(&DAT_145abd870);
}
}   // namespace f4m_140d4ec50

// @f4 0x140d4ec70
// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ec80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* VATS_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_66()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = VATS_ctor(&DAT_145ab3b10);
}
}   // namespace f4m_140d4ec80

// @f4 0x140d4ecb0
// BSAwardsSystemUtility::Initialize   bsawardssystemutility.h:30
namespace f4m_140d4ecc0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSAwardsSystemUtility_Initialize(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[3](arg0);
    char* value3 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[1](arg0);
}
}   // namespace f4m_140d4ecc0

// @f4 0x140d4ed70
// BSPackedTaskQueue::Kill   bspackedtaskqueue.h:189
namespace f4m_140d4ed80 {
class Enumerator {
public:
    virtual ~Enumerator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool Next(void* item);

    void BSPackedTaskQueue_Kill();
};

// Steps the enumerator to its end, discarding every item.
void Enumerator::BSPackedTaskQueue_Kill()
{
    char item[0x80];
    memset(item, 0, sizeof(item));
    while (Next(item)) {
    }
}
}   // namespace f4m_140d4ed80

// @f4 0x140d4edb0
// BSTSingletonSDM<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4edc0 {
extern void* DAT_145aa4728;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_145aa4728 != 0)
    {
        MovementControllerSetDescriptions_dtor(DAT_145aa4728);
        DAT_145aa4728 = 0;
    }
}
}   // namespace f4m_140d4edc0

// @f4 0x140d4ede0
// BSTSingletonSDM<ActorEquipManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4edf0 {
extern "C" {
    void BSTEventSource_dtor_3(void* arg1);
}

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

void BSTSingletonSDM_KillSDM_2()
{
    uint64_t val = DAT_1459d75c8;

    if (val != 0)
    {
        BSTEventSource_dtor_3((void*)((uint8_t*)val + 8));
        DAT_1459d75c8 = 0;
    }
}
}   // namespace f4m_140d4edf0

// @f4 0x140d4ee10
// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ee20 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* g_145aa4710;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ActorMediator,BSTSingletonSDMOpStaticBuffer>
struct ActorMediatorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDM::KillSDM()
{
    if (g_145aa4710) {
        g_145aa4710->~ActorMediator();
        g_145aa4710 = nullptr;
    }
}
}   // namespace f4m_140d4ee20

// @f4 0x140d4ee40
// BSTSingletonSDM<AnimationObjects,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ee50 {
extern void* DAT_1459d75c0;
void AnimationObjects_dtor(void*);

void BSTSingletonSDM_KillSDM_3()
{
    if (DAT_1459d75c0 != 0)
    {
        AnimationObjects_dtor(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
}
}   // namespace f4m_140d4ee50

// @f4 0x140d4ee70
// BSTSingletonSDM<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ee80 {
extern void* DAT_145a59110;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDM_KillSDM_4()
{
    if (DAT_145a59110 != 0)
    {
        AttractionObjectLOSManager_dtor(DAT_145a59110);
        DAT_145a59110 = 0;
    }
}
}   // namespace f4m_140d4ee80

// @f4 0x140d4eeb0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eec0 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDM_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4eec0

// @f4 0x140d4eee0
// BSTSingletonSDM<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eef0 {
extern void* DAT_1458d4bd0;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDM_KillSDM_6()
{
    if (DAT_1458d4bd0 != 0)
    {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4eef0

// @f4 0x140d4ef10
// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef20 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* g_145aa4718;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer>
struct BGSFootstepManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDM::KillSDM()
{
    if (g_145aa4718) {
        g_145aa4718->~BGSFootstepManager();
        g_145aa4718 = nullptr;
    }
}
}   // namespace f4m_140d4ef20

// @f4 0x140d4ef40
// BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef50 {
extern void* DAT_1458d0a98;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDM_KillSDM_7()
{
    if (DAT_1458d0a98 != 0)
    {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4ef50

// @f4 0x140d4ef70
// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef80 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* g_1459da120;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>
struct BGSImpactManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDM::KillSDM()
{
    if (g_1459da120) {
        g_1459da120->~BGSImpactManager();
        g_1459da120 = nullptr;
    }
}
}   // namespace f4m_140d4ef80

// @f4 0x140d4efa0
// BSTSingletonSDM<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4efb0 {
extern void* DAT_1458d4980;
void BGSInventoryInterface_dtor(void*);

void BSTSingletonSDM_KillSDM_8()
{
    if (DAT_1458d4980 != 0)
    {
        BGSInventoryInterface_dtor(DAT_1458d4980);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4efb0

// @f4 0x140d4efd0
// BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4efe0 {
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void* DAT_1458ceb20;

extern "C" void BSTSingletonSDM_KillSDM_9()
{
    void* p = DAT_1458ceb20;
    if (p != nullptr) {
        BSTScatterTableBase_dtor_2(reinterpret_cast<uint8_t*>(p) + 0x48);
        BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(p) + 0x18);
        DAT_1458ceb20 = nullptr;
    }
}
}   // namespace f4m_140d4efe0

// @f4 0x140d4f010
// BSTSingletonSDM<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f020 {
// BSTSingletonSDM_KillSDM_10: tears down the object that DAT_145a057e0 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a057e0;

void BSTSingletonSDM_KillSDM_10()
{
    if (DAT_145a057e0)
    {
        DAT_145a057e0->~ItemRegistry();
        DAT_145a057e0 = 0;
    }
}
}   // namespace f4m_140d4f020

// @f4 0x140d4f060
// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f070 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* g_1458d32f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryManager,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDM::KillSDM()
{
    if (g_1458d32f8) {
        g_1458d32f8->~BGSStoryManager();
        g_1458d32f8 = nullptr;
    }
}
}   // namespace f4m_140d4f070

// @f4 0x140d4f090
// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f0a0 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* g_1458d0778;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>
struct BGSStoryTellerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDM::KillSDM()
{
    if (g_1458d0778) {
        g_1458d0778->~BGSStoryTeller();
        g_1458d0778 = nullptr;
    }
}
}   // namespace f4m_140d4f0a0

// @f4 0x140d4f0c0
// BSTSingletonSDM<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f0d0 {
extern void* DAT_1458d0880;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDM_KillSDM_11()
{
    if (DAT_1458d0880 != 0)
    {
        BSFaceGenManager_dtor(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
}
}   // namespace f4m_140d4f0d0

// @f4 0x140d4f100
// BSTSingletonSDM<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f110 {
struct SubObject
{
    virtual void unknown000(bool value);
};

struct Container
{
    uint8_t unknown000[0x10];
    SubObject unknown010;
};

extern Container* DAT_145a59238;

void BSTSingletonSDM_KillSDM_12()
{
    Container* object = DAT_145a59238;
    if (object != NULL)
    {
        object->unknown010.unknown000(false);
        DAT_145a59238 = NULL;
    }
}
}   // namespace f4m_140d4f110

// @f4 0x140d4f130
// BSTSingletonSDM<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f140 {
extern void* DAT_145a5f668;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDM_KillSDM_13()
{
    if (DAT_145a5f668 != 0)
    {
        BSInputDeviceManager_dtor(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
}
}   // namespace f4m_140d4f140

// @f4 0x140d4f160
// BSTSingletonSDM<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f170 {
extern void* DAT_1458d0780;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDM_KillSDM_14()
{
    if (DAT_1458d0780 != 0)
    {
        BSInputEnableManager_dtor(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
}
}   // namespace f4m_140d4f170

// @f4 0x140d4f190
// BSTSingletonSDM<BSMaterialManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f1a0 {
extern void* DAT_1459d96a0;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDM_KillSDM_15()
{
    if (DAT_1459d96a0 != 0)
    {
        BSMaterialManager_dtor(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
}
}   // namespace f4m_140d4f1a0

// @f4 0x140d4f1c0
// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f1d0 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* g_145aa4700;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>
struct BSPathEventManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDM::KillSDM()
{
    if (g_145aa4700) {
        g_145aa4700->~BSPathEventManager();
        g_145aa4700 = nullptr;
    }
}
}   // namespace f4m_140d4f1d0

// @f4 0x140d4f1f0
// BSTSingletonSDM<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f200 {
extern void* DAT_145aa4708;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDM_KillSDM_16()
{
    if (DAT_145aa4708 != 0)
    {
        BSResourceReloadManager_dtor(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
}
}   // namespace f4m_140d4f200

// @f4 0x140d4f220
// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f230 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* g_1458de410;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSScaleformManager,BSTSingletonSDMOpStaticBuffer>
struct BSScaleformManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDM::KillSDM()
{
    if (g_1458de410) {
        g_1458de410->~BSScaleformManager();
        g_1458de410 = nullptr;
    }
}
}   // namespace f4m_140d4f230

// @f4 0x140d4f250
// BSTSingletonSDM<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f260 {
extern void* DAT_145a6bda0;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDM_KillSDM_17()
{
    if (DAT_145a6bda0 != 0)
    {
        BSThreadStagesManager_dtor(DAT_145a6bda0);
        DAT_145a6bda0 = 0;
    }
}
}   // namespace f4m_140d4f260

// @f4 0x140d4f280
// BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f290 {
extern void* DAT_1458d0890;
void BSTreeManager_dtor(void*);

void BSTSingletonSDM_KillSDM_18()
{
    if (DAT_1458d0890 != 0)
    {
        BSTreeManager_dtor(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
}
}   // namespace f4m_140d4f290

// @f4 0x140d4f2b0
// BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f2c0 {
extern void* DAT_145a5f890;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDM_KillSDM_19()
{
    if (DAT_145a5f890 != 0)
    {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d4f2c0

// @f4 0x140d4f2e0
// BSTSingletonSDM<Calendar,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f2f0 {
extern void* DAT_1458d0ac0;
void Calendar_dtor(void*);

void BSTSingletonSDM_KillSDM_20()
{
    if (DAT_1458d0ac0 != 0)
    {
        Calendar_dtor(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
}
}   // namespace f4m_140d4f2f0

// @f4 0x140d4f310
// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f320 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* g_145aa4720;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer>
struct CharacterCollisionHandlerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDM::KillSDM()
{
    if (g_145aa4720) {
        g_145aa4720->~CharacterCollisionHandler();
        g_145aa4720 = nullptr;
    }
}
}   // namespace f4m_140d4f320

// @f4 0x140d4f340
// BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f350 {
extern void* DAT_1459d9dc8;
void CombatManager_dtor(void*);

void BSTSingletonSDM_KillSDM_21()
{
    if (DAT_1459d9dc8 != 0)
    {
        CombatManager_dtor(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
}
}   // namespace f4m_140d4f350

// @f4 0x140d4f370
// BSTSingletonSDM<ConsoleLog,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f380 {
extern void* DAT_1458e0ae0;
void ConsoleLog_dtor(void*);

void BSTSingletonSDM_KillSDM_22()
{
    if (DAT_1458e0ae0 != 0)
    {
        ConsoleLog_dtor(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
}
}   // namespace f4m_140d4f380

// @f4 0x140d4f3a0
// BSTSingletonSDM<ControlMap,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f3b0 {
extern void* DAT_1459da210;
void ControlMap_dtor(void*);

void BSTSingletonSDM_KillSDM_23()
{
    if (DAT_1459da210 != 0)
    {
        ControlMap_dtor(DAT_1459da210);
        DAT_1459da210 = 0;
    }
}
}   // namespace f4m_140d4f3b0

// @f4 0x140d4f3d0
// BSTSingletonSDM<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f3e0 {
extern void* DAT_1458e0ae8;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDM_KillSDM_24()
{
    if (DAT_1458e0ae8 != 0)
    {
        DynamicNavmesh_dtor(DAT_1458e0ae8);
        DAT_1458e0ae8 = 0;
    }
}
}   // namespace f4m_140d4f3e0

// @f4 0x140d4f400
// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f410 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* g_1458d0ad0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>
struct FOCollisionListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDM::KillSDM()
{
    if (g_1458d0ad0) {
        g_1458d0ad0->~FOCollisionListener();
        g_1458d0ad0 = nullptr;
    }
}
}   // namespace f4m_140d4f410

// @f4 0x140d4f430
// BSTSingletonSDM<FavoritesManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f440 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a5fc90;

void BSTSingletonSDM_KillSDM_25()
{
	if (DAT_145a5fc90)
	{
		reinterpret_cast<Virtual1*>(DAT_145a5fc90 + 0x10)->Dtor(0);
		DAT_145a5fc90 = 0;
	}
}
}   // namespace f4m_140d4f440

// @f4 0x140d4f460
// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f470 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>
struct FlatScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDM::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d4f470

// @f4 0x140d4f490
// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f4a0 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* g_145a62f40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameUIModel,BSTSingletonSDMOpStaticBuffer>
struct GameUIModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDM::KillSDM()
{
    if (g_145a62f40) {
        g_145a62f40->~GameUIModel();
        g_145a62f40 = nullptr;
    }
}
}   // namespace f4m_140d4f4a0

// @f4 0x140d4f4c0
// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f4d0 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* g_1458d3308;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<GameVM,BSTSingletonSDMOpStaticBuffer>
struct GameVMSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDM::KillSDM()
{
    if (g_1458d3308) {
        g_1458d3308->~GameVM();
        g_1458d3308 = nullptr;
    }
}
}   // namespace f4m_140d4f4d0

// @f4 0x140d4f4f0
// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f500 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>
struct HUDScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDM::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d4f500

// @f4 0x140d4f520
// BSTSingletonSDM<HelpMessageManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f530 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da118;

void BSTSingletonSDM_KillSDM_26()
{
	if (DAT_1459da118)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da118 + 0x10)->Dtor(0);
		DAT_1459da118 = 0;
	}
}
}   // namespace f4m_140d4f530

// @f4 0x140d4f550
// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f560 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* g_145a67e60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer>
struct HolotapeDataManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDM::KillSDM()
{
    if (g_145a67e60) {
        g_145a67e60->~HolotapeDataManager();
        g_145a67e60 = nullptr;
    }
}
}   // namespace f4m_140d4f560

// @f4 0x140d4f580
// BSTSingletonSDM<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f590 {
extern "C" {
    void BSTEventSource_dtor(void* arg1);
}

extern "C" {
    extern uint64_t DAT_145a675a0;
}

void BSTSingletonSDM_KillSDM_27()
{
    uint64_t val = DAT_145a675a0;

    if (val != 0)
    {
        BSTEventSource_dtor((void*)((uint8_t*)val + 8));
        DAT_145a675a0 = 0;
    }
}
}   // namespace f4m_140d4f590

// @f4 0x140d4f5b0
// BSTSingletonSDM<`anonymous namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f5c0 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* g_145aa4738;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_MainCullingCameraSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDM::KillSDM()
{
    if (g_145aa4738) {
        g_145aa4738->~Anonymous_namespace_MainCullingCamera();
        g_145aa4738 = nullptr;
    }
}
}   // namespace f4m_140d4f5c0

// @f4 0x140d4f5e0
// BSTSingletonSDM<Explosion::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f5f0 {
extern void* DAT_145a6ad70;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDM_KillSDM_28()
{
    if (DAT_145a6ad70 != 0)
    {
        Explosion_Manager_dtor(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
}
}   // namespace f4m_140d4f5f0

// @f4 0x140d4f610
// BSTSingletonSDM<Hazard::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f620 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayOwner {
    void* unk00;
    PointerArray items;
};

extern ArrayOwner* DAT_145a6bd90;

// Tears down the owner's array and clears the global pointer to it.
void BSTSingletonSDM_KillSDM_29()
{
    ArrayOwner* owner = DAT_145a6bd90;
    if (owner) {
        owner->items.Destroy();
        DAT_145a6bd90 = 0;
    }
}
}   // namespace f4m_140d4f620

// @f4 0x140d4f660
// BSTSingletonSDM<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f670 {
// BSTSingletonSDM_KillSDM_30: tears down the object that DAT_145a6ab60 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void BSTSingletonSDM_KillSDM_30()
{
    if (DAT_145a6ab60)
    {
        DAT_145a6ab60->~ItemRegistry();
        DAT_145a6ab60 = 0;
    }
}
}   // namespace f4m_140d4f670

// @f4 0x140d4f6b0
// BSTSingletonSDM<Projectile::Manager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f6c0 {
extern void* DAT_1458d32f0;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDM_KillSDM_31()
{
    if (DAT_1458d32f0 != 0)
    {
        Projectile_Manager_dtor(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
}
}   // namespace f4m_140d4f6c0

// @f4 0x140d4f6e0
// BSTSingletonSDM<MenuControls,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f6f0 {
extern void* DAT_1458d0ad8;
void MenuControls_dtor(void*);

void BSTSingletonSDM_KillSDM_32()
{
    if (DAT_1458d0ad8 != 0)
    {
        MenuControls_dtor(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
}
}   // namespace f4m_140d4f6f0

// @f4 0x140d4f710
// BSTSingletonSDM<MenuCursor,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f720 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a67210;

void BSTSingletonSDM_KillSDM_33()
{
	if (DAT_145a67210)
	{
		reinterpret_cast<Virtual1*>(DAT_145a67210 + 0x10)->Dtor(0);
		DAT_145a67210 = 0;
	}
}
}   // namespace f4m_140d4f720

// @f4 0x140d4f740
// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f750 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* g_1458ceb30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>
struct MenuTopicManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDM::KillSDM()
{
    if (g_1458ceb30) {
        g_1458ceb30->~MenuTopicManager();
        g_1458ceb30 = nullptr;
    }
}
}   // namespace f4m_140d4f750

// @f4 0x140d4f770
// BSTSingletonSDM<MessageMenuManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f780 {
extern void* DAT_1458d0ae8;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDM_KillSDM_34()
{
    if (DAT_1458d0ae8 != 0)
    {
        MessageMenuManager_dtor(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
}
}   // namespace f4m_140d4f780

// @f4 0x140d4f7a0
// BSTSingletonSDM<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f7b0 {
extern void* DAT_145a6bda8;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDM_KillSDM_35()
{
    if (DAT_145a6bda8 != 0)
    {
        MovementAvoidBoxManager_dtor(DAT_145a6bda8);
        DAT_145a6bda8 = 0;
    }
}
}   // namespace f4m_140d4f7b0

// @f4 0x140d4f7d0
// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f7e0 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* g_145a6bd98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer>
struct MovementAvoidanceManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDM::KillSDM()
{
    if (g_145a6bd98) {
        g_145a6bd98->~MovementAvoidanceManager();
        g_145a6bd98 = nullptr;
    }
}
}   // namespace f4m_140d4f7e0

// @f4 0x140d4f800
// BSTSingletonSDM<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f810 {
extern void* DAT_145a6bdb0;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDM_KillSDM_36()
{
    if (DAT_145a6bdb0 != 0)
    {
        MovementNavmeshBoundsManager_dtor(DAT_145a6bdb0);
        DAT_145a6bdb0 = 0;
    }
}
}   // namespace f4m_140d4f810

// @f4 0x140d4f830
// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f840 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* g_145a65b00;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>
struct MultiActivateManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDM::KillSDM()
{
    if (g_145a65b00) {
        g_145a65b00->~MultiActivateManager();
        g_145a65b00 = nullptr;
    }
}
}   // namespace f4m_140d4f840

// @f4 0x140d4f860
// BSTSingletonSDM<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f870 {
extern void* DAT_1458d0af8;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDM_KillSDM_37()
{
    if (DAT_1458d0af8 != 0)
    {
        NavMeshObstacleManager_dtor(DAT_1458d0af8);
        DAT_1458d0af8 = 0;
    }
}
}   // namespace f4m_140d4f870

// @f4 0x140d4f890
// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f8a0 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* g_1458cd038;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<Pathing,BSTSingletonSDMOpStaticBuffer>
struct PathingSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDM::KillSDM()
{
    if (g_1458cd038) {
        g_1458cd038->~Pathing();
        g_1458cd038 = nullptr;
    }
}
}   // namespace f4m_140d4f8a0

// @f4 0x140d4f8c0
// BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f8d0 {
extern void* DAT_1458d0af0;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDM_KillSDM_38()
{
    if (DAT_1458d0af0 != 0)
    {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d4f8d0

// @f4 0x140d4f8f0
// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f900 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>
struct PipboyManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDM::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d4f900

// @f4 0x140d4f920
// BSTSingletonSDM<PlayerControls,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f930 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da218;

void BSTSingletonSDM_KillSDM_39()
{
	if (DAT_1459da218)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da218 + 0x10)->Dtor(0);
		DAT_1459da218 = 0;
	}
}
}   // namespace f4m_140d4f930

// @f4 0x140d4f950
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f960 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>
struct ProcessListsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDM::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d4f960

// @f4 0x140d4f980
// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f990 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* g_145a5cd60;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer>
struct StaticAvoidNodeManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDM::KillSDM()
{
    if (g_145a5cd60) {
        g_145a5cd60->~StaticAvoidNodeManager();
        g_145a5cd60 = nullptr;
    }
}
}   // namespace f4m_140d4f990

// @f4 0x140d4f9b0
// BSTSingletonSDM<SubtitleManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f9c0 {
extern "C" void* DAT_1458d0ae0;
extern "C" void BSTValueEventSource_dtor(void* self);
extern "C" void BSTArray_dtor(void* self);

extern "C" void BSTSingletonSDM_KillSDM_40()
{
    void* p = DAT_1458d0ae0;
    if (p != nullptr) {
        BSTValueEventSource_dtor(reinterpret_cast<uint8_t*>(p) + 0x28);
        BSTArray_dtor(reinterpret_cast<uint8_t*>(p) + 8);
        DAT_1458d0ae0 = nullptr;
    }
}
}   // namespace f4m_140d4f9c0

// @f4 0x140d4f9f0
// BSTSingletonSDM<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa00 {
extern void* DAT_145aa4730;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDM_KillSDM_41()
{
    if (DAT_145aa4730 != 0)
    {
        UI3DSceneManager_dtor(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
}
}   // namespace f4m_140d4fa00

// @f4 0x140d4fa20
// BSTSingletonSDM<UI,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa30 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008(bool value);
};

extern Object* DAT_1458d0898;

void BSTSingletonSDM_KillSDM_42()
{
    Object* object = DAT_1458d0898;
    if (object != NULL)
    {
        object->unknown008(false);
        DAT_1458d0898 = NULL;
    }
}
}   // namespace f4m_140d4fa30

// @f4 0x140d4fa50
// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa60 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* g_145a73648;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UIBlurManager,BSTSingletonSDMOpStaticBuffer>
struct UIBlurManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDM::KillSDM()
{
    if (g_145a73648) {
        g_145a73648->~UIBlurManager();
        g_145a73648 = nullptr;
    }
}
}   // namespace f4m_140d4fa60

// @f4 0x140d4fa80
// BSTSingletonSDM<UIMessageQueue,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fa90 {
extern void* DAT_1458d0ac8;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDM_KillSDM_43()
{
    if (DAT_1458d0ac8 != 0)
    {
        UIMessageQueue_dtor(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
}
}   // namespace f4m_140d4fa90

// @f4 0x140d4fab0
// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4fac0 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* g_1459da208;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>
struct UISaveLoadManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDM::KillSDM()
{
    if (g_1459da208) {
        g_1459da208->~UISaveLoadManager();
        g_1459da208 = nullptr;
    }
}
}   // namespace f4m_140d4fac0

// @f4 0x140d4fae0
// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4faf0 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>
struct VATSSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDM::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d4faf0

// @f4 0x140d4fb10
// BSTSingletonSDMBase<BSTSDMTraits<MovementControllerSetDescriptions,BSTSingletonSDMOpStaticBuffer<MovementControllerSetDescriptions> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fb20 {
extern void* DAT_145aa4728;
void MovementControllerSetDescriptions_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145aa4728 != 0)
    {
        MovementControllerSetDescriptions_dtor(DAT_145aa4728);
        DAT_145aa4728 = 0;
    }
}
}   // namespace f4m_140d4fb20

// @f4 0x140d4fb40
// BSTSingletonSDMBase<BSTSDMTraits<ActorEquipManager,BSTSingletonSDMOpStaticBuffer<ActorEquipManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fb50 {
extern "C" {
    void BSTEventSource_dtor_3(void* arg1);
}

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

void BSTSingletonSDMBase_KillSDM_2()
{
    uint64_t val = DAT_1459d75c8;

    if (val != 0)
    {
        BSTEventSource_dtor_3((void*)((uint8_t*)val + 8));
        DAT_1459d75c8 = 0;
    }
}
}   // namespace f4m_140d4fb50

// @f4 0x140d4fb70
// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fb80 {
// ActorMediator: the singleton object (destroyed through its virtual destructor).
class ActorMediator {
public:
    virtual ~ActorMediator();
};

extern ActorMediator* g_145aa4710;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ActorMediator,BSTSingletonSDMOpStaticBuffer<ActorMediator>>>
struct ActorMediatorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ActorMediatorSDMBase::KillSDM()
{
    if (g_145aa4710) {
        g_145aa4710->~ActorMediator();
        g_145aa4710 = nullptr;
    }
}
}   // namespace f4m_140d4fb80

// @f4 0x140d4fba0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationObjects,BSTSingletonSDMOpStaticBuffer<AnimationObjects> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fbb0 {
extern void* DAT_1459d75c0;
void AnimationObjects_dtor(void*);

void BSTSingletonSDMBase_KillSDM_3()
{
    if (DAT_1459d75c0 != 0)
    {
        AnimationObjects_dtor(DAT_1459d75c0);
        DAT_1459d75c0 = 0;
    }
}
}   // namespace f4m_140d4fbb0

// @f4 0x140d4fbd0
// BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fbe0 {
extern void* DAT_145a59110;
void AttractionObjectLOSManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_4()
{
    if (DAT_145a59110 != 0)
    {
        AttractionObjectLOSManager_dtor(DAT_145a59110);
        DAT_145a59110 = 0;
    }
}
}   // namespace f4m_140d4fbe0

// @f4 0x140d4fc10
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc20 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4fc20

// @f4 0x140d4fc40
// BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc50 {
extern void* DAT_1458d4bd0;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_6()
{
    if (DAT_1458d4bd0 != 0)
    {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4fc50

// @f4 0x140d4fc70
// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc80 {
// BGSFootstepManager: the singleton object (destroyed through its virtual destructor).
class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();
};

extern BGSFootstepManager* g_145aa4718;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager,BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>
struct BGSFootstepManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSFootstepManagerSDMBase::KillSDM()
{
    if (g_145aa4718) {
        g_145aa4718->~BGSFootstepManager();
        g_145aa4718 = nullptr;
    }
}
}   // namespace f4m_140d4fc80

// @f4 0x140d4fca0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager,BSTSingletonSDMOpStaticBuffer<BGSGrassManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fcb0 {
extern void* DAT_1458d0a98;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_7()
{
    if (DAT_1458d0a98 != 0)
    {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4fcb0

// @f4 0x140d4fcd0
// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fce0 {
// BGSImpactManager: the singleton object (destroyed through its virtual destructor).
class BGSImpactManager {
public:
    virtual ~BGSImpactManager();
};

extern BGSImpactManager* g_1459da120;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSImpactManager,BSTSingletonSDMOpStaticBuffer<BGSImpactManager>>>
struct BGSImpactManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSImpactManagerSDMBase::KillSDM()
{
    if (g_1459da120) {
        g_1459da120->~BGSImpactManager();
        g_1459da120 = nullptr;
    }
}
}   // namespace f4m_140d4fce0

// @f4 0x140d4fd00
// BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd10 {
extern void* DAT_1458d4980;
void BGSInventoryInterface_dtor(void* arg);

void BSTSingletonSDMBase_KillSDM_8()
{
    void* p = DAT_1458d4980;
    if (p) {
        BGSInventoryInterface_dtor(p);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4fd10

// @f4 0x140d4fd30
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd40 {
void BSTScatterTableBase_dtor_2(char*);
void BSTScatterTableBase_dtor(char*);
extern char* DAT_1458ceb20;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_9()
{
    char* value1 = DAT_1458ceb20;
    if (value1 != 0) {
        BSTScatterTableBase_dtor_2((value1 + 0x48));
        BSTScatterTableBase_dtor((value1 + 0x18));
        DAT_1458ceb20 = 0;
    }
}
}   // namespace f4m_140d4fd40

// @f4 0x140d4fd70
// BSTSingletonSDMBase<BSTSDMTraits<BGSSceneFillerSingleton,BSTSingletonSDMOpStaticBuffer<BGSSceneFillerSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd80 {
// BSTSingletonSDMBase_KillSDM_10: tears down the object that DAT_145a057e0 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a057e0;

void BSTSingletonSDMBase_KillSDM_10()
{
    if (DAT_145a057e0)
    {
        DAT_145a057e0->~ItemRegistry();
        DAT_145a057e0 = 0;
    }
}
}   // namespace f4m_140d4fd80

// @f4 0x140d4fdc0
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fdd0 {
// BGSStoryManager: the singleton object (destroyed through its virtual destructor).
class BGSStoryManager {
public:
    virtual ~BGSStoryManager();
};

extern BGSStoryManager* g_1458d32f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryManager,BSTSingletonSDMOpStaticBuffer<BGSStoryManager>>>
struct BGSStoryManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryManagerSDMBase::KillSDM()
{
    if (g_1458d32f8) {
        g_1458d32f8->~BGSStoryManager();
        g_1458d32f8 = nullptr;
    }
}
}   // namespace f4m_140d4fdd0

// @f4 0x140d4fdf0
// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fe00 {
// BGSStoryTeller: the singleton object (destroyed through its virtual destructor).
class BGSStoryTeller {
public:
    virtual ~BGSStoryTeller();
};

extern BGSStoryTeller* g_1458d0778;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>
struct BGSStoryTellerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSStoryTellerSDMBase::KillSDM()
{
    if (g_1458d0778) {
        g_1458d0778->~BGSStoryTeller();
        g_1458d0778 = nullptr;
    }
}
}   // namespace f4m_140d4fe00

// @f4 0x140d4fe20
// BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager,BSTSingletonSDMOpStaticBuffer<BSFaceGenManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fe30 {
extern void* DAT_1458d0880;
void BSFaceGenManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_11()
{
    if (DAT_1458d0880 != 0)
    {
        BSFaceGenManager_dtor(DAT_1458d0880);
        DAT_1458d0880 = 0;
    }
}
}   // namespace f4m_140d4fe30

// @f4 0x140d4fe60
// BSTSingletonSDMBase<BSTSDMTraits<BSIdleInputWatcher,BSTSingletonSDMOpStaticBuffer<BSIdleInputWatcher> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fe70 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a59238;

void BSTSingletonSDMBase_KillSDM_12()
{
	if (DAT_145a59238)
	{
		reinterpret_cast<Virtual1*>(DAT_145a59238 + 0x10)->Dtor(0);
		DAT_145a59238 = 0;
	}
}
}   // namespace f4m_140d4fe70

// @f4 0x140d4fe90
// BSTSingletonSDMBase<BSTSDMTraits<BSInputDeviceManager,BSTSingletonSDMOpStaticBuffer<BSInputDeviceManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fea0 {
extern void* DAT_145a5f668;
void BSInputDeviceManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_13()
{
    if (DAT_145a5f668 != 0)
    {
        BSInputDeviceManager_dtor(DAT_145a5f668);
        DAT_145a5f668 = 0;
    }
}
}   // namespace f4m_140d4fea0

// @f4 0x140d4fec0
// BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager,BSTSingletonSDMOpStaticBuffer<BSInputEnableManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fed0 {
extern void* DAT_1458d0780;
void BSInputEnableManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_14()
{
    if (DAT_1458d0780 != 0)
    {
        BSInputEnableManager_dtor(DAT_1458d0780);
        DAT_1458d0780 = 0;
    }
}
}   // namespace f4m_140d4fed0

// @f4 0x140d4fef0
// BSTSingletonSDMBase<BSTSDMTraits<BSMaterialManager,BSTSingletonSDMOpStaticBuffer<BSMaterialManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff00 {
extern void* DAT_1459d96a0;
void BSMaterialManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_15()
{
    if (DAT_1459d96a0 != 0)
    {
        BSMaterialManager_dtor(DAT_1459d96a0);
        DAT_1459d96a0 = 0;
    }
}
}   // namespace f4m_140d4ff00

// @f4 0x140d4ff20
// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff30 {
// BSPathEventManager: the singleton object (destroyed through its virtual destructor).
class BSPathEventManager {
public:
    virtual ~BSPathEventManager();
};

extern BSPathEventManager* g_145aa4700;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSPathEventManager,BSTSingletonSDMOpStaticBuffer<BSPathEventManager>>>
struct BSPathEventManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSPathEventManagerSDMBase::KillSDM()
{
    if (g_145aa4700) {
        g_145aa4700->~BSPathEventManager();
        g_145aa4700 = nullptr;
    }
}
}   // namespace f4m_140d4ff30

// @f4 0x140d4ff50
// BSTSingletonSDMBase<BSTSDMTraits<BSResourceReloadManager,BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff60 {
extern void* DAT_145aa4708;
void BSResourceReloadManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_16()
{
    if (DAT_145aa4708 != 0)
    {
        BSResourceReloadManager_dtor(DAT_145aa4708);
        DAT_145aa4708 = 0;
    }
}
}   // namespace f4m_140d4ff60

// @f4 0x140d4ff80
// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ff90 {
// BSScaleformManager: the singleton object (destroyed through its virtual destructor).
class BSScaleformManager {
public:
    virtual ~BSScaleformManager();
};

extern BSScaleformManager* g_1458de410;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSScaleformManager,BSTSingletonSDMOpStaticBuffer<BSScaleformManager>>>
struct BSScaleformManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSScaleformManagerSDMBase::KillSDM()
{
    if (g_1458de410) {
        g_1458de410->~BSScaleformManager();
        g_1458de410 = nullptr;
    }
}
}   // namespace f4m_140d4ff90

// @f4 0x140d4ffb0
// BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager,BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4ffc0 {
extern void* DAT_145a6bda0;
void BSThreadStagesManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_17()
{
    if (DAT_145a6bda0 != 0)
    {
        BSThreadStagesManager_dtor(DAT_145a6bda0);
        DAT_145a6bda0 = 0;
    }
}
}   // namespace f4m_140d4ffc0

// @f4 0x140d4ffe0
// BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager,BSTSingletonSDMOpStaticBuffer<BSTreeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fff0 {
extern void* DAT_1458d0890;
void BSTreeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_18()
{
    if (DAT_1458d0890 != 0)
    {
        BSTreeManager_dtor(DAT_1458d0890);
        DAT_1458d0890 = 0;
    }
}
}   // namespace f4m_140d4fff0

// @f4 0x140d50010
// BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50020 {
extern void* DAT_145a5f890;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDMBase_KillSDM_19()
{
    if (DAT_145a5f890 != 0)
    {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d50020

// @f4 0x140d50040
// BSTSingletonSDMBase<BSTSDMTraits<Calendar,BSTSingletonSDMOpStaticBuffer<Calendar> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50050 {
extern void* DAT_1458d0ac0;
void Calendar_dtor(void*);

void BSTSingletonSDMBase_KillSDM_20()
{
    if (DAT_1458d0ac0 != 0)
    {
        Calendar_dtor(DAT_1458d0ac0);
        DAT_1458d0ac0 = 0;
    }
}
}   // namespace f4m_140d50050

// @f4 0x140d50070
// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50080 {
// CharacterCollisionHandler: the singleton object (destroyed through its virtual destructor).
class CharacterCollisionHandler {
public:
    virtual ~CharacterCollisionHandler();
};

extern CharacterCollisionHandler* g_145aa4720;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CharacterCollisionHandler,BSTSingletonSDMOpStaticBuffer<CharacterCollisionHandler>>>
struct CharacterCollisionHandlerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CharacterCollisionHandlerSDMBase::KillSDM()
{
    if (g_145aa4720) {
        g_145aa4720->~CharacterCollisionHandler();
        g_145aa4720 = nullptr;
    }
}
}   // namespace f4m_140d50080

// @f4 0x140d500a0
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d500b0 {
extern void* DAT_1459d9dc8;
void CombatManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_21()
{
    if (DAT_1459d9dc8 != 0)
    {
        CombatManager_dtor(DAT_1459d9dc8);
        DAT_1459d9dc8 = 0;
    }
}
}   // namespace f4m_140d500b0

// @f4 0x140d500d0
// BSTSingletonSDMBase<BSTSDMTraits<ConsoleLog,BSTSingletonSDMOpStaticBuffer<ConsoleLog> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d500e0 {
extern void* DAT_1458e0ae0;
void ConsoleLog_dtor(void*);

void BSTSingletonSDMBase_KillSDM_22()
{
    if (DAT_1458e0ae0 != 0)
    {
        ConsoleLog_dtor(DAT_1458e0ae0);
        DAT_1458e0ae0 = 0;
    }
}
}   // namespace f4m_140d500e0

// @f4 0x140d50100
// BSTSingletonSDMBase<BSTSDMTraits<ControlMap,BSTSingletonSDMOpStaticBuffer<ControlMap> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50110 {
extern void* DAT_1459da210;
void ControlMap_dtor(void*);

void BSTSingletonSDMBase_KillSDM_23()
{
    if (DAT_1459da210 != 0)
    {
        ControlMap_dtor(DAT_1459da210);
        DAT_1459da210 = 0;
    }
}
}   // namespace f4m_140d50110

// @f4 0x140d50130
// BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh,BSTSingletonSDMOpStaticBuffer<DynamicNavmesh> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50140 {
extern void* DAT_1458e0ae8;
void DynamicNavmesh_dtor(void*);

void BSTSingletonSDMBase_KillSDM_24()
{
    if (DAT_1458e0ae8 != 0)
    {
        DynamicNavmesh_dtor(DAT_1458e0ae8);
        DAT_1458e0ae8 = 0;
    }
}
}   // namespace f4m_140d50140

// @f4 0x140d50160
// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50170 {
// FOCollisionListener: the singleton object (destroyed through its virtual destructor).
class FOCollisionListener {
public:
    virtual ~FOCollisionListener();
};

extern FOCollisionListener* g_1458d0ad0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FOCollisionListener,BSTSingletonSDMOpStaticBuffer<FOCollisionListener>>>
struct FOCollisionListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FOCollisionListenerSDMBase::KillSDM()
{
    if (g_1458d0ad0) {
        g_1458d0ad0->~FOCollisionListener();
        g_1458d0ad0 = nullptr;
    }
}
}   // namespace f4m_140d50170

// @f4 0x140d50190
// BSTSingletonSDMBase<BSTSDMTraits<FavoritesManager,BSTSingletonSDMOpStaticBuffer<FavoritesManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d501a0 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a5fc90;

void BSTSingletonSDMBase_KillSDM_25()
{
	if (DAT_145a5fc90)
	{
		reinterpret_cast<Virtual1*>(DAT_145a5fc90 + 0x10)->Dtor(0);
		DAT_145a5fc90 = 0;
	}
}
}   // namespace f4m_140d501a0

// @f4 0x140d501c0
// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d501d0 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>
struct FlatScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDMBase::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d501d0

// @f4 0x140d501f0
// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50200 {
// GameUIModel: the singleton object (destroyed through its virtual destructor).
class GameUIModel {
public:
    virtual ~GameUIModel();
};

extern GameUIModel* g_145a62f40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameUIModel,BSTSingletonSDMOpStaticBuffer<GameUIModel>>>
struct GameUIModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameUIModelSDMBase::KillSDM()
{
    if (g_145a62f40) {
        g_145a62f40->~GameUIModel();
        g_145a62f40 = nullptr;
    }
}
}   // namespace f4m_140d50200

// @f4 0x140d50220
// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50230 {
// GameVM: the singleton object (destroyed through its virtual destructor).
class GameVM {
public:
    virtual ~GameVM();
};

extern GameVM* g_1458d3308;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<GameVM,BSTSingletonSDMOpStaticBuffer<GameVM>>>
struct GameVMSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void GameVMSDMBase::KillSDM()
{
    if (g_1458d3308) {
        g_1458d3308->~GameVM();
        g_1458d3308 = nullptr;
    }
}
}   // namespace f4m_140d50230

// @f4 0x140d50250
// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50260 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>
struct HUDScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDMBase::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d50260

// @f4 0x140d50280
// BSTSingletonSDMBase<BSTSDMTraits<HelpMessageManager,BSTSingletonSDMOpStaticBuffer<HelpMessageManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50290 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da118;

void BSTSingletonSDMBase_KillSDM_26()
{
	if (DAT_1459da118)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da118 + 0x10)->Dtor(0);
		DAT_1459da118 = 0;
	}
}
}   // namespace f4m_140d50290

// @f4 0x140d502b0
// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d502c0 {
// HolotapeDataManager: the singleton object (destroyed through its virtual destructor).
class HolotapeDataManager {
public:
    virtual ~HolotapeDataManager();
};

extern HolotapeDataManager* g_145a67e60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager,BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>
struct HolotapeDataManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HolotapeDataManagerSDMBase::KillSDM()
{
    if (g_145a67e60) {
        g_145a67e60->~HolotapeDataManager();
        g_145a67e60 = nullptr;
    }
}
}   // namespace f4m_140d502c0

// @f4 0x140d502e0
// BSTSingletonSDMBase<BSTSDMTraits<LooksMenuEventHelper,BSTSingletonSDMOpStaticBuffer<LooksMenuEventHelper> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d502f0 {
extern void* DAT_145a675a0;
void BSTEventSource_dtor(void*);

void BSTSingletonSDMBase_KillSDM_27()
{
    if (DAT_145a675a0 != 0)
    {
        void* v1 = (void*)((uintptr_t)DAT_145a675a0 + 8);
        BSTEventSource_dtor(v1);
        DAT_145a675a0 = 0;
    }
}
}   // namespace f4m_140d502f0

// @f4 0x140d50310
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::MainCullingCamera> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50320 {
// `anonymous_namespace'::MainCullingCamera: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_MainCullingCamera {
public:
    virtual ~Anonymous_namespace_MainCullingCamera();
};

extern Anonymous_namespace_MainCullingCamera* g_145aa4738;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::MainCullingCamera,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::MainCullingCamera>>>
struct Anonymous_namespace_MainCullingCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_MainCullingCameraSDMBase::KillSDM()
{
    if (g_145aa4738) {
        g_145aa4738->~Anonymous_namespace_MainCullingCamera();
        g_145aa4738 = nullptr;
    }
}
}   // namespace f4m_140d50320

// @f4 0x140d50340
// BSTSingletonSDMBase<BSTSDMTraits<Explosion::Manager,BSTSingletonSDMOpStaticBuffer<Explosion::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50350 {
extern void* DAT_145a6ad70;
void Explosion_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_28()
{
    if (DAT_145a6ad70 != 0)
    {
        Explosion_Manager_dtor(DAT_145a6ad70);
        DAT_145a6ad70 = 0;
    }
}
}   // namespace f4m_140d50350

// @f4 0x140d50370
// BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager,BSTSingletonSDMOpStaticBuffer<Hazard::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50380 {
// BSTSingletonSDMBase_KillSDM_29: tears down the object that DAT_145a6bd90 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6bd90;

void BSTSingletonSDMBase_KillSDM_29()
{
    if (DAT_145a6bd90)
    {
        DAT_145a6bd90->~ItemRegistry();
        DAT_145a6bd90 = 0;
    }
}
}   // namespace f4m_140d50380

// @f4 0x140d503c0
// BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager,BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d503d0 {
// BSTSingletonSDMBase_KillSDM_30: tears down the object that DAT_145a6ab60 points to, when there is one: destroys it in place (its
// array's block goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void BSTSingletonSDMBase_KillSDM_30()
{
    if (DAT_145a6ab60)
    {
        DAT_145a6ab60->~ItemRegistry();
        DAT_145a6ab60 = 0;
    }
}
}   // namespace f4m_140d503d0

// @f4 0x140d50410
// BSTSingletonSDMBase<BSTSDMTraits<Projectile::Manager,BSTSingletonSDMOpStaticBuffer<Projectile::Manager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50420 {
extern void* DAT_1458d32f0;
void Projectile_Manager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_31()
{
    if (DAT_1458d32f0 != 0)
    {
        Projectile_Manager_dtor(DAT_1458d32f0);
        DAT_1458d32f0 = 0;
    }
}
}   // namespace f4m_140d50420

// @f4 0x140d50440
// BSTSingletonSDMBase<BSTSDMTraits<MenuControls,BSTSingletonSDMOpStaticBuffer<MenuControls> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50450 {
extern void* DAT_1458d0ad8;
void MenuControls_dtor(void*);

void BSTSingletonSDMBase_KillSDM_32()
{
    if (DAT_1458d0ad8 != 0)
    {
        MenuControls_dtor(DAT_1458d0ad8);
        DAT_1458d0ad8 = 0;
    }
}
}   // namespace f4m_140d50450

// @f4 0x140d50470
// BSTSingletonSDMBase<BSTSDMTraits<MenuCursor,BSTSingletonSDMOpStaticBuffer<MenuCursor> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50480 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_145a67210;

void BSTSingletonSDMBase_KillSDM_33()
{
	if (DAT_145a67210)
	{
		reinterpret_cast<Virtual1*>(DAT_145a67210 + 0x10)->Dtor(0);
		DAT_145a67210 = 0;
	}
}
}   // namespace f4m_140d50480

// @f4 0x140d504a0
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d504b0 {
// MenuTopicManager: the singleton object (destroyed through its virtual destructor).
class MenuTopicManager {
public:
    virtual ~MenuTopicManager();
};

extern MenuTopicManager* g_1458ceb30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager>>>
struct MenuTopicManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MenuTopicManagerSDMBase::KillSDM()
{
    if (g_1458ceb30) {
        g_1458ceb30->~MenuTopicManager();
        g_1458ceb30 = nullptr;
    }
}
}   // namespace f4m_140d504b0

// @f4 0x140d504d0
// BSTSingletonSDMBase<BSTSDMTraits<MessageMenuManager,BSTSingletonSDMOpStaticBuffer<MessageMenuManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d504e0 {
extern void* DAT_1458d0ae8;
void MessageMenuManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_34()
{
    if (DAT_1458d0ae8 != 0)
    {
        MessageMenuManager_dtor(DAT_1458d0ae8);
        DAT_1458d0ae8 = 0;
    }
}
}   // namespace f4m_140d504e0

// @f4 0x140d50500
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50510 {
extern void* DAT_145a6bda8;
void MovementAvoidBoxManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_35()
{
    if (DAT_145a6bda8 != 0)
    {
        MovementAvoidBoxManager_dtor(DAT_145a6bda8);
        DAT_145a6bda8 = 0;
    }
}
}   // namespace f4m_140d50510

// @f4 0x140d50530
// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50540 {
// MovementAvoidanceManager: the singleton object (destroyed through its virtual destructor).
class MovementAvoidanceManager {
public:
    virtual ~MovementAvoidanceManager();
};

extern MovementAvoidanceManager* g_145a6bd98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager,BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>
struct MovementAvoidanceManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MovementAvoidanceManagerSDMBase::KillSDM()
{
    if (g_145a6bd98) {
        g_145a6bd98->~MovementAvoidanceManager();
        g_145a6bd98 = nullptr;
    }
}
}   // namespace f4m_140d50540

// @f4 0x140d50560
// BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager,BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50570 {
extern void* DAT_145a6bdb0;
void MovementNavmeshBoundsManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_36()
{
    if (DAT_145a6bdb0 != 0)
    {
        MovementNavmeshBoundsManager_dtor(DAT_145a6bdb0);
        DAT_145a6bdb0 = 0;
    }
}
}   // namespace f4m_140d50570

// @f4 0x140d50590
// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d505a0 {
// MultiActivateManager: the singleton object (destroyed through its virtual destructor).
class MultiActivateManager {
public:
    virtual ~MultiActivateManager();
};

extern MultiActivateManager* g_145a65b00;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<MultiActivateManager,BSTSingletonSDMOpStaticBuffer<MultiActivateManager>>>
struct MultiActivateManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void MultiActivateManagerSDMBase::KillSDM()
{
    if (g_145a65b00) {
        g_145a65b00->~MultiActivateManager();
        g_145a65b00 = nullptr;
    }
}
}   // namespace f4m_140d505a0

// @f4 0x140d505c0
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshObstacleManager,BSTSingletonSDMOpStaticBuffer<NavMeshObstacleManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d505d0 {
extern void* DAT_1458d0af8;
void NavMeshObstacleManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_37()
{
    if (DAT_1458d0af8 != 0)
    {
        NavMeshObstacleManager_dtor(DAT_1458d0af8);
        DAT_1458d0af8 = 0;
    }
}
}   // namespace f4m_140d505d0

// @f4 0x140d505f0
// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50600 {
// Pathing: the singleton object (destroyed through its virtual destructor).
class Pathing {
public:
    virtual ~Pathing();
};

extern Pathing* g_1458cd038;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<Pathing,BSTSingletonSDMOpStaticBuffer<Pathing>>>
struct PathingSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PathingSDMBase::KillSDM()
{
    if (g_1458cd038) {
        g_1458cd038->~Pathing();
        g_1458cd038 = nullptr;
    }
}
}   // namespace f4m_140d50600

// @f4 0x140d50620
// BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager,BSTSingletonSDMOpStaticBuffer<PipboyDataManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50630 {
extern void* DAT_1458d0af0;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_38()
{
    if (DAT_1458d0af0 != 0)
    {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d50630

// @f4 0x140d50650
// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50660 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager>>>
struct PipboyManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDMBase::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d50660

// @f4 0x140d50680
// BSTSingletonSDMBase<BSTSDMTraits<PlayerControls,BSTSingletonSDMOpStaticBuffer<PlayerControls> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50690 {
struct Virtual1
{
	virtual void* Dtor(unsigned int auiFlags);
};
extern char* DAT_1459da218;

void BSTSingletonSDMBase_KillSDM_39()
{
	if (DAT_1459da218)
	{
		reinterpret_cast<Virtual1*>(DAT_1459da218 + 0x10)->Dtor(0);
		DAT_1459da218 = 0;
	}
}
}   // namespace f4m_140d50690

// @f4 0x140d506b0
// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d506c0 {
// ProcessLists: the singleton object (destroyed through its virtual destructor).
class ProcessLists {
public:
    virtual ~ProcessLists();
};

extern ProcessLists* g_1458cee98;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<ProcessLists,BSTSingletonSDMOpStaticBuffer<ProcessLists>>>
struct ProcessListsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void ProcessListsSDMBase::KillSDM()
{
    if (g_1458cee98) {
        g_1458cee98->~ProcessLists();
        g_1458cee98 = nullptr;
    }
}
}   // namespace f4m_140d506c0

// @f4 0x140d506e0
// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d506f0 {
// StaticAvoidNodeManager: the singleton object (destroyed through its virtual destructor).
class StaticAvoidNodeManager {
public:
    virtual ~StaticAvoidNodeManager();
};

extern StaticAvoidNodeManager* g_145a5cd60;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<StaticAvoidNodeManager,BSTSingletonSDMOpStaticBuffer<StaticAvoidNodeManager>>>
struct StaticAvoidNodeManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void StaticAvoidNodeManagerSDMBase::KillSDM()
{
    if (g_145a5cd60) {
        g_145a5cd60->~StaticAvoidNodeManager();
        g_145a5cd60 = nullptr;
    }
}
}   // namespace f4m_140d506f0

// @f4 0x140d50710
// BSTSingletonSDMBase<BSTSDMTraits<SubtitleManager,BSTSingletonSDMOpStaticBuffer<SubtitleManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50720 {
void BSTValueEventSource_dtor(char*);
void BSTArray_dtor(char*);
extern char* DAT_1458d0ae0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_40()
{
    char* value1 = DAT_1458d0ae0;
    if (value1 != 0) {
        BSTValueEventSource_dtor((value1 + 0x28));
        BSTArray_dtor((value1 + 0x8));
        DAT_1458d0ae0 = 0;
    }
}
}   // namespace f4m_140d50720

// @f4 0x140d50750
// BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer<UI3DSceneManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50760 {
extern void* DAT_145aa4730;
void UI3DSceneManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_41()
{
    if (DAT_145aa4730 != 0)
    {
        UI3DSceneManager_dtor(DAT_145aa4730);
        DAT_145aa4730 = 0;
    }
}
}   // namespace f4m_140d50760

// @f4 0x140d50780
// BSTSingletonSDMBase<BSTSDMTraits<UI,BSTSingletonSDMOpStaticBuffer<UI> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50790 {
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMBase_KillSDM_42()
{
    char* value1 = DAT_1458d0898;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[1](value1, 0);
        DAT_1458d0898 = 0;
    }
}
}   // namespace f4m_140d50790

// @f4 0x140d507b0
// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d507c0 {
// UIBlurManager: the singleton object (destroyed through its virtual destructor).
class UIBlurManager {
public:
    virtual ~UIBlurManager();
};

extern UIBlurManager* g_145a73648;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager,BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>
struct UIBlurManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UIBlurManagerSDMBase::KillSDM()
{
    if (g_145a73648) {
        g_145a73648->~UIBlurManager();
        g_145a73648 = nullptr;
    }
}
}   // namespace f4m_140d507c0

// @f4 0x140d507e0
// BSTSingletonSDMBase<BSTSDMTraits<UIMessageQueue,BSTSingletonSDMOpStaticBuffer<UIMessageQueue> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d507f0 {
extern void* DAT_1458d0ac8;
void UIMessageQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM_43()
{
    if (DAT_1458d0ac8 != 0)
    {
        UIMessageQueue_dtor(DAT_1458d0ac8);
        DAT_1458d0ac8 = 0;
    }
}
}   // namespace f4m_140d507f0

// @f4 0x140d50810
// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50820 {
// UISaveLoadManager: the singleton object (destroyed through its virtual destructor).
class UISaveLoadManager {
public:
    virtual ~UISaveLoadManager();
};

extern UISaveLoadManager* g_1459da208;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager>>>
struct UISaveLoadManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void UISaveLoadManagerSDMBase::KillSDM()
{
    if (g_1459da208) {
        g_1459da208->~UISaveLoadManager();
        g_1459da208 = nullptr;
    }
}
}   // namespace f4m_140d50820

// @f4 0x140d50840
// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50850 {
// VATS: the singleton object (destroyed through its virtual destructor).
class VATS {
public:
    virtual ~VATS();
};

extern VATS* g_1458e2a30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<VATS,BSTSingletonSDMOpStaticBuffer<VATS>>>
struct VATSSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void VATSSDMBase::KillSDM()
{
    if (g_1458e2a30) {
        g_1458e2a30->~VATS();
        g_1458e2a30 = nullptr;
    }
}
}   // namespace f4m_140d50850

// @f4 0x140d508b0
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d508c0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSFootstepEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace f4m_140d508c0

// @f4 0x140d508e0
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d508f0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMainStatus_StageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace f4m_140d508f0

// @f4 0x140d50910
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:148
namespace f4m_140d50920 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140d50920

// @f4 0x140d50920
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:148
namespace f4m_140d50930 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140d50930

// @f4 0x140d50930
// BSTEventSource<DoBeforeNewOrLoadCompletedEvent>::Notify   bstevent.h:207
namespace f4m_140d50940 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50940Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50940Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50940;
class Unknown140d50940;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50940 {
public:
    virtual ~UnknownSink140d50940();
    virtual int ProcessEvent(const UnknownEvent140d50940* event, Unknown140d50940* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50940 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50940*> sinks;
    BSTArray<UnknownSink140d50940*> pendingRegisters;
    BSTArray<UnknownSink140d50940*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140d50940* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50940::BSTEventSource_Notify_3(const UnknownEvent140d50940* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50940

// @f4 0x140d50c30
// BSTEventSource<PlayerUpdateEvent>::Notify   bstevent.h:207
namespace f4m_140d50c40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50c40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50c40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50c40;
class Unknown140d50c40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50c40 {
public:
    virtual ~UnknownSink140d50c40();
    virtual int ProcessEvent(const UnknownEvent140d50c40* event, Unknown140d50c40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50c40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50c40*> sinks;
    BSTArray<UnknownSink140d50c40*> pendingRegisters;
    BSTArray<UnknownSink140d50c40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140d50c40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50c40::BSTEventSource_Notify_2(const UnknownEvent140d50c40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50c40

// @f4 0x140d50f30
// BSTEventSource<MainStatus::StageEvent>::Notify   bstevent.h:207
namespace f4m_140d50f40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d50f40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d50f40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d50f40;
class Unknown140d50f40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d50f40 {
public:
    virtual ~UnknownSink140d50f40();
    virtual int ProcessEvent(const UnknownEvent140d50f40* event, Unknown140d50f40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d50f40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d50f40*> sinks;
    BSTArray<UnknownSink140d50f40*> pendingRegisters;
    BSTArray<UnknownSink140d50f40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140d50f40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d50f40::BSTEventSource_Notify(const UnknownEvent140d50f40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d50f40

// @f4 0x140d51230
// BSTEventSource<HUDSubtitleDisplayEvent>::Notify   bstevent.h:207
namespace f4m_140d51240 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140d51240Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140d51240Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140d51240;
class Unknown140d51240;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140d51240 {
public:
    virtual ~UnknownSink140d51240();
    virtual int ProcessEvent(const UnknownEvent140d51240* event, Unknown140d51240* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140d51240 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140d51240*> sinks;
    BSTArray<UnknownSink140d51240*> pendingRegisters;
    BSTArray<UnknownSink140d51240*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140d51240* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140d51240::BSTEventSource_Notify_4(const UnknownEvent140d51240* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140d51240

// @f4 0x140d51580
// BSTCommonMessageQueue<BSPackedTask>::Pop   bstmessagequeue.h:119
namespace f4m_140d51590 {
struct LockedCaller_140d51590;
typedef bool (*Fn_140d51590)(LockedCaller_140d51590* self, void* arg);
struct LockedCaller_140d51590 { Fn_140d51590* vtable; volatile long lock; bool CallLocked(void* arg); };
bool LockedCaller_140d51590::CallLocked(void* arg) { for (;;) { bool got = _InterlockedCompareExchange(&lock, 1, 0) == 0; if (got) break; } _mm_mfence(); bool r = vtable[6](this, arg); _mm_mfence(); _InterlockedCompareExchange(&lock, 0, 1); return r; }
}   // namespace f4m_140d51590

// @f4 0x140d51cc0
// BSTCommonMessageQueue<BSPackedTask>::Push   bstmessagequeue.h:97
#pragma push_macro("ENGINE_LOCKS_H")
namespace f4m_140d51cd0 {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

struct BSPackedTask;

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message) = 0;
    virtual bool TryPush(const T& message) = 0;
    virtual bool Pop(T& message) = 0;
    virtual bool TryPop(T& message) = 0;
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool Push(const T& message);
    bool TryPush(const T& message);
    bool Pop(T& message);
    bool TryPop(T& message);
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    uint32_t queueLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T& message)
{
    LockWord(queueLock);
    bool pushed = DoTryPush(message);
    UnlockWord(queueLock);
    return pushed;
}

// src: PC_PDB_2019 0x140d51cd0
template bool BSTCommonMessageQueue<BSPackedTask>::Push(const BSPackedTask& message);
}   // namespace f4m_140d51cd0
#pragma pop_macro("ENGINE_LOCKS_H")

// @f4 0x140d52180
// SettingT<RegSettingCollection>::QCollection   setting.h:1131
namespace f4m_140d52190 {
extern void* SettingT_pCollection_3;
void SettingT_InitCollection();

void* SettingT_QCollection()
{
    SettingT_InitCollection();
    return SettingT_pCollection_3;
}
}   // namespace f4m_140d52190

// @f4 0x140d52280
// BSTSingletonImplicit<`anonymous namespace'::StageEventSource>::QInstance   bstsingleton.h:412
namespace f4m_140d52290 {
// src: PC_PDB_2019 0x140d52290

extern uint32_t DAT_145aa4680;
extern uint8_t DAT_145aa46e0;
extern uint32_t DAT_145aa46e8;
extern uint8_t QInstance_10_destroy_instance;

namespace {
struct StageEventSource {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

extern StageEventSource DAT_145aa4690_src;
extern uint8_t DAT_145aa46a8;
extern uint8_t DAT_145aa46b0;
extern uint8_t DAT_145aa46c0;
extern uint8_t DAT_145aa46c8;
extern uint8_t DAT_145aa46d8;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);
void atexit_f(void* context);

uint32_t* BSTSingletonImplicit_QInstance()
{
    uint32_t state = DAT_145aa4680;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&DAT_145aa4680, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = DAT_145aa4680;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((DAT_145aa46e8 & 1) == 0)
    {
        uint32_t flags = DAT_145aa46e8 | 1;
        DAT_145aa4690_src.m_src[0] = 0;
        void* alloc1 = &DAT_145aa4690_src.m_allocator1;
        DAT_145aa46e8 = flags;
        DAT_145aa4690_src.m_src[1] = 0;
        uint64_t source = DAT_145aa4690_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&DAT_145aa4690_src.m_allocator1);
        BSTArrayBase_ctor(&DAT_145aa4690_src.m_array1);
        BSTArrayHeapAllocator_ctor(&DAT_145aa4690_src.m_allocator2);
        BSTArrayBase_ctor(&DAT_145aa4690_src.m_array2);
        BSTArrayHeapAllocator_ctor(&DAT_145aa4690_src.m_allocator3);
        BSTArrayBase_ctor(&DAT_145aa4690_src.m_array3);
        DAT_145aa4690_src.m_bRegistered = 0;
        atexit_f(&QInstance_10_destroy_instance);
    }

    uint32_t* result = (uint32_t*)&DAT_145aa4690_src;
    if (state == 0)
    {
        _mm_mfence();
        DAT_145aa4680 = 2;
    }
    return result;
}
}   // namespace f4m_140d52290

// @f4 0x140d52790
// BSTEventSource<BGSFootstepEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d527a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d527a0

// @f4 0x140d52940
// BSTEventSource<MainStatus::StageEvent>::RegisterSink   bstevent.h:131
namespace f4m_140d52950 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d52950

// @f4 0x140d52af0
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140d52b00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d52b00

// @f4 0x140d52ce0
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d52cf0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d52cf0

// @f4 0x140d52d40
// BSTArray<BSTEventSink<MainStatus::StageEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d52d50 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d52d50

// @f4 0x140d52da0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d52db0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140d52db0

// @f4 0x140d52e20
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d52e30 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_2(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140d52e30

// @f4 0x140d52ea0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140d52eb0 {
struct PoolBlock_140d52eb0
{
    void* items[32];
    PoolBlock_140d52eb0* next;
};

struct BlockPool_140d52eb0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140d52eb0** tailLink;
    PoolBlock_140d52eb0* current;
    PoolBlock_140d52eb0* freeList;
    void** cursor;
    PoolBlock_140d52eb0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140d52eb0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140d52eb0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140d52eb0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140d52eb0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140d52eb0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140d52eb0

// @f4 0x140d52f30
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140d52f40 {
// One 32-entry block of a ChunkedQueue140d52f40.
struct ChunkedQueueBlock140d52f40 {
    uint32_t items[32];
    ChunkedQueueBlock140d52f40* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator140d52f40 {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue140d52f40 {
    ChunkedQueueAllocator140d52f40 allocator;
    ChunkedQueueBlock140d52f40** tailLink;
    ChunkedQueueBlock140d52f40* writeBlock;
    ChunkedQueueBlock140d52f40* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock140d52f40* headBlock;
    uint32_t count;

    uint32_t* AddEntry_140d52f40();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue140d52f40::AddEntry_140d52f40()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock140d52f40* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock140d52f40*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock140d52f40)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_140d52f40

// @f4 0x140d536b0
// BSTCommonMessageQueue<BSPackedTask>::TryPop   bstmessagequeue.h:160
namespace f4m_140d536c0 {
struct BSPackedTask
{
    char pTaskDataA[128];
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool TryPop(T& aMessage);
    virtual bool PushInternal(const T& aMessage);
    virtual bool PopInternal(T& aMessage);

    unsigned int uiLock;    // 0x08
};

// src: PC_PDB_2019 0x140d536c0
template <>
bool BSTCommonMessageQueue<BSPackedTask>::TryPop(BSPackedTask& aMessage)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = PopInternal(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140d536c0

// @f4 0x140d53710
// BSTCommonMessageQueue<BSPackedTask>::TryPush   bstmessagequeue.h:142
namespace f4m_140d53720 {
struct BSPackedTask;

// BSTCommonMessageQueue<BSPackedTask>: try-lock wrapper around the queue's locked pop (slot 5).
struct MessageQueue_140d53720
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool DoTryPop(BSPackedTask& task);

    long lock;      // 0x08

    bool BSTCommonMessageQueue_TryPush(BSPackedTask& task);
};

bool MessageQueue_140d53720::BSTCommonMessageQueue_TryPush(BSPackedTask& task)
{
    bool result = false;
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        result = DoTryPop(task);
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }
    return result;
}
}   // namespace f4m_140d53720

// @f4 0x140d53780
// BSTEventSource<BGSFootstepEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d53790 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53790

// @f4 0x140d53920
// BSTEventSource<MainStatus::StageEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140d53930 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53930

// @f4 0x140d53ac0
// BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140d53ad0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d53ad0

// @f4 0x140d53ea0
// BSTObjectArena<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140d53eb0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140d53eb0

// @f4 0x142a9f210
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9f220 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a9f220

// @f4 0x142a9f240
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9f250 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9f250

// @f4 0x142a9f2f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9f300 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9f300

// @f4 0x142a9f300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a9f310 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142a9f310

// @f4 0x142a9f310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_142a9f320 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142a9f320

// @f4 0x142a9f320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9f330 {
void destroy_MaxKeyValue_9();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_9()
{
    atexit_f(destroy_MaxKeyValue_9);
}
}   // namespace f4m_142a9f330

// @f4 0x142a9f330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_142a9f340 {
void destroy_MaxKeyValue_10();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_10()
{
    atexit_f(destroy_MaxKeyValue_10);
}
}   // namespace f4m_142a9f340

// @f4 0x142a9f390
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9f3a0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a9f3a0

// @f4 0x142a9f3b0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a9f3c0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a9f3c0

// @f4 0x142a9f3f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f400 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a9f400

// @f4 0x142a9f410
// `dynamic initializer for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a9f420 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a9f420

// @f4 0x142a9f5e0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a9f5f0 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a9f5f0

// @f4 0x142a9f710
// `dynamic initializer for 'NiParticleSDMObject''   niparticle.h:25
namespace f4m_142a9f720 {
extern unsigned char NiParticleSDMObject_f[];
void NiParticleSDM_ctor(void*);

void init_NiParticleSDMObject()
{
    NiParticleSDM_ctor(NiParticleSDMObject_f);
}
}   // namespace f4m_142a9f720

// @f4 0x142aa0c20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa0c30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa0c30

// @f4 0x142aa1340
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa1350 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa1350

// @f4 0x142aa1360
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa1370 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa1370

// @f4 0x142aa1540
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa1550 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa1550

// @f4 0x142aa1560
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa1570 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa1570

// @f4 0x142aa20d0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142aa20e0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142aa20e0

// @f4 0x142aa24c0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142aa24d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142aa24d0

// @f4 0x142aa2a30
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142aa2a40 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142aa2a40

// @f4 0x142aa2c40
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142aa2c50 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142aa2c50

// @f4 0x142aa3090
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142aa30a0 {
struct FixedString
{
    const void* entry;
};

extern FixedString sUngroupedPropertyGroupNameC_f;

void BSFixedString_ctor_2(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

int BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(&sUngroupedPropertyGroupNameC_f, "");
    return atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142aa30a0

// @f4 0x142aa3320
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa3330 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145aa43d4;
extern float DAT_145aa43d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145aa43d4 = fBS2HkScaleSC_f;
	DAT_145aa43d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa3330

// @f4 0x142aa3350
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa3360 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145aa43c4;
extern float DAT_145aa43c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145aa43c4 = fHk2BSScaleSC;
	DAT_145aa43c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa3360

// @f4 0x142bd96a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd96b0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd96b0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd96b0

// @f4 0x142bd9720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bd9730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd9730

// @f4 0x142bd9730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTrai
namespace f4m_142bd9740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd9740

// @f4 0x142bd9740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd9750

// @f4 0x142bd9750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd9760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd9760

// @f4 0x142bd9760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd9770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bd9770

// @f4 0x142bd97f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bd9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bd9800

// @f4 0x142bd9800
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''
namespace f4m_142bd9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bd9810

// @f4 0x142bd9820
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bd9830

// @f4 0x142bd9830
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bd9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bd9840

// @f4 0x142bd99a0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14378e480;
void BSTScatterTableBase_dtor_3(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor_3(&DAT_14378e480); }
}   // namespace f4m_142bd99b0

// @f4 0x142bdb1e0
// `BSTSingletonImplicit<`anonymous namespace'::StageEventSource>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bdb1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa4690;
void BSTEventSource_dtor_5(void *object);

void QInstance_10_destroy_instance_2() { BSTEventSource_dtor_5(&DAT_145aa4690); }
}   // namespace f4m_142bdb1f0

// @f4 0x142bdb500
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bdb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bdb510

// @f4 0x142bdb790
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bdb7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bdb7a0

// @f4 0x142bdbb20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bdbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bdbb30

// @f4 0x142bdbc70
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bdbc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bdbc80

// @f4 0x142bdbf40
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bdbf50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC_2() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bdbf50

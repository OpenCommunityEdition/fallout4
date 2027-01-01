#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405630e0
// IAnimationGraphManagerHolder::ForEachAnimationGraph<`anonymous namespace'::ApplyOnAddAnimationGraphVisitor>   ianimationgraphmanagerholder.h:98
namespace f4m_1405630f0 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1405630f0 {
public:
    virtual ~Result_1405630f0();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_1405630f0* a_result, void* a_arg);

class Object_1405630f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1405630f0** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_1405630f0::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_1405630f0* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_1405630f0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1405630f0

// @f4 0x140563190
// BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice   bgsentrypointfunction.h:473
namespace f4m_1405631a0 {
// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void BGSLocalizedString_ctor(void* string);
// BGSLocalizedString::SetString  // src: PDB 1.10.155
void BGSLocalizedString_SetString(void* string, const char* value);

// `vftable' of BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
extern const unsigned char DAT_142cb4498[];

struct BGSPerk;    // src: PDB 1.10.155
struct SpellItem;  // src: PDB 1.10.155

// BGSLocalizedString  // src: PDB 1.10.155
struct BGSLocalizedString
{
    const void* StringData;
};

// BGSEntryPointFunctionDataActivateChoice : BGSEntryPointFunctionData  // src: PDB 1.10.155
struct BGSEntryPointFunctionDataActivateChoice
{
    const void* vftable;                        // 0x00
    BGSPerk* pParent;                           // 0x08
    unsigned short ID;                          // 0x10
    BGSLocalizedString ActivateChoiceLabel;     // 0x18
    SpellItem* pSpell;                          // 0x20
    unsigned short usFlags;                     // 0x28
};

// BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice  // src: PDB 1.10.155
BGSEntryPointFunctionDataActivateChoice* BGSEntryPointFunctionDataActivateChoice_ctor(
    BGSEntryPointFunctionDataActivateChoice* self,
    BGSPerk* apParent,
    unsigned short ausID)
{
    self->pParent = apParent;
    self->ID = ausID;
    self->vftable = DAT_142cb4498;
    BGSLocalizedString_ctor(&self->ActivateChoiceLabel);
    self->pSpell = nullptr;
    self->usFlags = 0;
    BGSLocalizedString_SetString(&self->ActivateChoiceLabel, nullptr);
    return self;
}
}   // namespace f4m_1405631a0

// @f4 0x140563260
// BGSEntryPointFunctionDataText::BGSEntryPointFunctionDataText   bgsentrypointfunction.h:438
namespace f4m_140563270 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	char pad12[0x6];
	Member18_Object k18;
};

extern void* DAT_142cb4460[];
void BGSLocalizedString_ctor(void*);

Object* BGSEntryPointFunctionDataText_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned short auiArg2)
{
	apThis->u8 = auiArg1;
	apThis->u10 = (unsigned short)auiArg2;
	apThis->pVtable = DAT_142cb4460;
	BGSLocalizedString_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_140563270

// @f4 0x1405632d0
// BGSEntryPointFunctionDataActivateChoice::~BGSEntryPointFunctionDataActivateChoice   bgsentrypointfunction.h:474
namespace f4m_1405632e0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cb4498[];
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142cb42d8[];

void BGSEntryPointFunctionDataActivateChoice_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cb4498;
	BSFixedStringCS_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cb42d8;
}
}   // namespace f4m_1405632e0

// @f4 0x140563740
// BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_140563750 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140563750;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140563750> SmallPointerAllocator_140563750;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140563750 : public SmallPointerStorage_140563750
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(SmallPointerArray_140563750* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140563750 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140563750

// @f4 0x1405637c0
// BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_1405637d0 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct PointerArray_1405637d0 : public BSTSmallArrayHeapAllocator<0x20>
{
    BSTArrayBase base;          // 0x28

    uint32_t BSTArray_AddUninitialized();
};

uint32_t PointerArray_1405637d0::BSTArray_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
}
}   // namespace f4m_1405637d0

// @f4 0x140563810
// BGSEntryPointPerkEntry::GetEntryPoint   bgsperk.h:308
namespace f4m_140563820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BGSEntryPointPerkEntry_GetEntryPoint(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140563820

// @f4 0x140563820
// BGSEntryPointFunctionDataLeveledList::GetLeveledList   bgsentrypointfunction.h:339
namespace f4m_140563830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointFunctionDataLeveledList_GetLeveledList(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563830

// @f4 0x140563830
// BGSEntryPointFunctionDataActivateChoice::GetReplaceDefault   bgsentrypointfunction.h:487
namespace f4m_140563840 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned short u28;
};



unsigned int BGSEntryPointFunctionDataActivateChoice_GetReplaceDefault(Object* apThis)
{

	return (apThis->u28 >> 1) & 1;
}
}   // namespace f4m_140563840

// @f4 0x140563840
// BGSEntryPointFunctionDataActivateChoice::GetRunImmediately   bgsentrypointfunction.h:484
namespace f4m_140563850 {
struct Record_140563850
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short flags;
};
unsigned int BGSEntryPointFunctionDataActivateChoice_GetRunImmediately(const Record_140563850* record)
{
    return record->flags & 0x1u;
}
}   // namespace f4m_140563850

// @f4 0x140563850
// BGSEntryPointFunctionDataAVAndValue::GetType   bgsentrypointfunction.h:294
namespace f4m_140563860 {
// src: RTTI .?AVBGSEntryPointFunctionDataAVAndValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataAVAndValue {
public:
    virtual uint32_t BGSEntryPointFunctionDataAVAndValue_GetType();  // vtable slot 1
};

// Returns the constant 8 for this class.
uint32_t BGSEntryPointFunctionDataAVAndValue::BGSEntryPointFunctionDataAVAndValue_GetType()
{
    return 8;
}
}   // namespace f4m_140563860

// @f4 0x140563860
// BGSEntryPointFunctionDataActivateChoice::GetType   bgsentrypointfunction.h:476
namespace f4m_140563870 {
// src: RTTI .?AVBGSEntryPointFunctionDataActivateChoice@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataActivateChoice {
public:
    virtual uint32_t BGSEntryPointFunctionDataActivateChoice_GetType();  // vtable slot 1
};

// Returns the constant 4 for this class.
uint32_t BGSEntryPointFunctionDataActivateChoice::BGSEntryPointFunctionDataActivateChoice_GetType()
{
    return 4;
}
}   // namespace f4m_140563870

// @f4 0x140563870
// BGSEntryPointFunctionDataBooleanGraphVariable::GetType   bgsentrypointfunction.h:408
namespace f4m_140563880 {
// src: RTTI .?AVBGSEntryPointFunctionDataBooleanGraphVariable@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataBooleanGraphVariable {
public:
    virtual uint32_t BGSEntryPointFunctionDataBooleanGraphVariable_GetType();  // vtable slot 1
};

// Returns the constant 6 for this class.
uint32_t BGSEntryPointFunctionDataBooleanGraphVariable::BGSEntryPointFunctionDataBooleanGraphVariable_GetType()
{
    return 6;
}
}   // namespace f4m_140563880

// @f4 0x140563880
// BGSEntryPointFunctionDataLeveledList::GetType   bgsentrypointfunction.h:335
namespace f4m_140563890 {
// src: RTTI .?AVBGSEntryPointFunctionDataLeveledList@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataLeveledList {
public:
    virtual uint32_t BGSEntryPointFunctionDataLeveledList_GetType();  // vtable slot 1
};

// Returns the constant 3 for this class.
uint32_t BGSEntryPointFunctionDataLeveledList::BGSEntryPointFunctionDataLeveledList_GetType()
{
    return 3;
}
}   // namespace f4m_140563890

// @f4 0x140563890
// BGSEntryPointFunctionDataOneValue::GetType   bgsentrypointfunction.h:226
namespace f4m_1405638a0 {
// src: RTTI .?AVBGSEntryPointFunctionDataOneValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataOneValue {
public:
    virtual uint32_t BGSEntryPointFunctionDataOneValue_GetType();  // vtable slot 1
};

// Returns the constant 1 for this class.
uint32_t BGSEntryPointFunctionDataOneValue::BGSEntryPointFunctionDataOneValue_GetType()
{
    return 1;
}
}   // namespace f4m_1405638a0

// @f4 0x1405638a0
// BGSEntryPointFunctionDataSpellItem::GetType   bgsentrypointfunction.h:372
namespace f4m_1405638b0 {
// src: RTTI .?AVBGSEntryPointFunctionDataSpellItem@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataSpellItem {
public:
    virtual uint32_t BGSEntryPointFunctionDataSpellItem_GetType();  // vtable slot 1
};

// Returns the constant 5 for this class.
uint32_t BGSEntryPointFunctionDataSpellItem::BGSEntryPointFunctionDataSpellItem_GetType()
{
    return 5;
}
}   // namespace f4m_1405638b0

// @f4 0x1405638b0
// BGSEntryPointFunctionDataText::GetType   bgsentrypointfunction.h:440
namespace f4m_1405638c0 {
// src: RTTI .?AVBGSEntryPointFunctionDataText@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataText {
public:
    virtual uint32_t BGSEntryPointFunctionDataText_GetType();  // vtable slot 1
};

// Returns the constant 7 for this class.
uint32_t BGSEntryPointFunctionDataText::BGSEntryPointFunctionDataText_GetType()
{
    return 7;
}
}   // namespace f4m_1405638c0

// @f4 0x1405638c0
// BGSEntryPointFunctionDataTwoValue::GetType   bgsentrypointfunction.h:258
namespace f4m_1405638d0 {
// src: RTTI .?AVBGSEntryPointFunctionDataTwoValue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointFunctionDataTwoValue {
public:
    virtual uint32_t BGSEntryPointFunctionDataTwoValue_GetType();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointFunctionDataTwoValue::BGSEntryPointFunctionDataTwoValue_GetType()
{
    return 2;
}
}   // namespace f4m_1405638d0

// @f4 0x1405638d0
// BGSEntryPointFunctionDataTwoValue::GetValue1   bgsentrypointfunction.h:262
namespace f4m_1405638e0 {
float BGSEntryPointFunctionDataTwoValue_GetValue1(float* param)
{
	return param[6];
}
}   // namespace f4m_1405638e0

// @f4 0x1405638e0
// BGSEntryPointFunctionDataTwoValue::GetValue2   bgsentrypointfunction.h:263
namespace f4m_1405638f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    unsigned char pad18;
    unsigned char pad19;
    unsigned char pad1a;
    unsigned char pad1b;
    float unk1c;
};

float BGSEntryPointFunctionDataTwoValue_GetValue2(C* self)
{
    return self->unk1c;
}
}   // namespace f4m_1405638f0

// @f4 0x1405638f0
// BGSEntryPointFunctionDataOneValue::GetValue   bgsentrypointfunction.h:228
namespace f4m_140563900 {
// Reads the float stored at offset 0x18 and returns it.
struct FUN_140563900_Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    float f18;
};

static_assert(offsetof(FUN_140563900_Owner, f18) == 0x18, "");

float BGSEntryPointFunctionDataOneValue_GetValue(FUN_140563900_Owner* a)
{
    return a->f18;
}
}   // namespace f4m_140563900

// @f4 0x140563910
// BGSEntryPointFunctionDataAVAndValue::QActorValue   bgsentrypointfunction.h:296
namespace f4m_140563920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointFunctionDataAVAndValue_QActorValue(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563920

// @f4 0x140563920
// BGSEntryPointFunctionDataActivateChoice::QSpell   bgsentrypointfunction.h:490
namespace f4m_140563930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BGSEntryPointFunctionDataActivateChoice_QSpell(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140563930

// @f4 0x140563930
// BGSEntryPointFunctionDataSpellItem::QSpell   bgsentrypointfunction.h:376
namespace f4m_140563940 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSEntryPointFunctionDataSpellItem_QSpell(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140563940

// @f4 0x140563940
// BGSEntryPointFunctionDataText::QText   bgsentrypointfunction.h:442
namespace f4m_140563950 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void BGSLocalizedString_QString(void*);

void BGSEntryPointFunctionDataText_QText(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m18);
}
}   // namespace f4m_140563950

// @f4 0x140563950
// BGSEntryPointFunctionDataAVAndValue::QValue   bgsentrypointfunction.h:297
namespace f4m_140563960 {
// Unknown class; BGSEntryPointFunctionDataAVAndValue_QValue returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float BGSEntryPointFunctionDataAVAndValue_QValue(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_140563960

// @f4 0x140563960
// BGSEntryPointFunctionDataBooleanGraphVariable::QVariable   bgsentrypointfunction.h:412
namespace f4m_140563970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BGSEntryPointFunctionDataBooleanGraphVariable_QVariable(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140563970

// @f4 0x140563970
// BGSEntryPointFunctionDataAVAndValue::SetActorValue   bgsentrypointfunction.h:299
namespace f4m_140563980 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BGSEntryPointFunctionDataAVAndValue_SetActorValue(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_140563980

// @f4 0x140563980
// BGSEntryPointFunctionDataAVAndValue::SetValue   bgsentrypointfunction.h:300
namespace f4m_140563990 {
// Object touched by this setter; only the field at offset 0x20 is known.
struct Unk563990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

static_assert(offsetof(Unk563990, unk20) == 0x20, "field offset");

// Stores the float argument into the object's field at offset 0x20.
void BGSEntryPointFunctionDataAVAndValue_SetValue(Unk563990* obj, float value)
{
    obj->unk20 = value;
}
}   // namespace f4m_140563990

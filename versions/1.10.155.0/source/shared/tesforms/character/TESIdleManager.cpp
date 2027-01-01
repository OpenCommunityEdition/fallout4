#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <ctype.h>
#include "BSSimpleList.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a9f00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1405a9f10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1405a9f10

// @f4 0x1405a9f20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1405a9f30 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1405a9f30

// @f4 0x1405a9f60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1405a9f70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1405a9f70

// @f4 0x1405a9f70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405a9f80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a9f80

// @f4 0x1405a9fc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405a9fd0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a9fd0

// @f4 0x1405aa0e0
// EVENT_COLLECT_FILTER::EVENT_COLLECT_FILTER   tesidlemanager.cpp:63
namespace f4m_1405aa0f0 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* EVENT_COLLECT_FILTER_ctor(Object* apThis)
{
	apThis->u0 = 0xffffffff;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace f4m_1405aa0f0

// @f4 0x1405aa100
// EVENT_COLLECT_FILTER::EVENT_COLLECT_FILTER   tesidlemanager.cpp:68
namespace f4m_1405aa110 {
// A 32-bit value at +0x0 with a flag at +0x4 saying it is set.
struct OptionalInt_1405aa110
{
	int m_value;  // 00
	bool m_set;   // 04

	OptionalInt_1405aa110* EVENT_COLLECT_FILTER_ctor_2(int a_value);
};

// Stores the value, marks it set and returns the object.
OptionalInt_1405aa110* OptionalInt_1405aa110::EVENT_COLLECT_FILTER_ctor_2(int a_value)
{
	m_value = a_value;
	m_set = true;
	return this;
}
}   // namespace f4m_1405aa110

// @f4 0x1405aa210
// TESIdleManager::AddLoadedIdle   tesidlemanager.cpp:90
namespace f4m_1405aa220 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends a copy of the item; nothing happens when the array cannot grow.
    void Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
    }
};

class BSFixedString {
public:
    const char* QString() const;

    const char* pData;
};

class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t GetFormType() const { return cFormType; }

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BGSAction : public TESForm {};

class TESIdleForm : public TESForm {
public:
    void* pConditions;
    uint64_t uiData;
    void* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

class IDLE_ANIM_ROOT;

class TESIdleManager {
public:
    void AddLoadedIdle(TESIdleForm* apIdle);
    IDLE_ANIM_ROOT* AddIdleAnimRoot(const char* apBehaviorGraphName);
    void AddIdleForAction(TESIdleForm* apIdle, const BGSAction* apAction, IDLE_ANIM_ROOT* apRoot);

    uint64_t uiSingletonData;
    uint64_t IdleArrayMap[5];
    BSTArray<TESIdleForm*> LoadedIdleArray;
};

enum {
    FORM_TYPE_ACTION = 6
};

// Records a loaded idle; an idle whose parent is an action is filed under that action.
// src: PC_PDB_2019 0x1405aa220
void TESIdleManager::AddLoadedIdle(TESIdleForm* apIdle) {
    if (apIdle) {
        LoadedIdleArray.Add(apIdle);
        uint32_t uiparent = (uint32_t)(uintptr_t)apIdle->pParentIdle;
        TESForm::AddCompileIndex(uiparent, apIdle->GetFile(-1));
        TESForm* pParent = TESForm::GetFormByNumericID(uiparent);
        if (pParent && pParent->GetFormType() == FORM_TYPE_ACTION) {
            AddIdleForAction(apIdle, static_cast<BGSAction*>(pParent),
                             AddIdleAnimRoot(apIdle->BehaviorGraphName.QString()));
            apIdle->pParentIdle = nullptr;
        }
    }
}
}   // namespace f4m_1405aa220

// @f4 0x1405aa2f0
// TESIdleManager::RemoveLoadedIdle   tesidlemanager.cpp:120
namespace f4m_1405aa300 {
struct Member1405aa300 {
    uint64_t value;
};
struct Owner1405aa300 {
    uint8_t pad00[0x30];
    Member1405aa300 member;   // 0x30
};
void RemoveFirstEqual_f(Member1405aa300* member, void* const* item);

void TESIdleManager_RemoveLoadedIdle(Owner1405aa300* owner, void* item)
{
    RemoveFirstEqual_f(&owner->member, &item);
}
}   // namespace f4m_1405aa300

// @f4 0x1405aa320
// TESIdleManager::AddIdleForAction   tesidlemanager.cpp:129
namespace f4m_1405aa330 {
struct FUN_1405aa330_Source {
    char unknown0[0x28];
    uint32_t index;
};

struct FUN_1405aa330_Table {
    char unknown0[8];
    void** slots;
    uint32_t unknown10;
    uint32_t size;
    uint32_t used;
};

void NiTLargeArray_SetSize(FUN_1405aa330_Table* table, uint32_t size);

// Stores the value in the table slot named by the source's index, growing the table and counting newly used slots.
void TESIdleManager_AddIdleForAction(void* unused, void* value, FUN_1405aa330_Source* source, FUN_1405aa330_Table* table)
{
    if (value && source && table) {
        uint32_t index = source->index;
        if (index >= table->size) {
            NiTLargeArray_SetSize(table, index + 1);
        }
        if (index >= table->size) {
            table->size = index + 1;
            table->used++;
        } else if (!table->slots[index]) {
            table->used++;
        }
        table->slots[index] = value;
    }
}
}   // namespace f4m_1405aa330

// @f4 0x1405aa540
// TESIdleManager::IsRootIdle   tesidlemanager.cpp:151
namespace f4m_1405aa550 {
class TESForm;
struct FormList {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t count;
};
TESForm* NiFormArray_GetFormAt(FormList* list, uint32_t index);

// True when form is one of the list's entries.
bool TESIdleManager_IsRootIdle(void* unused, TESForm* form, FormList* list) {
    bool found = false;
    if (form && list) {
        uint32_t count = list->count;
        for (uint32_t i = 0; i < count && !found; ++i) {
            if (NiFormArray_GetFormAt(list, i) == form) {
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_1405aa550

// @f4 0x1405aa890
// TESIdleManager::DestroyRootIdleArrayForms   tesidlemanager.cpp:326
namespace f4m_1405aa8a0 {
struct TESForm;
struct NiFormArray;
extern "C" TESForm* NiFormArray_GetFormAt(NiFormArray* array, unsigned index);

// A form stored in an idle animation array.
struct TESForm
{
	virtual void Release(int deleteForm) = 0;
};

// An array of forms owned by an idle animation root.
struct NiFormArray
{
	void* vptr;
	TESForm** m_pBase;
	unsigned m_uiReserved;
	unsigned m_uiSize;
	unsigned m_uiESize;

	void ResetCounts()
	{
		m_uiSize = 0;
		m_uiESize = 0;
	}
};

// A root idle entry holds the normal and alternate animation arrays.
struct IDLE_ANIM_ROOT
{
	NiFormArray ActionAnimA;
	NiFormArray ActionAnimB;
};

// A hash bucket entry in the case-insensitive idle array map.
struct NiTMapItem
{
	NiTMapItem* m_pkNext;
	const char* m_key;
	IDLE_ANIM_ROOT* m_val;
};

// The case-insensitive map from animation names to idle roots.
struct BSTCaseInsensitiveStringMap
{
	virtual void UnusedVirtual();
	virtual unsigned KeyToHashIndex(const char* key);

	unsigned m_uiHashSize;
	NiTMapItem** m_ppkHashTable;

	NiTMapItem* First()
	{
		for (unsigned i = 0; i < m_uiHashSize; ++i)
			if (m_ppkHashTable[i])
				return m_ppkHashTable[i];
		return 0;
	}

	IDLE_ANIM_ROOT* Next(NiTMapItem*& position)
	{
		NiTMapItem* node = position;
		IDLE_ANIM_ROOT* value = node->m_val;
		if (node->m_pkNext)
			position = node->m_pkNext;
		else
		{
			unsigned index = KeyToHashIndex(node->m_key) + 1;
			for (; index < m_uiHashSize; ++index)
			{
				position = m_ppkHashTable[index];
				if (position)
					return value;
			}
			position = 0;
		}
		return value;
	}
};

struct TESIdleManager
{
	void* m_unusedBase;
	BSTCaseInsensitiveStringMap IdleArrayMap;
	char m_padding[0x20];
	void DestroyRootIdleArrayForms(); // src: PC_PDB_2019 0x1405aa8a0
};

void TESIdleManager::DestroyRootIdleArrayForms()
{
	NiTMapItem* position = IdleArrayMap.First();
	while (position)
	{
		IDLE_ANIM_ROOT* value = IdleArrayMap.Next(position);
		if (value)
		{
			unsigned count = value->ActionAnimA.m_uiSize;
			for (unsigned i = 0; i < count; ++i)
			{
				TESForm* form = NiFormArray_GetFormAt(&value->ActionAnimA, i);
				if (form)
					form->Release(1);
			}
			for (unsigned j = 0; j < value->ActionAnimA.m_uiSize; ++j)
				value->ActionAnimA.m_pBase[j] = nullptr;
			value->ActionAnimA.ResetCounts();

			unsigned count2 = value->ActionAnimB.m_uiSize;
			for (unsigned k = 0; k < count2; ++k)
			{
				TESForm* form = NiFormArray_GetFormAt(&value->ActionAnimB, k);
				if (form)
					form->Release(1);
			}
			for (unsigned m = 0; m < value->ActionAnimB.m_uiSize; ++m)
				value->ActionAnimB.m_pBase[m] = nullptr;
			value->ActionAnimB.m_uiSize = 0;
			value->ActionAnimB.m_uiESize = 0;
		}
	}
}
}   // namespace f4m_1405aa8a0

// @f4 0x1405aaa10
// TESIdleManager::AddIdleAnimRoot   tesidlemanager.cpp:365
namespace f4m_1405aaa20 {
struct MemoryManager;
struct NamedEntry;
struct EntryIndex;

struct EntryCatalog
{
    void* vtable;
    EntryIndex* index;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

NamedEntry* TESIdleManager_GetIdleAnimRoot(EntryCatalog* catalog, const char* name);
NamedEntry* IDLE_ANIM_ROOT_ctor(void* storage, const char* name);
void NiTStringTemplateMap_SetAt(EntryIndex** index, const char* name, NamedEntry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateNamedEntry()
{
    const size_t entrySize = 0x48;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, entrySize, 0, false);
}

NamedEntry* TESIdleManager_AddIdleAnimRoot(EntryCatalog* catalog, const char* name)
{
    struct LookupResult { NamedEntry* entry; } result = { 0 };
    if (name && *name)
    {
        if (NamedEntry* existing = TESIdleManager_GetIdleAnimRoot(catalog, name))
            return existing;
        if (void* storage = AllocateNamedEntry())
            result.entry = IDLE_ANIM_ROOT_ctor(storage, name);
        NiTStringTemplateMap_SetAt(&catalog->index, name, result.entry);
    }
    return result.entry;
}
}   // namespace f4m_1405aaa20

// @f4 0x1405aaab0
// TESIdleManager::AddIdleAnimRoot   tesidlemanager.cpp:388
namespace f4m_1405aaac0 {
struct Arg1;

struct Member48_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x48];
	Member48_Arg1 k48;
};

unsigned __int64 BSFixedString_QString(void*);
unsigned int TESIdleManager_AddIdleAnimRoot(unsigned __int64, unsigned __int64);

unsigned int TESIdleManager_AddIdleAnimRoot_2(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = BSFixedString_QString(&apArg1->k48);
	unsigned __int64 v0 = r0;
	return TESIdleManager_AddIdleAnimRoot(auiArg0, r0);

	}
	return 0;
}
}   // namespace f4m_1405aaac0

// @f4 0x1405aaaf0
// TESIdleManager::GetIdleAnimRoot   tesidlemanager.cpp:438
namespace f4m_1405aab00 {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* QString() const throw();
    const char* data;
};

class NiAVObject;
class IDLE_ANIM_ROOT;

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char cFormType;      // 0x1a
};

class TESModel
{
public:
    static const char* GetModel(TESForm* apForm) throw();
};

class TESNPC : public TESForm
{
public:
    bool GetRootBehaviorGraphName(BSFixedString& arName) const throw();
};

class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(TESForm* apForm) const throw();
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const throw();
private:
    static void GetBehaviorGraphNameFromModelAnd3D(const char* apModel, const NiAVObject* ap3D, BSFixedString& arName) throw();
};

// src: PC_PDB_2019 0x1405aab00
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(TESForm* apForm) const throw()
{
    if (apForm)
    {
        BSFixedString rootname;
        unsigned int type = apForm->cFormType;
        switch (type)
        {
        case 0x2d:
            static_cast<TESNPC*>(apForm)->GetRootBehaviorGraphName(rootname);
            break;
        case 0x51:
            rootname = *reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(apForm) + 0x48);
            break;
        default:
            GetBehaviorGraphNameFromModelAnd3D(TESModel::GetModel(apForm), 0, rootname);
            break;
        }
        return GetIdleAnimRoot(rootname.QString());
    }
    return 0;
}
}   // namespace f4m_1405aab00

// @f4 0x1405aaba0
// TESIdleManager::GetIdleAnimRoot   tesidlemanager.cpp:455
namespace f4m_1405aabb0 {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* QString() const throw();
    const char* data;
};

class NiAVObject;
class IDLE_ANIM_ROOT;

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad08[0x12];
    unsigned char cFormType;      // 0x1a
};

class TESModel
{
public:
    static const char* GetModel(TESForm* apForm) throw();
};

class TESNPC : public TESForm
{
public:
    bool GetRootBehaviorGraphName(BSFixedString& arName) const throw();
};

class BehaviorForm_1405aabb0 : public TESForm
{
public:
    char pad1b[0x40 - 0x1b];
    BSFixedString behaviorGraphName;   // 0x48
};

struct OBJ_REFR
{
    char pad00[0x20];
    TESForm* pBaseForm;           // 0x20
    char pad28[8];
};

class TESObjectREFR : public TESForm
{
public:
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual void vf10() throw();
    virtual void vf11() throw();
    virtual void vf12() throw();
    virtual void vf13() throw();
    virtual void vf14() throw();
    virtual void vf15() throw();
    virtual void vf16() throw();
    virtual void vf17() throw();
    virtual void vf18() throw();
    virtual void vf19() throw();
    virtual void vf20() throw();
    virtual void vf21() throw();
    virtual void vf22() throw();
    virtual void vf23() throw();
    virtual void vf24() throw();
    virtual void vf25() throw();
    virtual void vf26() throw();
    virtual void vf27() throw();
    virtual void vf28() throw();
    virtual void vf29() throw();
    virtual void vf30() throw();
    virtual void vf31() throw();
    virtual void vf32() throw();
    virtual void vf33() throw();
    virtual void vf34() throw();
    virtual void vf35() throw();
    virtual void vf36() throw();
    virtual void vf37() throw();
    virtual void vf38() throw();
    virtual void vf39() throw();
    virtual void vf40() throw();
    virtual void vf41() throw();
    virtual void vf42() throw();
    virtual void vf43() throw();
    virtual void vf44() throw();
    virtual void vf45() throw();
    virtual void vf46() throw();
    virtual void vf47() throw();
    virtual void vf48() throw();
    virtual void vf49() throw();
    virtual void vf50() throw();
    virtual void vf51() throw();
    virtual void vf52() throw();
    virtual void vf53() throw();
    virtual void vf54() throw();
    virtual void vf55() throw();
    virtual void vf56() throw();
    virtual void vf57() throw();
    virtual void vf58() throw();
    virtual void vf59() throw();
    virtual void vf60() throw();
    virtual void vf61() throw();
    virtual void vf62() throw();
    virtual void vf63() throw();
    virtual void vf64() throw();
    virtual void vf65() throw();
    virtual void vf66() throw();
    virtual void vf67() throw();
    virtual void vf68() throw();
    virtual void vf69() throw();
    virtual void vf70() throw();
    virtual void vf71() throw();
    virtual void vf72() throw();
    virtual void vf73() throw();
    virtual void vf74() throw();
    virtual void vf75() throw();
    virtual void vf76() throw();
    virtual void vf77() throw();
    virtual void vf78() throw();
    virtual void vf79() throw();
    virtual void vf80() throw();
    virtual void vf81() throw();
    virtual void vf82() throw();
    virtual void vf83() throw();
    virtual void vf84() throw();
    virtual void vf85() throw();
    virtual void vf86() throw();
    virtual void vf87() throw();
    virtual void vf88() throw();
    virtual void vf89() throw();
    virtual void vf90() throw();
    virtual void vf91() throw();
    virtual void vf92() throw();
    virtual void vf93() throw();
    virtual void vf94() throw();
    virtual void vf95() throw();
    virtual void vf96() throw();
    virtual void vf97() throw();
    virtual void vf98() throw();
    virtual void vf99() throw();
    virtual void vf100() throw();
    virtual void vf101() throw();
    virtual void vf102() throw();
    virtual void vf103() throw();
    virtual void vf104() throw();
    virtual void vf105() throw();
    virtual void vf106() throw();
    virtual void vf107() throw();
    virtual void vf108() throw();
    virtual void vf109() throw();
    virtual void vf110() throw();
    virtual void vf111() throw();
    virtual void vf112() throw();
    virtual void vf113() throw();
    virtual void vf114() throw();
    virtual void vf115() throw();
    virtual void vf116() throw();
    virtual void vf117() throw();
    virtual void vf118() throw();
    virtual void vf119() throw();
    virtual void vf120() throw();
    virtual void vf121() throw();
    virtual void vf122() throw();
    virtual void vf123() throw();
    virtual void vf124() throw();
    virtual void vf125() throw();
    virtual void vf126() throw();
    virtual void vf127() throw();
    virtual void vf128() throw();
    virtual void vf129() throw();
    virtual void vf130() throw();
    virtual void vf131() throw();
    virtual void vf132() throw();
    virtual void vf133() throw();
    virtual void vf134() throw();
    virtual void vf135() throw();
    virtual void vf136() throw();
    virtual void vf137() throw();
    virtual void vf138() throw();
    virtual void vf139() throw();
    virtual NiAVObject* Get3D() const throw();   // 0x460
    virtual void vg141() throw();
    virtual void vg142() throw();
    virtual void vg143() throw();
    virtual void vg144() throw();
    virtual void vg145() throw();
    virtual void vg146() throw();
    virtual void vg147() throw();
    virtual void vg148() throw();
    virtual void vg149() throw();
    virtual void SetBehaviorGraphName(const BSFixedString& arName) throw();  // 0x4b0

    char pad_1b[0xc0 - 0x1b - 0x8 + 0x8 - 0x8 + 0x0];
    OBJ_REFR data;                // 0xc0
};

class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const TESObjectREFR& arObjectToFindRoot) const throw();
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const throw();
private:
    static void GetBehaviorGraphNameFromModelAnd3D(const char* apModel, const NiAVObject* ap3D, BSFixedString& arName) throw();
};

// src: PC_PDB_2019 0x1405aabb0
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(const TESObjectREFR& arObjectToFindRoot) const throw()
{
    BSFixedString rootname;
    TESObjectREFR& ref = const_cast<TESObjectREFR&>(arObjectToFindRoot);
    TESForm* pBase = ref.data.pBaseForm;
    NiAVObject* p3D = ref.Get3D();
    unsigned int type = pBase->cFormType;
    switch (type)
    {
    case 0x2d:
        static_cast<TESNPC*>(pBase)->GetRootBehaviorGraphName(rootname);
        break;
    case 0x51:
        rootname = static_cast<BehaviorForm_1405aabb0*>(pBase)->behaviorGraphName;
        break;
    default:
        GetBehaviorGraphNameFromModelAnd3D(TESModel::GetModel(pBase), p3D, rootname);
        break;
    }
    ref.SetBehaviorGraphName(rootname);
    return GetIdleAnimRoot(rootname.QString());
}
}   // namespace f4m_1405aabb0

// @f4 0x1405aac70
// TESIdleManager::GetIdleAnimRoot   tesidlemanager.cpp:467
namespace f4m_1405aac80 {
class IDLE_ANIM_ROOT;

// src: Gamebryo (NiTMapItem)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

// src: Gamebryo (NiTMapBase: hashing and key comparison are virtual)
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashCode(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        const unsigned int uiIndex = KeyToHashCode(key);
        for (NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
        }
        return false;
    }

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
    unsigned int m_uiCount;
};

// src: PC_PDB_2019 (BSTCaseInsensitiveStringMap<T>: a string-keyed NiTMap)
template <class T>
class BSTCaseInsensitiveStringMap : public NiTMapBase<const char*, T>
{
};

// src: PC_PDB_2019 (BSTSingletonSDM base; only its size is needed here)
struct BSTSingletonSDMBase
{
    char cSingletonData[8];
};

// src: PC_PDB_2019 (TESIdleManager, 72 bytes: IdleArrayMap at 0x8)
class TESIdleManager : public BSTSingletonSDMBase
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apBehaviorGraphName) const;

    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;   // 0x08
};

// The idle root of a behavior graph name, or null for an empty name or an unknown one.
// src: PC_PDB_2019 0x1405aac80
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(const char* apBehaviorGraphName) const
{
    IDLE_ANIM_ROOT* pRoot = 0;
    if (apBehaviorGraphName && *apBehaviorGraphName)
        IdleArrayMap.GetAt(apBehaviorGraphName, pRoot);
    return pRoot;
}
}   // namespace f4m_1405aac80

// @f4 0x1405aaed0
// TESIdleManager::GetLooseIdleArray   tesidlemanager.cpp:402
namespace f4m_1405aaee0 {
class TESForm;

// src: PC_PDB_2019 layout (size 0x20, base NiTLargePrimitiveArray<TESForm*>); contents not used here
class NiFormArray
{
public:
    char pad00[0x20];
};

struct IDLE_ANIM_ROOT
{
    char pad00[0x20];
    NiFormArray LooseIdleArray;         // 0x20
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;               // 0x00
    TKEY m_key;                         // 0x08
    TVAL m_val;                         // 0x10
};

template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    bool GetAt(TKEY key, TVAL& val) const
    {
        uint32_t uiIndex = KeyToHashIndex(key);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

protected:
    virtual uint32_t KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    uint32_t m_uiHashSize;                      // 0x08
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;    // 0x10
    uint32_t m_uiCount;                         // 0x18
};

template <class T>
class BSTCaseInsensitiveStringMap : public NiTMapBase<const char*, T>
{
public:
    bool m_bCopy;                       // 0x20
};

class TESIdleManager
{
public:
    NiFormArray* GetLooseIdleArray(const char* apBehaviorGraphName) const;

    char pad00[0x08];
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;     // 0x08
    char pad30[0x18];                                               // 0x30 LoadedIdleArray
};

// src: PC_PDB_2019 0x1405aaee0
NiFormArray* TESIdleManager::GetLooseIdleArray(const char* apBehaviorGraphName) const
{
    NiFormArray* pResult = 0;
    if (apBehaviorGraphName && *apBehaviorGraphName)
    {
        IDLE_ANIM_ROOT* pRoot = 0;
        if (IdleArrayMap.GetAt(apBehaviorGraphName, pRoot) && pRoot)
            pResult = &pRoot->LooseIdleArray;
    }
    return pResult;
}
}   // namespace f4m_1405aaee0

// @f4 0x1405aaf70
// TESIdleManager::GetLooseIdleArray   tesidlemanager.cpp:421
namespace f4m_1405aaf80 {
void* TESIdleManager_GetIdleAnimRoot_2(void* self);

// Returns the entry sitting past the header of the object found for the
// given side, or null when there is none.
void* TESIdleManager_GetLooseIdleArray(void* self, void* other)
{
    void* result = NULL;

    if (other != NULL) {
        void* found = TESIdleManager_GetIdleAnimRoot_2(self);
        if (found != NULL) {
            result = static_cast<char*>(found) + 0x20;
        }
    }

    return result;
}
}   // namespace f4m_1405aaf80

// @f4 0x1405aafa0
// TESIdleManager::RemoveAsActionRoot   tesidlemanager.cpp:497
namespace f4m_1405aafb0 {
class TESForm;

template <class T>
class NiTLargePrimitiveArray
{
public:
    virtual ~NiTLargePrimitiveArray();

    T NiFormArray_GetFormAt(uint32_t index) const;

    void SetAt(uint32_t index, T element)
    {
        if (index >= size)
        {
            size = index + 1;
            if (element != 0)
                ++usedCount;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++usedCount;
        }
        else if (base[index] != 0)
        {
            --usedCount;
        }
        base[index] = element;
    }

    T* base;
    uint32_t maxSize;
    uint32_t size;
    uint32_t usedCount;
    uint32_t growBy;
};

struct FormListMap
{
    NiTLargePrimitiveArray<TESForm*>* TESIdleManager_GetIdleAnimRoot_2(TESForm* form);
    void TESIdleManager_RemoveAsActionRoot(TESForm* form);
};

void FormListMap::TESIdleManager_RemoveAsActionRoot(TESForm* form)
{
    if (form)
    {
        NiTLargePrimitiveArray<TESForm*>* list = TESIdleManager_GetIdleAnimRoot_2(form);
        if (list)
        {
            uint32_t count = list->size;
            for (uint32_t i = 0; i < count; ++i)
            {
                if (list->NiFormArray_GetFormAt(i) == form)
                    list->SetAt(i, 0);
            }
        }
    }
}
}   // namespace f4m_1405aafb0

// @f4 0x1405ab060
// TESIdleManager::GetIdleToPlay   tesidlemanager.cpp:647
namespace f4m_1405ab070 {
// Source: disassembly of 0x1405ab070; PDB function facts (parameter apActionData) and PDB class layouts of
// TESIdleManager, BGSActionData, ActionInput, ActionOutput, TESIdleForm, IDLE_DATA; shared TESForm.h; decorated names of every callee.

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet)
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& arString);   // src: PC_PDB_2019 BSFixedString::operator= (decorated callee)
    BSStringPool::Entry* pData;   // 0x0
};
bool operator==(const BSFixedString& arString, const char* apText);   // src: decorated callee ??8@YA_NAEBVBSFixedString@@PEBD@Z

class TESObjectREFR;
class BGSAction;
class NiFormArray;

// src: PC_PDB_2019 NiPointer<T> (one pointer m_pObject); only the read is used here
template<class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }   // src: reasoned (smart pointer read)
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 class TESCondition (head pointer)
class TESConditionItem;
class TESCondition {
public:
    TESConditionItem* pHead;   // 0x0
};

// src: PC_PDB_2019 struct IDLE_DATA
struct IDLE_DATA {
    unsigned char cLoopMin;   // 0x0
    unsigned char cLoopMax;   // 0x1
    unsigned char cFlags;   // 0x2
    unsigned short sReplayDelay;   // 0x4
};

// src: PC_PDB_2019 class TESIdleForm (fields up to AnimEventName)
class TESIdleForm : public TESForm {
public:
    TESCondition Conditions;   // 0x20
    IDLE_DATA data;   // 0x28
    NiFormArray* pChildIdles;   // 0x30
    TESIdleForm* pParentIdle;   // 0x38
    TESIdleForm* pPrevIdle;   // 0x40
    BSFixedString BehaviorGraphName;   // 0x48
    BSFixedString AnimEventName;   // 0x50
};

// src: PC_PDB_2019 class ActionInput
class ActionInput {
public:
    enum ACTIONPRIORITY { };   // src: PDB class layout (enumerators not in the facts)
    union Data {   // src: PC_PDB_2019 ActionInput::Data
        float fData;
        int iData;
        unsigned int uiData;
    };
    virtual ~ActionInput();   // src: reasoned (the PDB class layout has a vtable pointer)
    NiPointer<TESObjectREFR> spRef;   // 0x8
    NiPointer<TESObjectREFR> spTargetRef;   // 0x10
    BGSAction* pAction;   // 0x18
    ACTIONPRIORITY ePriority;   // 0x20
    Data ActionData;   // 0x24
};

// src: PC_PDB_2019 class ActionOutput
class ActionOutput {
public:
    BSFixedString AnimEvent;   // 0x0
    BSFixedString TargetAnimEvent;   // 0x8
    int iResult;   // 0x10
    TESIdleForm* pSequence;   // 0x18
    const TESIdleForm* pAnimObjIdle;   // 0x20
    unsigned int uiSequenceIndex;   // 0x28
};

// src: PC_PDB_2019 class BGSActionData
class BGSActionData : public ActionInput, public ActionOutput {
public:
    unsigned int uiFlags;   // 0x58
};

// src: PC_PDB_2019 class TESIdleManager (only the members this function uses)
class TESIdleManager {
public:
    TESIdleForm* GetIdleToPlay(BGSActionData* apActionData);
    TESIdleForm* GetIdleToPlay(TESObjectREFR* apRef, TESObjectREFR* apTarget, const BGSAction* apAction);   // src: decorated callee
private:
    TESIdleForm* GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget);   // src: decorated callee
};

// the PDB static member TESIdleManager::pCurrentActionData (thread .tls offset 0x8a0); the symbol map has no address for it
extern __declspec(thread) const BGSActionData* TESIdleManager_pCurrentActionData;

TESIdleForm* TESIdleManager::GetIdleToPlay(BGSActionData* apActionData) {
    TESIdleForm* pIdle = 0;
    if (apActionData) {
        TESIdleManager_pCurrentActionData = apActionData;
        if (apActionData->spRef) {
            if (apActionData->pSequence) {
                pIdle = GetIdleForSequence(apActionData, apActionData->spRef, apActionData->spTargetRef);
            } else {
                pIdle = GetIdleToPlay(apActionData->spRef, apActionData->spTargetRef, apActionData->pAction);
            }
        }
        if (pIdle) {
            if (pIdle->data.cFlags & 2) {
                static_cast<ActionOutput*>(apActionData)->pSequence = pIdle;   // Q14: written through the ActionOutput base, which keeps both stores ahead of the call's argument loads as in the game
                static_cast<ActionOutput*>(apActionData)->uiSequenceIndex = 0;   // Q14: same base as the line above
                pIdle = GetIdleForSequence(apActionData, apActionData->spRef, apActionData->spTargetRef);
            }
            if (pIdle) {
                BSFixedString& rEvent = pIdle->AnimEventName;
                if (rEvent == 0) {
                    pIdle = 0;
                }
                apActionData->AnimEvent = rEvent;
                apActionData->pAnimObjIdle = pIdle;
            }
        } else {
            apActionData->pSequence = 0;
            apActionData->uiSequenceIndex = 0;
        }
        TESIdleManager_pCurrentActionData = 0;
    }
    return pIdle;
}
}   // namespace f4m_1405ab070

// @f4 0x1405ab160
// TESIdleManager::GetIdleToPlay   tesidlemanager.cpp:716
namespace f4m_1405ab170 {
// Scrap-heap allocator of a local array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    void** entries;
    uint32_t capacity;
};

// A scrap-heap array of pointers: the allocator followed by the element count.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct Form
{
    char unk00[0x1a];
    uint8_t formType;          // 0x1a
};

struct OwnerInfo
{
    char unk00[0x28];
    uint32_t unk28;            // 0x28
};

struct GlobalState
{
    char unk000[0x1c8];
    OwnerInfo* owner;          // 0x1c8
};

struct Entry
{
    char unk00[0x10];
    uint32_t flags;            // 0x10
};

struct Match
{
    char unk00[0x2a];
    uint8_t flags;             // 0x2a
};

struct QueryContext
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
};

GlobalState* BSTSingletonImplicit_QInstance();
void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);
void TESIdleManager_GetIdleAnimRootOverrides(void* source, Form* form, ScrapPointerArray* list);
void* TESIdleManager_GetIdleAnimRoot_3(void* source, Form* form);
void* Actor_GetReplayDelayArray(Form* reference);
Entry* NiFormArray_GetFormAt(void* item, uint32_t key);
QueryContext* ConditionCheckParams_ctor(QueryContext* context, Form* form, void* target, void* extra);
Match* TESIdleForm_GetIdleToPlay(Entry* entry, QueryContext* context, void* referenceData);
bool TESIdleForm_CheckIdleEvent(Match* match);

Match* TESIdleManager_GetIdleToPlay(void* source, Form* form, void* target, OwnerInfo* owner)
{
    Match* result = 0;
    if (owner == 0)
        owner = BSTSingletonImplicit_QInstance()->owner;
    if (form != 0 && owner != 0) {
        ScrapPointerArray list;
        list.scrapHeap = 0;
        list.entries = 0;
        list.capacity = 0;
        BSTArrayBase_ctor(&list.size);
        BSTArrayBase_InitialReserve(&list.size, &BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&list), 17, 8);

        TESIdleManager_GetIdleAnimRootOverrides(source, form, &list);
        void* extra = TESIdleManager_GetIdleAnimRoot_3(source, form);
        if (extra) {
            int index = -1;
            for (int i = 0; (uint32_t)i < list.size && index == -1; ++i) {
                if (list.entries[i] == extra)
                    index = i;
            }
            if (index == -1) {
                uint32_t slot = list.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&list),
                                                      list.capacity, 8);
                if (slot != (uint32_t)-1) {
                    void** entry = &list.entries[slot];
                    if (entry)
                        *entry = extra;
                }
            }
        }

        Form* reference = form->formType == 0x41 ? form : 0;
        void* referenceData = 0;
        if (reference)
            referenceData = Actor_GetReplayDelayArray(reference);

        for (uint32_t i = 0; i < list.size && !result; ++i) {
            void* item = list.entries[i];
            if (item) {
                uint32_t key = owner->unk28;
                Entry* entry = NiFormArray_GetFormAt(item, key);
                if (entry && !((uint8_t)(entry->flags >> 5) & 1)) {
                    QueryContext context;
                    ConditionCheckParams_ctor(&context, form, target, 0);
                    result = TESIdleForm_GetIdleToPlay(entry, &context, referenceData);
                    if (result && !(result->flags & 2)) {
                        if (!TESIdleForm_CheckIdleEvent(result))
                            result = 0;
                    }
                }
            }
        }

        if (list.entries) {
            BSScrapArrayAllocator_Deallocate(&list);
            list.size = 0;
        }
        BSTArrayBase_dtor(&list.size);
    }
    return result;
}
}   // namespace f4m_1405ab170

// @f4 0x1405ab4c0
// TESIdleManager::CollectIdles   tesidlemanager.cpp:791
namespace f4m_1405ab4d0 {
struct BGSActionData {
    void* vtable;
    void* spRef;
    void* spTargetRef;
    void* pAction;
};
struct IdleArray;
class TESIdleManager {
public:
    bool CollectIdles(BGSActionData& actionData, IdleArray& idleArray);
};
extern __declspec(thread) BGSActionData* TESIdleManager_pCurrentActionData;
bool TESIdleManager_CollectIdles(TESIdleManager* manager, void* actor, void* action, void* target, IdleArray& idleArray);

// src: PC_PDB_2019 0x1405ab4d0
bool TESIdleManager::CollectIdles(BGSActionData& actionData, IdleArray& idleArray)
{
    TESIdleManager_pCurrentActionData = &actionData;
    bool result = TESIdleManager_CollectIdles(this, actionData.spRef, actionData.spTargetRef, actionData.pAction, idleArray);
    TESIdleManager_pCurrentActionData = 0;
    return result;
}
}   // namespace f4m_1405ab4d0

// @f4 0x1405ab7b0
// TESIdleManager::CollectActionIdlesForRoot   tesidlemanager.cpp:1058
namespace f4m_1405ab7c0 {
// src: PC_PDB_2019 0x1405ab7c0

class TESConditionItem;
class TESObjectREFR;
class TESIdleForm;
class BGSAction;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1
    };
}


class BGSAction : public TESForm {
public:
    BSFixedString kKeywordString;
    uint32_t uiIndex;
};

class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm* GetFormAt(uint32_t auiIndex) const;

    TESForm** m_pBase;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint32_t m_uiCount;
    bool GetAt(uint32_t auiIdx, TESForm*& arpOut) const { if (auiIdx >= m_uiCount) return false; arpOut = m_pBase[auiIdx]; return true; }
};

class IDLE_ANIM_ROOT {
public:
    NiFormArray ActionAnimA;
    NiFormArray LooseAnimA;
    BSFixedString BehaviorGraphName;
};

struct EVENT_COLLECT_FILTER {
    uint32_t AnimationFilter;
    bool bDefaultCheckConditions;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* pDefaultObjects[0x150];
};

class TESCondition {
public:
    TESConditionItem* pHead;
};

struct ObjectEventFinder;
extern "C" BSContainer::ForEachResult ObjectEventFinder_op_call(ObjectEventFinder* apThis, TESIdleForm* apIdle);
extern "C" void TESIdleForm_ForEachIdle(TESIdleForm* apThis, ObjectEventFinder& arFinder);

struct ObjectEventFinder {
    ObjectEventFinder(
        const TESObjectREFR* apActionRef,
        const TESObjectREFR* apActivatedRef,
        BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
        const EVENT_COLLECT_FILTER* apFilterData,
        bool abIgnoreConditions)
        : pActionRef(apActionRef),
          pActivatedRef(apActivatedRef),
          pOutArray(&arOutArray),
          pFilterData(apFilterData),
          bIgnoreConditions(abIgnoreConditions),
          bFound(false) {
        if (!pActionRef) pActionRef = apActivatedRef;
    }

    BSContainer::ForEachResult operator()(TESIdleForm* apIdle) {
        return ObjectEventFinder_op_call(this, apIdle);
    }

    const TESObjectREFR* pActionRef;
    const TESObjectREFR* pActivatedRef;
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>* pOutArray;
    const EVENT_COLLECT_FILTER* pFilterData;
    bool bIgnoreConditions;
    bool bFound;
};

class TESIdleForm : public TESForm {
public:
    template <class T>
    void ForEachIdle(T& arFunctor) {
        if (arFunctor(this) == BSContainer::kContinue && pChildArray) {
            TESForm* pChildForm = nullptr;
            for (uint32_t i = 0; pChildArray->GetAt(i, pChildForm); ++i) {
                if (pChildForm) {
                    TESIdleForm_ForEachIdle(static_cast<TESIdleForm*>(pChildForm), arFunctor);
                }
            }
        }
    }

    TESCondition kConditions;
    uint8_t aIdleData[0x08];
    NiFormArray* pChildArray;
};

class TESIdleManager {
public:
    static bool CollectActionIdlesForRoot(
        unsigned int auiAction,
        const IDLE_ANIM_ROOT& arRoot,
        const TESObjectREFR* apActionRef,
        const TESObjectREFR* apActivatedRef,
        BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
        const EVENT_COLLECT_FILTER* apFilterData,
        bool abIgnoreConditionsC);
};

bool TESIdleManager::CollectActionIdlesForRoot(
    unsigned int auiAction,
    const IDLE_ANIM_ROOT& arRoot,
    const TESObjectREFR* apActionRef,
    const TESObjectREFR* apActivatedRef,
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arOutArray,
    const EVENT_COLLECT_FILTER* apFilterData,
    bool abIgnoreConditionsC)
{

    TESForm* pActionForm = BGSDefaultObjectManager::QInstance().pDefaultObjects[static_cast<int>(auiAction)];
    BGSAction* pAction = (pActionForm && pActionForm->cFormType == 6) ? static_cast<BGSAction*>(pActionForm) : nullptr;
    uint32_t uiIndex = pAction ? pAction->uiIndex : 0;
    TESIdleForm* pIdle = pAction ? static_cast<TESIdleForm*>(arRoot.ActionAnimA.GetFormAt(uiIndex)) : nullptr;

    bool bResult = false;
    if (pIdle) {
        ObjectEventFinder eventfinder(apActionRef, apActivatedRef, arOutArray, apFilterData, abIgnoreConditionsC);
        pIdle->ForEachIdle(eventfinder);
        bResult = eventfinder.bFound;
    }
    return bResult;
}
}   // namespace f4m_1405ab7c0

// @f4 0x1405ab8b0
// TESIdleManager::GetBehaviorGraphNameForForm   tesidlemanager.cpp:539
namespace f4m_1405ab8c0 {
void* TESModel_GetModel(void* form);
void TESIdleManager_GetBehaviorGraphNameFromModelAnd3D(void* model, void* argA, void* argB);
void* BSFixedString_op_assign(void* target, void* source);
bool TESNPC_GetRootBehaviorGraphName(void* npc, void* argA, void* argB);

// Dispatches a per-form request to the handler for the record's type tag.
void TESIdleManager_GetBehaviorGraphNameForForm(void* self, void* a2, void* a3)
{
    unsigned int formType = *((const unsigned char*)self + 0x1a);

    switch (formType) {
    case 0x2d:
        TESNPC_GetRootBehaviorGraphName(self, a2, a3);
        break;
    case 0x51:
        BSFixedString_op_assign(a2, (char*)self + 0x48);
        break;
    default:
        TESIdleManager_GetBehaviorGraphNameFromModelAnd3D(TESModel_GetModel(self), a3, a2);
        break;
    }
}
}   // namespace f4m_1405ab8c0

// @f4 0x1405ab920
// TESIdleManager::GetBehaviorGraphNameFromModelAnd3D   tesidlemanager.cpp:569
namespace f4m_1405ab930 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142c4bc48[];
void BSStringT_op_add(__int64, __int64);
unsigned char AnimationSystemUtils_GetRootBehaviorFilenameFromProject(__int64, __int64, __int64);
void AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(__int64, __int64, __int64);
void BSFixedString_ctor(__int64);
__int64 BSFixedString_ctor_2(__int64, __int64);
__int64 BSFixedString_ctor_2(__int64, int);
void BSFixedString_dtor(__int64);
void BSFixedString_op_assign_2(__int64, __int64);
__int64 BSFixedString_QString(__int64);
void FilePathUtilities_SplitPath(__int64, __int64, __int64);
void FilePathUtilities_SplitExt(__int64, __int64, __int64);
void FilePathUtilities_NormPath(__int64, __int64, unsigned char);

void TESIdleManager_GetBehaviorGraphNameFromModelAnd3D(__int64 obj, __int64 value, __int64 value2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        int item35;
        int item36;
        __int64 item37;
        __int64 item38;
        __int64 item39;
        __int64 item40;
        __int64 item41;
        __int64 item42;
        __int64 item43;
        __int64 item44;
        __int64 item45;
        __int64 item46;
        __int64 item47;
        __int64 item48;
        __int64 item49;
        __int64 item50;
        __int64 item51;
        __int64 item52;
        __int64 item53;
        __int64 item54;
        __int64 item55;
        __int64 item56;
        __int64 item57;
        __int64 item58;
        __int64 item59;
        __int64 item60;
        __int64 item61;
        __int64 item62;
        __int64 item63;
        __int64 item64;
        __int64 item65;
        __int64 item66;
        __int64 item67;
        __int64 item68;
        __int64 item69;
        __int64 item70;
        __int64 item71;
        int item72;
        int item73;
        __int64 item74;
        __int64 item75;
        __int64 item76;
        __int64 item77;
        __int64 item78;
        __int64 item79;
        __int64 item80;
        __int64 item81;
        __int64 item82;
        __int64 item83;
        __int64 item84;
        __int64 item85;
        __int64 item86;
        __int64 item87;
        __int64 item88;
        __int64 item89;
        __int64 item90;
        __int64 item91;
        __int64 item92;
        __int64 item93;
        __int64 item94;
        __int64 item95;
        __int64 item96;
        __int64 item97;
        __int64 item98;
        __int64 item99;
        __int64 item100;
        __int64 item101;
        __int64 item102;
        __int64 item103;
        __int64 item104;
        __int64 item105;
        __int64 item106;
        __int64 item107;
        __int64 item108;
        int item109;
        int item110;
        __int64 item111;
        __int64 item112;
        __int64 item113;
        __int64 item114;
        __int64 item115;
        __int64 item116;
        __int64 item117;
        __int64 item118;
        __int64 item119;
        __int64 item120;
        __int64 item121;
        __int64 item122;
        __int64 item123;
        __int64 item124;
        __int64 item125;
        __int64 item126;
        __int64 item127;
        __int64 item128;
        __int64 item129;
        __int64 item130;
        __int64 item131;
        __int64 item132;
        __int64 item133;
        __int64 item134;
        __int64 item135;
        __int64 item136;
        __int64 item137;
        __int64 item138;
        __int64 item139;
        __int64 item140;
        __int64 item141;
        __int64 item142;
        __int64 item143;
        __int64 item144;
        __int64 item145;
        int item146;
        int item147;
    } locals;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    BSFixedString_op_assign_2(value2, BSFixedString_ctor_2((__int64)&value3, 0));
    BSFixedString_dtor((__int64)&value3);
    if (obj != 0) {
        if (*(unsigned char*)obj != 0) {
            locals.item71 = 0;
            locals.item72 = (unsigned int)0;
            locals.item108 = 0;
            locals.item109 = (unsigned int)0;
            locals.item34 = 0;
            locals.item35 = (unsigned int)0;
            locals.item145 = 0;
            locals.item146 = (unsigned int)0;
            if (value != 0) {
                BSFixedString_ctor((__int64)&value3);
                AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(value, obj, (__int64)&value3);
                FilePathUtilities_SplitPath(BSFixedString_QString((__int64)&value3), (__int64)&locals.item75, (__int64)&locals);
                BSFixedString_dtor((__int64)&value3);
            } else {
                FilePathUtilities_SplitPath(obj, (__int64)&locals.item75, (__int64)&locals);
                value4 = locals.item34;
                FilePathUtilities_SplitExt(value4 != 0 ? value4 : (__int64)DAT_142c4bb83, (__int64)&locals, (__int64)&locals.item112);
                BSStringT_op_add((__int64)&locals, (__int64)DAT_142c4bc48);
            }
            value5 = locals.item34;
            value6 = (__int64)&locals.item38;
            value7 = value5 != 0 ? value5 : (__int64)DAT_142c4bb83;
            value8 = locals.item108;
            if (AnimationSystemUtils_GetRootBehaviorFilenameFromProject(value8 != 0 ? value8 : (__int64)DAT_142c4bb83, value7, value6) != 0) {
                value9 = locals.item71;
                FilePathUtilities_NormPath(value9 != 0 ? value9 : (__int64)DAT_142c4bb83, (__int64)&locals.item38, 1);
                value10 = locals.item71;
                BSFixedString_op_assign_2(value2, BSFixedString_ctor_2((__int64)&value3, value10 != 0 ? value10 : (__int64)DAT_142c4bb83));
                BSFixedString_dtor((__int64)&value3);
            }
        }
    }
}
}   // namespace f4m_1405ab930

// @f4 0x1405abaf0
// TESIdleManager::GetIdleForSequence   tesidlemanager.cpp:605
namespace f4m_1405abb00 {
class TESForm;
class TESObjectREFR;
struct IDLE_REPLAY_DELAY;
template <class T, int N> class BSTSmallArray;
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apSubject, TESObjectREFR* apTarget, const TESForm* apForm);
    uint64_t data[14];
};
class TESIdleForm {
public:
    TESIdleForm* GetChildIdleToPlay(ConditionCheckParams& arParams, BSTSmallArray<IDLE_REPLAY_DELAY, 1>* apDelays);
    uint32_t GetChildCount() const;
    TESIdleForm* TESIdleForm_GetChildByIndex(uint32_t auiIndex);   // GetChildByIndex
};
class BGSActionData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TESIdleForm* pSequence;      // 40
    uint64_t unk48;
    uint32_t uiSequenceIndex;    // 50
};
class TESIdleManager {
    TESIdleForm* GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1405abb00
TESIdleForm* TESIdleManager::GetIdleForSequence(BGSActionData* apActionData, TESObjectREFR* apRef, TESObjectREFR* apTarget) {
    TESIdleForm* pResult = 0;
    TESIdleForm* pSequence = apActionData->pSequence;
    if (pSequence) {
        const uint32_t uiIndex = apActionData->uiSequenceIndex;
        const uint32_t uiCount = pSequence->GetChildCount();
        if (uiIndex < uiCount) {
            TESIdleForm* pIdle = pSequence->TESIdleForm_GetChildByIndex(uiIndex);
            if (pIdle) {
                ConditionCheckParams kParams(apRef, apTarget, 0);
                TESIdleForm* pChild = pIdle->GetChildIdleToPlay(kParams, 0);
                if (pChild)
                    pIdle = pChild;
            }
            ++apActionData->uiSequenceIndex;
            pResult = pIdle;
            if (apActionData->uiSequenceIndex >= uiCount) {
                apActionData->pSequence = 0;
                apActionData->uiSequenceIndex = 0;
            }
        }
    }
    return pResult;
}
}   // namespace f4m_1405abb00

// @f4 0x1405abbc0
// <lambda_88342bddd133446723abbadcaa1d4408>::operator()   tesidlemanager.cpp:224
namespace f4m_1405abbd0 {
uint64_t TESForm_InitItem(uint64_t);

uint32_t lambda_88342bdd_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 3)) & 1) != 0)) {
            TESForm_InitItem(value1);
            return 1;
        }
        *reinterpret_cast<uint8_t*>(arg3) = 1;
        return 1;
    }
    *reinterpret_cast<uint8_t*>(arg3) = 1;
    return 1;
}
}   // namespace f4m_1405abbd0

// @f4 0x1405abc00
// <lambda_88342bddd133446723abbadcaa1d4408>::<helper_func_cdecl>   tesidlemanager.cpp:232
namespace f4m_1405abc10 {
extern "C" void TESForm_InitItem(void* self);

struct FUN_1405abc10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" int lambda_88342bdd(FUN_1405abc10_Struct** self, uint8_t* out)
{
    FUN_1405abc10_Struct* obj = *self;
    if (obj != nullptr) {
        uint32_t flags = obj->unk10;
        uint8_t bit = (uint8_t)((flags >> 3) & 1);
        if (bit == 0) {
            TESForm_InitItem(obj);
            return 1;
        }
    }
    *out = 1;
    return 1;
}
}   // namespace f4m_1405abc10

// @f4 0x1405abc50
// <lambda_eb0f7f22124d7ee2988f728b7d448f0d>::operator()   tesidlemanager.cpp:237
namespace f4m_1405abc60 {
struct Object_1405abc60
{
};

bool TESIdleForm_InitParents(Object_1405abc60* object, void* arg) throw();

int lambda_eb0f7f22_op_call(void* self, Object_1405abc60** object, bool* result)
{
    Object_1405abc60* o = *object;
    if (o && TESIdleForm_InitParents(o, 0))
    {
        *result = true;
        return 1;
    }
    *result = false;
    return 1;
}
}   // namespace f4m_1405abc60

// @f4 0x1405abc90
// <lambda_eb0f7f22124d7ee2988f728b7d448f0d>::<helper_func_cdecl>   tesidlemanager.cpp:240
namespace f4m_1405abca0 {
extern "C" bool TESIdleForm_InitParents(void* self, uint32_t flags);

extern "C" int lambda_eb0f7f22(void** self, uint8_t* out)
{
    void* obj = *self;
    if (obj != nullptr && TESIdleForm_InitParents(obj, 0)) {
        *out = 1;
        return 1;
    }
    *out = 0;
    return 1;
}
}   // namespace f4m_1405abca0

// @f4 0x1405abd00
// <lambda_75c703568a4368e595ae66b3b6f0e85c>::operator()   tesidlemanager.cpp:827
namespace f4m_1405abd10 {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};
struct ItemArray { BSScrapArrayAllocator allocator; BSTArrayBase base; };
struct Filter {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
};
struct Input { void* field00; void* field08; void* field10; void* field18; void* value; };
struct Context { void* first; void** second; ItemArray* array; };
void ConditionCheckParams_ctor(Filter*, void*, void*, int);
bool TESCondition_IsTrue(void*, Filter*);
bool TESIdleForm_CheckIdleEvent(Input*);
int lambda_75c70356_op_call(Context* context, Input* item)
{
    Filter filter;
    ConditionCheckParams_ctor(&filter, context->first, *context->second, 0);
    int result = TESCondition_IsTrue(&item->value, &filter) != 0;
    if (result == 1 && TESIdleForm_CheckIdleEvent(item)) {
        ItemArray* array = context->array;

        uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), array->allocator.capacity, 8);
        if (index != 0xffffffff) {
            void** slot = &array->allocator.data[index];
            if (slot)
                *slot = item;
        }
    }
    return result;
}
}   // namespace f4m_1405abd10

// @f4 0x1405abec0
// <lambda_f68f9d9b44a6876fc8aa2a65e0993ee9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405abed0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f68f9d9b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405abed0

// @f4 0x1405abf40
// <lambda_64f8ce8304f3d2710760f2bfb86f27e9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405abf50 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_64f8ce83_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405abf50

// @f4 0x1405abfd0
// <lambda_db9e3c9313f220e33ee17903f012723c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405abfe0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_db9e3c93_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405abfe0

// @f4 0x1405ac020
// <lambda_db9e3c9313f220e33ee17903f012723c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405ac030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_db9e3c93(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405ac030

// @f4 0x1405ac0a0
// <lambda_220dafee46637c0882df104b4d3774e5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405ac0b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_220dafee_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405ac0b0

// @f4 0x1405ac0c0
// <lambda_220dafee46637c0882df104b4d3774e5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405ac0d0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_220dafee(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405ac0d0

// @f4 0x1405ac0f0
// AddUnique<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1405ac100 {
class ScrapHeap;

struct BSScrapArrayOfPointers_1405ac100 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_1405ac100::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_1405ac100

// @f4 0x1405ac1a0
// AllocateSufficient<BSFixedString,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_1405ac1b0 {
struct ScrapArray_1405ac1b0 : public BSScrapArrayAllocator
{
    BSTArrayBase base;          // 0x18

    void AllocateSufficient_f(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

void ScrapArray_1405ac1b0::AllocateSufficient_f(uint32_t count)
{
    uint32_t cap = capacity;
    uint32_t needed = base.size + count;
    if (needed > cap)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_SetAllocSize(&base, functor, cap, needed, 8);
    }
}
}   // namespace f4m_1405ac1b0

// @f4 0x1405ac1e0
// ClearArray<TESIdleForm,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1405ac1f0 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1405ac1f0

// @f4 0x1405ac3c0
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_eb0f7f22124d7ee2988f728b7d448f0d> >   bstarray.h:614
namespace f4m_1405ac3d0 {
extern "C" bool TESIdleForm_InitParents(void* item, uint32_t flag);

struct Array_1405ac3d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    void** Data() const { return static_cast<void**>(data); }

    void** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(void*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(void*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_1405ac3d0 {
    void** ptr;
    EndIter_1405ac3d0(const Array_1405ac3d0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1405ac3d0() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x1405ac3d0
void Array_1405ac3d0::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    void** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1405ac3d0(this).ptr && result == 1) {
        bool removeItem = (*it && TESIdleForm_InitParents(*it, 0));
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1405ac3d0

// @f4 0x1405ac580
// Find<IDLE_ANIM_ROOT *,ArrayEqualFunctor<IDLE_ANIM_ROOT *,IDLE_ANIM_ROOT *>,BSScrapArrayAllocator,IDLE_ANIM_ROOT *>   bstarrayalg.h:197
namespace f4m_1405ac590 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1405ac590

// @f4 0x1405ac5d0
// Find<IDLE_ANIM_ROOT *,BSScrapArrayAllocator,IDLE_ANIM_ROOT *>   bstarrayalg.h:220
namespace f4m_1405ac5e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1405ac5e0

// @f4 0x1405ac620
// Find<TESIdleForm *,ArrayEqualFunctor<TESIdleForm *,TESIdleForm *>,BSTArrayHeapAllocator,TESIdleForm *>   bstarrayalg.h:197
namespace f4m_1405ac630 {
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
}   // namespace f4m_1405ac630

// @f4 0x1405ac670
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<TESIdleForm> >   bstarray.h:676
namespace f4m_1405ac680 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1405ac680

// @f4 0x1405ac6d0
// TESIdleForm::ForEachIdle<<lambda_75c703568a4368e595ae66b3b6f0e85c> >   tesidleform.h:183
namespace f4m_1405ac6e0 {
struct Node_1405ac6e0;

struct Children_1405ac6e0
{
    char pad00[8];
    Node_1405ac6e0** data;  // 0x08
    char pad10[4];
    uint32_t size;          // 0x14
};

struct Node_1405ac6e0
{
    char pad00[0x30];
    Children_1405ac6e0* children;  // 0x30

    void TESIdleForm_ForEachIdle_2(void* arg);
};

int lambda_75c70356_op_call(void* arg, Node_1405ac6e0* node);

void Node_1405ac6e0::TESIdleForm_ForEachIdle_2(void* arg)
{
    if (lambda_75c70356_op_call(arg, this) == 1 && children)
    {
        uint32_t i = 0;
        bool done = false;
        while (!done)
        {
            if (i >= children->size)
                done = true;
            else
            {
                Node_1405ac6e0* child = children->data[i];
                if (child)
                    child->TESIdleForm_ForEachIdle_2(arg);
                ++i;
            }
        }
    }
}
}   // namespace f4m_1405ac6e0

// @f4 0x1405ac740
// TESIdleForm::ForEachIdle<`anonymous namespace'::ObjectEventFinder>   tesidleform.h:183
namespace f4m_1405ac750 {
struct Node_1405ac6e0;

struct Children_1405ac6e0
{
    char pad00[8];
    Node_1405ac6e0** data;  // 0x08
    char pad10[4];
    uint32_t size;          // 0x14
};

struct Node_1405ac6e0
{
    char pad00[0x30];
    Children_1405ac6e0* children;  // 0x30

    void TESIdleForm_ForEachIdle(void* arg);
};

int ObjectEventFinder_op_call(void* arg, Node_1405ac6e0* node);

void Node_1405ac6e0::TESIdleForm_ForEachIdle(void* arg)
{
    if (ObjectEventFinder_op_call(arg, this) == 1 && children)
    {
        uint32_t i = 0;
        bool done = false;
        while (!done)
        {
            if (i >= children->size)
                done = true;
            else
            {
                Node_1405ac6e0* child = children->data[i];
                if (child)
                    child->TESIdleForm_ForEachIdle(arg);
                ++i;
            }
        }
    }
}
}   // namespace f4m_1405ac750

// @f4 0x1405ac7b0
// TESCondition::IsTrue<ConditionItemIsTrueForActivateObjectCheck>   tescondition.h:299
namespace f4m_1405ac7c0 {
// addr: 0x1405ac7c0
// src: public symbol name, PC_PDB_2019 0x1405ac7c0

struct TESConditionItem_1405ac7c0
{
    TESConditionItem_1405ac7c0* pNext;   // 0x00
    uint8_t pad08[0x28];                // 0x08
    uint8_t cFlags;                     // 0x30
};

struct ConditionCheckParams_1405ac7c0
{
    uint8_t pad00[0x64];                // 0x00
    bool bOutDispFailure;               // 0x64
};

bool ConditionItemIsTrueForActivateObjectCheck_op_call(const void* apSelf, const TESConditionItem_1405ac7c0& arItem, ConditionCheckParams_1405ac7c0& arParams) throw();
void TESCondition_ScriptScopeData_ctor(void* apSelf, ConditionCheckParams_1405ac7c0& arParams) throw();
void TESCondition_ScriptScopeData_dtor(void* apSelf) throw();

struct ConditionItemIsTrueForActivateObjectCheck_1405ac7c0
{
    const void* pFilter;

    bool operator()(const TESConditionItem_1405ac7c0& arItem, ConditionCheckParams_1405ac7c0& arParams) const throw()
    {
        return ConditionItemIsTrueForActivateObjectCheck_op_call(this, arItem, arParams);
    }
};

class TESCondition_1405ac7c0
{
public:
    TESConditionItem_1405ac7c0* pHead;

    struct ScriptScopeData_1405ac7c0
    {
        uint64_t m_data[3];

        ScriptScopeData_1405ac7c0(ConditionCheckParams_1405ac7c0& arParams) throw()
        {
            TESCondition_ScriptScopeData_ctor(this, arParams);
        }

        ~ScriptScopeData_1405ac7c0() throw()
        {
            TESCondition_ScriptScopeData_dtor(this);
        }
    };

    bool TESCondition_IsTrue_2(ConditionCheckParams_1405ac7c0& aParamData,
        const ConditionItemIsTrueForActivateObjectCheck_1405ac7c0& arIsTrueFunc) const;
};

bool TESCondition_1405ac7c0::TESCondition_IsTrue_2(ConditionCheckParams_1405ac7c0& aParamData,
    const ConditionItemIsTrueForActivateObjectCheck_1405ac7c0& arIsTrueFunc) const
{
    TESConditionItem_1405ac7c0* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem)
    {
        ScriptScopeData_1405ac7c0 scopeData(aParamData);
        bool bCurrent = false;
        bool bInOr = false;
        do
        {
            if (!bInOr)
            {
                bCurrent = arIsTrueFunc(*pItem, aParamData);
                if ((pItem->cFlags & 1) != 0)
                {
                    bInOr = true;
                }
                else
                {
                    bResult &= bCurrent;
                }
            }
            else
            {
                if (!bCurrent)
                {
                    bCurrent = arIsTrueFunc(*pItem, aParamData);
                }
                if ((pItem->cFlags & 1) == 0)
                {
                    bInOr = false;
                    bResult &= bCurrent;
                }
            }
        } while ((bInOr | bResult) && (pItem = pItem->pNext) != 0);
        if (bInOr)
        {
            bResult &= bCurrent;
        }
    }
    return bResult;
}
}   // namespace f4m_1405ac7c0

// @f4 0x1405ac870
// RemoveFirstEqual<TESIdleForm *,ArrayEqualFunctor<TESIdleForm *,TESIdleForm *>,BSTArrayHeapAllocator,TESIdleForm *>   bstarrayalg.h:409
namespace f4m_1405ac880 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405ac880

// @f4 0x1405ac910
// RemoveFirstEqual<TESIdleForm *,BSTArrayHeapAllocator,TESIdleForm *>   bstarrayalg.h:417
namespace f4m_1405ac920 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405ac920

// @f4 0x1405ac9c0
// BSScrapArray<IDLE_ANIM_ROOT *>::BSScrapArray<IDLE_ANIM_ROOT *>   bsscraparray.inl:35
namespace f4m_1405ac9d0 {
class IDLE_ANIM_ROOT;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IDLE_ANIM_ROOT*>: a BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>.
class IDLE_ANIM_ROOTPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IDLE_ANIM_ROOTPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IDLE_ANIM_ROOTPtrScrapArray* IDLE_ANIM_ROOTPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(IDLE_ANIM_ROOT*));
    return this;
}
}   // namespace f4m_1405ac9d0

// @f4 0x1405aca30
// BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>::BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1405aca40 {
class IDLE_ANIM_ROOT;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
class IDLE_ANIM_ROOTPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IDLE_ANIM_ROOTPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IDLE_ANIM_ROOTPtrScrapBSTArray* IDLE_ANIM_ROOTPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(IDLE_ANIM_ROOT*));
    return this;
}
}   // namespace f4m_1405aca40

// @f4 0x1405acaa0
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::BSTArray<TESIdleForm *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405acab0 {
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
}   // namespace f4m_1405acab0

// @f4 0x1405acb20
// BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>   bstcaseinsensitivestringmap.h:45
namespace f4m_1405acb30 {
void* NiMalloc(uint32_t size);

// src: RTTI
class IDLE_ANIM_ROOT;

// src: RTTI
template <class K, class V>
class NiTMapItem {
};

// The default allocator of map items.  src: RTTI
template <class Item>
class DFALL {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// A string-keyed map that ignores case.  src: RTTI
template <class V>
class BSTCaseInsensitiveStringMap : public StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, V> >, const char*, V>, V> {
public:
    BSTCaseInsensitiveStringMap(uint32_t hashSize, bool copy);
    virtual ~BSTCaseInsensitiveStringMap();
};

template <>
BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*>::BSTCaseInsensitiveStringMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>, IDLE_ANIM_ROOT*>(hashSize, copy)
{
}
}   // namespace f4m_1405acb30

// @f4 0x1405acbc0
// NiTMap<char const *,IDLE_ANIM_ROOT *>::NiTMap<char const *,IDLE_ANIM_ROOT *>   nitmap.h:66
namespace f4m_1405acbd0 {
class IDLE_ANIM_ROOT;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc(unsigned int size);
void* memset_f(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc(hashSize * 8));
        memset_f(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEBDPEAVIDLE_ANIM_ROOT@@@@6B@)
template <>
NiTMap<const char*, IDLE_ANIM_ROOT*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>(hashSize)
{
}
}   // namespace f4m_1405acbd0

// @f4 0x1405acc20
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>   nitmapbase.inl:21
namespace f4m_1405acc30 {
extern "C" void *NiMalloc(unsigned int bytes);
extern "C" char DAT_142cb9378;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142cb9378;
    this->size = 0;

    void *table = NiMalloc(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_1405acc30

// @f4 0x1405acc70
// NiTStringMap<IDLE_ANIM_ROOT *>::NiTStringMap<IDLE_ANIM_ROOT *>   nitstringmap.inl:20
namespace f4m_1405acc80 {
void* NiMalloc(uint32_t size);

// src: RTTI
class IDLE_ANIM_ROOT;

// The map's item allocator.  src: RTTI
template <class T0>
class DFALL {
};

// src: RTTI
template <class T0, class T1>
class NiTMapItem;

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)NiMalloc(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringMap;

// src: RTTI
template <>
class NiTStringMap<IDLE_ANIM_ROOT* > : public StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT* > >, const char*, IDLE_ANIM_ROOT* >, IDLE_ANIM_ROOT* > {
public:
    NiTStringMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringMap();
};

NiTStringMap<IDLE_ANIM_ROOT* >::NiTStringMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT* > >, const char*, IDLE_ANIM_ROOT* >, IDLE_ANIM_ROOT* >(hashSize, copy)
{
}
}   // namespace f4m_1405acc80

// @f4 0x1405acce0
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>   nitstringmap.inl:34
namespace f4m_1405accf0 {
extern "C" void* DAT_142cb9378;
extern "C" void* DAT_142cb93f8;
extern "C" void* NiMalloc(uint32_t size);
extern "C" void* memset_f(void* dest, int value, size_t count);

struct NiTStringTemplateMap_1405accf0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
};

extern "C" NiTStringTemplateMap_1405accf0* NiTStringTemplateMap_ctor(NiTStringTemplateMap_1405accf0* self, uint32_t count, uint8_t flag)
{
    self->vtable = &DAT_142cb9378;
    self->unk08 = count;
    self->unk18 = 0;
    void* mem = NiMalloc(count * 8);
    self->unk10 = mem;
    memset_f(mem, 0, static_cast<size_t>(self->unk08) * 8);
    self->vtable = &DAT_142cb93f8;
    self->unk20 = flag;
    return self;
}
}   // namespace f4m_1405accf0

// @f4 0x1405acd90
// BSScrapArray<IDLE_ANIM_ROOT *>::~BSScrapArray<IDLE_ANIM_ROOT *>
namespace f4m_1405acda0 {
struct IDLE_ANIM_ROOT;  // IDLE_ANIM_ROOT
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
struct IDLE_ANIM_ROOTPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IDLE_ANIM_ROOTPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1405acda0

// @f4 0x1405acdc0
// BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>::~BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1405acdd0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1405acdd0

// @f4 0x1405acdf0
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::~BSTArray<TESIdleForm *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405ace00 {
struct TESIdleForm;  // TESIdleForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESIdleFormPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405ace00

// @f4 0x1405aceb0
// NiTMap<char const *,IDLE_ANIM_ROOT *>::~NiTMap<char const *,IDLE_ANIM_ROOT *>   nitmap.inl:17
namespace f4m_1405acec0 {
// NiTMap<const char*, IDLE_ANIM_ROOT*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_char_IDLE_ANIM_ROOT {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142cb93b8[];
extern const void* const DAT_142cb9378[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll(NiTMap_char_IDLE_ANIM_ROOT* map);
// NiFree
void NiFree_f(void* memory);

// src: RTTI: destructor of NiTMap<const char*, IDLE_ANIM_ROOT*> (NiTMapBase destructor inlined)
void DestroyNiTMap_char_IDLE_ANIM_ROOT(NiTMap_char_IDLE_ANIM_ROOT* map)
{
    map->vtable = DAT_142cb93b8;
    NiTMapBase_RemoveAll(map);
    map->vtable = DAT_142cb9378;
    NiTMapBase_RemoveAll(map);
    NiFree_f(map->m_ppkHashTable);
}
}   // namespace f4m_1405acec0

// @f4 0x1405acef0
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::~NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>   nitmapbase.inl:34
namespace f4m_1405acf00 {
// Frees the map's nodes.  src: reasoned name
extern "C" void NiTMapBase_RemoveAll(void* pMap);

// The engine allocator's free.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void NiFree_f(void* pBlock);

// The idle-animation map vtable.  src: RTTI (NiTMapBase instantiation)
extern "C" char DAT_142cb9378[];

// The idle-animation map base.  src: reasoned name
struct IdleAnimMap
{
    void* m_pVtable;      // 0x00
    uint32_t m_uiCount;   // 0x08
    uint32_t m_uiPad0C;   // 0x0c
    void* m_pAt10;        // 0x10
};

// Destroys the map and frees its bucket block.  src: reasoned name
void NiTMapBase_dtor(IdleAnimMap* pMap)
{
    pMap->m_pVtable = &DAT_142cb9378;
    NiTMapBase_RemoveAll(pMap);
    NiFree_f(pMap->m_pAt10);
}
}   // namespace f4m_1405acf00

// @f4 0x1405acf30
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::~NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>   nitstringmap.inl:40
namespace f4m_1405acf40 {
extern void* DAT_142cb93f8[];extern void* DAT_142cb93b8[];extern void* DAT_142cb9378[];void NiFree_f(void*);
struct Item{Item* next;const char* key;void* value;};struct Map{void* vtable;unsigned hashSize,field0c;Item** buckets;void* field18;bool copy;void NiTMapBase_RemoveAll();void NiTStringTemplateMap_dtor();};void Map::NiTStringTemplateMap_dtor(){vtable=DAT_142cb93f8;if(copy){for(unsigned i=0;i<hashSize;++i){Item* item=buckets[i];while(item){Item* old=item;item=item->next;NiFree_f((void*)old->key);}}}vtable=DAT_142cb93b8;NiTMapBase_RemoveAll();vtable=DAT_142cb9378;NiTMapBase_RemoveAll();NiFree_f(buckets);}
}   // namespace f4m_1405acf40

// @f4 0x1405acfd0
// IDLE_ANIM_ROOT::~IDLE_ANIM_ROOT
namespace f4m_1405acfe0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void NiFree_f(void* self);
extern "C" void* DAT_142c8b5e0;

struct NiTLargeArray_1405acfe0 {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];
    void* vtable20;
    void* unk28;
    uint8_t unk30[0x10];
    uint8_t unk40[0x10];
};

extern "C" void IDLE_ANIM_ROOT_dtor(NiTLargeArray_1405acfe0* self)
{
    BSFixedString_dtor(&self->unk40);
    void* p28 = self->unk28;
    self->vtable20 = &DAT_142c8b5e0;
    NiFree_f(p28);
    void* p08 = self->unk08;
    self->vtable = &DAT_142c8b5e0;
    NiFree_f(p08);
}
}   // namespace f4m_1405acfe0

// @f4 0x1405ad0c0
// BSContainer::ArrayElementDeleter<TESIdleForm>::operator()   bstarrayalg.h:114
namespace f4m_1405ad0d0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1405ad0d0

// @f4 0x1405ad110
// ConditionItemIsTrueForActivateObjectCheck::operator()   tesidlemanager.cpp:878
namespace f4m_1405ad120 {
enum class ConditionCommand : unsigned {
    GET_ACTOR_VALUE = 0x100e,
    GET_LINE_OF_SIGHT = 0x101b,
    GET_DEAD = 0x102e,
    GET_ITEM_COUNT = 0x102f,
    GET_SLEEPING = 0x1031,
    GET_IS_RACE = 0x1045,
    GET_IS_ID = 0x1048,
    IS_WEAPON_MAGIC_OUT = 0x1065,
    GET_CURRENT_AI_PROCEDURE = 0x108f,
    GET_SITTING = 0x109f,
    IS_SWIMMING = 0x10b9,
    GET_GHOST = 0x10ed,
    GET_IS_USED_ITEM = 0x10f6,
    GET_IS_USED_ITEM_TYPE = 0x10f7,
    IS_SNEAKING = 0x111e,
    IS_IN_COMBAT = 0x1121,
    IS_RIDING_MOUNT = 0x1147,
    IS_ESSENTIAL = 0x1162,
    IS_CHILD = 0x116d,
    IS_IN_LIST = 0x1174,
    IS_WEAPON_IN_LIST = 0x118e,
    GET_PLANTED_EXPLOSIVE = 0x11ab,
    GET_IS_OBJECT_TYPE = 0x11b0,
    IS_FURN_ENTRYTYPE = 0x11b7,
    GET_GRAPH_VARIABLE_FLOAT = 0x11bf,
    GET_PLAYER_TEAMMATE = 0x11c5,
    IS_CARRYABLE = 0x11e7,
    HAS_KEYWORD = 0x1230,
    IS_SPRINTING = 0x1238,
    GET_RELATIVE_ANGLE = 0x1248,
    PATHING_GET_OFFSET = 0x126b,
    PATHING_GET_ANGLE_OFFSET = 0x126c,
    PATHING_GET_SPEED = 0x126d,
    PATHING_GET_SPEED_ANGLE = 0x126e,
    GET_MOVEMENT_SPEED = 0x126f,
    IS_FURN_EXITTYPE = 0x127d,
    IS_ATTACKING = 0x12a0,
    GET_GRAPH_VARIABLE_INT = 0x12a3,
    GET_ACTIVATION_HEIGHT = 0x12a8,
    WORN_HAS_KEYWORD = 0x12aa,
    PATHING_GET_CURRENT_SPEED = 0x12ab,
    PATHING_GET_CURRENT_SPEED_ANGLE = 0x12ac,
    GET_KNOCKSTATE_ENUM = 0x12d5,
    GET_ACTOR_STANCE = 0x12d9,
    MOVEMENT_IDLE_MATCHES = 0x12e8,
    GET_ACTION_DATA_BYTE = 0x12eb,
    CURR_FURN_HAS_KEYWORD = 0x12fe,
    IS_MID_ACTION = 0x1316,
    IS_MELEE_ATTACKING = 0x131b,
    PATHING_REQUESTED_QUICK_TURN = 0x132c,
};
// The stored condition index is relative to the script command section.
struct TESConditionItem {
    TESConditionItem* next;
    union {
        void* global;
        float value;
    } comparison;
    unsigned runOnRef, dataID;
    unsigned short function;
    void* parameters[2];
    unsigned char flags, runOnObject;
};
struct AnimationGraphHolder {
    void* vtable;
};
struct ConditionReference {
    char formAndHandle[0x48];
    AnimationGraphHolder graph;
};
struct ConditionCheckParams {
    ConditionReference* subject;
    ConditionReference* target;
};
struct FurnitureConditionFilter {
    unsigned entryExitMask;
    bool evaluateOtherConditions;
};
struct ConditionFilterContext {
    const FurnitureConditionFilter* filter;
};
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(AnimationGraphHolder*);
bool TESConditionItem_IsTrue(const TESConditionItem*, ConditionCheckParams&);

bool ConditionItemIsTrueForActivateObjectCheck_op_call(const ConditionFilterContext* context, const TESConditionItem* item,
                   ConditionCheckParams& params) {
    bool result = true;
    const FurnitureConditionFilter* filter = context->filter;
    if (filter) {
        switch (static_cast<ConditionCommand>(item->function + 0x1000u)) {
        case ConditionCommand::GET_ITEM_COUNT:
        case ConditionCommand::GET_IS_RACE:
        case ConditionCommand::GET_IS_ID:
        case ConditionCommand::GET_GHOST:
        case ConditionCommand::GET_IS_USED_ITEM:
        case ConditionCommand::GET_IS_USED_ITEM_TYPE:
        case ConditionCommand::IS_IN_COMBAT:
        case ConditionCommand::IS_ESSENTIAL:
        case ConditionCommand::IS_CHILD:
        case ConditionCommand::IS_IN_LIST:
        case ConditionCommand::GET_IS_OBJECT_TYPE:
        case ConditionCommand::IS_CARRYABLE:
        case ConditionCommand::HAS_KEYWORD:
        case ConditionCommand::GET_ACTIVATION_HEIGHT:
        case ConditionCommand::GET_KNOCKSTATE_ENUM:
        case ConditionCommand::CURR_FURN_HAS_KEYWORD:
            if (item->runOnObject == 1 || params.subject != params.target)
                result = TESConditionItem_IsTrue(item, params);
            break;
        case ConditionCommand::GET_ACTOR_VALUE:
        case ConditionCommand::GET_LINE_OF_SIGHT:
        case ConditionCommand::GET_DEAD:
        case ConditionCommand::GET_SLEEPING:
        case ConditionCommand::IS_WEAPON_MAGIC_OUT:
        case ConditionCommand::GET_SITTING:
        case ConditionCommand::IS_SWIMMING:
        case ConditionCommand::IS_SNEAKING:
        case ConditionCommand::IS_RIDING_MOUNT:
        case ConditionCommand::IS_WEAPON_IN_LIST:
        case ConditionCommand::GET_PLAYER_TEAMMATE:
        case ConditionCommand::IS_SPRINTING:
        case ConditionCommand::GET_RELATIVE_ANGLE:
        case ConditionCommand::PATHING_GET_OFFSET:
        case ConditionCommand::PATHING_GET_ANGLE_OFFSET:
        case ConditionCommand::PATHING_GET_SPEED:
        case ConditionCommand::PATHING_GET_SPEED_ANGLE:
        case ConditionCommand::GET_MOVEMENT_SPEED:
        case ConditionCommand::IS_ATTACKING:
        case ConditionCommand::WORN_HAS_KEYWORD:
        case ConditionCommand::PATHING_GET_CURRENT_SPEED:
        case ConditionCommand::PATHING_GET_CURRENT_SPEED_ANGLE:
        case ConditionCommand::GET_ACTOR_STANCE:
        case ConditionCommand::MOVEMENT_IDLE_MATCHES:
        case ConditionCommand::GET_ACTION_DATA_BYTE:
        case ConditionCommand::IS_MID_ACTION:
        case ConditionCommand::IS_MELEE_ATTACKING:
        case ConditionCommand::PATHING_REQUESTED_QUICK_TURN:
            result = true;
            break;
        case ConditionCommand::GET_CURRENT_AI_PROCEDURE:
        case ConditionCommand::GET_PLANTED_EXPLOSIVE:
            result = false;
            break;
        case ConditionCommand::IS_FURN_ENTRYTYPE:
        case ConditionCommand::IS_FURN_EXITTYPE:
            result = (reinterpret_cast<uintptr_t>(item->parameters[0]) & filter->entryExitMask) > 0;
            break;
        case ConditionCommand::GET_GRAPH_VARIABLE_FLOAT:
        case ConditionCommand::GET_GRAPH_VARIABLE_INT:
            if ((item->runOnObject == 0 && params.subject && IAnimationGraphManagerHolder_HasAnimationGraphManager(&params.subject->graph)) ||
                (item->runOnObject == 0 && params.target && IAnimationGraphManagerHolder_HasAnimationGraphManager(&params.target->graph)))
                result = TESConditionItem_IsTrue(item, params);
            break;
        default:
            result = !filter->evaluateOtherConditions || TESConditionItem_IsTrue(item, params);
            break;
        }
    } else {
        result = TESConditionItem_IsTrue(item, params);
    }
    return result;
}
}   // namespace f4m_1405ad120

// @f4 0x1405ad590
// `anonymous namespace'::ObjectEventFinder::operator()   tesidlemanager.cpp:1009
namespace f4m_1405ad5a0 {
// src: PC_PDB_2019 0x1405ad5a0 (declaration types; members are read and written at byte offsets)

bool TESCondition_IsTrue_2(uint8_t*, uint8_t*, uint8_t*);
uint32_t BSTArray_Add(uint8_t*, uint8_t*);
uint32_t BSFixedString_QLength(uint8_t*);
void ConditionCheckParams_ctor(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

uint32_t ObjectEventFinder_op_call(uint8_t* a0, uint64_t a1)
{
    uint8_t* form = (uint8_t*)a1;
    uint32_t result = 0;
    if (form != 0 && ((uint8_t)(*(uint32_t*)(form + 0x10) >> 5) & 1) == 0) {
        uint64_t l78[14];
        ConditionCheckParams_ctor((uint8_t*)l78, *(uint8_t**)(a0), *(uint8_t**)(a0 + 0x8), 0);
        uint64_t h18 = *(uint64_t*)(a0 + 0x18);
        if (*(uint8_t*)(a0 + 0x20) != 0 || TESCondition_IsTrue_2(form + 0x20, (uint8_t*)l78, (uint8_t*)&h18)) {
            if (BSFixedString_QLength(form + 0x50) != 0) {
                BSTArray_Add(*(uint8_t**)(a0 + 0x10), (uint8_t*)&a1);
                *(uint8_t*)(a0 + 0x21) = 1;
            }
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1405ad5a0

// @f4 0x1405ad650
// BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::`scalar deleting destructor'
namespace f4m_1405ad660 {
struct MemoryManager;
struct IdleAnimationMapDispatch;

struct IdleAnimationMap
{
    const IdleAnimationMapDispatch* dispatch;
};

extern const IdleAnimationMapDispatch DAT_142cb9478;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NiTStringTemplateMap_dtor(IdleAnimationMap* map);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IdleAnimationMap* BSTCaseInsensitiveStringMap_scalar_deleting_destructor(IdleAnimationMap* map, uint32_t flags)
{
    map->dispatch = &DAT_142cb9478;
    NiTStringTemplateMap_dtor(map);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, map, false);
    }
    return map;
}
}   // namespace f4m_1405ad660

// @f4 0x1405ad6b0
// NiTMap<char const *,IDLE_ANIM_ROOT *>::`scalar deleting destructor'
namespace f4m_1405ad6c0 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142cb93b8[];
extern const void* const DAT_142cb9378[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapCharConstIDLE_ANIM_ROOT; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapCharConstIDLE_ANIM_ROOT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb93b8;
    NiTMapBase_RemoveAll(object);
    *static_cast<const void* const**>(object) = DAT_142cb9378;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405ad6c0

// @f4 0x1405ad730
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::`scalar deleting destructor'
namespace f4m_1405ad740 {
void NiTMapBase_RemoveAll(void* map);
void NiFree_f(void* storage);
extern const void* const DAT_142cb9378[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemCharConstIDLE_ANIM_ROOTCharConstIDLE_ANIM_ROOT; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemCharConstIDLE_ANIM_ROOTCharConstIDLE_ANIM_ROOT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb9378;
    NiTMapBase_RemoveAll(object);
    NiFree_f(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405ad740

// @f4 0x1405ad7a0
// NiTStringMap<IDLE_ANIM_ROOT *>::`scalar deleting destructor'
namespace f4m_1405ad7b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NiTStringTemplateMap_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiTStringMap_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiTStringTemplateMap_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ad7b0

// @f4 0x1405ad800
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::`scalar deleting destructor'
namespace f4m_1405ad810 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NiTStringTemplateMap_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiTStringTemplateMap_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiTStringTemplateMap_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ad810

// @f4 0x1405ad860
// IDLE_ANIM_ROOT::`scalar deleting destructor'
namespace f4m_1405ad870 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c8b5e0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_f(void*);
void* BSFixedString_dtor(void*, int);

void* IDLE_ANIM_ROOT_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m40, apArg2);
    void* value2 = apArg1->m28;
    apArg1->m20 = DAT_142c8b5e0;
    NiFree_f(value2);
    void* value4 = apArg1->m8;
    apArg1->m0 = DAT_142c8b5e0;
    NiFree_f(value4);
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
}   // namespace f4m_1405ad870

// @f4 0x1405ad8f0
// BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1405ad900 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1405ad900

// @f4 0x1405ad950
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405ad960 {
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
}   // namespace f4m_1405ad960

// @f4 0x1405ad9b0
// BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ad9c0 {
struct IDLE_ANIM_ROOT;  // IDLE_ANIM_ROOT
class ScrapHeap;

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
struct IDLE_ANIM_ROOTPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IDLE_ANIM_ROOTPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IDLE_ANIM_ROOT*));
}
}   // namespace f4m_1405ad9c0

// @f4 0x1405ad9f0
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ada00 {
struct TESIdleForm;  // TESIdleForm

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESIdleFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESIdleForm*));
}
}   // namespace f4m_1405ada00

// @f4 0x1405ada30
// DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >::Allocate   nitdefaultallocator.h:30
namespace f4m_1405ada40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_Allocate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_1405ada40

// @f4 0x1405ada70
// BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405ada80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405ada80

// @f4 0x1405adaa0
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405adab0 {
struct TESIdleForm;  // TESIdleForm

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESIdleFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405adab0

// @f4 0x1405adad0
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::ClearValue   nitmapbase.inl:197
namespace f4m_1405adae0 {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue()
{
}
}   // namespace f4m_1405adae0

// @f4 0x1405adae0
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::ClearValue   nitstringmap.inl:106
namespace f4m_1405adaf0 {
struct FUN_1405adaf0_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint8_t flag_20;
    uint32_t unk_field_5;
    uint16_t unk_field_6;
    uint8_t unk_field_7;
};

extern "C" void NiFree_f(void* ptr);

extern "C" void NiTStringTemplateMap_ClearValue(FUN_1405adaf0_Target* rcx, void* rdx)
{
    if (rcx->flag_20 != 0)
    {
        struct FUN_1405adaf0_RDX
        {
            void* unk00;
            void* unk08;
        };

        FUN_1405adaf0_RDX* rdx_struct = (FUN_1405adaf0_RDX*)rdx;
        NiFree_f(rdx_struct->unk08);
    }
}
}   // namespace f4m_1405adaf0

// @f4 0x1405adb00
// DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_1405adb10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405adb10

// @f4 0x1405adb40
// NiTMap<char const *,IDLE_ANIM_ROOT *>::DeleteItem   nitmap.inl:33
namespace f4m_1405adb50 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_DeleteItem(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1405adb50

// @f4 0x1405adbb0
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::GetAt   nitmapbase.inl:148
namespace f4m_1405adbc0 {
struct Cls_1405adbc0 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_GetAt(Cls_1405adbc0* self, void* key, void** out)
{
    uint32_t idx = reinterpret_cast<uint32_t(*)(Cls_1405adbc0*)>(self->vtable[1])(self);
    void* node = self->buckets[idx];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls_1405adbc0*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *out = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_1405adbc0

// @f4 0x1405adc70
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::GetNext   nitmapbase.inl:214
namespace f4m_1405adc80 {
// NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*>>, const char*, IDLE_ANIM_ROOT*>::GetNext: returns the
// item at the iterator and advances it to the next item in the chain or the next non-empty bucket.
// src: claim signature (Gamebryo NiTMap iteration)

class IDLE_ANIM_ROOT;

template <class T>
class DFALL
{
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;

    void GetNext(void*& pos, TKEY& key, TVAL& val) const;

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

template <>
void NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>::GetNext(
    void*& pos, const char*& key, IDLE_ANIM_ROOT*& val) const
{
    NiTMapItem<const char*, IDLE_ANIM_ROOT*>* pkItem = (NiTMapItem<const char*, IDLE_ANIM_ROOT*>*)pos;
    key = pkItem->m_key;
    val = pkItem->m_val;
    if (pkItem->m_pkNext)
    {
        pos = pkItem->m_pkNext;
        return;
    }
    unsigned int i = KeyToHashIndex(pkItem->m_key);
    for (++i; i < m_uiHashSize; i++)
    {
        pkItem = m_ppkHashTable[i];
        if (pkItem)
        {
            pos = pkItem;
            return;
        }
    }
    pos = 0;
}
}   // namespace f4m_1405adc80

// @f4 0x1405add30
// BSTArray<IDLE_ANIM_ROOT *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1405add40 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1405add40 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1405add40::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1405add40

// @f4 0x1405add70
// BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::IsKeysEqual   bstcaseinsensitivestringmap.h:70
namespace f4m_1405add80 {
bool BSTCaseInsensitiveStringMap_IsKeysEqual(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace f4m_1405add80

// @f4 0x1405add90
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::IsKeysEqual   nitmapbase.inl:181
namespace f4m_1405adda0 {
bool NiTMapBase_IsKeysEqual(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_1405adda0

// @f4 0x1405adda0
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::IsKeysEqual   nitstringmap.inl:79
namespace f4m_1405addb0 {
bool NiTStringTemplateMap_IsKeysEqual(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace f4m_1405addb0

// @f4 0x1405addc0
// BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>::KeyToHashIndex   bstcaseinsensitivestringmap.h:55
namespace f4m_1405addd0 {
struct LookupTable
{
    uint8_t unknown000[8];
    uint32_t modulus;
};

uint32_t BSTCaseInsensitiveStringMap_KeyToHashIndex(LookupTable* object, const char* text)
{
    uint32_t hash = 0;
    for (const char* current = text; *current; ++current)
        hash = hash * 33 + (char)tolower(*current);
    return hash % object->modulus;
}
}   // namespace f4m_1405addd0

// @f4 0x1405ade20
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::KeyToHashIndex   nitmapbase.inl:171
namespace f4m_1405ade30 {
unsigned int NiTMapBase_KeyToHashIndex(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace f4m_1405ade30

// @f4 0x1405ade30
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::KeyToHashIndex   nitstringmap.inl:59
namespace f4m_1405ade40 {
unsigned int NiTStringTemplateMap_KeyToHashIndex(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace f4m_1405ade40

// @f4 0x1405ade60
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405ade70 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1405ade70

// @f4 0x1405ade90
// NiTMap<char const *,IDLE_ANIM_ROOT *>::NewItem   nitmap.inl:26
namespace f4m_1405adea0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class IDLE_ANIM_ROOT;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<const char*, IDLE_ANIM_ROOT*>* NiTMap_NewItem(NiTMap<const char*, IDLE_ANIM_ROOT*>*)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<NiTMapItem<const char*, IDLE_ANIM_ROOT*>*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiTMapItem<const char*, IDLE_ANIM_ROOT*>), 0, false));
}
}   // namespace f4m_1405adea0

// @f4 0x1405adf40
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405adf50 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405adf50

// @f4 0x1405adfa0
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::RemoveAll   nitmapbase.inl:130
namespace f4m_1405adfb0 {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace f4m_1405adfb0

// @f4 0x1405ae050
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1405ae060 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405ae060

// @f4 0x1405ae0f0
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1405ae100 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405ae100

// @f4 0x1405ae180
// BSTArray<TESIdleForm *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405ae190 {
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
}   // namespace f4m_1405ae190

// @f4 0x1405ae1f0
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::SetAt   nitstringmap.inl:145
namespace f4m_1405ae200 {
extern int DAT_1438cce00;
struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Node{Node* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Node*,void*,void*);unsigned bucketCount;Node** buckets;unsigned count;unsigned reserved;bool keepKey;void NiTStringTemplateMap_SetAt(void*,void*);};
void Map::NiTStringTemplateMap_SetAt(void* key,void* value){unsigned index=Hash(key);Node* item=buckets[index];while(item){if(Equal(key,item->key)){if(!keepKey)item->key=key;item->value=value;return;}item=item->next;}
 if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
 item=(Node*)DAT_1438cc980.MemoryManager_Allocate(sizeof(Node),0,false);Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;
}
}   // namespace f4m_1405ae200

// @f4 0x1405ae300
// NiTMapBase<DFALL<NiTMapItem<char const *,IDLE_ANIM_ROOT *> >,char const *,IDLE_ANIM_ROOT *>::SetValue   nitmapbase.inl:189
namespace f4m_1405ae310 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void NiTMapBase_SetValue(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::NiTMapBase_SetValue(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace f4m_1405ae310

// @f4 0x1405ae310
// NiTStringTemplateMap<NiTMap<char const *,IDLE_ANIM_ROOT *>,IDLE_ANIM_ROOT *>::SetValue   nitstringmap.inl:88
namespace f4m_1405ae320 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: RTTI (NiTStringTemplateMap<NiTPointerMap<const char*, NiObject*(*)()>, NiObject*(*)()>, slot 3);
// Gamebryo NiTStringTemplateMap::SetValue_1405ae320: copy the key when the map owns its strings.

void* NiMalloc(size_t size);  // NiAlloc-style allocator

typedef void* (*CreateFunction)();

struct NiTMapItem
{
    NiTMapItem* m_pkNext;      // 00
    const char* m_key;         // 08
    CreateFunction m_val;      // 10
};

class NiTStringTemplateMap
{
public:
    virtual ~NiTStringTemplateMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue_1405ae320(NiTMapItem* pkItem, const char* pcKey, CreateFunction val);

    unsigned int m_uiHashSize;         // 08
    NiTMapItem** m_ppkHashTable;       // 10
    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
        unsigned int m_uiReserved;     // layout only: the allocator spans 8 bytes in this build
    } m_kAllocator;                    // 18
    bool m_bCopy;                      // 20
};

// src: reasoned name (Gamebryo NiTStringTemplateMap::SetValue_1405ae320)
void NiTStringTemplateMap::SetValue_1405ae320(NiTMapItem* pkItem, const char* pcKey, CreateFunction val)
{
    if (m_bCopy)
    {
        size_t stLen = strlen(pcKey) + 1;
        pkItem->m_key = (const char*)NiMalloc(stLen);
        strcpy_s((char*)pkItem->m_key, stLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace f4m_1405ae320

// @f4 0x1429d5c90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d5ca0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d5ca0

// @f4 0x1429d5cb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d5cc0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d5cc0

// @f4 0x1429d5cd0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d5ce0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d5ce0

// @f4 0x1429d5ce0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d5cf0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d5cf0

// @f4 0x1429d5d00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d5d10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d5d10

// @f4 0x1429d5d20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d5d30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d5d30

// @f4 0x1429d5d40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d5d50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d5d50

// @f4 0x1429d5d60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d5d70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dacc4;
extern float DAT_1459dacc8;

void bhkConvert_init_vBS2HkScaleSC()
{
    const float component = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = component;
    DAT_1459dacc4 = component;
    DAT_1459dacc8 = component;
}
}   // namespace f4m_1429d5d70

// @f4 0x1429d5d90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d5da0 {
struct Point1429d5da0 {
    float x, y, z;
};

extern Point1429d5da0 vHk2BSScaleSC_f;
extern const float fHk2BSScaleSC;

// Static initializer: set every component of the global point at vHk2BSScaleSC_f to fHk2BSScaleSC.
void bhkConvert_init_vHk2BSScaleSC()
{
    const float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = value;
    vHk2BSScaleSC_f.y = value;
    vHk2BSScaleSC_f.z = value;
}
}   // namespace f4m_1429d5da0

// @f4 0x142b6e3b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6e3c0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6e3c0

#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140145a10
// BGSOverridePackCollection::BGSOverridePackCollection   bgsoverridepackcollection.cpp:23
namespace f4m_140145a20 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* DAT_142c586e8[];

Object* BGSOverridePackCollection_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c586e8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_140145a20

// @f4 0x140145a40
// BGSOverridePackCollection::~BGSOverridePackCollection   bgsoverridepackcollection.cpp:29
namespace f4m_140145a50 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140145a50(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140145a50

// @f4 0x140145a60
// BGSOverridePackCollection::InitializeDataComponent   bgsoverridepackcollection.cpp:34
namespace f4m_140145a70 {
// Sets an override package collection component's data to its defaults: no override package lists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSListForm;

// src: RTTI (BGSOverridePackCollection)
class BGSOverridePackCollection
{
public:
    virtual ~BGSOverridePackCollection();

    void BGSOverridePackCollection_InitializeDataComponent();

    BGSListForm* spectatorOverRidePackList;
    BGSListForm* observeCorpseOverRidePackList;
    BGSListForm* guardWarnOverRidePackList;
    BGSListForm* enterCombatOverRidePackList;
    BGSListForm* followerCommandPackList;
    BGSListForm* elevatorOverRidePackList;
};

void BGSOverridePackCollection::BGSOverridePackCollection_InitializeDataComponent()
{
    spectatorOverRidePackList = 0;
    observeCorpseOverRidePackList = 0;
    guardWarnOverRidePackList = 0;
    enterCombatOverRidePackList = 0;
    followerCommandPackList = 0;
    elevatorOverRidePackList = 0;
}
}   // namespace f4m_140145a70

// @f4 0x140145a90
// BGSOverridePackCollection::ClearDataComponent   bgsoverridepackcollection.cpp:45
namespace f4m_140145aa0 {
// Does nothing (an empty override or callback).
void BGSOverridePackCollection_ClearDataComponent()
{
}
}   // namespace f4m_140145aa0

// @f4 0x140145aa0
// BGSOverridePackCollection::CopyComponent   bgsoverridepackcollection.cpp:51
namespace f4m_140145ab0 {
// Copies the six override package lists of another override package collection.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;
class BGSListForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (BGSOverridePackCollection), members after CommonLibF4 FormComponents.h
class BGSOverridePackCollection : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    BGSListForm* spectatorOverRidePackList;       // 08
    BGSListForm* observeCorpseOverRidePackList;   // 10
    BGSListForm* guardWarnOverRidePackList;       // 18
    BGSListForm* enterCombatOverRidePackList;     // 20
    BGSListForm* followerCommandPackList;         // 28
    BGSListForm* elevatorOverRidePackList;        // 30
};

void BGSOverridePackCollection::CopyComponent(BaseFormComponent* copy)
{
    BGSOverridePackCollection* other = dynamic_cast<BGSOverridePackCollection*>(copy);
    if (other)
    {
        spectatorOverRidePackList = other->spectatorOverRidePackList;
        observeCorpseOverRidePackList = other->observeCorpseOverRidePackList;
        guardWarnOverRidePackList = other->guardWarnOverRidePackList;
        enterCombatOverRidePackList = other->enterCombatOverRidePackList;
        followerCommandPackList = other->followerCommandPackList;
        elevatorOverRidePackList = other->elevatorOverRidePackList;
    }
}
}   // namespace f4m_140145ab0

// @f4 0x140145ca0
// BGSOverridePackCollection::InitComponent   bgsoverridepackcollection.cpp:133
namespace f4m_140145cb0 {
class TESForm {
public:
  virtual ~TESForm();
};
class BGSListForm : public TESForm {
public:
  char formData[24];
  TESForm **items;
  unsigned capacity;
  unsigned allocatorState;
  unsigned size;
  bool empty() const { return size == 0; }
  TESForm **begin() const { return empty() ? 0 : items; }
  TESForm **end() const { return empty() ? 0 : items + size; }
};
struct TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool BGSListForm_ContainsOnlyType(BGSListForm *, unsigned);
extern void TESPackage_QInterruptOverrideType(TESForm *);
struct FormIterator {
  TESForm **p;
  FormIterator(TESForm **start) : p(start) {}
  TESForm *operator*() const { return *p; }
  void operator++() { ++p; }
  bool operator!=(const FormIterator &other) const { return p != other.p; }
};
inline void linkList(BGSListForm *&list, TESForm *owner, unsigned &id) {
  id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(list));
  if (id && owner) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    list = dynamic_cast<BGSListForm *>(TESForm_GetFormByNumericID(id));
  }
}
inline void validateList(BGSListForm *&list) {
  if (list && !BGSListForm_ContainsOnlyType(list, 82))
    list = 0;
}
struct BGSOverridePackCollection {
  virtual ~BGSOverridePackCollection();
  BGSListForm *lists[6];
  void InitComponent(TESForm *owner);
};
// src: RTTI BGSOverridePackCollection and the component initialization slot.
void BGSOverridePackCollection::InitComponent(TESForm *owner) {
  unsigned id;
  linkList(lists[0], owner, id);
  linkList(lists[1], owner, id);
  linkList(lists[2], owner, id);
  linkList(lists[3], owner, id);
  linkList(lists[4], owner, id);
  linkList(lists[5], owner, id);
  validateList(lists[0]);
  validateList(lists[1]);
  validateList(lists[2]);
  validateList(lists[3]);
  if (BGSListForm *list = lists[3]) {
    FormIterator first(list->begin()), last(list->end());
    for (; first != last; ++first)
      TESPackage_QInterruptOverrideType(*first);
  }
  validateList(lists[4]);
  validateList(lists[5]);
}
}   // namespace f4m_140145cb0

// @f4 0x140145fa0
// BGSOverridePackCollection::ValidPackListForQuestFilter   bgsoverridepackcollection.cpp:247
namespace f4m_140145fb0 {
// src: PC_PDB_2019 0x140145fb0
// static bool BGSOverridePackCollection::ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest)
// (Shared/FormComponents/BGSOverridePackCollection.cpp): every entry of the form list must be a package
// whose owner quest, when it has one, is the given quest.

class TESFile;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum { kInitialized = 1 << 3 };   // reasoned name: bit 3 of iFormFlags (references resolved)

    TESFile* GetFile(int aiIndex) const;
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }   // reasoned name
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);

    void* vtable;                     // 00
    void* SourceFiles;                // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

enum FORM_TYPE
{
    PACK_ID = 0x52,
    FLST_ID = 0x5e
};

// src: PC_PDB_2019 (BSTArray<TESForm*>, reduced)
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { T* p = 0; if (size) p = (T*)data; return p; }
    T* end() { T* p = 0; if (size) p = (T*)data + size; return p; }
};

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;   // 20
};

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage : public TESForm
{
public:
    char m_unk20[0x70 - 0x20];
    union
    {
        TESForm* pOwnerQuest;           // 70, once the form is initialized
        unsigned int iOwnerQuestID;     // 70, while loading
    };
};

// src: PC_PDB_2019
class BGSOverridePackCollection
{
public:
    static bool ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest);
};

bool BGSOverridePackCollection::ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest)
{
    if (apForm) {
        if (apForm->cFormType == FLST_ID) {
            TESForm* pQuest = (TESForm*)apQuest;
            BGSListForm* pList = (BGSListForm*)apForm;
            bool bValid = true;
            for (TESForm** it = pList->arrayOfForms.begin(), **last = pList->arrayOfForms.end(); it != last; ++it) {
                TESForm* pForm = *it;
                if (!pForm || pForm->cFormType != PACK_ID) {
                    bValid = false;
                    break;
                }
                TESPackage* pPackage = (TESPackage*)pForm;
                if (pPackage->pOwnerQuest) {
                    if (pPackage->GetInitialized()) {
                        if (pPackage->pOwnerQuest->iFormID != pQuest->iFormID) {
                            bValid = false;
                            break;
                        }
                    } else {
                        unsigned int iQuestID = pPackage->iOwnerQuestID;
                        TESForm::AddCompileIndex(iQuestID, pPackage->GetFile(-1));
                        if (iQuestID != pQuest->iFormID) {
                            bValid = false;
                            break;
                        }
                    }
                }
            }
            return bValid;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140145fb0

// @f4 0x140146080
// BGSOverridePackCollection::ValidateDataForQuest   bgsoverridepackcollection.cpp:271
namespace f4m_140146090 {
struct FilteredEntries
{
    void* owner;
    void* entries[6];
};

extern bool BGSOverridePackCollection_ValidPackListForQuestFilter(void* entry, void* filter);

void BGSOverridePackCollection_ValidateDataForQuest(FilteredEntries* list, void* filter)
{
    if (!filter)
        return;

    if (list->entries[0] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[0], filter))
        list->entries[0] = nullptr;

    if (list->entries[1] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[1], filter))
        list->entries[1] = nullptr;

    if (list->entries[2] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[2], filter))
        list->entries[2] = nullptr;

    if (list->entries[3] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[3], filter))
        list->entries[3] = nullptr;

    if (list->entries[4] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[4], filter))
        list->entries[4] = nullptr;

    if (list->entries[5] && !BGSOverridePackCollection_ValidPackListForQuestFilter(list->entries[5], filter))
        list->entries[5] = nullptr;
}
}   // namespace f4m_140146090

// @f4 0x140146150
// <lambda_c4960f006386e965676172b878c39f3a>::operator()   bgsbasealias.h:166
namespace f4m_140146160 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_c4960f00_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140146160

// @f4 0x140146180
// <lambda_c4960f006386e965676172b878c39f3a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140146190 {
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
int lambda_c4960f00(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140146190

// @f4 0x1401461b0
// <lambda_c1e4796af3571f61aa446955bb67021f>::operator()   bgsoverridepackcollection.cpp:175
namespace f4m_1401461c0 {
void TESPackage_QInterruptOverrideType(void*, void*);

int lambda_c1e4796a_op_call(void* apArg1, void* apArg2)
{
    TESPackage_QInterruptOverrideType(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_1401461c0

// @f4 0x1401461d0
// <lambda_c1e4796af3571f61aa446955bb67021f>::<helper_func_cdecl>   bgsoverridepackcollection.cpp:180
namespace f4m_1401461e0 {
void TESPackage_QInterruptOverrideType();

int lambda_c1e4796a()
{
    TESPackage_QInterruptOverrideType();
    return 1;
}
}   // namespace f4m_1401461e0

// @f4 0x140146200
// BGSListForm::ForEachInList<`anonymous namespace'::PackListFilterFunc>   bgslistform.h:64
namespace f4m_140146210 {
struct ArrayElement_140146210;
struct Visitor_140146210;

int PackListFilterFunc_op_call(Visitor_140146210* a_visitor, ArrayElement_140146210* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140146210
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140146210** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140146210**>(m_block.data); }
	ArrayElement_140146210** end() { if (!m_size) return 0; return static_cast<ArrayElement_140146210**>(m_block.data) + m_size; }
};

struct ArrayOwner_140146210
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140146210 m_elements;   // 20

	void BGSListForm_ForEachInList(Visitor_140146210* a_visitor);
};

// Offers every element to the visitor (PackListFilterFunc_op_call) in order, stopping at the first one it declines.
void ArrayOwner_140146210::BGSListForm_ForEachInList(Visitor_140146210* a_visitor)
{
	ArrayElement_140146210** it = m_elements.begin();
	ArrayElement_140146210** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!PackListFilterFunc_op_call(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140146210

// @f4 0x140146260
// BGSListForm::ForEachInList<<lambda_c1e4796af3571f61aa446955bb67021f> >   bgslistform.h:75
namespace f4m_140146270 {
// addr: 0x1401f8300
// src: reasoned

void TESPackage_QInterruptOverrideType(void* item);

struct Array_1401f8300
{
    void**   data;     // 0x20
    uint32_t capacity; // 0x28
    uint32_t pad2C;
    uint32_t size;     // 0x30

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct Object_1401f8300
{
    uint8_t unk00[0x20];
    Array_1401f8300 items; // 0x20

    void BGSListForm_ForEachInList_2();
};

void Object_1401f8300::BGSListForm_ForEachInList_2()
{
    for (void* item : items)
    {
        TESPackage_QInterruptOverrideType(item);
    }
}
}   // namespace f4m_140146270

// @f4 0x1401462c0
// `anonymous namespace'::PackListFilterFunc::operator()   bgsoverridepackcollection.cpp:208
namespace f4m_1401462d0 {
namespace BSContainer { enum ForEachResult { FOR_EACH_STOP = 0, FOR_EACH_CONTINUE = 1 }; }
class TESFile { public: char unk00[0x14]; unsigned int uiparentQuestID; };
class TESForm
{
public:
    char unk00[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char unk1b[0x70 - 0x1b];
    TESFile* pFile;
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiID, TESFile* apFile);
};
class TESQuest { public: char unk00[0x14]; unsigned int uiparentQuestID; };
namespace {
class PackListFilterFunc
{
public:
    TESQuest* pQuest;
    bool bResult;
    BSContainer::ForEachResult operator()(TESForm* apForm);
};
// src: PC_PDB_2019 0x1401462d0
BSContainer::ForEachResult PackListFilterFunc::operator()(TESForm* apForm)
{
    if (apForm && apForm->cFormType == 0x52)
    {
        TESFile* pFile = apForm->pFile;
        if (pFile)
        {
            bool bFlag = ((apForm->iFormFlags >> 3) & 1) != 0;
            if (bFlag)
            {
                if (pFile->uiparentQuestID != pQuest->uiparentQuestID)
                    bResult = false;
            }
            else
            {
                unsigned int uiparentQuestID = (unsigned int)(unsigned long long)pFile;
                TESForm::AddCompileIndex(uiparentQuestID, apForm->GetFile(-1));
                if (uiparentQuestID != pQuest->uiparentQuestID)
                    bResult = false;
            }
        }
    }
    else
        bResult = false;
    return bResult ? BSContainer::FOR_EACH_CONTINUE : BSContainer::FOR_EACH_STOP;
}
}
}   // namespace f4m_1401462d0

// @f4 0x140146360
// BGSOverridePackCollection::`scalar deleting destructor'
namespace f4m_140146370 {
struct MemoryManager;
struct FormComponentVTable;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern FormComponentVTable DAT_142c4bf38;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct BGSOverridePackCollection
{
    FormComponentVTable* vtable;

    BGSOverridePackCollection* BGSOverridePackCollection_scalar_deleting_destructor(uint32_t destructionFlags);
};

BGSOverridePackCollection* BGSOverridePackCollection::BGSOverridePackCollection_scalar_deleting_destructor(uint32_t destructionFlags)
{
    vtable = &DAT_142c4bf38;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140146370

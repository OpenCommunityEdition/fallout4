#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>

// @f4 0x140306ce0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140306cf0 {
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
}   // namespace f4m_140306cf0

// @f4 0x140306d00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140306d10 {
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
}   // namespace f4m_140306d10

// @f4 0x140306d40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140306d50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140306d50

// @f4 0x140306d50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140306d60 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140306d60

// @f4 0x140306da0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140306db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140306db0

// @f4 0x140306e10
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140306e20 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140306e20

// @f4 0x140306e70
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140306e80 {
// Vtable of the allocator callback used by the owner below.  src: RTTI (vtable slot order)
struct AllocatorCallback {
    virtual bool allocate(unsigned int count, unsigned int itemSize) = 0;
    virtual bool reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize) = 0;
    virtual void deallocate() = 0;
    virtual void unusedEntry() = 0;
    virtual bool test(void* arg) = 0;
};

// Owner keeps a validity flag and the callback object.  src: reasoned name
struct Owner {
    bool* flag;
    AllocatorCallback* callback;
};

int lambda_8070c6ed_op_call(Owner* self, void* unused, void* arg) {
    if (arg) {
        *self->flag &= self->callback->test(arg);
    }
    return 1;
}
}   // namespace f4m_140306e80

// @f4 0x140306eb0
// BGSTerminal::BodyTextItem::BodyTextItem   bgsterminal.cpp:617
namespace f4m_140306ec0 {
struct Obj {
    void* p0;
    void* p8;
};

void BSFixedStringCS_ctor(Obj* a);
void TESCondition_ctor(void* slot);
void TESCondition_Copy(void* dst, void* src, int flag);

// Initializes the object's slot from the source object's slot and returns the object.
Obj* BGSTerminal_BodyTextItem_ctor(Obj* a, Obj* b)
{
    BSFixedStringCS_ctor(a);
    TESCondition_ctor(&a->p8);
    TESCondition_Copy(&a->p8, &b->p8, 0);
    return a;
}
}   // namespace f4m_140306ec0

// @f4 0x140306f00
// BGSTerminal::MenuItem::MenuItem   bgsterminal.cpp:630
namespace f4m_140306f10 {
extern "C" void BGSLocalizedString_ctor(void* self);
extern "C" void TESCondition_ctor(void* self);

struct Cls_140306f10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    uint16_t unk20;
    uint8_t unk22;
};

extern "C" Cls_140306f10* BGSTerminal_MenuItem_ctor(Cls_140306f10* self)
{
    BGSLocalizedString_ctor(self);
    BGSLocalizedString_ctor(&self->unk08);
    TESCondition_ctor(&self->unk18);
    self->unk22 = 4;
    self->unk20 = 0xFFFF;
    self->unk10 = 0;
    return self;
}
}   // namespace f4m_140306f10

// @f4 0x140307070
// BGSTerminal::MenuItem::~MenuItem   bgsterminal.cpp:667
namespace f4m_140307080 {
struct Member8
{
	char data[0x10];
};

struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member18 k18;
};
void BGSTerminal_MenuItem_ClearExistingResult(Object* apThis);
void TESCondition_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);

void BGSTerminal_MenuItem_dtor(Object* apThis)
{
	BGSTerminal_MenuItem_ClearExistingResult(apThis);
	TESCondition_dtor(&apThis->k18);
	BSFixedStringCS_dtor(&apThis->k8);
	BSFixedStringCS_dtor(apThis);
}
}   // namespace f4m_140307080

// @f4 0x1403070b0
// BGSTerminal::MenuItem::GetResultType   bgsterminal.cpp:675
namespace f4m_1403070c0 {
struct FlagsHolder
{
    uint8_t unk00[0x22];
    uint8_t flags;   
};

int BGSTerminal_MenuItem_GetResultType(const FlagsHolder* holder)
{
    uint8_t flags = holder->flags;
    if (flags & 4)
        return 2;
    if (flags & 8)
        return 3;
    if (flags & 0x10)
        return 4;
    if (flags & 0x20)
        return 5;
    return -1;
}
}   // namespace f4m_1403070c0

// @f4 0x1403070f0
// BGSTerminal::MenuItem::ClearExistingResult   bgsterminal.cpp:690
namespace f4m_140307100 {
struct MemoryManager;
struct ManagedPayload
{
    virtual void Destroy(uint32_t flags);
};

struct TextPayload
{
    uintptr_t text;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);
void BSFixedStringCS_dtor(TextPayload* payload);

struct MessageValue
{
    unsigned char messageState[0x10];
    union
    {
        TextPayload* text;
        ManagedPayload* object;
        void* pointer;
    } data;
    uintptr_t auxiliary;
    uint16_t type;
    uint8_t ownership;

    void BGSTerminal_MenuItem_ClearExistingResult();
};

void MessageValue::BGSTerminal_MenuItem_ClearExistingResult()
{
    const uint8_t flags = ownership;
    if (flags & 8)
    {
        TextPayload* text = data.text;
        if (text)
        {
            BSFixedStringCS_dtor(text);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, text, false);
        }
        data.text = 0;
        return;
    }
    if (flags & 0x10)
    {
        ManagedPayload* object = data.object;
        if (object)
            object->Destroy(1);
        data.object = 0;
        return;
    }
    data.pointer = 0;
}
}   // namespace f4m_140307100

// @f4 0x1403071a0
// BGSTerminal::MenuItem::SetDisplayResult   bgsterminal.cpp:711
namespace f4m_1403071b0 {
extern void BGSTerminal_MenuItem_ClearExistingResult(void *storage);
// src: reasoned — replaces the stored pointer and selects value kind one.
uint8_t SetStoredPointerKindOne(void *storage, void *value) {
  BGSTerminal_MenuItem_ClearExistingResult(storage);
  uint8_t *data = static_cast<uint8_t *>(storage);
  uint8_t flags = data[0x22];
  *reinterpret_cast<void **>(data + 0x10) = value;
  flags = (flags & 0xC3) | 4;
  data[0x22] = flags;
  return flags;
}
}   // namespace f4m_1403071b0

// @f4 0x1403072b0
// BGSTerminal::MenuItem::SetDisplayResult   bgsterminal.cpp:766
namespace f4m_1403072c0 {
extern void BGSTerminal_MenuItem_ClearExistingResult(void *storage);
// src: reasoned — replaces the stored pointer and selects value kind eight.
uint8_t SetStoredPointerKindEight(void *storage, void *value) {
  BGSTerminal_MenuItem_ClearExistingResult(storage);
  uint8_t *data = static_cast<uint8_t *>(storage);
  uint8_t flags = data[0x22];
  *reinterpret_cast<void **>(data + 0x10) = value;
  flags = (flags & 0xC3) | 0x20;
  data[0x22] = flags;
  return flags;
}
}   // namespace f4m_1403072c0

// @f4 0x1403072f0
// BGSTerminal::MenuItem::LoadDisplayResultString   bgsterminal.cpp:778
namespace f4m_140307300 {
// Creates the object's 8-byte helper (+0x10), initialises it from the argument (BGSLocalizedString_LoadChunk) and updates the
// flag bits at +0x22 (bit 3 set; bit 2 and the 2-bit field at 4 cleared). Real name unknown.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct Helper140307300;
Helper140307300* BGSLocalizedString_ctor(Helper140307300* helper);   // Helper()

struct Helper140307300
{
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void BGSLocalizedString_LoadChunk(void* source);

    void* data;
};

struct Owner140307300
{
    void BGSTerminal_MenuItem_LoadDisplayResultString(void* source);

    char unk00[0x10];
    Helper140307300* helper;   // 10
    char unk18[0x22 - 0x18];
    uint8_t flag0 : 1;         // 22
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t hasHelper : 1;
    uint8_t mode : 2;
};

void Owner140307300::BGSTerminal_MenuItem_LoadDisplayResultString(void* source)
{
    void* block = Helper140307300::operator new(sizeof(Helper140307300));
    helper = block ? BGSLocalizedString_ctor((Helper140307300*)block) : 0;
    helper->BGSLocalizedString_LoadChunk(source);
    flag2 = 0;
    hasHelper = 1;
    mode = 0;
}
}   // namespace f4m_140307300

// @f4 0x140307370
// BGSTerminal::BGSTerminal   bgsterminal.cpp:83
namespace f4m_140307380 {
// addr: 0x140307380
// src: PC_PDB_2019 0x140307380
// src: RTTI class BGSTerminal (BGSTerminal::BGSTerminal, vftables)

void TESFurniture_ctor(void* self);   // TESFurniture::TESFurniture
void BSTArrayHeapAllocator_ctor(void* self);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);   // BSTArrayBase::BSTArrayBase
void BGSLocalizedString_ctor(void* self);   // BGSLocalizedString::BGSLocalizedString
void TESFurniture_InitializeData(void* self);   // TESFurniture::InitializeData

extern void* DAT_142c73f08[];   // BGSTerminal vftable (TESBoundAnimObject)
extern void* DAT_142c74248[];   // BGSTerminal vftable (TESFullName)
extern void* DAT_142c74298[];   // BGSTerminal vftable (BGSModelMaterialSwap)
extern void* DAT_142c742f8[];   // BGSTerminal vftable (BGSDestructibleObjectForm)
extern void* DAT_142c74338[];   // BGSTerminal vftable (BGSOpenCloseForm)
extern void* DAT_142c74368[];   // BGSTerminal vftable (BaseFormComponent)
extern void* DAT_142c743b0[];   // BGSTerminal vftable (IKeywordFormBase)
extern void* DAT_142c743d8[];   // BGSTerminal vftable (BGSPropertySheet)
extern void* DAT_142c74418[];   // BGSTerminal vftable (BGSForcedLocRefType)
extern void* DAT_142c74458[];   // BGSTerminal vftable (BGSNativeTerminalForm)

struct TESFurniture_140307380
{
    void** vftable;              // 000
    uint8_t pad008[0x12];
    uint8_t formType;            // 01A
    uint8_t pad01B[0x68 - 0x1B];
    void** fullNameVftable;      // 068
    uint8_t pad070[0x08];
    void** materialSwapVftable;  // 078
    uint8_t pad080[0x38];
    void** destructibleVftable;  // 0B8
    uint8_t pad0C0[0x08];
    void** openCloseVftable;     // 0C8
    void** keywordFormVftable;   // 0D0
    void** keywordBaseVftable;   // 0D8
    uint8_t pad0E0[0x10];
    void** propertySheetVftable; // 0F0
    uint8_t pad0F8[0x08];
    void** forcedLocVftable;     // 100
    uint8_t pad108[0x08];
    void** nativeTermVftable;    // 110
    uint8_t pad118[0x1A0 - 0x118];
};

struct TerminalArray_140307380
{
    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct BGSLocalizedString_140307380
{
    void Construct() { BGSLocalizedString_ctor(this); }

    void* data;
};

struct BGSTerminal_140307380 : TESFurniture_140307380
{
    BGSTerminal_140307380* BGSTerminal_ctor();

    TerminalArray_140307380 bodyText;          // 1A0
    TerminalArray_140307380 menuItems;         // 1B8
    BGSLocalizedString_140307380 headerText;   // 1D0
    BGSLocalizedString_140307380 welcomeText;  // 1D8
};

BGSTerminal_140307380* BGSTerminal_140307380::BGSTerminal_ctor()
{
    TESFurniture_ctor(this);
    vftable = DAT_142c73f08;
    fullNameVftable = DAT_142c74248;
    materialSwapVftable = DAT_142c74298;
    destructibleVftable = DAT_142c742f8;
    openCloseVftable = DAT_142c74338;
    keywordFormVftable = DAT_142c74368;
    keywordBaseVftable = DAT_142c743b0;
    propertySheetVftable = DAT_142c743d8;
    forcedLocVftable = DAT_142c74418;
    nativeTermVftable = DAT_142c74458;
    bodyText.Construct();
    menuItems.Construct();
    headerText.Construct();
    welcomeText.Construct();
    formType = 0x37;
    TESFurniture_InitializeData(this);
    return this;
}
}   // namespace f4m_140307380

// @f4 0x140307550
// BGSTerminal::InitializeData   bgsterminal.cpp:96
namespace f4m_140307560 {
void TESFurniture_InitializeData();

void BGSTerminal_InitializeData(void)
{
    TESFurniture_InitializeData();
    return;
}
}   // namespace f4m_140307560

// @f4 0x140307560
// BGSTerminal::ClearData   bgsterminal.cpp:107
namespace f4m_140307570 {
// src: PC_PDB_2019 (BSFixedStringCS: a case-sensitive pooled string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();

    void* pData;
};

// src: PC_PDB_2019 (TESCondition: the head of the condition item list)
class TESCondition
{
public:
    ~TESCondition() throw();

    void* pHead;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESFurniture: its data cleared before the terminal's)
class TESFurniture
{
public:
    virtual ~TESFurniture();

    void ClearData() throw();

    char cFurnitureData[0x1a0 - 0x08];
};

// src: PC_PDB_2019 (BGSTerminal: the body texts at 0x1a0, the menu items at 0x1b8)
class BGSTerminal : public TESFurniture
{
public:
    // src: PC_PDB_2019 (BGSTerminal::BodyText, 16 bytes)
    struct BodyText
    {
        BSFixedStringCS kText;      // 0x00
        TESCondition kConditions;   // 0x08
    };

    // src: PC_PDB_2019 (BGSTerminal::MenuItem, 40 bytes)
    struct MenuItem
    {
        ~MenuItem() { ClearExistingResult(); }

        void ClearExistingResult() throw();

        BSFixedStringCS kText;          // 0x00
        BSFixedStringCS kResponseText;  // 0x08
        char cItemData[0x18 - 0x10];
        TESCondition kConditions;       // 0x18
        void* pResult;                  // 0x20
    };

    virtual void ClearData();

    BSTArray<BodyText> kBodyTexts;      // 0x1a0
    BSTArray<MenuItem> kMenuItems;      // 0x1b8
};

// Clears the furniture data, then destroys the body texts and the menu items and frees both arrays.
// src: PC_PDB_2019 0x140307570
void BGSTerminal::ClearData()
{
    TESFurniture::ClearData();
    BSTArray<BodyText>& rTexts = kBodyTexts;
    if (rTexts.data)
    {
        BodyText* pText = static_cast<BodyText*>(rTexts.data);
        const uint32_t uiSize = rTexts.size;
        if (uiSize)
        {
            for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pText)
                pText->~BodyText();
        }
        rTexts.Deallocate();
        rTexts.size = 0;
    }
    BSTArray<MenuItem>& rItems = kMenuItems;
    if (rItems.data)
    {
        MenuItem* pItem = static_cast<MenuItem*>(rItems.data);
        const uint32_t uiSize = rItems.size;
        if (uiSize)
        {
            for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pItem)
                pItem->~MenuItem();
        }
        rItems.Deallocate();
        rItems.size = 0;
    }
}
}   // namespace f4m_140307570

// @f4 0x140307e30
// BGSTerminal::InitItemImpl   bgsterminal.cpp:118
namespace f4m_140307e40 {
struct Terminal_140307e40;

struct Entry_140307e40
{
    void* first;        // 0x00
    char condition[8];  // 0x08
};

struct Functor_140307e40
{
    Terminal_140307e40* self;
    void* a;
    int* b;
};

void TESFurniture_InitItemImpl(Terminal_140307e40* self) throw();
void TESCondition_InitItem(void* condition, Terminal_140307e40* owner) throw();
void BSTArray_ForEach(void* table, Functor_140307e40* functor) throw();
void SetDwordBitAt17CMask40000000(uint32_t* object, bool value) throw();
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

struct Terminal_140307e40
{
    virtual void Slot0();
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t flags;                 // 0x10
    char pad14[0x1a0 - 0x14];
    Entry_140307e40* entries;       // 0x1a0
    uint32_t capacity;              // 0x1a8
    uint32_t pad1ac;
    uint32_t count;                 // 0x1b0
    char pad1b4[4];
    char table[8];                  // 0x1b8

    bool IsDeleted() const { return (flags >> 3) & 1; }
    Entry_140307e40* begin() { return count == 0 ? 0 : entries; }
    Entry_140307e40* end() { return count == 0 ? 0 : entries + count; }
    void BGSTerminal_InitItemImpl();
};

void Terminal_140307e40::BGSTerminal_InitItemImpl()
{
    if (IsDeleted())
        return;
    TESFurniture_InitItemImpl(this);
    Entry_140307e40* it = begin();
    Entry_140307e40* last = end();
    for (; it != last; ++it)
        TESCondition_InitItem(it->condition, this);
    char local58[8];
    int local50 = 0;
    Functor_140307e40 functor = { this, local58, &local50 };
    BSTArray_ForEach(table, &functor);
    SetDwordBitAt17CMask40000000((uint32_t*)this, true);
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_140307e40

// @f4 0x140308040
// BGSTerminal::Show   bgsterminal.cpp:574
namespace f4m_140308050 {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void SendUIRefHandleMessage(void* self, int flag, void* ptr);
extern "C" void SendUITESFormMessage(void* self, int flag, void* ptr);

extern "C" void BGSTerminal_Show(void* self, void* arg)
{
    if (arg != nullptr) {
        void* out;
        void* result = TESObjectREFR_GetHandle(arg, &out);
        void* mgr = InterfaceStrings_QTerminalMenu();
        SendUIRefHandleMessage(mgr, 1, result);
        return;
    }
    void* mgr = InterfaceStrings_QTerminalMenu();
    SendUITESFormMessage(mgr, 1, self);
}
}   // namespace f4m_140308050

// @f4 0x1403080a0
// BGSTerminal::GetHackDifficultyLockLevel   bgsterminal.cpp:412
namespace f4m_1403080b0 {
// src: PDB 1.10.155
enum LOCK_LEVEL
{
    kLockLevel_Unlocked = -1,
    kLockLevel_Easy = 0,
    kLockLevel_Average = 1,
    kLockLevel_Hard = 2,
    kLockLevel_VeryHard = 3,
    kLockLevel_RequiresKey = 4,
    kLockLevel_Inaccessible = 5,
    kLockLevel_Terminal = 6,
    kLockLevel_Barred = 7,
    kLockLevel_Chained = 8
};

class TESObjectREFR;
class TESKey;

// src: PDB 1.10.155
struct REFR_LOCK
{
    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;

    // src: reasoned from the level adjustment
    bool IsLeveled() const
    {
        const unsigned int leveledFlagShift = 2;
        // Q14: Narrow the shifted flags before testing the leveled bit.
        const unsigned char difficultyFlags = static_cast<unsigned char>(
            static_cast<unsigned int>(cFlags) >> leveledFlagShift);
        return (difficultyFlags & 1) != 0;
    }

    unsigned int uiNumTries;

    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const; // src: PC_PDB_2019 0x1400b7d40
};

class TESObjectREFR
{
public:
    REFR_LOCK* GetLock() const; // src: PC_PDB_2019 0x14047fee0
    unsigned short GetCalcLevel(bool abAdjustLevel) const; // src: PC_PDB_2019 0x14047f570
};

class Actor
{
public:
    unsigned short GetLevel() const; // src: PC_PDB_2019 0x140d79e90
};

extern SettingT<GameSettingCollection> fHackLevelMult; // src: PC_PDB_2019 0x1436e29f8
extern Actor* pPlayer_f; // src: PDB 1.10.155 pPlayer

// src: PC_PDB_2019 0x1403080b0
class BGSTerminal
{
public:
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1403080b0
LOCK_LEVEL BGSTerminal::GetHackDifficultyLockLevel(TESObjectREFR* apRef)
{
    REFR_LOCK* lock = apRef->GetLock();
    int difficulty = kLockLevel_Unlocked;
    if (lock != nullptr)
    {
        difficulty = lock->GetLockLevel(apRef);
        if (lock->IsLeveled())
        {
            const unsigned short level = apRef ? apRef->GetCalcLevel(false) : pPlayer_f->GetLevel();
            const int maxDifficulty = kLockLevel_VeryHard;
            const int adjustment = static_cast<int>(static_cast<unsigned int>(
                fHackLevelMult.uValue.f * level));
            difficulty += adjustment;
            if (difficulty > maxDifficulty)
                difficulty = maxDifficulty;
        }
    }
    return static_cast<LOCK_LEVEL>(difficulty);
}
}   // namespace f4m_1403080b0

// @f4 0x140308140
// BGSTerminal::Activate   bgsterminal.cpp:455
namespace f4m_140308150 {
// src: BGSTerminal virtual slot 64 (Activate).

extern "C" const char DAT_142c4bb83[];

class FixedStringBuffer260
{
public:
    char buffer[0x108];
    const char* text;
    uint32_t length;

    FixedStringBuffer260() : text(0), length(0) {}
    const char* c_str() const { return text ? text : DAT_142c4bb83; }
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);

class ObjectRefHandle
{
public:
    uint32_t handle;
    ObjectRefHandle() {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
};

class ProcessLists_FUN_140e753a0
{
public:
    ObjectRefHandle GetHandle_FUN_140e753a0();
};

class NameHolder
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual const char* GetName();
};

class NamedForm
{
public:
    uint8_t pad00[0x68];
    NameHolder name;
};

class TerminalEntry
{
public:
    uint8_t pad00[8];
    NamedForm* form;
    uint8_t flags;
};

class MenuHolder
{
public:
    uint8_t pad00[0x18];
    void* menu;
};

class Actor_FUN_140308150
{
public:
    void* vtbl;
    uint8_t pad08[0x12c];
    uint32_t flags134;
    uint8_t pad138[0x300 - 0x138];
    void* process;

    void Notify() { typedef void (*Fn)(Actor_FUN_140308150*); ((Fn*)vtbl)[0x7c8 / 8](this); }
};

class PlayerData_FUN_140308150
{
public:
    uint8_t pad00[0x300];
    ProcessLists_FUN_140e753a0* lists;
    uint8_t pad308[0xbc0 - 0x308];
    uint32_t state;

    bool IsKnown_FUN_140eba4e0(void* p);
};

class BGSTerminal;

extern Actor_FUN_140308150* TESObjectREFR_pPlayerRefr;
extern PlayerData_FUN_140308150* pPlayer_f;
extern ObjectRefHandle BSUntypedPointerHandle_hNull;
extern void* DAT_1458ceb28;
extern void* DAT_1458cee98;
extern const char* DAT_14372ef48;
extern const char* DAT_143731a98;
extern const char* DAT_143731a80;
extern const char* DAT_143730b20;
extern const char* DAT_143731a68;

TerminalEntry* TESObjectREFR_GetLock(TESObjectREFR* ref);
MenuHolder* TESObjectREFR_GetExtraLock(TESObjectREFR* ref);
void SitWaitMenu_OnExitFurniture();
void BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& handle, TESObjectREFR*& out);
void PlayerCamera_StartFurnitureMode(void* manager, TESObjectREFR* ref);
bool BGSTerminal_IsTerminalRefInUse(TESObjectREFR* ref);
void SendHUDMessage_ShowHUDMessage(const char* text, const char* sound, bool a, bool b);
void AIProcess_ProcessGreet(void* process, Actor_FUN_140308150* actor, int a, int b, TESObjectREFR* target, void* c, bool d, bool e, bool f, bool g);
bool TESObjectREFR_IsAnOwner(TESObjectREFR* ref, Actor_FUN_140308150* actor, bool a, void* b);
int BGSTerminal_GetHackDifficultyLockLevel(BGSTerminal* terminal, TESObjectREFR* ref);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* out);
bool Actor_HasObjects(Actor_FUN_140308150* actor, NamedForm* form, void* a, int b, int c, uint32_t* out);
void REFR_LOCK_SetLocked(void* menu, void* a);
void TESObjectREFR_AddLockChange(TESObjectREFR* ref);
void BSStringT_Set(FixedStringBuffer260* out, const char* text, void* a);
bool GamePlayFormulas_CanHackGateCheck(int state);
bool TESObjectREFR_GetHasOwner(TESObjectREFR* ref);
int ProcessLists_RequestHighestDetectionLevelAgainstActor(void* a, PlayerData_FUN_140308150* b, uint32_t* out);
void* TESObjectREFR_GetOwner(TESObjectREFR* ref);
void Actor_TrespassAlarm(Actor_FUN_140308150* actor, TESObjectREFR* target, void* a, int b);
void TESFurniture_Activate(BGSTerminal* terminal, TESObjectREFR* target, Actor_FUN_140308150* actor, void* object, int count);

class BGSTerminal
{
public:
    bool Activate(TESObjectREFR* target, Actor_FUN_140308150* activator, void* object, int count);
};

bool BGSTerminal::Activate(TESObjectREFR* target, Actor_FUN_140308150* activator, void* object, int count)
{
    if (!activator)
        return false;

    bool result = true;
    TerminalEntry* entry = TESObjectREFR_GetLock(target);
    MenuHolder* holder = TESObjectREFR_GetExtraLock(target);
    uint32_t unused = 0;
    bool isPlayer = activator == TESObjectREFR_pPlayerRefr;

    if (activator->flags134 & 0xc0000)
    {
        if (isPlayer)
        {
            pPlayer_f->state = 0;
            SitWaitMenu_OnExitFurniture();
            ProcessLists_FUN_140e753a0* lists = pPlayer_f->lists;
            ObjectRefHandle handle(lists ? ObjectRefHandle(lists->GetHandle_FUN_140e753a0()) : ObjectRefHandle(BSUntypedPointerHandle_hNull));
            TESObjectREFR* refOut = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(handle, refOut);
            TESObjectREFR* ref = refOut;
            if (ref)
            {
                PlayerCamera_StartFurnitureMode(DAT_1458ceb28, ref);
                ref->handleRef.DecRef();
            }
        }
        activator->Notify();
    }
    else if (BGSTerminal_IsTerminalRefInUse(target))
    {
        if (isPlayer)
            SendHUDMessage_ShowHUDMessage(DAT_14372ef48, 0, true, true);
        result = false;
    }
    else
    {
        if (isPlayer)
            AIProcess_ProcessGreet(activator->process, activator, 7, 0x78, target, 0, false, false, false, false);

        if (entry && (entry->flags & 1) && (isPlayer || !TESObjectREFR_IsAnOwner(target, activator, true, 0)))
        {
            int state = BGSTerminal_GetHackDifficultyLockLevel(this, target);
            bool known;
            uint32_t tmp;
            PlayerData_FUN_140308150* data;
            if (isPlayer && (data = pPlayer_f)->IsKnown_FUN_140eba4e0(TESObjectREFR_GetHandle(target, &tmp)))
                known = true;
            else
                known = false;
            bool blocked = (unsigned)(state - 4) <= 1 || known;

            if (state != 5 && entry->form && Actor_HasObjects(activator, entry->form, 0, 1, 0, &unused))
            {
                if (holder)
                {
                    REFR_LOCK_SetLocked(holder->menu, 0);
                    TESObjectREFR_AddLockChange(target);
                }
            }
            else if (blocked)
            {
                if (isPlayer)
                {
                    if (state != 5)
                    {
                        FixedStringBuffer260 text;
                        if (known)
                            BSStringT_Set(&text, DAT_143731a98, 0);
                        else if (entry->form)
                        {
                            const char* format = DAT_143731a80;
                            FormatFixedString260(&text, format, entry->form->name.GetName());
                        }
                        else if (state == 4)
                            BSStringT_Set(&text, DAT_143730b20, 0);
                        SendHUDMessage_ShowHUDMessage(text.c_str(), 0, true, true);
                    }
                    result = false;
                }
            }
            else if (isPlayer && !GamePlayFormulas_CanHackGateCheck(state))
            {
                SendHUDMessage_ShowHUDMessage(DAT_143731a68, 0, true, true);
                result = false;
            }
        }

        uint32_t mode = 1;
        if (isPlayer && target && TESObjectREFR_GetHasOwner(target) && !TESObjectREFR_IsAnOwner(target, activator, true, 0) &&
            ProcessLists_RequestHighestDetectionLevelAgainstActor(DAT_1458cee98, pPlayer_f, &mode) > 0)
        {
            Actor_TrespassAlarm(activator, target, TESObjectREFR_GetOwner(target), -1);
        }

        if (result)
            TESFurniture_Activate(this, target, activator, object, count);
    }
    return result;
}
}   // namespace f4m_140308150

// @f4 0x140308570
// BGSTerminal::IsTerminalRefInUse   bgsterminal.cpp:433
namespace f4m_140308580 {
struct Object_140308580;
struct Object2_140308580;

Object_140308580* TESObjectREFR_GetLinkedRef(Object_140308580* reference, Object2_140308580* keyword);
bool TESObjectREFR_IsFurniture(Object_140308580* reference);
bool TESObjectREFR_HasFreeMarker(Object_140308580* reference, bool flag);

bool BGSTerminal_IsTerminalRefInUse(Object_140308580* reference)
{
    bool result = false;
    if (reference != 0)
    {
        Object_140308580* linked = TESObjectREFR_GetLinkedRef(reference, 0);
        if (linked != 0 && TESObjectREFR_IsFurniture(linked))
        {
            bool keep = TESObjectREFR_HasFreeMarker(linked, true);
            if (!keep)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140308580

// @f4 0x1403085f0
// BGSTerminal::SaveGame   bgsterminal.cpp:588
namespace f4m_140308600 {
extern "C" void TESObjectACTI_SaveGame(void* self, void* buffer);
// src: PC_PDB_2019 0x140308600
void BGSTerminal_SaveGame(void* self, void* buffer) { TESObjectACTI_SaveGame(self, buffer); }
}   // namespace f4m_140308600

// @f4 0x140308600
// BGSTerminal::LoadGame   bgsterminal.cpp:595
namespace f4m_140308610 {
void TESObjectACTI_LoadGame();

void BGSTerminal_LoadGame(void)
{
    TESObjectACTI_LoadGame();
    return;
}
}   // namespace f4m_140308610

// @f4 0x140308610
// BGSTerminal::Revert   bgsterminal.cpp:602
namespace f4m_140308620 {
void TESForm_Revert();

void BGSTerminal_Revert(void)
{
    TESForm_Revert();
    return;
}
}   // namespace f4m_140308620

// @f4 0x140308620
// <lambda_73e30e5414aea7ed5cd66b70b47832d8>::<lambda_73e30e5414aea7ed5cd66b70b47832d8>   aiprocess.h:1380
namespace f4m_140308630 {
void* lambda_73e30e54_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140308630

// @f4 0x140308630
// <lambda_73e30e5414aea7ed5cd66b70b47832d8>::operator()   aiprocess.h:1380
namespace f4m_140308640 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_73e30e54_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140308640

// @f4 0x140308660
// <lambda_a0639c8da4aa74dbf348aa107eba8b24>::operator()   aiprocess.h:1395
namespace f4m_140308670 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a0639c8d_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140308670

// @f4 0x140308680
// `anonymous namespace'::GetComponentsTERM   bgsterminal.cpp:63
namespace f4m_140308690 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140308690;

struct Object_140308690
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

int TESForm_GetFormComponentFromForm(Object_140308690*, int, int);

int GetComponentsTERM_f(Object_140308690* apArg1, int apArg2)
{
    if ((apArg1 != 0 && apArg1->m1a == 0x37) && apArg2 != 0x43534443)
    {
        return TESForm_GetFormComponentFromForm(apArg1, 0x2a, apArg2);
    }
    return 0;
}
}   // namespace f4m_140308690

// @f4 0x1403086c0
// <lambda_e5e91d2c6f8fe1e515a09ca3dd6ca651>::operator()   bgsterminal.cpp:126
namespace f4m_1403086d0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x08.  src: reasoned name
struct Holder {
    char unknown000[8];
    Member member;
};

void TESCondition_InitItem(Member* member, Item* item);

// Hands the captured item to the holder's member; always continues.
int lambda_e5e91d2c_op_call(Item* const* item, Holder* holder)
{
    TESCondition_InitItem(&holder->member, *item);
    return 1;
}
}   // namespace f4m_1403086d0

// @f4 0x140308710
// <lambda_9ea1470d9ccf2f44756de51cfb27c9c9>::operator()   bgsterminal.cpp:136
namespace f4m_140308720 {
uint64_t TESForm_InitItemTT(uint64_t, uint64_t, uint64_t);
void TESForm_InitItemTT_2(uint64_t, uint64_t, uint64_t);
void TESCondition_InitItem(uint64_t, uint64_t);

uint64_t lambda_9ea1470d_op_call(uint64_t *argument1,int64_t argument2)

{
  char value1;
  
  if ((*(uint8_t *)(argument2 + 0x22) & 4) != 0) {
    value1 = (char)(TESForm_InitItemTT((uint64_t)(argument2 + 0x10),(uint64_t)(argument1[1]),(uint64_t)(*argument1)));
    if (value1 == '\0') goto finish;
  }
  if ((*(uint8_t *)(argument2 + 0x22) & 0x20) != 0) {
    TESForm_InitItemTT_2((uint64_t)(argument2 + 0x10),(uint64_t)(argument1[1]),(uint64_t)(*argument1));
  }
finish:
  TESCondition_InitItem((uint64_t)(argument2 + 0x18),(uint64_t)(*argument1));
  *(int *)argument1[2] = *(int *)argument1[2] + 1;
  return 1;
}
}   // namespace f4m_140308720

// @f4 0x140308790
// <lambda_48f3c31a5f0be90bf96f140ba8d07a96>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403087a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_48f3c31a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403087a0

// @f4 0x140308810
// <lambda_22ab5b3934bcbb554c67d187b304e4ff>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140308820 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_22ab5b39_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140308820

// @f4 0x1403088c0
// <lambda_b93449dd7d6d997fe72761460e3418fc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403088d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b93449dd_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403088d0

// @f4 0x140308910
// <lambda_b93449dd7d6d997fe72761460e3418fc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140308920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b93449dd(ManagedObject* const& object)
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
}   // namespace f4m_140308920

// @f4 0x140308990
// <lambda_b1b2bf9861070a07ffc942ff75ae11f0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403089a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b1b2bf98_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403089a0

// @f4 0x1403089b0
// <lambda_b1b2bf9861070a07ffc942ff75ae11f0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403089c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b1b2bf98(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403089c0

// @f4 0x140308a00
// <lambda_328fe0add78b3ab8d9784b5ea6bd48c5>::operator()   aiprocess.h:1441
namespace f4m_140308a10 {
class TESForm;
class FormEntryArray;

struct FormEntry140308a10 {
    TESForm* form;
};

struct FormTypeCollector140308a10 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140308a10* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140308a10(FormTypeCollector140308a10* collector, const FormEntry140308a10& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140308a10

// @f4 0x140308a40
// <lambda_e71043594352c58d02b21b542f6d9644>::operator()   aiprocess.h:1453
namespace f4m_140308a50 {
void BSTArray_Add_2(void* apArg1);

int lambda_e7104359_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140308a50

// @f4 0x140308a80
// <lambda_9849c5b5bb87df158616034509c2909f>::operator()   aiprocess.h:1441
namespace f4m_140308a90 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_9849c5b5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140308a90

// @f4 0x140308ab0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::ForEach<<lambda_9ea1470d9ccf2f44756de51cfb27c9c9> >   bstarray.h:700
namespace f4m_140308ac0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aFormID);

    // Turns a form ID read from a file into a form pointer.  src: PC_PDB_2019 0x1400a6430 (template argument)
    template <class T>
    struct DefaultFormIDResolver
    {
        static T* Resolve(unsigned int aFormID)  // src: reasoned name
        {
            return dynamic_cast<T*>(GetFormByNumericID(aFormID));
        }
    };

    // Replaces the form ID stored in arpForm with the form it names; false when that form does not exist.
    // src: PC_PDB_2019 0x1400a6430 (TESObjectREFR instance)
    template <class T, class Resolver>
    static bool InitItemTT(T*& arpForm, unsigned int& aFormID, TESForm* apOwner)
    {
        aFormID = *reinterpret_cast<unsigned int*>(&arpForm);
        if (!aFormID || !apOwner) {
            return true;
        }
        AddCompileIndex(aFormID, apOwner->GetFile(-1));
        arpForm = Resolver::Resolve(aFormID);
        return arpForm != 0;
    }

    // src: PC_PDB_2019 0x1400a6390 (TESObjectREFR instance)
    template <class T>
    static bool InitItemT(T*& arpForm, unsigned int& aFormID, TESForm* apOwner)
    {
        return InitItemTT<T, DefaultFormIDResolver<T> >(arpForm, aFormID, apOwner);
    }
};

class BGSNote : public TESForm
{
public:
    virtual ~BGSNote();
};

class TESCondition
{
public:
    void InitItem(TESForm* apForm);

    void* head;
};

class BGSTerminal : public TESForm
{
public:
    virtual ~BGSTerminal();

    // One entry of a terminal menu (0x28 bytes).  src: PC_PDB_2019 0x140306f60 (copy constructor)
    class MenuItem
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        union {
            unsigned int formID;           // src: reasoned name
            BGSTerminal* submenu;          // src: reasoned name
            BGSNote* note;                 // src: reasoned name
        };
        TESCondition conditions;           // src: reasoned name
        uint16_t unk20;
        uint8_t flags;                     // src: reasoned name
        uint8_t unk23;
    };
};

// The values every menu item is resolved against.  src: reasoned name
struct MenuItemInitContext
{
    TESForm* owner;
    unsigned int* formID;
    unsigned int* count;
};

// The menu items of a terminal.  src: PC_PDB_2019 0x140309500 (AddUninitialized)
struct BGSTerminal_MenuItemArray
{
    // src: reasoned name
    BGSTerminal::MenuItem* begin() { return base.size == 0 ? 0 : static_cast<BGSTerminal::MenuItem*>(allocator.data); }
    // src: reasoned name
    BGSTerminal::MenuItem* end() { return base.size == 0 ? 0 : static_cast<BGSTerminal::MenuItem*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Resolves the submenu or note form ID of every menu item, then the item's conditions, counting the items.
uint32_t BSTArray_ForEach(BGSTerminal_MenuItemArray& aItems, MenuItemInitContext& aContext)
{
    BGSTerminal::MenuItem* item = aItems.begin();
    BGSTerminal::MenuItem* last = aItems.end();
    for (; item != last; ++item) {
        if (!(item->flags & 4) || TESForm::InitItemT(item->submenu, *aContext.formID, aContext.owner)) {
            if (item->flags & 0x20) {
                TESForm::InitItemT(item->note, *aContext.formID, aContext.owner);
            }
        }
        item->conditions.InitItem(aContext.owner);
        ++*aContext.count;
    }
    return 1;
}
}   // namespace f4m_140308ac0

// @f4 0x140308c00
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::ForEach<<lambda_e5e91d2c6f8fe1e515a09ca3dd6ca651> >   bstarray.h:700
namespace f4m_140308c10 {
struct Element
{
    uint8_t unknown000[0x8];
    uint8_t unknown008[0x8];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void TESCondition_InitItem(void* field, void* value);

uint32_t BSTArray_ForEach_2(ElementArray* array, void* const* source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        TESCondition_InitItem(element->unknown008, *source);
    return 1;
}
}   // namespace f4m_140308c10

// @f4 0x140308cc0
// TESForm::InitItemTT<BGSNote,TESForm::DefaultFormIDResolver<BGSNote> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSNote_DEFINED")
namespace f4m_140308cd0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSNote_DEFINED
#define F4_FORM_REFERENCE_BGSNote_DEFINED
class BGSNote : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<BGSNote>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSNote*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140308cd0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSNote_DEFINED")

// @f4 0x140308d40
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140308d50 {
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
}   // namespace f4m_140308d50

// @f4 0x140308d60
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140308d70 {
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
}   // namespace f4m_140308d70

// @f4 0x140308dc0
// ConcreteFormFactory<BGSTerminal,55>::ConcreteFormFactory<BGSTerminal,55>   tesform.h:206
namespace f4m_140308dd0 {
class TESForm;
class BGSTerminal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTerminal, 55>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(55, this);
}
}   // namespace f4m_140308dd0

// @f4 0x140308e30
// BGSTerminal::BodyTextItem::BodyTextItem   bgsterminal.h:74
namespace f4m_140308e40 {
// BGSTerminal_BodyTextItem_ctor_2: runs BGSLocalizedString_ctor on itself and TESCondition_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_140308e40 {
    uint64_t unk00;  // 00

    void TESCondition_ctor();
};

struct Object_140308e40 {
    uint64_t unk00;  // 00
    Part_140308e40 part;  // 08

    void BGSLocalizedString_ctor();
    Object_140308e40* BGSTerminal_BodyTextItem_ctor_2();
};

Object_140308e40* Object_140308e40::BGSTerminal_BodyTextItem_ctor_2()
{
    BGSLocalizedString_ctor();
    part.TESCondition_ctor();
    return this;
}
}   // namespace f4m_140308e40

// @f4 0x140308e50
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::~BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140308e60 {
void TESCondition_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        TESCondition_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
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
}   // namespace f4m_140308e60

// @f4 0x140308ec0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::~BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140308ed0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

void BGSTerminal_MenuItem_ClearExistingResult(void* element) throw();
void TESCondition_dtor(void* member) throw();
void BSFixedStringCS_dtor(void* member) throw();

struct Element_140308ed0
{
    ~Element_140308ed0() throw()
    {
        BGSTerminal_MenuItem_ClearExistingResult(this);
        TESCondition_dtor(&member18);
        BSFixedStringCS_dtor(&member08);
        BSFixedStringCS_dtor(&member00);
    }

    void* member00;         // 0x00
    void* member08;         // 0x08
    char pad10[8];
    char member18[0x10];    // 0x18
};

class Outer_FUN_140308ed0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Outer_FUN_140308ed0() throw();
};

Outer_FUN_140308ed0::~Outer_FUN_140308ed0() throw()
{
    Element_140308ed0* items = (Element_140308ed0*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                items->~Element_140308ed0();
                ++items;
                --n;
            } while (n != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140308ed0

// @f4 0x140308f80
// ConcreteFormFactory<BGSTerminal,55>::~ConcreteFormFactory<BGSTerminal,55>   tesform.h:207
namespace f4m_140308f90 {
class TESForm;
class BGSTerminal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(55);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140308f90

// @f4 0x140308fe0
// BGSTerminal::BodyTextItem::~BodyTextItem
namespace f4m_140308ff0 {
struct FixedString140308ff0 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString140308ff0* string);
// Destructor of the member at +8.
void TESCondition_dtor(void* member);

// A named entry: the name, then its data.
struct NamedEntry140308ff0 {
    FixedString140308ff0 name;  // 00
    char data[8];               // 08

    void BGSTerminal_BodyTextItem_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry140308ff0::BGSTerminal_BodyTextItem_dtor()
{
    TESCondition_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace f4m_140308ff0

// @f4 0x140309060
// TESForm::DefaultFormIDResolver<BGSNote>::operator()   tesform.h:1147
namespace f4m_140309070 {
// src: RTTI
class BGSNote : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSNote.
BGSNote* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSNote*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140309070

// @f4 0x140309100
// ConcreteFormFactory<BGSTerminal,55>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140309110 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTerminal;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTerminal, 55>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSTerminal, 55>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140309110
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140309170
// ConcreteObjectFormFactory<BGSTerminal,55,116,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140309180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTerminal;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTerminal, 55>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSTerminal, 55>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140309180
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403091e0
// BGSLocalizedString::`scalar deleting destructor'
namespace f4m_1403091f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFixedStringCS_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLocalizedString_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFixedStringCS_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403091f0

// @f4 0x140309240
// BGSTerminal::`scalar deleting destructor'
namespace f4m_140309250 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct Object
{
    void BGSTerminal_dtor();
    Object* BGSTerminal_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: runs the destructor and frees the block when bit 0 of the flags is set.
Object* Object::BGSTerminal_scalar_deleting_destructor(uint32_t flags)
{
    BGSTerminal_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140309250

// @f4 0x1403092a0
// BGSTerminal::BodyTextItem::`scalar deleting destructor'
namespace f4m_1403092b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* BGSTerminal_BodyTextItem_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TESCondition_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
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
}   // namespace f4m_1403092b0

// @f4 0x140309310
// BGSTerminal::MenuItem::`scalar deleting destructor'
namespace f4m_140309320 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x10];
};

struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member18 k18;
};
void BGSTerminal_MenuItem_ClearExistingResult(Object* apThis);
void TESCondition_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);

Object* BGSTerminal_MenuItem_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BGSTerminal_MenuItem_ClearExistingResult(apThis);
	TESCondition_dtor(&apThis->k18);
	BSFixedStringCS_dtor(&apThis->k8);
	BSFixedStringCS_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140309320

// @f4 0x140309380
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_140309390 {
struct Elem_140309390 {
    uint8_t m_o0[8];
    uint8_t m_o8[8];
};

struct S1_140309390 {
    Elem_140309390* m_o0;
    uint32_t m_o8;
    uint8_t m_oc[4];
    uint8_t m_o10;
};

struct BSTArrayAllocatorFunctor_140309390 {
    void* m_o0;
    void* m_o8;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BGSLocalizedString_ctor(void*);
extern void TESCondition_ctor(void*);

uint32_t BSTArray_Add_3(S1_140309390* a1) {
    BSTArrayAllocatorFunctor_140309390 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(&a1->m_o10, &functor, a1->m_o8, 0x10);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_140309390* e = &a1->m_o0[idx];
        if (e) {
            BGSLocalizedString_ctor(e);
            TESCondition_ctor(e->m_o8);
        }
    }
    return idx;
}
}   // namespace f4m_140309390

// @f4 0x140309410
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_140309420 {
extern "C" void BGSLocalizedString_ctor(void* object);
extern "C" void* TESCondition_ctor(void* object);

// The allocator functor's two vtables.  src: reasoned name
extern "C" char DAT_142c4a948[];
extern "C" char DAT_142c496c8[];

// One stored record: two strings, a link, a payload pointer and two flags.
// src: reasoned name
struct StoredRecord {
    void* first;       // +0x00
    void* second;      // +0x08
    void* payload;     // +0x10
    void* link;        // +0x18
    uint16_t form;     // +0x20
    uint8_t kind;      // +0x22
    char pad23[5];     // +0x23
};

// The heap-backed array of stored records.  src: reasoned name
struct RecordArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;                     // +0x00
    BSTArrayHeapAllocator* allocator; // +0x08
};

// Appends a default record and returns its index, or -1 when the array is full.
// src: reasoned name
uint32_t AddRecord(RecordArray* self)
{
    AllocatorFunctor functor;
    functor.allocator = &self->allocator;
    functor.vtable = DAT_142c4a948;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        self->allocator.capacity, sizeof(StoredRecord));
    functor.vtable = DAT_142c496c8;

    if (index != (uint32_t)-1) {
        StoredRecord* record = &reinterpret_cast<StoredRecord*>(self->allocator.data)[index];
        if (record != NULL) {
            BGSLocalizedString_ctor(&record->first);
            BGSLocalizedString_ctor(&record->second);
            TESCondition_ctor(&record->link);
            record->kind = 4;
            record->form = 0xffff;
            record->payload = NULL;
        }
    }

    return index;
}
}   // namespace f4m_140309420

// @f4 0x1403094b0
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403094c0 {
struct BGSTerminal_BodyTextItem;  // BGSTerminal::BodyTextItem

// BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>
struct BGSTerminal_BodyTextItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminal_BodyTextItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSTerminal::BodyTextItem) */);
}
}   // namespace f4m_1403094c0

// @f4 0x1403094f0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140309500 {
struct BGSTerminal_MenuItem;  // BGSTerminal::MenuItem

// BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>
struct BGSTerminal_MenuItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminal_MenuItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSTerminal::MenuItem) */);
}
}   // namespace f4m_140309500

// @f4 0x140309530
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140309540 {
void TESCondition_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        TESCondition_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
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
}   // namespace f4m_140309540

// @f4 0x1403095b0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403095c0 {
void BGSTerminal_MenuItem_ClearExistingResult(uint64_t);
void TESCondition_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_2(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BGSTerminal_MenuItem_ClearExistingResult((uint64_t)(value1));
        TESCondition_dtor((uint64_t)(value1 + 0x18));
        BSFixedStringCS_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x28;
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
}   // namespace f4m_1403095c0

// @f4 0x140309650
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140309660 {
class BGSLocalizedString {
    const char* data;
};
struct TESConditionItem;
class TESCondition {
    TESConditionItem* head;
};
extern void BGSLocalizedString_ctor(BGSLocalizedString* text) throw();
extern void TESCondition_ctor(TESCondition* conditions) throw();

class BGSTerminal {
public:
    class BodyTextItem {
        BGSLocalizedString itemText;
        TESCondition conditions;

    public:
        BodyTextItem() {
            BGSLocalizedString_ctor(&itemText);
            TESCondition_ctor(&conditions);
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140309660
void BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSTerminal::BodyTextItem Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++item)
        new (item) Item;
}
}   // namespace f4m_140309660

// @f4 0x1403096a0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1403096b0 {
struct KeyA {
    uint64_t unk00;
};

struct KeyB {
    uint64_t unk00;
};

struct Name {
    uint64_t unk00;
};

struct Slot {
    KeyA first;
    KeyB second;
    void* handle;
    Name name;
    uint16_t id;
    uint8_t kind;
};

struct SlotTable {
    Slot* slots;
};

void BGSLocalizedString_ctor(void* part) throw();
void TESCondition_ctor(Name* name) throw();

static inline void InitSlot(Slot* e)
{
    BGSLocalizedString_ctor(&e->first);
    BGSLocalizedString_ctor(&e->second);
    TESCondition_ctor(&e->name);
    e->id = 0xffff;
    e->kind = 4;
    e->handle = 0;
}
void BSTArray_ConstructDefaultItems(SlotTable* self, uint32_t first, uint32_t count)
{
    Slot* e = self->slots + first;
    if (count) {
        size_t n = count;
        do {
            if (e)
                InitSlot(e);
            ++e;
            --n;
        } while (n);
    }
}
}   // namespace f4m_1403096b0

// @f4 0x140309720
// ConcreteFormFactory<BGSTerminal,55>::Create   tesform.h:210
namespace f4m_140309730 {
class MemoryManager;
class BGSTerminal;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTerminal* BGSTerminal_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSTerminal* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSTerminal* ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x1e0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BGSTerminal_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140309730

// @f4 0x140309770
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140309780 {
struct KeyValuePair_140309780 { void* key; void* value; };
void TESCondition_dtor(void* value); void BSFixedStringCS_dtor(void* key);
struct KeyValuePairArray_140309780 { KeyValuePair_140309780* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyValuePairArray_140309780::DestroyRange(uint32_t index, uint32_t count) { KeyValuePair_140309780* p = data + index; for (uint32_t i = 0; i < count; i++) { TESCondition_dtor(&p[i].value); BSFixedStringCS_dtor(&p[i].key); } }
}   // namespace f4m_140309780

// @f4 0x1403097c0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403097d0 {
void BGSTerminal_MenuItem_ClearExistingResult(void* element);
void TESCondition_dtor(void* member);
void BSFixedStringCS_dtor(void* member);

struct Element40_1403097d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ElementTable_1403097d0
{
    Element40_1403097d0* items;
};

void BSTArray_DestructItems(ElementTable_1403097d0* table, uint32_t index, uint32_t count)
{
    Element40_1403097d0* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BGSTerminal_MenuItem_ClearExistingResult(item);
        TESCondition_dtor(&item->unk18);
        BSFixedStringCS_dtor(&item->unk08);
        BSFixedStringCS_dtor(item);
        ++item;
    }
}
}   // namespace f4m_1403097d0

// @f4 0x140309830
// ConcreteFormFactory<BGSTerminal,55>::GetFormID   tesform.h:219
namespace f4m_140309840 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTerminal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTerminalFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x37);
}
}   // namespace f4m_140309840

// @f4 0x140309840
// ConcreteFormFactory<BGSTerminal,55>::GetFormName   tesform.h:215
namespace f4m_140309850 {
class BGSTerminal;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)> {
public:
    virtual const char* ConcreteFormFactory_GetFormName() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)>::ConcreteFormFactory_GetFormName() const
{
    return name;
}
}   // namespace f4m_140309850

// @f4 0x140309850
// BGSTerminal::MenuItem::GetHolotape   bgsterminal.h:149
namespace f4m_140309860 {
// Reasoned: the object at 0x10 when flag 0x20 of the byte at 0x22 is set, else NULL.
struct FUN_140309860_Object
{
    void* BGSTerminal_MenuItem_GetHolotape() const;

    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint8_t unk18[0xa];
    uint8_t flags;  // 0x22
};

void* FUN_140309860_Object::BGSTerminal_MenuItem_GetHolotape() const
{
    if (flags & 0x20)
        return object;
    return NULL;
}
}   // namespace f4m_140309860

// @f4 0x140309860
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_140309870 {
struct FUN_140309870_Entry
{
    uint8_t data[0x10];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_140309870_Array
{
    FUN_140309870_Entry* BSTArray_GetLast();

    FUN_140309870_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

FUN_140309870_Entry* FUN_140309870_Array::BSTArray_GetLast()
{
    return &data[size - 1];
}
}   // namespace f4m_140309870

// @f4 0x140309870
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_140309880 {
struct FUN_140309880_Entry
{
    uint8_t data[0x28];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_140309880_Array
{
    FUN_140309880_Entry* BSTArray_GetLast_2();

    FUN_140309880_Entry* data;     // 0x00
    uint64_t             capacity; // 0x08
    uint32_t             size;     // 0x10
};

FUN_140309880_Entry* FUN_140309880_Array::BSTArray_GetLast_2()
{
    return &data[size - 1];
}
}   // namespace f4m_140309880

// @f4 0x140309890
// ConcreteObjectFormFactory<BGSTerminal,55,116,3>::GetObjectCategory   tesform.h:235
namespace f4m_1403098a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTerminal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTerminalFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_1403098a0

// @f4 0x1403098a0
// ConcreteObjectFormFactory<BGSTerminal,55,116,3>::GetObjectName   tesform.h:233
namespace f4m_1403098b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403098b0

// @f4 0x1403098b0
// ConcreteObjectFormFactory<BGSTerminal,55,116,3>::GetObjectType   tesform.h:234
namespace f4m_1403098c0 {
class BGSTerminal;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 116;
}
}   // namespace f4m_1403098c0

// @f4 0x1403098c0
// BGSTerminal::MenuItem::GetSubMenu   bgsterminal.h:137
namespace f4m_1403098d0 {
// Reasoned: the object at 0x10 when flag 4 of the byte at 0x22 is set, else NULL.
struct FUN_1403098d0_Object
{
    void* BGSTerminal_MenuItem_GetSubMenu() const;

    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint8_t unk18[0xa];
    uint8_t flags;  // 0x22
};

void* FUN_1403098d0_Object::BGSTerminal_MenuItem_GetSubMenu() const
{
    if (flags & 4)
        return object;
    return NULL;
}
}   // namespace f4m_1403098d0

// @f4 0x1403098d0
// BGSTerminal::MenuItem::IsFlagSet   bgsterminal.h:117
namespace f4m_1403098e0 {
// Reasoned: tests one bit of the flag byte at 0x22.
struct FUN_1403098e0_Object
{
    bool BGSTerminal_MenuItem_IsFlagSet(uint32_t bit) const;

    uint8_t unk00[0x22];
    uint8_t flags; // 0x22
};

bool FUN_1403098e0_Object::BGSTerminal_MenuItem_IsFlagSet(uint32_t bit) const
{
    return (flags & (1 << bit)) ? true : false;
}
}   // namespace f4m_1403098e0

// @f4 0x1403098f0
// REFR_LOCK::IsLocked   extradataobjects.h:362
namespace f4m_140309900 {
// Object this getter reads; only the flags byte at 0x10 is known.
struct UnkObj309900 {
    uint64_t unk00;
    uint64_t unk08;
    char unk10;
};

// Returns bit 0 of the flags byte.
int REFR_LOCK_IsLocked(UnkObj309900* obj) {
    return obj->unk10 & 1;
}
}   // namespace f4m_140309900

// @f4 0x140309900
// ActorState::QInteractingState   actorstate.h:145
namespace f4m_140309910 {
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t ActorState_QInteractingState() const;
};

// The 2-bit field at bit 18.
uint32_t Flags::ActorState_QInteractingState() const
{
    return (bits >> 18) & 3;
}
}   // namespace f4m_140309910

// @f4 0x140309910
// REFR_LOCK::QLeveled   extradataobjects.h:367
namespace f4m_140309920 {
// Reasoned: bit 2 of the signed flag byte at 0x10.
struct FUN_140309920_Object
{
    int32_t REFR_LOCK_QLeveled() const;

    uint8_t unk00[0x10];
    char    flags; // 0x10
};

int32_t FUN_140309920_Object::REFR_LOCK_QLeveled() const
{
    return ((uint32_t)flags & 4) >> 2;
}
}   // namespace f4m_140309920

// @f4 0x140309920
// BGSTerminal::MenuItem::QResultIsHolotape   bgsterminal.h:134
namespace f4m_140309930 {
struct Object_140309930
{
    uint32_t BGSTerminal_MenuItem_QResultIsHolotape() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 5; // 0x22
    uint8_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object_140309930::BGSTerminal_MenuItem_QResultIsHolotape() const
{
    return flag;
}
}   // namespace f4m_140309930

// @f4 0x140309930
// BGSTerminal::MenuItem::QResultIsImage   bgsterminal.h:133
namespace f4m_140309940 {
struct Object_140309940
{
    uint32_t BGSTerminal_MenuItem_QResultIsImage() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 4; // 0x22
    uint8_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object_140309940::BGSTerminal_MenuItem_QResultIsImage() const
{
    return flag;
}
}   // namespace f4m_140309940

// @f4 0x140309940
// BGSTerminal::MenuItem::QResultIsSubmenu   bgsterminal.h:131
namespace f4m_140309950 {
struct Object_140309950
{
    uint32_t BGSTerminal_MenuItem_QResultIsSubmenu() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 2; // 0x22
    uint8_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_140309950::BGSTerminal_MenuItem_QResultIsSubmenu() const
{
    return flag;
}
}   // namespace f4m_140309950

// @f4 0x140309950
// BGSTerminal::MenuItem::QResultIsText   bgsterminal.h:132
namespace f4m_140309960 {
struct Object_140309960
{
    uint32_t BGSTerminal_MenuItem_QResultIsText() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 3; // 0x22
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_140309960::BGSTerminal_MenuItem_QResultIsText() const
{
    return flag;
}
}   // namespace f4m_140309960

// @f4 0x140309960
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140309970 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140309970

// @f4 0x1403099a0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403099b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_1403099b0

// @f4 0x1429c2ad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c2ae0 {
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
}   // namespace f4m_1429c2ae0

// @f4 0x1429c2b00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c2b10 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c2b10

// @f4 0x1429c2b10
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_1429c2b20 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c2b20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429c2b20

// @f4 0x1429c2b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c2b70 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c2b70

// @f4 0x1429c2b70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c2b80 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c2b80

// @f4 0x1429c2b80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c2b90 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c2b90

// @f4 0x1429c2b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c2ba0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c2ba0

// @f4 0x1429c2ba0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c2bb0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c2bb0

// @f4 0x1429c2bc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c2bd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c2bd0

// @f4 0x1429c2be0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c2bf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c2bf0

// @f4 0x1429c2bf0
// `anonymous namespace'::`dynamic initializer for 'TERMregister''   bgsterminal.cpp:78
namespace f4m_1429c2c00 {
extern unsigned char DAT_1458e31c4[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTERM_f();

void init_TERMregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e31c4, 0x37, GetComponentsTERM_f);
}
}   // namespace f4m_1429c2c00

// @f4 0x1429c2c10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c2c20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c2c20

// @f4 0x1429c2ca0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c2cb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c2cb0

// @f4 0x1429c2cc0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c2cd0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c2cd0

// @f4 0x1429c2ce0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c2cf0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c2cf0

// @f4 0x1429c2d00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c2d10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c2d10

// @f4 0x1429c2e40
// `anonymous namespace'::`dynamic initializer for 'sTreeFactory''   bgsterminal.cpp:56
namespace f4m_1429c2e50 {
extern void* sTreeFactory_f;
extern void* DAT_142c74598[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sTreeFactory();
int atexit_f(void (*apFunc)());

void init_sTreeFactory()
{
	IFormFactory_RegisterFormFactory(0x37, &sTreeFactory_f);
	sTreeFactory_f = DAT_142c74598;
	atexit_f(destroy_sTreeFactory);
}
}   // namespace f4m_1429c2e50

// @f4 0x1429c2e70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c2e80 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e31e4;
extern "C" float DAT_1458e31e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e31e4 = v;
    DAT_1458e31e8 = v;
}
}   // namespace f4m_1429c2e80

// @f4 0x1429c2ea0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c2eb0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e31d4;
extern "C" float DAT_1458e31d8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e31d4 = v;
    DAT_1458e31d8 = v;
}
}   // namespace f4m_1429c2eb0

// @f4 0x142b637f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b63800 {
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
void DestroyNiPtrArray_142b63800() {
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
}   // namespace f4m_142b63800

// @f4 0x142b63850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b63860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b63860

// @f4 0x142b63860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b63870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b63870

// @f4 0x142b63870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b63880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b63880

// @f4 0x142b63880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b63890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b63890

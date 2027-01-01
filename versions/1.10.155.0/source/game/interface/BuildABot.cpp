#include "f4_common.h"
#include <windows.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include "BSTArray_inst.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <string.h>
#include <utility>

// @f4 0x1409e6d60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409e6d70 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e6d70

// @f4 0x1409e6db0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409e6dc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409e6dc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409e6dc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409e6dc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409e6dc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409e6dc0** item)
{
    EntryManager1409e6dc0* manager = DAT_1458cd0a0;
    Entry1409e6dc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409e6dc0

// @f4 0x1409e6e00
// BuildABot::QEnabled   buildabot.cpp:559
namespace f4m_1409e6e10 {
extern uint8_t BuildABot_bEnabled;

uint32_t BuildABot_QEnabled()
{
    return BuildABot_bEnabled;
}
}   // namespace f4m_1409e6e10

// @f4 0x1409e7940
// BuildABot::SetBuildRobot   buildabot.cpp:547
namespace f4m_1409e7950 {
extern uint32_t BuildABot_hBuildRobot;  // the stored value

// src: reasoned name. Stores the value in BuildABot_hBuildRobot.
void BuildABot_SetBuildRobot(const uint32_t* value)
{
    BuildABot_hBuildRobot = *value;
}
}   // namespace f4m_1409e7950

// @f4 0x1409e7950
// BuildABot::HasBuildRobot   buildabot.cpp:549
namespace f4m_1409e7960 {
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int BSUntypedPointerHandle_hNull;
    extern int BuildABot_hBuildRobot;
}

bool BuildABot_HasBuildRobot()
{
    return BuildABot_hBuildRobot != BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1409e7960

// @f4 0x1409e7970
// BuildABot::QBuildRobot   buildabot.cpp:548
namespace f4m_1409e7980 {
// src: reasoned name. The fields this function touches.
struct Record_1409e7980 {
    uint32_t value;  // 0
};

extern uint32_t BuildABot_hBuildRobot;  // the default value

// src: reasoned name. Takes the default value from BuildABot_hBuildRobot and returns the record (a constructor, written out).
Record_1409e7980* BuildABot_QBuildRobot(Record_1409e7980* record)
{
    record->value = BuildABot_hBuildRobot;
    return record;
}
}   // namespace f4m_1409e7980

// @f4 0x1409e7ea0
// BuildABot::HandleActorCastPermanentMagicEvent   buildabot.cpp:2596
namespace f4m_1409e7eb0 {
extern bool BuildABot_QueuedPreviewMod;      // set while the tracked id is not the current one
extern uint32_t BuildABot_hBuildRobot;  // the tracked id

// src: reasoned name. Clears the flag when the given id is the tracked one; otherwise leaves it as it is.
void BuildABot_HandleActorCastPermanentMagicEvent(const uint32_t* id)
{
    BuildABot_QueuedPreviewMod = *id == BuildABot_hBuildRobot ? false : BuildABot_QueuedPreviewMod;
}
}   // namespace f4m_1409e7eb0

// @f4 0x1409e7ed0
// BuildABot::InputHandler::InputHandler   buildabot.cpp:1400
namespace f4m_1409e7ee0 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	void** pVtable10;
	unsigned char u18;
	char pad19[0x7];
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142d11c98[];
extern void* DAT_142d11ca8[];

Object* BuildABot_InputHandler_ctor(Object* apThis)
{
	apThis->u8 = 0xffffffff;
	apThis->u18 = 1;
	apThis->pVtable = DAT_142d11c98;
	apThis->u20 = 0;
	apThis->pVtable10 = DAT_142d11ca8;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_1409e7ee0

// @f4 0x1409e7f10
// BuildABot::InputHandler::~InputHandler   buildabot.cpp:1403
namespace f4m_1409e7f20 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};
extern void* DAT_142d11c98[];
extern void* DAT_142c5fba8[];

void BuildABot_InputHandler_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d11c98;
	apThis->pVtable10 = DAT_142c5fba8;
}
}   // namespace f4m_1409e7f20

// @f4 0x1409e7f30
// BuildABot::InputHandler::ShouldHandleEvent   buildabot.cpp:1408
namespace f4m_1409e7f40 {
class BSFixedString {
public:
	bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }
	void* pData;
};

class ControlMap {
public:
	char pad000[0x140];
	unsigned char ucTextEntryCount;   // 0x140 (name guessed)

	bool GetTextEntryActive() const { return ucTextEntryCount > 0; }
};

extern ControlMap* DAT_1459da210; // ControlMap::pinstanceS

enum INPUT_DEVICE {};
enum INPUT_EVENT_TYPE { BUTTON_EVENT = 0 };

class InputEvent {
public:
	virtual ~InputEvent();
	INPUT_DEVICE eDevice;          // 0x08
	int _DeviceID;                 // 0x0c
	INPUT_EVENT_TYPE eEventType;   // 0x10
	InputEvent* pNext;             // 0x18
	unsigned int uiTimeCode;       // 0x20
	int eHandled;                  // 0x24
};

class IDEvent : public InputEvent {
public:
	BSFixedString strUserEvent;    // 0x28
};

namespace UserEvents {
	const BSFixedString& QLShoulder();
	const BSFixedString& QLTrigger();
	const BSFixedString& QRTrigger();
	const BSFixedString& QRotateLeft();
	const BSFixedString& QRotateRight();
}

class BSInputEventSingleUser {
public:
	virtual ~BSInputEventSingleUser();
	virtual bool ShouldHandleEvent(const InputEvent* apEvent);
	char pad08[0x18];
};

namespace BuildABot {
	struct InputHandler : BSInputEventSingleUser {
		float fTimeDelta;
		bool bMouseRotation;

		virtual bool ShouldHandleEvent(const InputEvent* apEvent);
	};

	// src: PC_PDB_2019 0x1409e7f40
	bool InputHandler::ShouldHandleEvent(const InputEvent* apEvent)
	{
		if (!DAT_1459da210->GetTextEntryActive() && apEvent->eEventType == BUTTON_EVENT) {
			const BSFixedString& strUserEvent = static_cast<const IDEvent*>(apEvent)->strUserEvent;
			if (strUserEvent == UserEvents::QLShoulder()
				|| strUserEvent == UserEvents::QLTrigger()
				|| strUserEvent == UserEvents::QRTrigger()
				|| strUserEvent == UserEvents::QRotateLeft()
				|| strUserEvent == UserEvents::QRotateRight())
				return true;
		}
		return false;
	}
}
}   // namespace f4m_1409e7f40

// @f4 0x1409e8200
// BuildABot::InputHandler::HandleEvent   buildabot.cpp:1450
namespace f4m_1409e8210 {
// src: PC_PDB_2019 0x1409e8210

class MouseMoveEvent {
public:
    uint8_t pad0[0x38];
    int iMouseInputX;
    int iMouseInputY;
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x98];
    float fAngleZ;

    void SetAngleOnReferenceZ(float a) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
    }
}

struct RefrHandle { unsigned int m_bits; };

extern "C" {
    bool BSPointerHandleManagerInterface_GetSmartPointer(RefrHandle const* aHandle, NiPointer<TESObjectREFR>& aOut);
    extern RefrHandle BuildABot_hBuildRobot;
    extern float DAT_143759b28;
}

class BSInputEventSingleUser {
public:
    virtual ~BSInputEventSingleUser();
    virtual void vfn_08();
};

namespace BuildABot {
class InputHandler : public BSInputEventSingleUser {
public:
    uint8_t pad0[0x8];
    float fTimeDelta;
    bool bMouseRotation;

    virtual void HandleEvent(MouseMoveEvent const* apEvent) throw();
};

// src: PC_PDB_2019 0x1409e8210
void InputHandler::HandleEvent(MouseMoveEvent const* apEvent) throw()
{
    if (!bMouseRotation)
        return;

    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface_GetSmartPointer(&BuildABot_hBuildRobot, sprobot);

    TESObjectREFR* refr = sprobot.m_pObject;
    if (refr) {
        float angle = DAT_143759b28 * fTimeDelta * (float)apEvent->iMouseInputX + refr->fAngleZ;
        refr->SetAngleOnReferenceZ(angle);
        ((void (*)(TESObjectREFR*, bool))(*(void***)refr)[0x50])(refr, true);
        releaseRefr(refr);
    }
}
}
}   // namespace f4m_1409e8210

// @f4 0x1409e82b0
// BuildABot::ModTreeNode::BuildModTree   buildabot.cpp:316
namespace f4m_1409e82c0 {
// 0x1409e82c0

struct Elem16 {
    uint64_t a;
    uint64_t b;
};

struct Visitor1 {
    void** out;
};

struct Visitor2 {
    void** out;
    bool* changed;
};

extern "C" uint32_t lambda_c0f20f60_op_call(Visitor1* v, const Elem16* e);
extern "C" uint32_t lambda_83eccdfc_op_call(Visitor2* v, const Elem16* e);

struct Container {
    void* pad0;
    Elem16* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    __forceinline const Elem16* begin() const { return size == 0 ? nullptr : data; }
    __forceinline const Elem16* end() const { return size == 0 ? nullptr : data + size; }

    template <class Fn>
    void Visit(Fn& fn) const {
        for (const Elem16* it = begin(), *e = end(); it != e; ++it) {
            if (fn(it) != 1) break;
        }
    }
};

struct F1 { Visitor1 v; uint32_t operator()(const Elem16* e) { return lambda_c0f20f60_op_call(&v, e); } };
struct F2 { Visitor2 v; uint32_t operator()(const Elem16* e) { return lambda_83eccdfc_op_call(&v, e); } };

extern "C" void* BuildABot_ModTreeNode_BuildModTree(const Container* self) {
    void* result = nullptr;
    {
        Visitor1 v1 = { &result };
        for (const Elem16* it = self->begin(), *end = self->end(); it != end; ++it) {
            if (lambda_c0f20f60_op_call(&v1, it) != 1) break;
        }
    }
    if (result) {
        bool changed;
        Visitor2 v2 = { &result, &changed };
        do {
            changed = false;
            for (const Elem16* it = self->begin(), *end = self->end(); it != end; ++it) {
                if (lambda_83eccdfc_op_call(&v2, it) != 1) break;
            }
        } while (changed);
    }
    return result;
}
}   // namespace f4m_1409e82c0

// @f4 0x1409e83c0
// BuildABot::ModTreeNode::AddNodesFor3DConnectPoints   buildabot.cpp:232
namespace f4m_1409e83d0 {
struct Local_1409e83d0
{
    char base[8];                   // 0x00 (initialised by BSTObjectArenaScrapAllocBase_ctor)
    void* head;                     // 0x08
    void** self;                    // 0x10
    void* pad18;                    // 0x18
    __m128i zero;                   // 0x20
    uint64_t tail;                  // 0x30
    uint32_t count;                 // 0x38
};

struct Wrapper_1409e83d0
{
    Local_1409e83d0* local;
};

struct Callback_1409e83d0
{
    void* owner;
    uint8_t* result;
};

void BSTObjectArenaScrapAllocBase_ctor(Local_1409e83d0* local);
void BSVisit_TraverseScenegraphGeometries(void* source, Wrapper_1409e83d0* wrapper);
void BSTObjectArena_ForEach(Local_1409e83d0* local, Callback_1409e83d0* callback);
void BSTObjectArena_dtor(Local_1409e83d0* local);

uint8_t BuildABot_ModTreeNode_AddNodesFor3DConnectPoints(void* owner, void* source)
{
    uint8_t result = 0;
    Local_1409e83d0 local;
    BSTObjectArenaScrapAllocBase_ctor(&local);
    local.head = 0;
    local.self = &local.head;
    local.pad18 = 0;
    local.zero = _mm_setzero_si128();
    local.tail = 0;
    local.count = 0;
    Wrapper_1409e83d0 wrapper;
    wrapper.local = &local;
    BSVisit_TraverseScenegraphGeometries(source, &wrapper);
    Callback_1409e83d0 callback;
    callback.owner = owner;
    callback.result = &result;
    BSTObjectArena_ForEach(&local, &callback);
    uint8_t r = result;
    BSTObjectArena_dtor(&local);
    return r;
}
}   // namespace f4m_1409e83d0

// @f4 0x1409e8480
// BuildABot::ModTreeNode::SetSelectedMod   buildabot.cpp:214
namespace f4m_1409e8490 {
struct SelectableEntry_1409e8490 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t selectedIndex;
};

void ClearArray_f(void* selectionSlot, uint8_t notify);
void BuildABot_ModTreeNode_RebuildChildArray(SelectableEntry_1409e8490* entry);

void BuildABot_ModTreeNode_SetSelectedMod(SelectableEntry_1409e8490* entry, void* target)
{
    uint32_t found = 0xffffffff;
    uint32_t count = entry->count;
    uint32_t i = 0;
    while (i < count) {
        if (found != 0xffffffff)
            break;
        if (entry->items[i] == target) {
            found = i;
        }
        ++i;
    }
    if (found == 0xffffffff)
        return;
    if (found == entry->selectedIndex)
        return;

    entry->selectedIndex = found;
    ClearArray_f(&entry->unk08, 1);

    if (entry->items[entry->selectedIndex] != 0)
        return BuildABot_ModTreeNode_RebuildChildArray(entry);
}
}   // namespace f4m_1409e8490

// @f4 0x1409e8500
// BuildABot::ModTreeNode::RemoveModsWithoutRecipes   buildabot.cpp:435
namespace f4m_1409e8510 {
namespace BGSMod { namespace Attachment {
class Mod : public TESForm {};
}}

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm*);
};

namespace BSStringPool { class Entry; }
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return GetData()[index]; }

    void Remove(uint32_t index, uint32_t count) {
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

template<class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>&, bool);

template<class T, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& array, const Value& value) {
    uint32_t index = UINT32_MAX;
    for (uint32_t i = 0; i < array.QSize() && index == UINT32_MAX; ++i) {
        if (array[i] == value)
            index = i;
    }
    return index;
}

class BGSKeyword;
class BuildABot {
public:
    class ModTreeNode;
};

class BuildABot::ModTreeNode {
public:
    bool RemoveModsWithoutRecipes();

    void SetSelectedMod(const BGSMod::Attachment::Mod* mod) {
        uint32_t index = Find(AvailableModA, mod);
        if (index != UINT32_MAX && index != SelectedModIdx) {
            SelectedModIdx = index;
            ClearArray(ChildrenA, true);
            if (AvailableModA[SelectedModIdx])
                RebuildChildArray();
        }
    }

private:
    void RebuildChildArray();

    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
};

// src: PC_PDB_2019 0x1409e8510
bool BuildABot::ModTreeNode::RemoveModsWithoutRecipes()
{
    bool removed = false;
    for (int i = AvailableModA.QSize() - 1; i >= 0; --i) {
        if (AvailableModA[i] && !BGSConstructibleObject::FindRecipe(AvailableModA[i])) {
            AvailableModA.Remove(i, 1);
            removed = true;
        }
    }
    if (removed) {
        if (AvailableModA.QSize())
            SetSelectedMod(AvailableModA[0]);
        else
            SelectedModIdx = 0;
    }
    return removed;
}
}   // namespace f4m_1409e8510

// @f4 0x1409e8630
// BuildABot::ModTreeNode::ModTreeNode   buildabot.cpp:155
namespace f4m_1409e8640 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;  // TESDataHandler singleton

namespace BGSMod { namespace Attachment { class Mod; } }

// src: PC_PDB_2019 (class BGSKeyword)
class BGSKeyword
{
public:
    const char* GetDisplayName() const;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator) throw();  // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* apBase) throw();                // BSTArrayBase()

// TESDataHandler::ForEachFormOfType with this file's lambda (inlined body).  src: reasoned name
namespace BuildABot { class ModTreeNode; }

// The captures of the constructor's lambda that collects the mods for one attach point.  src: reasoned name
struct ModTreeNodeAddModsFunctor
{
    const BGSKeyword* pKeyword;
    unsigned char* pIdx;
    BuildABot::ModTreeNode* pNode;
};

void TESDataHandler_ForEachFormOfType(TESDataHandler* apHandler, int aeFormType, ModTreeNodeAddModsFunctor& arFunctor) throw();

// A BSTArray<T, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout), BSTArray.h parts
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    unsigned int PushBack(const T& aValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != (unsigned int)-1) {
            T* pSlot = (T*)allocator.data + index;
            if (pSlot) {
                *pSlot = aValue;
            }
        }
        return index;
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

namespace BuildABot
{
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aIdx);

    // src: PC_PDB_2019 (class BuildABot::ModTreeNode, 80 bytes)
    class ModTreeNode
    {
    private:
        ModTreeNode(ModTreeNode& arParent, const BGSKeyword& arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry);

    public:
        BSFixedString Name;                                  // 00
        HeapArray<ModTreeNode*> ChildrenA;                   // 08
        HeapArray<const BGSMod::Attachment::Mod*> AvailableModA;  // 20
        ModTreeNode* pParent;                                // 38
        const BGSKeyword* pKeyword;                          // 40
        unsigned int SelectedModIdx;                         // 48
        unsigned char ucIndex;                               // 4c
    };

    // src: PC_PDB_2019 0x1409e8640
    ModTreeNode::ModTreeNode(ModTreeNode& arParent, const BGSKeyword& arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry) :
        Name(arKeyword.GetDisplayName()),
        pParent(&arParent),
        pKeyword(&arKeyword),
        SelectedModIdx(0),
        ucIndex(aIdx)
    {
        if (aAddEmptyAvailableEntry) {
            AvailableModA.PushBack(0);
        }
        {
            ModTreeNodeAddModsFunctor addMod = { &arKeyword, &aIdx, this };
            TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x90, addMod);
        }
    }
}
}   // namespace f4m_1409e8640

// @f4 0x1409e8860
// BuildABot::ModTreeNode::RebuildChildArray   buildabot.cpp:467
namespace f4m_1409e8870 {
// Forward declarations
struct BGSKeyword;

namespace BGSMod {
namespace Attachment {
    struct BGSTypedKeywordValue
    {
        unsigned short KeywordIndex;
    };

    struct BGSAttachParentArray
    {
        void* vptr;
        BGSTypedKeywordValue* pArray;
        unsigned int uiSize;
    };

    struct Mod
    {
        char pad00[0x98];
        BGSAttachParentArray AttachParents;
    };
}
}

namespace BuildABot {
    struct ModTreeNode
    {
        char pad00[0x08];
        BSTArrayHeapAllocator ChildrenA_alloc;
        BSTArrayBase ChildrenA_base;
        BSTArrayHeapAllocator AvailableModA_alloc;
        BSTArrayBase AvailableModA_base;
        ModTreeNode* pParent;
        const BGSKeyword* pKeyword;
        unsigned int SelectedModIdx;
        unsigned char ucIndex;

        void RebuildChildArray();
    };
}

// BGSKeyword::GetTypedKeywordByIndex  // src: PDB 1.10.155
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(unsigned int aType, unsigned short aIndex);

// BuildABot::ModTreeNode::AddChild  // src: PDB 1.10.155
void BuildABot_ModTreeNode_AddChild(BuildABot::ModTreeNode* apThis, const BGSKeyword* apKeyword, unsigned char aucIndex, bool abFlag);

// src: PDB 1.10.155
void BuildABot::ModTreeNode::RebuildChildArray()
{
    ModTreeNode* parent = this->pParent;
    if (parent != nullptr)
    {
        unsigned char parentIndex = parent->ucIndex;
        if (parentIndex != 0)
            this->ucIndex = parentIndex;
    }

    const BGSMod::Attachment::Mod* mod = static_cast<const BGSMod::Attachment::Mod**>(this->AvailableModA_alloc.data)[this->SelectedModIdx];
    if (mod != nullptr)
    {
        for (unsigned int i = 0; i < mod->AttachParents.uiSize; ++i)
        {
            BGSKeyword* keyword = BGSKeyword_GetTypedKeywordByIndex(2, mod->AttachParents.pArray[i].KeywordIndex);
            if (keyword != nullptr)
                BuildABot_ModTreeNode_AddChild(this, keyword, this->ucIndex, true);
        }
    }
}
}   // namespace f4m_1409e8870

// @f4 0x1409e8960
// <lambda_d599038abdc6db602abea74359430d9e>::operator()   aiprocess.h:1380
namespace f4m_1409e8970 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_d599038a_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_1409e8970

// @f4 0x1409e8990
// <lambda_2b190df01f3ca1c9e9f96030c9fc4dbe>::operator()   aiprocess.h:1395
namespace f4m_1409e89a0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_2b190df0_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_1409e89a0

// @f4 0x1409e8a70
// BuildABot::VATSHighlightUtils::ClearHighlightedMod   buildabot.cpp:1498
namespace f4m_1409e8a80 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // name is a guess
    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&uiRefCount);
        if (!remaining)
            DeleteSelf();
        return remaining;
    }
    long uiRefCount;
};

class NiAVObject : public NiRefObject {};
class BSGeometry : public NiAVObject {};

template<class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    operator T*() const { return m_pObject; }
private:
    T* m_pObject;
};

class VatsEffectControl
{
public:
    static void ClearTargets();
    static void Disable(bool clearTargets);
};

class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool fade);
};

typedef NiPointer<BSGeometry> GeometryPtr;
template<class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;

    static bool IsEmptySlot(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* limit)
    {
        return entry < limit && !entry->pNext;
    }
};

typedef BSTScatterTableEntry<GeometryPtr, GeometryPtr, BSTSetKeyValuePolicy> HighlightEntry;

struct TableCounts
{
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
};

extern TableCounts DAT_143759b44;
extern HighlightEntry* DAT_143759b60;
void BSTScatterTableKernel_NoOpFunctor(const GeometryPtr& key, const GeometryPtr& value);

namespace BuildABot {
namespace VATSHighlightUtils {

// src: PC_PDB_2019 0x1409e8a80
void ClearHighlightedMod()
{
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Disable(true);

    HighlightEntry* table = DAT_143759b60;
    unsigned capacity = DAT_143759b44.uiSize;
    HighlightEntry* entry = 0;
    HighlightEntry* limit = 0;
    if (table)
    {
        limit = table + capacity;
        entry = table;
        while (HighlightEntry::IsEmptySlot(entry, limit))
            ++entry;
    }
    HighlightEntry* end = DAT_143759b60 ? DAT_143759b60 + DAT_143759b44.uiSize : 0;
    while (entry != end)
    {
        BSShaderUtil::SetMaterialAlpha(entry->key, 1.0f, false);
        do
            ++entry;
        while (HighlightEntry::IsEmptySlot(entry, limit));
    }

    entry = DAT_143759b60;
    if (entry)
    {
        for (unsigned remaining = DAT_143759b44.uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(entry->key, entry->key);
                entry->pNext = 0;
                entry->~HighlightEntry();
            }
        }
    }
    else
        DAT_143759b44.uiSize = 0;
    DAT_143759b44.uiLastFree = DAT_143759b44.uiFree = DAT_143759b44.uiSize;
}

}
}
}   // namespace f4m_1409e8a80

// @f4 0x1409e8da0
// BuildABot::CollectModsUnderNode   buildabot.cpp:1080
namespace f4m_1409e8db0 {
struct Node_1409e8db0;

struct Item_1409e8db0
{
    Node_1409e8db0* node;       // 0x00
    uint8_t flag;               // 0x08
};

class ItemArray_1409e8db0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Node_1409e8db0
{
    char pad00[8];
    Node_1409e8db0** children;  // 0x08
    uint32_t pad10;
    uint32_t pad14;
    uint32_t childCount;        // 0x18
    uint32_t pad1c;
    Node_1409e8db0** slots;     // 0x20
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t slotCount;         // 0x30
    char pad34[0x14];
    uint32_t slotIndex;         // 0x48
    uint8_t slotFlag;           // 0x4c

    void BuildABot_CollectModsUnderNode(ItemArray_1409e8db0* out);
};

void Node_1409e8db0::BuildABot_CollectModsUnderNode(ItemArray_1409e8db0* out)
{
    if (slotIndex < slotCount)
    {
        Node_1409e8db0* node = slots[slotIndex];
        if (node)
        {
            uint8_t flag = slotFlag;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(out);
            uint32_t index = out->base.AddUninitialized(functor, out->capacity, sizeof(Item_1409e8db0));
            if (index != 0xffffffff)
            {
                Item_1409e8db0* item = (Item_1409e8db0*)out->data + index;
                if (item)
                {
                    item->node = node;
                    item->flag = flag;
                }
            }
        }
    }
    Node_1409e8db0** it = childCount == 0 ? 0 : children;
    Node_1409e8db0** last = childCount == 0 ? 0 : children + childCount;
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->BuildABot_CollectModsUnderNode(out);
    }
}
}   // namespace f4m_1409e8db0

// @f4 0x1409e9100
// BuildABot::UpdateSelectionExcludedMods   buildabot.cpp:2155
namespace f4m_1409e9110 {
extern "C" {
extern const unsigned char DAT_142c49db8[];
extern unsigned DAT_143759a9c;
extern unsigned DAT_143759aa0;
extern unsigned DAT_143759aa4;
extern unsigned __int64 DAT_143759ab8;
extern unsigned DAT_143759acc;
extern unsigned DAT_143759ad0;
extern unsigned DAT_143759ad4;
extern unsigned __int64 DAT_143759ae8;
extern unsigned __int64 BuildABot_pModRootNode;
extern unsigned __int64 BuildABot_ModExclusionA;
extern unsigned DAT_145a5f950;
}

extern "C" void BSTScatterTableKernel_NoOpFunctor_2(void* a, void* b);
extern "C" void BuildABot_CollectModsUnderNode(void* root, void* array);
extern "C" int lambda_c18696e4_op_call(void* set, const void* element);
extern "C" void BSTBTreePolicy_dtor(void* map);
extern "C" void BSTBTreePolicy_SetAtImpl(void* map, const void* key, const void* value);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, void* functor, unsigned count, unsigned elemSize);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSScrapArrayAllocator_Deallocate(void* array);
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* arena, unsigned size);

// BSTScatterTableEntry<BGSMod::Attachment::Mod const*, ...>  // src: PDB 1.10.155
struct ScatterEntry
{
    void* Item;
    ScatterEntry* pNext;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct __declspec(align(8)) BSScrapArrayAllocator
{
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const*, unsigned char>, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    void* pAllocator;
};

// BSTObjectArenaScrapAllocBase  // src: PDB 1.10.155
struct BSTObjectArenaScrapAllocBase
{
    void* pScrapHeap;
};

// BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node  // src: PDB 1.10.155
struct ModSetNode
{
    unsigned int Entries[8];
    ModSetNode* pNodes[9];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>  // src: PDB 1.10.155
struct ModSetPolicy : BSTObjectArenaScrapAllocBase
{
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    ModSetNode* pRoot;
    ModSetNode* pAvailNodes;
};

// BSTScrapSet<unsigned int>  // src: PDB 1.10.155
struct ModSet
{
    ModSetPolicy Map;
};

// BSTTuple<unsigned int, unsigned int>  // src: PDB 1.10.155
struct UIntTuple
{
    unsigned int First;
    unsigned int Second;
};

// Shared stack slot: the insertion key and the set pointer have disjoint lifetimes.
union KeyOrSet
{
    UIntTuple key;
    void* pSet;
};

class BuildABot
{
public:
    static void UpdateSelectionExcludedMods();  // src: PC_PDB_2019 0x1409e9110
};

void BuildABot::UpdateSelectionExcludedMods()
{
    if (BuildABot_pModRootNode != 0)
    {
        ScatterEntry* pTable = reinterpret_cast<ScatterEntry*>(DAT_143759ab8);
        unsigned int uiSize;
        if (pTable != nullptr)
        {
            uiSize = DAT_143759a9c;
            if (uiSize != 0)
            {
                do
                {
                    --uiSize;
                    if (pTable->pNext != nullptr)
                    {
                        BSTScatterTableKernel_NoOpFunctor_2(&pTable->Item, &pTable->Item);
                        pTable->pNext = nullptr;
                    }
                    ++pTable;
                } while (uiSize != 0);
                uiSize = DAT_143759a9c;
            }
        }
        else
        {
            uiSize = 0;
            DAT_143759a9c = 0;
        }
        DAT_143759aa0 = uiSize;
        DAT_143759aa4 = uiSize;

        ScatterEntry* dirTable = reinterpret_cast<ScatterEntry*>(DAT_143759ae8);
        unsigned int dirSize;
        if (dirTable != nullptr)
        {
            dirSize = DAT_143759acc;
            if (dirSize != 0)
            {
                do
                {
                    --dirSize;
                    if (dirTable->pNext != nullptr)
                    {
                        BSTScatterTableKernel_NoOpFunctor_2(&dirTable->Item, &dirTable->Item);
                        dirTable->pNext = nullptr;
                    }
                    ++dirTable;
                } while (dirSize != 0);
                dirSize = DAT_143759acc;
            }
        }
        else
        {
            dirSize = 0;
            DAT_143759acc = 0;
        }
        DAT_143759ad0 = dirSize;
        DAT_143759ad4 = dirSize;

        ModScrapArray currentModsAndIndx;
        currentModsAndIndx.pScrapHeap = nullptr;
        currentModsAndIndx.pBuffer = nullptr;
        currentModsAndIndx.uiAllocSize = 0;
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(&currentModsAndIndx));

        AllocatorFunctorStorage arFunctor;
        arFunctor.vftable = DAT_142c49db8;
        arFunctor.pAllocator = &currentModsAndIndx;
        BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(&currentModsAndIndx), &arFunctor, 0x14u, 0x10u);

        BuildABot_CollectModsUnderNode(reinterpret_cast<void*>(BuildABot_pModRootNode), &currentModsAndIndx);

        ModSet currentMods;
        BSTObjectArenaScrapAllocBase_ctor(&currentMods.Map);
        currentMods.Map.uiActiveEntry = 0;
        currentMods.Map.uiAllocatedSize = 8;
        currentMods.Map.pRoot = nullptr;
        currentMods.Map.pAvailNodes = nullptr;
        ModSetNode* rootNode = static_cast<ModSetNode*>(BSTObjectArenaScrapAlloc_Allocate(&currentMods.Map, 0x80u));
        rootNode->uiUsedEntries = 0;
        rootNode->pNodes[0] = nullptr;
        currentMods.Map.pRoot = rootNode;

        KeyOrSet arKey;
        char* pBuffer = static_cast<char*>(currentModsAndIndx.pBuffer);
        unsigned int count = currentModsAndIndx.size;
        char* cur = count == 0 ? nullptr : pBuffer;
        char* bufferEnd;
        if (count == 0)
            bufferEnd = nullptr;
        else
            bufferEnd = pBuffer + 16 * static_cast<__int64>(count);
        for (; cur != bufferEnd; cur += 16)
        {
            const void* mod = *reinterpret_cast<const void* const*>(cur);
            if (mod != nullptr)
            {
                arKey.key.First = *reinterpret_cast<const unsigned int*>(static_cast<const char*>(mod) + 0x14);
                BSTBTreePolicy_SetAtImpl(&currentMods.Map, &arKey.key, &arKey.key);
            }
        }

        arKey.pSet = &currentMods;
        char* exBuffer = reinterpret_cast<char*>(BuildABot_ModExclusionA);
        char* exEnd = nullptr;
        unsigned int exCount = DAT_145a5f950;
        char* exCur = exCount == 0 ? nullptr : exBuffer;
        if (exCount != 0)
            exEnd = exBuffer + 8 * static_cast<__int64>(exCount);
        for (; exCur != exEnd; exCur += 8)
        {
            if (lambda_c18696e4_op_call(&arKey, exCur) != 1)
                break;
        }

        BSTBTreePolicy_dtor(&currentMods.Map);
        if (currentModsAndIndx.pBuffer != nullptr)
        {
            BSScrapArrayAllocator_Deallocate(&currentModsAndIndx);
            currentModsAndIndx.size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(&currentModsAndIndx));
    }
}
}   // namespace f4m_1409e9110

// @f4 0x1409e9340
// BuildABot::FindModTreeNode   buildabot.cpp:1377
namespace f4m_1409e9350 {
class BGSKeyword;

namespace BGSMod { namespace Attachment { class Mod; } }

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t i) { return GetData()[i]; }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }
    bool Contains(const T& aItem) const { return Find(aItem) != 0xFFFFFFFF; }
};

namespace BuildABot
{
    class ModTreeNode
    {
    public:
        BSFixedString Name;
        BSTArray<ModTreeNode*> ChildrenA;
        BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
        ModTreeNode* pParent;
        const BGSKeyword* pKeyword;
        uint32_t SelectedModIdx;
        unsigned char ucIndex;
    };

    ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSMod::Attachment::Mod* apMod, unsigned char ucIdx);

    // src: PC_PDB_2019 0x1409e9350
    // Depth-first search for the node with this index whose available mods include apMod.
    ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSMod::Attachment::Mod* apMod, unsigned char ucIdx)
    {
        ModTreeNode* pResult = 0;
        if (arNode.ucIndex == ucIdx && arNode.AvailableModA.Contains(apMod))
            pResult = &arNode;
        else
        {
            for (uint32_t i = 0; i < arNode.ChildrenA.QSize() && !pResult; ++i)
            {
                if (arNode.ChildrenA[i])
                    pResult = FindModTreeNode(*arNode.ChildrenA[i], apMod, ucIdx);
            }
        }
        return pResult;
    }
}
}   // namespace f4m_1409e9350

// @f4 0x1409e94a0
// BuildABot::BuildModTreeArray   buildabot.cpp:1256
namespace f4m_1409e94b0 {
struct Node;

struct NodeList : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline void push_back(Node* const& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Node*));
        new (&static_cast<Node**>(data)[index]) Node*(value);
    }
};

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Node {
    void BuildABot_BuildModTreeArray(NodeList& list);

    uint64_t unk00;
    Array<Node*> children;
};

// Appends this node and all descendants to list.
void Node::BuildABot_BuildModTreeArray(NodeList& list) {
    list.push_back(this);
    for (Array<Node*>::It it = children.begin(), last = children.end(); it != last; ++it) {
        Node* child = *it;
        if (child) {
            child->BuildABot_BuildModTreeArray(list);
        }
    }
}
}   // namespace f4m_1409e94b0

// @f4 0x1409e9550
// BuildABot::CanModBePlacedAtIdx   buildabot.cpp:661
namespace f4m_1409e9560 {
// src: PC_PDB_2019 0x1409e9560
// Game/Interface/BuildABot.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

namespace BuildABot
{
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx);
}

// the slot index each mod is restricted to, by mod form ID
extern BSTHashMap<unsigned int, unsigned char, BSTDefaultScatterTable> BuildABot_AssignedModToIndexMap;

bool BuildABot::CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx)
{
    unsigned char ucIdx;
    return !BuildABot_AssignedModToIndexMap.GetValue(arMod.GetFormID(), ucIdx) || ucIdx == aucIdx;
}
}   // namespace f4m_1409e9560

// @f4 0x1409e9610
// <lambda_f618be34c4d5459a8216093a608140e5>::operator()   buildabot.cpp:161
namespace f4m_1409e9620 {
uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint32_t);
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t BuildABot_CanModBePlacedAtIdx(uint64_t, uint32_t);
uint64_t BSTArray_Add_3(uint64_t, uint64_t);

uint32_t lambda_f618be34_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0xc2);
    if (value1 != 0x2d) {
        return 1;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg2 + 0xc0);
    const uint64_t callResult1 = BGSKeyword_GetTypedKeywordByIndex(2, static_cast<uint32_t>(value2));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    if (callResult1 != value4) {
        return 1;
    }
    const uint64_t callResult2 = BGSConstructibleObject_FindRecipe(arg2);
    if (callResult2 == 0) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
    const uint64_t callResult3 = BuildABot_CanModBePlacedAtIdx(arg2, static_cast<uint32_t>(value7));
    if (static_cast<uint8_t>(callResult3) == 0) {
        return 1;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    BSTArray_Add_3((value9 + 0x20), arg2);
    return 1;
}
}   // namespace f4m_1409e9620

// @f4 0x1409e9700
// <lambda_50dbdd85e3dafa30265a8c888d5dc18c>::operator()   buildabot.cpp:237
namespace f4m_1409e9710 {
class NiExtraData;
// The NiExtraData subclass behind BSConnectPoint_ChildOrigin_TagS; only its +0x20 pointer is read here.
class BuildABotExtraData_1409e9710
{
public:
    char pad_00[0x20];
    void* pData;   // +0x20
};

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};

class NiAVObject : public NiObjectNET
{
};

enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

class BuildABotExtraDataCollector_1409e9710;

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        iterator(const iterator& aRhs) : pCur(aRhs.pCur), pPage(aRhs.pPage) {}
        T& operator*() const { return *pCur; }
        bool operator==(const iterator& aRhs) const { return pCur == aRhs.pCur; }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->kItems + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->kItems;
            }
            return *this;
        }

        T* pCur;
        Page* pPage;
    };

    T* NormalizedEnd() const
    {
        T* pEnd = pWrite;
        if (pTail && pEnd >= pTail->kItems + N && pTail->pNext)
            pEnd = pTail->pNext->kItems;
        return pEnd;
    }

    iterator end() const { return iterator(NormalizedEnd(), 0); }
    iterator begin() const
    {
        return pRead == pWrite ? end() : iterator(pHead ? pRead : 0, pHead);
    }

    __forceinline unsigned int Find(const T aItem) const
    {
        unsigned int uiIndex = 0;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++uiIndex, ++it) {
            if (*it == aItem)
                return uiIndex;
        }
        return (unsigned int)-1;
    }

private:
    friend class BuildABotExtraDataCollector_1409e9710;
    void* BSTObjectArena_Reserve();   // Reserve (this instantiation has no name in the shared symbol map)
public:

    Page* pHead;     // +0x08
    void* pUnk10;    // +0x10
    Page* pTail;     // +0x18
    void* pUnk20;    // +0x20
    T* pWrite;       // +0x28
    T* pRead;        // +0x30
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

class BuildABotExtraDataCollector_1409e9710
{
public:
    BSVisitControl lambda_50dbdd85_op_call(NiAVObject* apObj) const;

    BSTObjectArena<BuildABotExtraData_1409e9710*, BSTObjectArenaScrapAlloc, 32>& kArena;
};

// src: Game/Interface/BuildABot.cpp (sibling of 0x140e87a90)
BSVisitControl BuildABotExtraDataCollector_1409e9710::lambda_50dbdd85_op_call(NiAVObject* apObj) const
{
    if (apObj) {
        BuildABotExtraData_1409e9710* pExtra = (BuildABotExtraData_1409e9710*)apObj->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
        if (pExtra && pExtra->pData && kArena.Find(pExtra) == (unsigned int)-1) {
            void* pSlot = kArena.BSTObjectArena_Reserve();
            if (pSlot)
                *(BuildABotExtraData_1409e9710**)pSlot = pExtra;
        }
    }
    return BSVISIT_CONTINUE;
}
}   // namespace f4m_1409e9710

// @f4 0x1409e9850
// <lambda_8f819832c70e5001b6921aa7c4e54cc2>::operator()   buildabot.cpp:251
namespace f4m_1409e9860 {
struct ModNode
{
    uint8_t pad0[0x20];
    void*    extra;
    uint32_t formID;
    uint8_t  attachIndex;
};

struct LambdaCtx
{
    void* tree;
    void* field;
};

struct ModList
{
    uint8_t pad0[0x18];
    void**   data;
    uint8_t pad20[0x8];
    uint32_t count;

    bool empty() const { return count == 0; }
    void** begin() { return empty() ? nullptr : data; }
    void** end() { return empty() ? nullptr : data + count; }
};

struct ApplyFrame
{
    void** pmod;
    void** pnode;
    void*  field;
};

extern unsigned char BSConnectPoint_Parents_TagS[];

void* TESForm_GetFormByNumericID(unsigned int);
void* BuildABot_FindModTreeNode(void*, void*, unsigned char);
void* NiObjectNET_GetExtraData(void*, void*);
int   lambda_f1e3f634_op_call(void*, void*);

int lambda_8f819832_op_call(LambdaCtx* ctx, ModNode* node)
{
    void* pmod = TESForm_GetFormByNumericID(node->formID);
    void* pnode = BuildABot_FindModTreeNode(ctx->tree, pmod, node->attachIndex);
    if (pnode != 0)
    {
        void* extra = node->extra;
        if (extra != 0)
        {
            ModList* list = (ModList*)NiObjectNET_GetExtraData(extra, BSConnectPoint_Parents_TagS);
            if (list != 0)
            {
                ApplyFrame frame;
                frame.pmod = &pmod;
                frame.pnode = &pnode;
                frame.field = ctx->field;

                for (void* ap : *list)
                {
                    if (ap != 0)
                        _InterlockedIncrement((long*)ap);
                    if (lambda_f1e3f634_op_call(&frame, &ap) != 1)
                        return 1;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409e9860

// @f4 0x1409e9950
// <lambda_f1e3f634ed5110fef4b4f518c1662020>::operator()   buildabot.cpp:261
namespace f4m_1409e9960 {
class MemoryManager;
uint64_t lambda_f1e3f634_op_call(uint64_t *a1,int64_t *a2);
class MemoryManager {
    friend uint64_t lambda_f1e3f634_op_call(uint64_t *a1,int64_t *a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
uint8_t BGSTypedKeywordValueArray_ForEachKeyword(int64_t, char * *);

void BSFixedString_dtor(uint8_t *);

uint64_t lambda_f1e3f634_op_call(uint64_t *a1,int64_t *a2)
{
    int *v1;
    uint32_t v2;
    char *v3;
    char *v4;
    uint64_t v5;
    int id;
    struct { char *f0; uint64_t f1; int *f2; uint64_t f3; } m_s138;
    char s118 [256];

    v2 = ((BSFixedString *)((uint8_t *)(*a2 + 0x10)))->QLength();
    if (2 < v2) {
        v3 = ((char *)(((BSFixedString *)((uint8_t *)(*a2 + 0x10)))->QString()));
        v3 = v3 + 2;
        v4 = strrchr(v3,0x7c);
        if (v4 != (char *)0x0) {
            v5 = strlen(v4);
            if ((1 < v5) && (id = atoi(v4 + 1), id != 0)) {
                s118[0] = '\0';
                memset(s118 + 1,0,0xff);
                strcpy_s(s118,0x100,v3);
                s118[v4 - v3] = '\0';
                m_s138.f0 = s118;
                m_s138.f1 = a1[1];
                m_s138.f2 = &id;
                m_s138.f3 = a1[2];
                BGSTypedKeywordValueArray_ForEachKeyword(*(int64_t *)*a1 + 0xa0,&m_s138.f0);
            }
        }
    }
    v1 = (int *)*a2;
    if (v1 != (int *)0x0) {
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            BSFixedString_dtor((uint8_t *)(v1 + 4));
            BSFixedString_dtor((uint8_t *)(v1 + 2));
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)((uint8_t *)(v1)), false);
        }
    }
    return 1;
}
}   // namespace f4m_1409e9960

// @f4 0x1409e9af0
// <lambda_e651b5106138bc7ab100401f88bd5ab1>::operator()   buildabot.cpp:281
namespace f4m_1409e9b00 {
struct SceneObject;
struct ObjectRegistry;
struct RegistryEntry;

struct SceneObjectDispatch
{
    void (*precedingMethods[0x1d0 / sizeof(void*)])();
    const char* (*GetName)(SceneObject* object);
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;

    const char* GetName()
    {
        return dispatch->GetName(this);
    }
};

const char* BSstristr(const char* text, const char* pattern);
RegistryEntry* BuildABot_FindModTreeNode_2(ObjectRegistry* registry, SceneObject* object, uint8_t kind);
RegistryEntry* BuildABot_ModTreeNode_AddChild(ObjectRegistry* registry, SceneObject* object, uint8_t kind, bool create);

struct NamedObjectVisitor
{
    const char* pattern;
    ObjectRegistry*& registry;
    const uint8_t& kind;
    bool& inserted;

    uint32_t lambda_e651b510_op_call(SceneObject* object);
};

uint32_t NamedObjectVisitor::lambda_e651b510_op_call(SceneObject* object)
{
    if (BSstristr(strrchr(object->GetName(), '_'), pattern))
    {
        const uint8_t entryKind = kind;
        ObjectRegistry* entries = registry;
        if (!BuildABot_FindModTreeNode_2(entries, object, entryKind))
        {
            BuildABot_ModTreeNode_AddChild(entries, object, entryKind, true);
            inserted = true;
        }
    }
    return 1;
}
}   // namespace f4m_1409e9b00

// @f4 0x1409e9bb0
// <lambda_c0f20f60c65593d617e434fa10420cff>::operator()   buildabot.cpp:320
namespace f4m_1409e9bc0 {
struct Node;
struct TESForm;

struct TESForm {
    uint8_t pad0[0xa0];
    uint16_t* mA0;
    uint32_t mA8;
    uint8_t padac[0x14];
    uint16_t mC0;
};

struct Form {
    TESForm* m0;
    uint8_t m8;
};

struct Holder {
    Node** m0;
};

struct Node {
    uint8_t pad0[0x20];
    TESForm** m20;
    uint8_t pad28[0x8];
    uint32_t m30;
    uint8_t pad34[0x14];
    int m48;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459de200;
extern void* DAT_1459de238;
void* BGSKeyword_GetTypedKeywordByIndex(int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BGSConstructibleObject_FindRecipe(void*);
Node* BuildABot_ModTreeNode_ctor(void*);
Node* BuildABot_ModTreeNode_AddChild(Node*, void*, uint8_t, bool);

int lambda_c0f20f60_op_call(Holder* holder, Form* form)
{
    if (BGSKeyword_GetTypedKeywordByIndex(2, form->m0->mC0) == DAT_1459de200 ||
        BGSKeyword_GetTypedKeywordByIndex(2, form->m0->mC0) == DAT_1459de238)
    {
        if (*holder->m0 == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, 0);
            *holder->m0 = memory != nullptr ? BuildABot_ModTreeNode_ctor(memory) : nullptr;
        }
        if (BGSConstructibleObject_FindRecipe(form->m0) != nullptr)
        {
            void* keyword = BGSKeyword_GetTypedKeywordByIndex(2, form->m0->mC0);
            Node* child = BuildABot_ModTreeNode_AddChild(*holder->m0, keyword, form->m8, false);
            int index = -1;
            uint32_t count = child->m30;
            for (uint32_t j = 0; j < count && index == -1; ++j)
            {
                if (child->m20[j] == form->m0)
                    index = (int)j;
            }
            if (index != -1)
                child->m48 = index;
            TESForm* tesForm = form->m0;
            for (uint32_t i = 0; i < tesForm->mA8; ++i)
            {
                void* childKeyword = BGSKeyword_GetTypedKeywordByIndex(2, tesForm->mA0[i]);
                if (childKeyword != nullptr)
                    BuildABot_ModTreeNode_AddChild(child, childKeyword, 0, true);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409e9bc0

// @f4 0x1409e9d60
// <lambda_83eccdfc1702795ec98f7af9c1c9ac2b>::operator()   buildabot.cpp:364
namespace f4m_1409e9d70 {
class TESForm;
class BGSKeyword;

template <class T0, class T1> struct BSTTuple {
  T0 first;
  T1 second;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
  char pad00[0xa0];
  unsigned short *attachParents;  // BGSAttachParentArray: keyword indices
  unsigned int attachParentCount;
  char padac[0xc0 - 0xac];
  unsigned short attachPoint;  // BGSTypedKeywordValue<KeywordType 2>
};
} // namespace Attachment
} // namespace BGSMod

typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;

class BGSConstructibleObject {
public:
  static BGSConstructibleObject *FindRecipe(const TESForm *apForm);
};

class BGSKeyword {
public:
  enum KeywordType { KT_ATTACH_POINT = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType, unsigned short aIndex);
};

namespace BuildABot {
class ModTreeNode {
public:
  BSFixedString Name;
  BSTArray<ModTreeNode *, BSTArrayHeapAllocator> ChildrenA;
  BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> AvailableModA;
  ModTreeNode *pParent;
  const BGSKeyword *pKeyword;
  unsigned int SelectedModIdx;
  unsigned char ucIndex;
  // private in the game; the lambda is defined inside a ModTreeNode scope there
  ModTreeNode *AddChild(const BGSKeyword &arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);
};
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSMod::Attachment::Mod *apMod, unsigned char ucIdx);
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSKeyword *apKeyword, unsigned char ucIdx);
} // namespace BuildABot

// Find<const Mod*, BSTArrayHeapAllocator, const Mod*>
extern unsigned int Find_f(const BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> &arArray,
                                  const BGSMod::Attachment::Mod *const &arValue);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// the lambda's captures, by reference, in capture order
struct Closure {
  BuildABot::ModTreeNode *&rpRoot;
  bool &rbChanged;
};

// src: PC_PDB_2019 0x1409e9d70
// <lambda_83eccdfc1702795ec98f7af9c1c9ac2b>::operator(), written as the closure's call function
BSContainer::ForEachResult lambda_83eccdfc_op_call(Closure *self, const ModAndIndex &arModAndIdx) {
  using namespace BuildABot;
  if (BGSConstructibleObject::FindRecipe(reinterpret_cast<const TESForm *>(arModAndIdx.first))) {
    const BGSMod::Attachment::Mod *pmod = arModAndIdx.first;
    ModTreeNode *pnode = FindModTreeNode(*self->rpRoot, pmod, arModAndIdx.second);
    if (!pnode || pnode->ChildrenA.size == 0) {
      if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pmod->attachPoint)) {
        ModTreeNode *ptarget =
            pnode ? pnode
                  : FindModTreeNode(*self->rpRoot,
                                    BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT,
                                                                       arModAndIdx.first->attachPoint),
                                    arModAndIdx.second);
        if (!ptarget) {
          const BGSKeyword *pkeyword =
              BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, arModAndIdx.first->attachPoint);
          ModTreeNode *proot = self->rpRoot;
          ModTreeNode *pparent = 0;
          if (proot->pKeyword == pkeyword) {
            pparent = proot;
          } else {
            for (unsigned int i = 0, count = proot->ChildrenA.size; i < count && !pparent; ++i) {
              ModTreeNode *pchild = static_cast<ModTreeNode **>(proot->ChildrenA.data)[i];
              if (pchild)
                pparent = FindModTreeNode(*pchild, pkeyword, 0xff);
            }
          }
          if (pparent) {
            ptarget = pparent->pParent->AddChild(*pparent->pKeyword, arModAndIdx.second, true);
            self->rbChanged = true;
          }
        }
        if (ptarget) {
          unsigned int idx = Find_f(ptarget->AvailableModA, arModAndIdx.first);
          if (idx != 0xffffffff)
            ptarget->SelectedModIdx = idx;
          const BGSMod::Attachment::Mod *pattachMod = arModAndIdx.first;
          // the game loads this capture once before the loop (likely an inner lambda's by-reference capture);
          // without the alias it is reloaded after every AddChild
          bool &rbChanged = self->rbChanged;
          for (unsigned int i = 0; i < pattachMod->attachParentCount; ++i) {
            if (BGSKeyword *pkeyword =
                    BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pattachMod->attachParents[i])) {
              ptarget->AddChild(*pkeyword, ptarget->ucIndex, true);
              rbChanged = true;
            }
          }
        }
      }
    }
  }
  return self->rbChanged ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1409e9d70

// @f4 0x1409e9f70
// <lambda_fb5de5767e050ffba051089f7cd823f6>::operator()   buildabot.cpp:342
namespace f4m_1409e9f80 {
void BuildABot_ModTreeNode_AddChild(void* context, void* item, uint8_t mode, bool flag);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item with the context held two levels
// down, mode 0 and true, when there is one; asks to continue.
uint32_t lambda_fb5de576_op_call(void** const* functor, void* item)
{
    if (item) {
        BuildABot_ModTreeNode_AddChild(**functor, item, 0, true);
    }
    return 1;
}
}   // namespace f4m_1409e9f80

// @f4 0x1409e9fc0
// <lambda_2c232a36b804c86527e0e71461cc63a9>::operator()   buildabot.cpp:395
namespace f4m_1409e9fd0 {
class AppliedItem;

// src: reasoned name. The object items are applied to; its byte at +0x4c is passed along as a mode.
class ApplyTarget {
public:
    void BuildABot_ModTreeNode_AddChild(AppliedItem* item, uint8_t mode, bool flag);  // applies one item

    char unk00[0x4c];
    uint8_t mode;  // 4c
};

// src: reasoned name. A visitor that applies each item to its target and records that something was applied.
struct ApplyItemVisitor {
    uint32_t lambda_2c232a36_op_call(AppliedItem* item);

    ApplyTarget** target;  // 00
    bool* applied;         // 08
};

// Applies a non-null item to the target with the target's mode and the flag set, marks the visit as having
// applied something, and asks for the next item.
uint32_t ApplyItemVisitor::lambda_2c232a36_op_call(AppliedItem* item)
{
    if (item) {
        ApplyTarget* to = *target;
        to->BuildABot_ModTreeNode_AddChild(item, to->mode, true);
        *applied = true;
    }
    return 1;
}
}   // namespace f4m_1409e9fd0

// @f4 0x1409ea010
// <lambda_375966a262e247eb0aec2329e09032ab>::operator()   buildabot.cpp:478
namespace f4m_1409ea020 {
// src: reasoned name. The functor's context: a byte at +0x4c is passed on.
struct VisitContext020 {
    char unk00[0x4c];
    uint8_t mode;  // 4C
};

void BuildABot_ModTreeNode_AddChild(VisitContext020* context, void* item, uint8_t mode, bool flag);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item with the context's mode and true when
// there is one; asks to continue.
uint32_t lambda_375966a2_op_call(VisitContext020* const* functor, void* item)
{
    if (item) {
        VisitContext020* context = *functor;
        BuildABot_ModTreeNode_AddChild(context, item, context->mode, true);
    }
    return 1;
}
}   // namespace f4m_1409ea020

// @f4 0x1409ea460
// BuildABot::ChangeRace   buildabot.cpp:2512
namespace f4m_1409ea470 {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int formID);

    void* vtable;                // 00
    void* sourceFiles;           // 08
    unsigned int formFlags;      // 10
    unsigned int formID;         // 14
    unsigned short inGameFormFlags;  // 18
    unsigned char formType;      // 1a
};

class TESRace;
class TESBoundObject;
class TBO_InstanceData;

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char type);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* pObject, bool bForce);
};

enum RESET_3D_FLAGS
{
    RESET_3D_SKIN = 4
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    void Clear3DUpdateFlag(RESET_3D_FLAGS flag);
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void SetScale(float scale);

    char pad[0xe0];
    TESBoundObject* pObjectReference;   // e0
    char pad2[0x18];
    ExtraDataList* pExtraList;          // 100
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    void DispelPermanentMagic(bool a, bool b, bool c, bool d, bool e);
    void UpdateMagic(float delta);
    void SwitchRace(TESRace* pRace, bool a, bool b);
    void Reset3D(bool bReloadAll, unsigned int additionalFlags, bool bQueueReset, unsigned int excludeFlags);

    char pad3[0x1f8];
    AIProcess* pCurrentProcess;         // 300
};

// src: PC_PDB_2019 (ScrapHeap, reduced)
class ScrapHeap
{
public:
    void Deallocate(void* p);
};

// BSTHashMap<unsigned int, unsigned int> entry
struct RaceMapEntry
{
    unsigned int key;       // 00
    unsigned int value;     // 04
    RaceMapEntry* next;     // 08
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>, reduced)
struct RaceMap
{
    __forceinline RaceMapEntry* find(unsigned int key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        RaceMapEntry* pResult = 0;
        if (entries) {
            RaceMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned int key, unsigned int& arValue) const
    {
        RaceMapEntry* pEntry = find(key);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;      // 0c
    char unk10[0x8];
    RaceMapEntry* sentinel;     // 18
    char unk20[0x8];
    RaceMapEntry* entries;      // 28
};

// The robot workbench data: the list of robot forms and the selected one.
struct BuildABotData
{
    char unk00[0x20];
    BSTArrayHeapAllocator robots;   // 20 (BSTArray<TESForm*>)
    BSTArrayBase robotsSize;        // 30
    char unk34[0x14];
    unsigned int selected;      // 48
};

extern BuildABotData* BuildABot_pCurrentModNode;
extern RaceMap BuildABot_ModFormToRaceFormMap;           // robot form ID -> race form ID
extern bool BuildABot_bQueueAnimInit;
extern bool BuildABot_InitializedAnimation;
extern void* DAT_145a5f988;             // scrap buffer
extern ScrapHeap* DAT_145a5f990;
extern unsigned int DAT_145a5f998;
extern unsigned __int64 DAT_145a5f9a0;

namespace BuildABot
{
// src: PC_PDB_2019 0x1409ea470
void ChangeRace(Actor& arRobot)
{
    BuildABotData* pData = BuildABot_pCurrentModNode;
    if (pData && pData->selected < pData->robotsSize.size) {
        TESForm* pRobot = ((TESForm**)pData->robots.data)[pData->selected];
        if (pRobot) {
            unsigned int raceID;
            if (BuildABot_ModFormToRaceFormMap.GetAt(pRobot->formID, raceID)) {
                TESForm* pRace = TESForm::GetFormByNumericID(raceID);
                if (pRace && pRace->formType == 0x11) {
                    arRobot.DispelPermanentMagic(true, true, true, true, true);
                    arRobot.UpdateMagic(0.0f);
                    arRobot.SwitchRace((TESRace*)pRace, false, false);
                    arRobot.pCurrentProcess->Clear3DUpdateFlag(RESET_3D_SKIN);
                    arRobot.pExtraList->RemoveExtra(0xba);
                    arRobot.pExtraList->CreateInstanceData(arRobot.pObjectReference, true);
                    arRobot.SetScale(1.0f);
                    arRobot.Reset3D(false, 0, false, 4);
                    BuildABot_bQueueAnimInit = true;
                    DAT_145a5f990->Deallocate(DAT_145a5f988);
                    DAT_145a5f988 = 0;
                    DAT_145a5f990 = 0;
                    DAT_145a5f998 = 0;
                    DAT_145a5f9a0 = 0;
                    BuildABot_InitializedAnimation = false;
                }
            }
        }
    }
}
}
}   // namespace f4m_1409ea470

// @f4 0x1409ea620
// BuildABot::UpdateRobot3D   buildabot.cpp:2557
namespace f4m_1409ea630 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Actor;

struct Actor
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
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void* vf119(int);
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x2d];
    unsigned char m48; // +0x48
    uint8_t pad49[0x2b7];
    void* m300; // +0x300
};

struct StackObj30_1409ea630
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj40_1409ea630
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x4];
    int m14; // +0x14
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

extern int DAT_145a5f998;
extern unsigned char DAT_142c89888[];
extern unsigned char BuildABot_Inpsect3dConnectPointsForModNodes;
extern unsigned char BuildABot_bQueueAnimInit;
extern unsigned char BuildABot_AnimLoadFormBuffer[];
extern unsigned char DAT_145a5f9cb;
extern void* DAT_145a5f988;
extern void* DAT_145a5f990;
extern void* DAT_145a5f9a0;
extern void* pSaveLoadManager;
void* BGSLoadGameBuffer_CopyBuffer(void*, void*, int);
void* IAnimationGraphManagerHolder_SaveAnimationGraphManager(void*, void*, unsigned char);
unsigned char BGSSaveLoadManager_GetMinorVersion(void*);
void* BGSSaveFormBuffer_ctor(void*);
void* BGSSaveFormBuffer_SetHeader(void*, int, int, int, unsigned char);
void* BGSSaveGameBuffer_dtor(void*);
void* AIProcess_Update3dModel(void*, Actor*, unsigned char);
void* AnimationStreamSaveGame_dtor(void*);
void* ScrapHeap_Deallocate(void*, void*);

namespace BuildABot
{
// src: PC_PDB_2019 0x1409ea630
void UpdateRobot3D(Actor& arRobot)
{
    StackObj40_1409ea630 saveFormBuffer;
    StackObj30_1409ea630 saveStream;
    BuildABot_Inpsect3dConnectPointsForModNodes = 1;
    arRobot.vf119(0x33);
    if (arRobot.m300 != 0)
    {
        if (BuildABot_bQueueAnimInit == 0)
        {
            ScrapHeap_Deallocate(DAT_145a5f990, DAT_145a5f988);
            DAT_145a5f988 = 0;
            DAT_145a5f990 = 0;
            DAT_145a5f998 = 0;
            DAT_145a5f9a0 = 0;
            BGSSaveFormBuffer_ctor(&saveFormBuffer);
            int value4 = arRobot.m1a;
            int value5 = arRobot.m14;
            unsigned char result4 = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
            BGSSaveFormBuffer_SetHeader(&saveFormBuffer, value5, 0x10000000, value4, result4);
            saveStream.m0 = DAT_142c89888;
            saveFormBuffer.m28 = &arRobot;
            saveStream.m8 = &saveFormBuffer;
            IAnimationGraphManagerHolder_SaveAnimationGraphManager(&arRobot.m48, &saveStream, 1);
            BGSLoadGameBuffer_CopyBuffer(BuildABot_AnimLoadFormBuffer, saveFormBuffer.m8, saveFormBuffer.m14);
            unsigned char result8 = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
            DAT_145a5f9cb = result8;
            AnimationStreamSaveGame_dtor(&saveStream);
            BGSSaveGameBuffer_dtor(&saveFormBuffer);
        }
        AIProcess_Update3dModel(arRobot.m300, &arRobot, 1);
        BuildABot_bQueueAnimInit = 1;
    }
}
}
}   // namespace f4m_1409ea630

// @f4 0x1409eaae0
// BuildABot::InitializeToIdleAnimation   buildabot.cpp:578
namespace f4m_1409eaaf0 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState() throw();
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState() throw();

namespace BuildABot {
// src: PC_PDB_2019 0x1409eaaf0
bool InitializeToIdleAnimation(Actor &arActor, bool abInstant) {
  BGSAction *pAction = abInstant ? AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState() : AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
  TESActionData instantActionData(ActionInput::Normal, &arActor, pAction, 0, ActionInput::Data(0));
  bool bResult = instantActionData.DoIt();
  BGSDefaultObjectManager &rTurnDefaults = BSTSingletonImplicit_QInstance();
  TESActionData turnStopActionData(ActionInput::Normal, &arActor, rTurnDefaults.objects[98], 0,
                                   ActionInput::Data(0));
  turnStopActionData.DoIt();
  BGSDefaultObjectManager &rMoveDefaults = BSTSingletonImplicit_QInstance();
  TESActionData moveStopActionData(ActionInput::Normal, &arActor, rMoveDefaults.objects[95], 0,
                                   ActionInput::Data(0));
  moveStopActionData.DoIt();
  return bResult;
}
} // namespace BuildABot
}   // namespace f4m_1409eaaf0

// @f4 0x1409eacd0
// BuildABot::InitializeAnimation   buildabot.cpp:602
namespace f4m_1409eace0 {
// The thread flag read into the lookup context.  src: reasoned name
extern "C" uint8_t BuildABot_bEnabled;

// The sticky flag set when the step reports success.  src: reasoned name
extern "C" uint8_t BuildABot_InitializedAnimation;

// The intrusively reference-counted object handed back by the query.
// src: reasoned name
class ResultObject {
public:
    virtual void Delete(uint32_t uiFree);   // +0x00
    virtual void Unknown08();               // +0x08

    long m_iRefCount;                       // +0x08
};

// Releases the object, deleting it when the count reaches zero.  src: reasoned name
inline void ReleaseResult(ResultObject* pObject)
{
    if (pObject != NULL && _InterlockedDecrement(&pObject->m_iRefCount) == 0)
        pObject->Delete(1);
}

// The local lookup context.  src: reasoned name
struct LookupContext {
    void* m_pSelf;      // +0x00
    uint8_t m_ucFlag;   // +0x08
};

// The query object at owner+0x48; its slot-0x20 virtual fills the result.
// src: reasoned name
class QueryObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Unknown18();   // +0x18
    virtual bool GetResult(ResultObject** ppResult);  // +0x20
};

// The step object: the query at +0x48.  src: reasoned name
struct StepOwner {
    char pad00[0x48];
    QueryObject m_kQuery;   // +0x48
};

// Applies the context to the result.  src: reasoned name
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph(ResultObject* pResult, LookupContext** ppContext);

// Runs the step and returns whether it succeeded.  src: reasoned name
extern "C" bool BuildABot_InitializeToIdleAnimation(StepOwner* pOwner, bool bArg);

// Queries the current result, forwards it, and records success.
// src: reasoned name
bool BuildABot_InitializeAnimation(StepOwner* pOwner)
{
    LookupContext kContext;
    kContext.m_ucFlag = BuildABot_bEnabled;
    kContext.m_pSelf = pOwner;

    ResultObject* pResult = NULL;
    LookupContext* pContext = &kContext;
    if (pOwner->m_kQuery.GetResult(&pResult))
        BSAnimationGraphManager_ForEachAnimationGraph(pResult, &pContext);

    ReleaseResult(pResult);

    bool bResult = BuildABot_InitializeToIdleAnimation(pOwner, false);
    BuildABot_InitializedAnimation = bResult ? 1 : BuildABot_InitializedAnimation;
    return bResult;
}
}   // namespace f4m_1409eace0

// @f4 0x1409ead70
// BuildABot::FillModSwapData   buildabot.cpp:617
namespace f4m_1409ead80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409ead80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Two form ids.  src: PC_PDB_2019 0x1409ead80 (BSTTuple<unsigned int, unsigned int>)
struct Unknown1409ead80Tuple {
    Unknown1409ead80Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409ead80Tuple(const Unknown1409ead80Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.  src: PC_PDB_2019 0x1409ead80
class Unknown1409ead80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409ead80Tuple& item)
    {
        Unknown1409ead80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409ead80Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409ead80Tuple*>(data) + index) Unknown1409ead80Tuple(item);
    }
};

// Adds (original mod, each mod of a replacement list) to the replacements.  src: PC_PDB_2019 0x1409f0530 (lambda)
struct Unknown1409ead80AddReplacement {
    Unknown1409ead80Array* replacements;
    const TESForm** original;
};

// A form list.  src: f4decomp_symbols.json (BGSListForm)
class BGSListForm : public TESForm {
public:
    // src: f4decomp_symbols.json (BGSListForm::QSizeOfArray)
    uint32_t QSizeOfArray() const;
    // src: f4decomp_symbols.json (BGSListForm::GetItemAtIndex)
    const TESForm* GetItemAtIndex(uint32_t auiIndex) const;
    // Calls arFunc for every form of the list.  src: PC_PDB_2019 0x1409f0530 (BGSListForm::ForEachInList)
    void BGSListForm_ForEachInList(Unknown1409ead80AddReplacement& arFunc) const;
};

namespace BuildABot {
    void FillModSwapData(Unknown1409ead80Array& arReplacementA, const BGSListForm& arOriginalModList, const BGSListForm& arReplacementModList);
}

// Pairs each object mod of arOriginalModList with the mod (or list of mods) at the same place in arReplacementModList.
// src: PC_PDB_2019 0x1409ead80
void BuildABot::FillModSwapData(Unknown1409ead80Array& arReplacementA, const BGSListForm& arOriginalModList, const BGSListForm& arReplacementModList)
{
    uint32_t count = arOriginalModList.QSizeOfArray();
    for (uint32_t i = 0; i < count; ++i) {
        const TESForm* original = arOriginalModList.GetItemAtIndex(i);
        const TESForm* replacement = arReplacementModList.GetItemAtIndex(i);
        if (original && original->cFormType == 0x90) {
            if (replacement) {
                if (replacement->cFormType == 0x5e) {
                    Unknown1409ead80AddReplacement addReplacement;
                    addReplacement.replacements = &arReplacementA;
                    addReplacement.original = &original;
                    static_cast<const BGSListForm*>(replacement)->BGSListForm_ForEachInList(addReplacement);
                } else if (replacement->cFormType == 0x90) {
                    arReplacementA.Add(Unknown1409ead80Tuple(original->iFormID, replacement->iFormID));
                }
            } else {
                arReplacementA.Add(Unknown1409ead80Tuple(original->iFormID, 0));
            }
        }
    }
}
}   // namespace f4m_1409ead80

// @f4 0x1409eaf30
// <lambda_c26b93d3d4f6d4bc5d334721f96b4edf>::operator()   buildabot.cpp:632
namespace f4m_1409eaf40 {
struct Pair_1409eaf40
{
    uint32_t first;
    uint32_t second;
};

struct Array_1409eaf40 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct Form_1409eaf40
{
    char pad[0x14];
    uint32_t id;
    char pad2[2];
    uint8_t type;
};


struct Collector_1409eaf40
{
    Array_1409eaf40* array;
    Form_1409eaf40** source;
};

int lambda_c26b93d3_op_call(Collector_1409eaf40* self, Form_1409eaf40* form)
{
    if (form && form->type == 0x90) {
        uint32_t first = (*self->source)->id;
        uint32_t second = form->id;
        Array_1409eaf40* array = self->array;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Pair_1409eaf40));
        Pair_1409eaf40* slot = (Pair_1409eaf40*)array->data + index;
        if (slot) {
            slot->first = first;
            slot->second = second;
        }
    }
    return 1;
}
}   // namespace f4m_1409eaf40

// @f4 0x1409eafe0
// <lambda_f35643483ae1ce2f90b5ade107a267ca>::operator()   buildabot.cpp:742
namespace f4m_1409eaff0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t data, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize> struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits> struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* entries, uint32_t hash, const key_type& key, const mapped_type& value, Functor& functor);

    uint32_t unk00;       // +0x00
    uint32_t size;        // +0x04
    uint32_t capacity;    // +0x08
    uint32_t free;        // +0x0C
    uint32_t lastFree;    // +0x10
    uint32_t unk14;       // +0x14
    entry_type* sentinel; // +0x18
    entry_type* entries;  // +0x20
};

template <class Traits> struct BSTScatterTableBase : BSTScatterTableKernel<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    // Adds or replaces the value for key, growing the table until it fits.
    bool Insert(const key_type& key, const mapped_type& value) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        uint32_t hash = crc;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, hash, key, value, functor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage> >, 8> >
    FormIDMap;

extern FormIDMap DAT_143759a38;

class TESForm {
public:
    const void* const* vtable; // +0x00
    void* sourceFiles;         // +0x08
    uint32_t formFlags;        // +0x10
    uint32_t formID;           // +0x14
    uint16_t inGameFormFlags;  // +0x18
    uint8_t formType;          // +0x1A
};

// Visitor over the mod forms: records each object mod (form type 0x90) in the map with the captured value.
struct RecordModFormVisitor {
    int lambda_f3564348_op_call(TESForm* apModForm) const;

    const uint32_t& value;
};

int RecordModFormVisitor::lambda_f3564348_op_call(TESForm* apModForm) const
{
    if (apModForm && apModForm->formType == 0x90) {
        uint32_t formID = apModForm->formID;
        DAT_143759a38.Insert(formID, value);
    }
    return 1;
}
}   // namespace f4m_1409eaff0

// @f4 0x1409eb0c0
// <lambda_7f379cf01b7d5ad90e42155070ee54f9>::operator()   buildabot.cpp:798
namespace f4m_1409eb0d0 {
struct Node_1409eb0d0
{
    char pad00[0x14];
    uint32_t value;
    char pad18[2];
    uint8_t type;
};

struct Holder_1409eb0d0
{
    Node_1409eb0d0** node;
};

struct Pair_1409eb0d0
{
    uint32_t first;
    uint32_t second;
};

struct Slot_1409eb0d0
{
    Node_1409eb0d0** target;
};

extern BSTArrayHeapAllocator BuildABot_ModExclusionA;
extern BSTArrayBase DAT_145a5f950;

void BGSListForm_ForEachInList_2(Node_1409eb0d0* node, Slot_1409eb0d0* slot);

int lambda_7f379cf0_op_call(Holder_1409eb0d0* self, Node_1409eb0d0* other)
{
    if (other && other->type == 0x90)
    {
        Node_1409eb0d0* node = *self->node;
        if (node->type == 0x90)
        {
            uint32_t otherValue = other->value;
            uint32_t nodeValue = node->value;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&BuildABot_ModExclusionA);
            uint32_t capacity = BuildABot_ModExclusionA.capacity;
            uint32_t index = DAT_145a5f950.AddUninitialized(functor, capacity, sizeof(Pair_1409eb0d0));
            Pair_1409eb0d0* element = &((Pair_1409eb0d0*)BuildABot_ModExclusionA.data)[index];
            if (element)
            {
                element->first = otherValue;
                element->second = nodeValue;
            }
        }
        else
        {
            Slot_1409eb0d0 slot = { &other };
            BGSListForm_ForEachInList_2(node, &slot);
        }
    }
    return 1;
}
}   // namespace f4m_1409eb0d0

// @f4 0x1409eb190
// <lambda_d2a1c1bde77fe2027fcc9afbed727644>::operator()   buildabot.cpp:827
namespace f4m_1409eb1a0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> BuildABot_ModExclusionA;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult lambda_d2a1c1bd_op_call(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::lambda_d2a1c1bd_op_call(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        BuildABot_ModExclusionA.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eb1a0

// @f4 0x1409eb230
// <lambda_a986462de792fbe2018eb71ec86ef940>::operator()   buildabot.cpp:843
namespace f4m_1409eb240 {
// src: reasoned name. A pair of 32-bit ids.
struct IdPair {
    IdPair(const IdPair& other) : first(other.first), second(other.second) {}

    uint32_t first;   // 00
    uint32_t second;  // 04
};

// A BSTArray of id pairs on the engine heap.
struct IdPairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern IdPairArray BuildABot_ModExclusionA;  // the pairs already known (stored mirrored)
extern IdPairArray BuildABot_DirectionalExclusionA;  // the pairs queued for adding

// src: reasoned name (a visitor callback). Queues the pair unless its mirror is already known; always asks
// for the next item.
uint32_t lambda_a986462d_op_call(void* visitor, const IdPair* pair)
{
    uint32_t count = BuildABot_ModExclusionA.size;
    uint32_t second = pair->second;
    uint32_t first = pair->first;
    uint32_t index = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        const IdPair& known = static_cast<IdPair*>(BuildABot_ModExclusionA.data)[i];
        if (known.first == second && known.second == first) {
            index = i;
        }
    }
    if (index == static_cast<uint32_t>(-1)) {
        uint32_t capacity = BuildABot_DirectionalExclusionA.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BuildABot_DirectionalExclusionA);
        uint32_t slot = BuildABot_DirectionalExclusionA.AddUninitialized(allocator, capacity, sizeof(IdPair));
        if (slot != static_cast<uint32_t>(-1)) {
            new (&static_cast<IdPair*>(BuildABot_DirectionalExclusionA.data)[slot]) IdPair(*pair);
        }
    }
    return 1;
}
}   // namespace f4m_1409eb240

// @f4 0x1409eb2f0
// <lambda_a986462de792fbe2018eb71ec86ef940>::<helper_func_cdecl>   buildabot.cpp:850
namespace f4m_1409eb300 {
// src: reasoned name. A pair of 32-bit values.
struct ValuePair300 {
    uint32_t first;
    uint32_t second;
};

void lambda_a986462d_op_call(void* owner, ValuePair300* pair);  // the call

// src: reasoned name. Passes a copy of the pair to 0x1409eb240 with no owner.
void lambda_a986462d(const ValuePair300* pair)
{
    ValuePair300 copy;
    copy.first = pair->first;
    copy.second = pair->second;
    lambda_a986462d_op_call(0, &copy);
}
}   // namespace f4m_1409eb300

// @f4 0x1409eb340
// <lambda_f060e4654f0743dd57f5f0d73f67b8b3>::operator()   buildabot.cpp:873
namespace f4m_1409eb350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_143759a68[];
extern void* DAT_143759a88;
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);
void BSCRC32_GenerateCRC(void*, int, int);

int lambda_f060e465_op_call(Object2* apArg1, Object* apArg2)
{
    int tmp;
    unsigned char tmp2;
    int tmp3;
    char tmp4;
    if (apArg2 != 0 && apArg2->m1a == 0x90)
    {
        int value2 = apArg1->m0->m0;
        tmp = apArg2->m14;
        int value3 = apArg2->m14;
        tmp2 = value2;
        BSCRC32_GenerateCRC(&tmp3, value3, 0);
        int value4 = tmp3;
        if ((BSTScatterTableKernel_SetAt(DAT_143759a68, DAT_143759a88, tmp3, &tmp, &tmp2, &tmp4)) == 0)
        {
            do
            {
                BSTScatterTableBase_Rehash(DAT_143759a68);
            } while ((BSTScatterTableKernel_SetAt(DAT_143759a68, DAT_143759a88, value4, &tmp, &tmp2, &tmp4)) == 0);
        }
    }
    return 1;
}
}   // namespace f4m_1409eb350

// @f4 0x1409eb410
// <lambda_c21c5f34529991ea9027ebe831f07689>::operator()   buildabot.cpp:890
namespace f4m_1409eb420 {
struct Entry_1409eb420
{
    void* key;                       
    Entry_1409eb420* next;           
};

struct Object_1409eb420
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint8_t unk18;                   
    uint8_t unk19;                   
    uint8_t type;                    
};

extern uint32_t DAT_143759afc;
extern uint32_t DAT_143759b00;
extern uint32_t DAT_143759b04;
extern uint8_t DAT_143759af8;
extern Entry_1409eb420* DAT_143759b08;
extern Entry_1409eb420* DAT_143759b18;

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableBase_Rehash_2(uint8_t* table);

int lambda_c21c5f34_op_call(void* context, Object_1409eb420* object)
{
    if (object == 0 || object->type != 4)
        return true;

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, object, 0);
    uint32_t h = hash;

    Entry_1409eb420* freeSlot = 0;
    for (;;)
    {
        Entry_1409eb420* table = DAT_143759b18;
        if (table == 0)
            goto grow;

        uint32_t mask = DAT_143759afc - 1;
        uint32_t index = h & mask;
        Entry_1409eb420* head = &table[index];

        if (head->next == 0)
        {
            Entry_1409eb420* sentinel = DAT_143759b08;
            head->key = object;
            head->next = sentinel;
            --DAT_143759b00;
            return true;
        }

        Entry_1409eb420* current = head;
        do
        {
            if (current->key == object)
                return true;
            current = current->next;
        } while (current != DAT_143759b08);

        if (DAT_143759b00 != 0)
            goto insert;

    grow:
        BSTScatterTableBase_Rehash_2(&DAT_143759af8);
        continue;

    insert:
        uint32_t hint = DAT_143759b04;
        do
        {
            hint = (hint - 1) & mask;
            DAT_143759b04 = hint;
            Entry_1409eb420* slot = &table[hint];
            if (slot->next == 0)
                freeSlot = slot;
        } while (freeSlot == 0);

        --DAT_143759b00;

        uint32_t rehash;
        BSCRC32_GenerateCRC_2(&rehash, head->key, 0);
        uint32_t newIndex = rehash & (DAT_143759afc - 1);
        Entry_1409eb420* target = &table[newIndex];

        if (head == target)
        {
            Entry_1409eb420* next = head->next;
            freeSlot->key = object;
            freeSlot->next = next;
            head->next = freeSlot;
        }
        else
        {
            Entry_1409eb420* previous = target;
            while (previous->next != head)
            {
                Entry_1409eb420** field = &previous->next;
                previous = *field;
            }
            memcpy_s(freeSlot, sizeof(Entry_1409eb420), head, sizeof(Entry_1409eb420));
            previous->next = freeSlot;
            head->next = DAT_143759b08;
            head->key = object;
        }
        return true;
    }
}
}   // namespace f4m_1409eb420

// @f4 0x1409eb5d0
// <lambda_649289077383597c7ea50a892f113b34>::operator()   buildabot.cpp:807
namespace f4m_1409eb5e0 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> BuildABot_ModExclusionA;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult lambda_64928907_op_call(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::lambda_64928907_op_call(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        BuildABot_ModExclusionA.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eb5e0

// @f4 0x1409eb770
// <lambda_afbc0fb9bb830cc44bd7c5a9aa3df70f>::operator()   buildabot.cpp:918
namespace f4m_1409eb780 {
struct SelectableEntry_1409e8490;

struct Form_1409eb780 {
    uint8_t unk00[0xc0];
    uint16_t unkC0;                 
};

struct List_1409eb780 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    void** items;                   
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;                 
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t index;                 
};

struct Context_1409eb780 {
    void** unk00;
    void** unk08;
    uint8_t* flag;                  
};

extern void* BuildABot_pModRootNode;
extern void* BuildABot_pCurrentModNode;

void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t formId);
void* BuildABot_FindModTreeNode_2(void* manager, void* form, uint8_t flag);
void BuildABot_ModTreeNode_SetSelectedMod(SelectableEntry_1409e8490*, void*);
void BGSObjectInstanceExtra_AddMod(void* target, Form_1409eb780* form, uint8_t flag, bool a, bool b);

int lambda_afbc0fb9_op_call(Context_1409eb780* context, Form_1409eb780* form, uint8_t flag)
{
    if (!BGSKeyword_GetTypedKeywordByIndex(2, form->unkC0))
        return 1;

    void* resolved = BGSKeyword_GetTypedKeywordByIndex(2, form->unkC0);
    void* list = BuildABot_FindModTreeNode_2(BuildABot_pModRootNode, resolved, flag);
    if (BuildABot_pCurrentModNode == list || list == 0)
        return 1;

    List_1409eb780* typedList = (List_1409eb780*)list;
    void* entry;
    if (typedList->index < typedList->count)
        entry = typedList->items[typedList->index];
    else
        entry = 0;

    if (entry == form)
        return 1;

    BuildABot_ModTreeNode_SetSelectedMod(reinterpret_cast<SelectableEntry_1409e8490*>(list), form);

    void* current = *context->unk00;
    if (current != *context->unk08 && current != 0)
        BGSObjectInstanceExtra_AddMod(current, form, flag, true, true);

    *context->flag = 1;
    return 1;
}
}   // namespace f4m_1409eb780

// @f4 0x1409eb860
// <lambda_bb5ba120afa3d47dfd5fd926deefbf02>::operator()   buildabot.cpp:1089
namespace f4m_1409eb870 {
extern "C" {
    void BuildABot_CollectModsUnderNode(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t lambda_bb5ba120_op_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        BuildABot_CollectModsUnderNode(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1409eb870

// @f4 0x1409ebae0
// <lambda_0d46497f6be8c4887b0506352216eb60>::operator()   buildabot.cpp:1110
namespace f4m_1409ebaf0 {
// src: PC_PDB_2019 0x1409ebaf0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSConnectPoint_ChildOrigin_TagS[];
uint64_t BSTObjectArena_Add(uint64_t, uint64_t);
uint8_t* BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint8_t* BSTObjectArena_Reserve_2(uint8_t*);
uint8_t* NiObjectNET_GetExtraData(uint8_t*, uint8_t*);

uint32_t lambda_0d46497f_op_call(uint64_t a0, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    uint8_t* r3;
    uint32_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint8_t* r9;
    t0 = *(uint64_t*)(a1);
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(a1);
    t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40);
    if ((r1 != (uint64_t)0)) {
        r3 = NiObjectNET_GetExtraData((uint8_t*)r1, BSConnectPoint_ChildOrigin_TagS);
        if (((uint64_t)r3 != (uint64_t)0)) {
            t4 = *(uint32_t*)(r3 + 0x28);
            r5 = BGSObjectInstanceExtra_GetModFromID(t4);
            if (((uint64_t)r5 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8)))) {
                if ((*(uint8_t*)(r3 + 0x2c) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8) + 0x8))) {
                    BSTObjectArena_Add(*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10), r1);
                    return 0;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        t6 = *(uint64_t*)(a1);
        r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x30))(a1);
        if ((r7 != (uint64_t)0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18);
            r9 = BSTObjectArena_Reserve_2((uint8_t*)t8);
            if (((uint64_t)r9 != (uint64_t)0)) {
                *(uint64_t*)(r9) = (uint64_t)a1;
                _InterlockedIncrement((long*)(a1 + 0x8));
                v0 = r9;
            } else {
                v0 = 0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        return 0;
    }
}
}   // namespace f4m_1409ebaf0

// @f4 0x1409ebfb0
// BuildABot::SwapRace   buildabot.cpp:1236
namespace f4m_1409ebfc0 {
struct Context_1409ebfc0 {
    uint8_t unk00[0x1a];       
    uint8_t kind;              
};

struct Container_1409ebfc0 {
    void* unk00;               
    void** items;              
    void* unk10;               
    uint32_t count;            
    uint8_t unk1c[0x24];       
    void* selected;            
};

extern void* DAT_1459de238;
extern void* BuildABot_pModRootNode;
extern void* BuildABot_pCurrentModNode;

void* BuildABot_FindModTreeNode_2(void* item, void* needle, uint8_t flags);
void BuildABot_ChangeRace(Context_1409ebfc0* context);

void BuildABot_SwapRace(Context_1409ebfc0* context)
{
    void* needle = DAT_1459de238;
    if (needle == 0)
        return;

    Container_1409ebfc0* container = (*reinterpret_cast<Container_1409ebfc0**>(&BuildABot_pModRootNode));
    if (container == 0)
        return;

    void* found = 0;
    void* saved = BuildABot_pCurrentModNode;

    if (container->selected == needle) {
        found = container;
    } else {
        uint32_t count = container->count;
        uint32_t index = 0;
        if (count != 0) {
            do {
                if (found)
                    break;
                void* item = ((void**)container->items)[index];
                if (item)
                    found = BuildABot_FindModTreeNode_2(item, needle, 0xff);
                ++index;
            } while (index < count);
        }
    }

    if (found == 0)
        return;

    BuildABot_pCurrentModNode = found;
    BuildABot_ChangeRace(context->kind == 0x41 ? context : 0);
    BuildABot_pCurrentModNode = saved;
}
}   // namespace f4m_1409ebfc0

// @f4 0x1409ec0b0
// <lambda_f469b7090e0e7d30a1eda196568530e4>::operator()   buildabot.cpp:1260
namespace f4m_1409ec0c0 {
// The object the lookup runs on.  src: reasoned name
struct Object;

// The target record.  src: reasoned name
struct Target;

struct LookupOwner {
    Object* object;  // +0x00
};

// Registers the target with the object.  src: reasoned name
extern "C" void BSTArray_Add_4(Object* object, Target** target);

// Records the resolved object on the target's second part.  src: reasoned name
extern "C" void BSTArray_ForEach(void* part, Object** object);

// Registers the target, if there is one.  src: reasoned name
int32_t lambda_f469b709_op_call(LookupOwner* self, Target* target)
{
    if (target != NULL)
    {
        Target* local = target;

        Object* object = self->object;
        BSTArray_Add_4(object, &local);

        Object* copy = object;
        BSTArray_ForEach(reinterpret_cast<char*>(local) + 8, &copy);
    }

    return 1;
}
}   // namespace f4m_1409ec0c0

// @f4 0x1409ec110
// <lambda_f3875e8ca8916f1b55a4da74238955a4>::operator()   buildabot.cpp:1283
namespace f4m_1409ec120 {
// src: PC_PDB_2019 0x1409ec120
// Real name: <lambda_f3875e8ca8916f1b55a4da74238955a4>::operator()
// Original source file: Game/Interface/BuildABot.cpp

class BSScrapArrayAllocator;

struct BuildABotModEntry
{
	void* pMod;		// 0x00
	uint8_t ucIdx;	// 0x08
};

struct BuildABotModArray
{
	void* pAllocator;				// 0x00
	BuildABotModEntry* pData;		// 0x08
	uint32_t uiCapacity;			// 0x10
	uint32_t _pad14;				// 0x14
	BSTArrayBase arrayBase;			// 0x18
};

int lambda_f3875e8c_op_call(BuildABotModArray** ppArray, void* arMod, uint8_t ucIdx)
{
	BuildABotModArray* pArray = *ppArray;
	uint32_t uiCapacity = pArray->uiCapacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)pArray);
	uint32_t uiIndex = pArray->arrayBase.AddUninitialized(functor, uiCapacity, 0x10);

	if (uiIndex != (uint32_t)-1)
	{
		BuildABotModEntry* pEntry = pArray->pData + uiIndex;
		if (pEntry)
		{
			pEntry->pMod = arMod;
			pEntry->ucIdx = ucIdx;
		}
	}

	return 1;
}
}   // namespace f4m_1409ec120

// @f4 0x1409ec190
// BuildABot::HasModsWithRecipes   buildabot.cpp:1469
namespace f4m_1409ec1a0 {
namespace BGSMod { namespace Attachment { class Mod : public TESForm {}; } }

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(TESForm const* pForm);
};

typedef BGSMod::Attachment::Mod const* ModPtr;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { T const* p = (T const*)data; return *(p + (uint64_t)i); }
};

class BuildABot {
public:
    static bool HasModsWithRecipes(BSTArray<ModPtr, BSTArrayHeapAllocator> const& arModA);
};

// src: PC_PDB_2019 0x1409ec1a0
bool BuildABot::HasModsWithRecipes(BSTArray<ModPtr, BSTArrayHeapAllocator> const& arModA)
{
    bool bFound = false;
    for (uint32_t i = 0; i < arModA.size && !bFound; ++i)
        bFound = (arModA[i] != nullptr) && (BGSConstructibleObject::FindRecipe(arModA[i]) != nullptr);
    return bFound;
}
}   // namespace f4m_1409ec1a0

// @f4 0x1409ec1f0
// <lambda_d84a282d2677b08028b729488a375301>::operator()   buildabot.cpp:1503
namespace f4m_1409ec200 {
void BSShaderUtil_SetMaterialAlpha(void*, float, int);

int lambda_d84a282d_op_call(void* apArg1, void* apArg2)
{
    BSShaderUtil_SetMaterialAlpha(apArg2, 1.0f, 0);
    return 1;
}
}   // namespace f4m_1409ec200

// @f4 0x1409ec220
// <lambda_d84a282d2677b08028b729488a375301>::<helper_func_cdecl>   buildabot.cpp:1506
namespace f4m_1409ec230 {
void BSShaderUtil_SetMaterialAlpha(void*, float, int);

int lambda_d84a282d(void* apArg1)
{
    BSShaderUtil_SetMaterialAlpha(apArg1, 1.0f, 0);
    return 1;
}
}   // namespace f4m_1409ec230

// @f4 0x1409ec280
// <lambda_3981d10734893980a0e46d7b2f8411af>::operator()   buildabot.cpp:1530
namespace f4m_1409ec290 {
// src: PC_PDB_2019 0x1409ec290

namespace BGSMod {
    namespace Attachment {
        struct Mod;
    }
}

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
    };
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

typedef BSTTuple<const BGSMod::Attachment::Mod*, uint8_t> ModTuple;

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? nullptr : (T*)data; }
    const T* begin() const { return empty() ? nullptr : (const T*)data; }
    T* end() { return empty() ? nullptr : (T*)data + size; }
    const T* end() const { return empty() ? nullptr : (const T*)data + size; }
};

typedef BSTArray<ModTuple, BSScrapArrayAllocator> ModScrapArray;

typedef struct {
    const BGSMod::Attachment::Mod* const* apExludedMod;
    void* captured_1;
} InnerClosure;

extern "C" uint32_t lambda_30e194a1_op_call(void* closure, const ModTuple* item);

typedef struct {
    ModScrapArray* array;
    void* captured_1;

    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apExludedMod) const;
} lambda_3981d10734893980a0e46d7b2f8411af;

BSContainer::ForEachResult lambda_3981d10734893980a0e46d7b2f8411af::operator()(const BGSMod::Attachment::Mod* apExludedMod) const
{
    InnerClosure closure;
    closure.apExludedMod = &apExludedMod;
    closure.captured_1 = this->captured_1;

    for (const auto& item : *this->array) {
        if (lambda_30e194a1_op_call(&closure, &item) != BSContainer::kContinue) {
            break;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409ec290

// @f4 0x1409ec330
// <lambda_87b840ec8ae3dde552d1244bb67683b9>::operator()   buildabot.cpp:1560
namespace f4m_1409ec340 {
struct BSGeometry {
  virtual void Destroy() = 0;
  virtual void DeleteThis() = 0;
  volatile long references;
};
struct BSFixedString;
struct ModExtra {
  char extraData[0x28];
  unsigned modID;
  unsigned char index;
};
struct Mod;
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern ModExtra *NiObjectNET_GetExtraData(BSGeometry *, const BSFixedString &);
extern Mod *BGSObjectInstanceExtra_GetModFromID(unsigned);
extern void BuildABot_VATSHighlightUtils_SetHightlightedAvObject(BSGeometry *);
extern void BSShaderUtil_SetMaterialAlpha(BSGeometry *, float, bool);
extern void BSCRC32_GenerateCRC_2(unsigned *, const void *, unsigned);
extern float BuildABot_VATSHighlightUtils_fCurrentRemoveFade;
struct QueueAllocator {
  void *heap;
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct GeometrySet;
void BSTScatterTableBase_Rehash_3(GeometrySet *);
struct GeometrySet {
  struct Entry {
    Entry(BSGeometry *value, Entry *link) : key(value) {
      if (value)
        _InterlockedIncrement(&value->references);
      key = value;
      next = link;
    }
    BSGeometry *key;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(BSGeometry *key) {
    unsigned result;
    BSCRC32_GenerateCRC_2(&result, key, 0);
    return result;
  }
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool contains(Entry *p, BSGeometry *key) const {
    do {
      if (p->key == key)
        return true;
      p = p->next;
    } while (p != sentinel);
    return false;
  }
};

extern GeometrySet DAT_143759b40;
struct ModAndIndex {
  Mod *mod;
  unsigned char index;
};
struct lambda_87b840ec8ae3dde552d1244bb67683b9 {
  ModAndIndex selected;
  void *context;
  bool *highlighted;
  ChunkQueue<ModAndIndex> *mods;
  int operator()(BSGeometry *apGeom) const;
};
// src: PC_PDB_2019 0x1409ec340
int lambda_87b840ec8ae3dde552d1244bb67683b9::operator()(
    BSGeometry *apGeom) const {
  if (apGeom) {
    ModExtra *extra = NiObjectNET_GetExtraData(apGeom, BSConnectPoint_ChildOrigin_TagS);
    if (extra) {
      Mod *mod = BGSObjectInstanceExtra_GetModFromID(extra->modID);
      if (selected.mod == mod && selected.index == extra->index) {
        *highlighted = true;
        BuildABot_VATSHighlightUtils_SetHightlightedAvObject(apGeom);
      } else {
        unsigned char index = extra->index;
        unsigned found = ~0u, i = 0;
        for (const ModAndIndex &item : *mods) {
          if (item.mod == mod && item.index == index) {
            found = i;
            break;
          }
          ++i;
        }
        if (found != ~0u) {
          BSShaderUtil_SetMaterialAlpha(apGeom, BuildABot_VATSHighlightUtils_fCurrentRemoveFade, false);
          _InterlockedIncrement(&apGeom->references);
          unsigned value = GeometrySet::hash(apGeom);
          for (;;) {
            GeometrySet::Entry *cells = DAT_143759b40.entries;
            if (cells) {
              unsigned mask = DAT_143759b40.capacity - 1;
              GeometrySet::Entry *home = DAT_143759b40.bucket(value);
              if (!home->next) {
                new (home) GeometrySet::Entry(apGeom, DAT_143759b40.sentinel);
                --DAT_143759b40.freeCount;
                break;
              }
              if (DAT_143759b40.contains(home, apGeom))
                break;
              GeometrySet::Entry *slot = 0;
              if (DAT_143759b40.freeCount) {
                do {
                  DAT_143759b40.freeIndex =
                      (DAT_143759b40.freeIndex - 1) & mask;
                  GeometrySet::Entry *entry = cells + DAT_143759b40.freeIndex;
                  if (!entry->next)
                    slot = entry;
                } while (!slot);
                --DAT_143759b40.freeCount;
                GeometrySet::Entry *prev =
                    cells + (size_t(DAT_143759b40.hash(home->key)) &
                             (DAT_143759b40.capacity - 1));
                if (home == prev) {
                  new (slot) GeometrySet::Entry(apGeom, home->next);
                  home->next = slot;
                } else {
                  while (prev->next != home)
                    prev = prev->next;
                  memcpy_s(slot, sizeof(GeometrySet::Entry), home,
                           sizeof(GeometrySet::Entry));
                  prev->next = slot;
                  new (home) GeometrySet::Entry(apGeom, DAT_143759b40.sentinel);
                }
                break;
              }
            }
            BSTScatterTableBase_Rehash_3(&DAT_143759b40);
          }
          if (!_InterlockedDecrement(&apGeom->references))
            apGeom->DeleteThis();
        }
      }
    }
  }
  return 0;
}
}   // namespace f4m_1409ec340

// @f4 0x1409ec640
// <lambda_30e194a1260464a5089e5104ab4eda25>::operator()   buildabot.cpp:1533
namespace f4m_1409ec650 {
// Name fixed by the shared functor's RTTI/vtable mangling; declaration only.
class BSScrapArrayAllocator;

class Target_1409ec650 {
public:
    void* unk00;
};

class Owner_1409ec650 {
public:
    Target_1409ec650* unk00;
    void* unk08;
};

class Arg_1409ec650 {
public:
    void* unk00;
    uint8_t unk08;
};

// The array handle embedded in the allocator block below (Q5 flagged stand-in).
class Arr_1409ec650 {
public:
    uint32_t unk00;
    uint32_t unk04;
};

// Allocator block: two pointers, a count, a filler dword, and the array at +0x18 (Q5 flagged).
class ScrapAlloc_1409ec650 {
public:
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    Arr_1409ec650 unk18;
};

extern void* BuildABot_pModRootNode;

extern void* BuildABot_FindModTreeNode(void*, void*, uint8_t);
extern void BSTArrayBase_ctor(void*);
extern void BSTArrayBase_InitialReserve(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
extern void BuildABot_CollectModsUnderNode(void*, void*);
extern void BSTArray_ForEach_2(void*, void*);
extern void BSScrapArrayAllocator_Deallocate(void*);
extern void BSTArrayBase_dtor(void*);

// Returns 1 on every path: guard on the expected target, then queue and process the entry.
int lambda_30e194a1_op_call(Owner_1409ec650* owner, Arg_1409ec650* arg)
{
    if (arg->unk00 == owner->unk00->unk00) {
        void* entry = BuildABot_FindModTreeNode(BuildABot_pModRootNode, arg->unk00, arg->unk08);
        if (entry) {
            ScrapAlloc_1409ec650 alloc;
            alloc.unk00 = 0;
            alloc.unk08 = 0;
            alloc.unk10 = 0;
            BSTArrayBase_ctor(&alloc.unk18);
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
                reinterpret_cast<BSScrapArrayAllocator*>(&alloc));
            BSTArrayBase_InitialReserve(&alloc.unk18, functor, 0x14, 0x10);
            BuildABot_CollectModsUnderNode(entry, &alloc);
            void* copied = owner->unk08;
            BSTArray_ForEach_2(&alloc, &copied);
            if (alloc.unk08 != 0) {
                BSScrapArrayAllocator_Deallocate(&alloc);
                alloc.unk18.unk00 = 0;
            }
            BSTArrayBase_dtor(&alloc.unk18);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1409ec650

// @f4 0x1409ec760
// <lambda_e66688cdfe1a29012d1f37ff052c6d18>::operator()   buildabot.cpp:1543
namespace f4m_1409ec770 {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

WordAndByte* BSTObjectArena_Reserve_3(void* table);  // the slot to fill (null when none)

// src: reasoned name. A holder of the table.
struct TableHolder {
    void* table;  // 00
};

// src: reasoned name (one instance of a visitor template). Copies the value into the table's slot, if any; always
// asks for more.
uint32_t lambda_e66688cd_op_call(TableHolder* holder, const WordAndByte* value)
{
    WordAndByte* slot = BSTObjectArena_Reserve_3(holder->table);
    if (slot) {
        slot->word = value->word;
        slot->byte = value->byte;
    }
    return 1;
}
}   // namespace f4m_1409ec770

// @f4 0x1409ecce0
// <lambda_1ef4ff48b3b8297d2b183142e87ca39c>::operator()   buildabot.cpp:2090
namespace f4m_1409eccf0 {
// lambda_1ef4ff48_op_call: the build-a-bot twin of the ExamineMenu loose-mod lambda 0x140b256e0 (src: PC_PDB_2019 for the
// sibling; this one's lambda and parameter names are reasoned). Lambdas get compiler-made names, so the closure is spelled out as a struct and the
// call operator keeps its address name. For each mod on the examined item that has a loose-mod item (and is not
// tagged with the default object keyword at 0xb18), gives the player that loose mod unless the item already
// carries the same mod at the same rank.

class TESForm;
class BSExtraData;
class TESBoundObject;
class TESObjectMISC;
class BGSKeyword;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (BGSTypedKeywordValueArray<4>::HasKeyword)
template <int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod::GetLooseMod)
        class Mod
        {
        public:
            TESObjectMISC* GetLooseMod() const;

            char unk00[0xb0];
            BGSTypedKeywordValueArray<4> kKeywords;   // b0
        };
    }
}

// src: PC_PDB_2019 (BGSDefaultObjectManager, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance)
class BGSDefaultObjectManager
{
public:
    char unk000[0xb18];
    BGSKeyword* pModNoLooseModKeyword;   // b18 (reasoned name)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetModRank(unsigned int auiRank);

    volatile long iRefCount;        // 00
    BSExtraData* pHead;             // 08
    BSExtraData** ppTail;           // 10
    unsigned char* pPresence;       // 18
    unsigned int uiLockOwner;       // 20
    volatile long iLockCount;       // 24
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            T* pOld = pObject;
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectREFR::AddInventoryItem)
class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

extern TESObjectREFR* pPlayer;   // the player

// Callback state of the mod walk: finds whether the item already has this mod at this rank.
struct HasModAtRankFunctor
{
    const BGSMod::Attachment::Mod& rMod;
    const unsigned char& rRank;
    bool& rbFound;
};

// Wrapper the mod walk builds around a callback (skip flag, callback).
struct ModIndexDataVisitor
{
    const bool& rbSkipDisabled;
    HasModAtRankFunctor& rFunctor;
};



// The callback the mod walk is handed (a reference to the visitor).
struct BuildABotModFunctor
{
    ModIndexDataVisitor& rVisitor;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ForEachModIndexData<BuildABotModFunctor>)
class BGSObjectInstanceExtra
{
public:
    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    void ForEachMod(HasModAtRankFunctor& aFunctor, bool abSkipDisabled = false) const
    {
        ModIndexDataVisitor kVisitor = { abSkipDisabled, aFunctor };
        BuildABotModFunctor kFunctor = { kVisitor };
        ForEachModIndexData(kFunctor);
    }
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BuildABotAddLooseModFunctor
{
    BGSObjectInstanceExtra*& rpInstanceExtra;

    BSContainer::ForEachResult lambda_1ef4ff48_op_call(const BGSMod::Attachment::Mod& arMod, unsigned char acRank, unsigned char acNewRank) const throw();
};

BSContainer::ForEachResult BuildABotAddLooseModFunctor::lambda_1ef4ff48_op_call(const BGSMod::Attachment::Mod& arMod, unsigned char acRank, unsigned char acNewRank) const throw()
{
    bool bfound = false;
    TESObjectMISC* pLooseMod = arMod.GetLooseMod();
    if (pLooseMod && !arMod.kKeywords.HasKeyword(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pModNoLooseModKeyword))
    {
        HasModAtRankFunctor kFunctor = { arMod, acRank, bfound };
        rpInstanceExtra->ForEachMod(kFunctor);
        if (!bfound)
        {
            BSTSmartPointer<ExtraDataList> spExtra;
            spExtra = new ExtraDataList;
            spExtra->SetModRank(acNewRank);
            pPlayer->AddInventoryItem((TESBoundObject*)pLooseMod, spExtra, 1, 0, 0, 0);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eccf0

// @f4 0x1409ecee0
// BuildABot::QModPreviewQueued   buildabot.cpp:2126
namespace f4m_1409ecef0 {
extern uint8_t BuildABot_QueuedPreviewMod;

uint32_t BuildABot_QModPreviewQueued()
{
    return BuildABot_QueuedPreviewMod;
}
}   // namespace f4m_1409ecef0

// @f4 0x1409ed0c0
// <lambda_6fb9b56f6872c5efc59082ea3a5341c4>::operator()   buildabot.cpp:2167
namespace f4m_1409ed0d0 {
class IdTarget;

// src: modding community (TESForm: formID at +0x14)
struct TESForm {
    char unk00[0x14];
    uint32_t formID;  // 14
};

void BSTBTreePolicy_SetAtImpl(IdTarget* target, uint32_t* key, uint32_t* value);  // records the id

// src: reasoned name. A visitor recording the id of each form into its target.
struct RecordFormIdVisitor {
    uint32_t lambda_6fb9b56f_op_call(TESForm* const& form);

    IdTarget* target;  // 00
};

// Records a non-null form's id (as both key and value) and asks for the next form.
uint32_t RecordFormIdVisitor::lambda_6fb9b56f_op_call(TESForm* const& form)
{
    if (form) {
        uint32_t id = form->formID;
        BSTBTreePolicy_SetAtImpl(target, &id, &id);
    }
    return 1;
}
}   // namespace f4m_1409ed0d0

// @f4 0x1409ed110
// <lambda_c18696e48fc760642239272b3fe9a815>::operator()   buildabot.cpp:2177
namespace f4m_1409ed120 {
struct Form;
extern Form *TESForm_GetFormByNumericID(unsigned id);
void BSCRC32_GenerateCRC_2(unsigned *, const void *, unsigned);
struct FormSet;
void BSTScatterTableBase_Rehash_4(FormSet *);
struct FormSet {
  struct Entry {
    Entry(Form *value, Entry *link) : key(value), next(link) {}
    Form *key;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(Form *key) {
    unsigned result;
    BSCRC32_GenerateCRC_2(&result, key, 0);
    return result;
  }
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool contains(Entry *p, Form *key) const {
    do {
      if (p->key == key)
        return true;
      p = p->next;
    } while (p != sentinel);
    return false;
  }
};
struct FormPair {
  unsigned first, second;
  bool operator==(const FormPair &b) const {
    return first == b.first && second == b.second;
  }
};
struct FormReader;
struct LoadContext {
  FormReader *reader;
};
bool BSTBTreePolicy_QContainsKeyImpl(FormReader *, unsigned *);
extern FormSet DAT_143759a98, DAT_143759ac8;
extern FormPair *BuildABot_DirectionalExclusionA;
extern unsigned DAT_145a5f968;
int lambda_c18696e4_op_call(LoadContext *context, FormPair *pair) {
  if (BSTBTreePolicy_QContainsKeyImpl(context->reader, &pair->first)) {
    Form *form = TESForm_GetFormByNumericID(pair->second);
    if (form) {
      if (BSTBTreePolicy_QContainsKeyImpl(context->reader, &pair->second)) {
        unsigned value = DAT_143759a98.hash(form);
        for (;;) {
          FormSet::Entry *cells = DAT_143759a98.entries;
          if (cells) {
            unsigned mask = DAT_143759a98.capacity - 1;
            FormSet::Entry *home = DAT_143759a98.bucket(value);
            if (!home->next) {
              new (home) FormSet::Entry(form, DAT_143759a98.sentinel);
              --DAT_143759a98.freeCount;
              break;
            }
            if (DAT_143759a98.contains(home, form))
              break;
            FormSet::Entry *slot = 0;
            if (DAT_143759a98.freeCount) {
              do {
                DAT_143759a98.freeIndex = (DAT_143759a98.freeIndex - 1) & mask;
                FormSet::Entry *entry = cells + DAT_143759a98.freeIndex;
                if (!entry->next)
                  slot = entry;
              } while (!slot);
              --DAT_143759a98.freeCount;
              FormSet::Entry *prev =
                  cells + (size_t(DAT_143759a98.hash(home->key)) &
                           (DAT_143759a98.capacity - 1));
              if (home == prev) {
                new (slot) FormSet::Entry(form, home->next);
                home->next = slot;
              } else {
                while (prev->next != home)
                  prev = prev->next;
                memcpy_s(slot, sizeof(FormSet::Entry), home,
                         sizeof(FormSet::Entry));
                prev->next = slot;
                home->next = DAT_143759a98.sentinel;
                home->key = form;
              }
              break;
            }
          }
          BSTScatterTableBase_Rehash_4(&DAT_143759a98);
        }
      }
      unsigned found = ~0u;
      for (unsigned i = 0; i < DAT_145a5f968 && found == ~0u; ++i)
        if (BuildABot_DirectionalExclusionA[i] == *pair)
          found = i;
      if (found != ~0u) {
        unsigned value = DAT_143759ac8.hash(form);
        for (;;) {
          FormSet::Entry *cells = DAT_143759ac8.entries;
          if (cells) {
            unsigned mask = DAT_143759ac8.capacity - 1;
            FormSet::Entry *home =
                cells + (size_t(value) & static_cast<size_t>(mask));
            if (!home->next) {
              new (home) FormSet::Entry(form, DAT_143759ac8.sentinel);
              --DAT_143759ac8.freeCount;
              break;
            }
            if (DAT_143759ac8.contains(home, form))
              break;
            FormSet::Entry *slot = 0;
            if (DAT_143759ac8.freeCount) {
              do {
                DAT_143759ac8.freeIndex = (DAT_143759ac8.freeIndex - 1) & mask;
                FormSet::Entry *entry =
                    DAT_143759ac8.entries + DAT_143759ac8.freeIndex;
                if (!entry->next)
                  slot = entry;
              } while (!slot);
              --DAT_143759ac8.freeCount;
              FormSet::Entry *prev =
                  cells + (size_t(DAT_143759ac8.hash(home->key)) &
                           (DAT_143759ac8.capacity - 1));
              if (home == prev) {
                new (slot) FormSet::Entry(form, home->next);
                home->next = slot;
              } else {
                while (prev->next != home)
                  prev = prev->next;
                memcpy_s(slot, sizeof(FormSet::Entry), home,
                         sizeof(FormSet::Entry));
                prev->next = slot;
                home->next = DAT_143759ac8.sentinel;
                home->key = form;
              }
              break;
            }
          }
          BSTScatterTableBase_Rehash_4(&DAT_143759ac8);
        }
      }
    }
  }
  return true;
}
}   // namespace f4m_1409ed120

// @f4 0x1409ed730
// BuildABot::RevertMod   buildabot.cpp:2330
namespace f4m_1409ed740 {
extern unsigned char BuildABot_QueueRevertMod;
void BuildABot_QueuePreviewMod(int, int);

void BuildABot_RevertMod()
{
    BuildABot_QueuePreviewMod(0, 0);
    BuildABot_QueueRevertMod = 1;
}
}   // namespace f4m_1409ed740

// @f4 0x1409ed810
// <lambda_0180d53094bc8a2d7c312d10ca0d9a79>::operator()   buildabot.cpp:2348
namespace f4m_1409ed820 {
uint64_t BGSKeywordForm_GetFormAsKeywordForm(uint64_t);
uint64_t BGSKeywordForm_GetInstanceKeywordData(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_ForEachImpl(uint64_t, uint64_t);

extern unsigned char DAT_143759af8[];

uint32_t lambda_0180d530_op_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    uint64_t localState3;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value1 == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x38);
    if ((static_cast<uint8_t>((value2 >> 2)) & 1) == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = BGSKeywordForm_GetFormAsKeywordForm(value3);
    if (callResult1 == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t callResult2 = BGSKeywordForm_GetInstanceKeywordData(callResult1, value5);
    if (callResult2 == 0) {
        return 1;
    }
    localState2 = (callResult2 + 8);
    if ((callResult2 + 8) == 0) {
        return 1;
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = value8;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    localState3 = reinterpret_cast<uintptr_t>(&localState1);
    BSTScatterTableBase_ForEachImpl(reinterpret_cast<uintptr_t>(DAT_143759af8), reinterpret_cast<uintptr_t>(&localState3));
    return 1;
}
}   // namespace f4m_1409ed820

// @f4 0x1409ed8c0
// <lambda_5b65a8b54432dcb9c63fc9a0e26454bf>::operator()   buildabot.cpp:2358
namespace f4m_1409ed8d0 {
// src: reasoned name. The object asked (vtable slot 1 answers for an argument).
class AnsweringObject {
public:
    virtual void V00();
    virtual bool Answer(void* argument, uint32_t mode);  // 08
};

// src: reasoned name. Holds the object asked.
struct AnsweringHolder {
    AnsweringObject* object;  // 00
};

// src: reasoned name. A visitor functor: where to store the answer and the holder of the object asked.
struct AnswerFunctor {
    bool* answer;              // 00
    AnsweringHolder* holder;   // 08
};

// src: reasoned name (one instance of a visitor template). Stores the object's answer for the argument; asks for the
// next one while the answer is false.
uint32_t lambda_5b65a8b5_op_call(AnswerFunctor* functor, void* argument)
{
    *functor->answer = functor->holder->object->Answer(argument, 0);
    return *functor->answer == false;
}
}   // namespace f4m_1409ed8d0

// @f4 0x1409ed910
// <lambda_02efe055be08771e6288b090d68af45a>::operator()   buildabot.cpp:2389
namespace f4m_1409ed920 {
extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

// src: reasoned name. The object whose part at +0x110 is updated.
struct HandlePartOwner {
    char unk000[0x110];
    char part[8];  // 110
};

void MagicTarget_Dispel(void* part, void* argument, uint32_t* handle, void* extra);  // updates the part

// src: reasoned name. A functor holding (through a pointer) the object.
struct HandlePartFunctor {
    HandlePartOwner** owner;  // 00
};

// src: reasoned name (one instance of a visitor template). Updates the owner's part for the argument with an invalid
// handle; always asks for the next one.
uint32_t lambda_02efe055_op_call(HandlePartFunctor* functor, void* argument)
{
    uint32_t handle = BSUntypedPointerHandle_hNull;
    MagicTarget_Dispel((*functor->owner)->part, argument, &handle, 0);
    return 1;
}
}   // namespace f4m_1409ed920

// @f4 0x1409ed960
// <lambda_d4369bdd300b55d316418538380df682>::operator()   buildabot.cpp:2400
namespace f4m_1409ed970 {

class TESForm
{
public:
    uint64_t unknown00, unknown08, unknown10;
    uint16_t unknown18;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

// src: modding community; F4SE GameObjects.h
class TESObjectWEAP : public TESBoundObject
{
public:
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    uint64_t unknown60, unknown68, unknown70, unknown78;
    uint64_t unknown80, unknown88, unknown90, unknown98;
    uint64_t unknownA0, unknownA8, unknownB0, unknownB8;
    uint64_t unknownC0, unknownC8, unknownD0, unknownD8;
    uint64_t unknownE0, unknownE8, unknownF0, unknownF8;
    uint64_t unknown100, unknown108, unknown110, unknown118;
    uint64_t unknown120, unknown128, unknown130, unknown138;
    uint64_t unknown140, unknown148, unknown150, unknown158;
    uint64_t unknown160, unknown168, unknown170, unknown178;
    uint64_t unknown180, unknown188, unknown190, unknown198;
    uint64_t unknown1A0, unknown1A8, unknown1B0, unknown1B8;
    uint64_t unknown1C0, unknown1C8, unknown1D0, unknown1D8;
    uint64_t unknown1E0, unknown1E8, unknown1F0;
    TESForm* addAmmoList;
};

class TBO_InstanceData
{
public:
    uint64_t unknown00, unknown08, unknown10, unknown18;
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    TESForm* addAmmoList;
};

class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int stackIndex) const;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    BSTSmallArrayHeapAllocatorCore() : capacity(0), local(1) {}

    uint32_t capacity : 31;
    uint32_t local : 1;
    void* heapData;
    uint64_t inlineStorage;
};

struct RemovalData
{
    BSTSmallArrayHeapAllocatorCore allocation;
    BSTArrayBase array;
    TESForm* item;
    uint64_t count;
    __m128i extra;
    void* context;
};

class TESObjectREFR;
struct InventoryRemovalVtable
{
    void* precedingSlots[109];
    void (*RemoveItem)(TESObjectREFR*, TESForm**, RemovalData*);
};

class TESObjectREFR
{
public:
    void RemoveAllFromLeveledItem(TESForm* object);
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* object) const;

    InventoryRemovalVtable* vtable;
};

void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

struct BuildABotRemoval
{
    TESObjectREFR* workshop;
};

// src: reasoned name; removes the item selected by the build-a-bot callback
int RemoveBuildABotItem(const BuildABotRemoval* callback, TESForm* apObj)
{
    TESForm* removeData = apObj;
    if (removeData) {
        const uint8_t leveledItemForm = 0x38;
        const uint8_t weaponForm = 0x2b;
        if (removeData->formType == leveledItemForm) {
            callback->workshop->RemoveAllFromLeveledItem(removeData);
            return 1;
        }

        if (removeData->formType == weaponForm) {
            const TESObjectWEAP* object = static_cast<const TESObjectWEAP*>(removeData);
            const BGSInventoryItem* item = callback->workshop->GetInventoryItem(object);
            TBO_InstanceData* instance = item ? item->GetInstanceData(0) : nullptr;
            TESForm* leveledItem = instance ? instance->addAmmoList : object->addAmmoList;
            callback->workshop->RemoveAllFromLeveledItem(leveledItem);
        }

        RemovalData removal;
        BSTArrayBase_ctor(&removal.array);
        TESObjectREFR* workshop = callback->workshop;
        removal.extra = _mm_setzero_si128();
        removal.item = removeData;
        removal.count = 1;
        removal.context = nullptr;
        TESForm* removedItem;
        workshop->vtable->RemoveItem(workshop, &removedItem, &removal);
        if (removal.allocation.local || removal.allocation.heapData) {
            removal.allocation.Deallocate();
            removal.array.size = 0;
        }
        BSTArrayBase_dtor(&removal.array);
    }
    return 1;
}
}   // namespace f4m_1409ed970

// @f4 0x1409eda80
// <lambda_00226b034d504f2f63cf0931873ac8ed>::operator()   buildabot.cpp:2461
namespace f4m_1409eda90 {
class TESForm {
public:
    char pad00[0x1A];
    uint8_t formType;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

class BSScrapArrayAllocator {
public:
    void* pAllocator;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void push_back(const T& arVal) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (idx != static_cast<uint32_t>(-1)) {
            T* slot = static_cast<T*>(this->pData) + idx;
            if (slot) {
                ::new (slot) T(arVal);
            }
        }
    }
};

struct InnerLambda {
    TESForm** apObj;
    BSTArray<TESForm*, BSScrapArrayAllocator>* pArray;
    bool* pAdded;
};

struct SetShim {
    InnerLambda* pLambda;
};

extern "C" {
extern char DAT_143759af8[];
void BSTScatterTableBase_ForEachImpl_2(void* pSet, SetShim* pShim);
}

// src: PC_PDB_2019 0x1409eda90
struct BuildABotFormCollector {
    BSTArray<TESForm*, BSScrapArrayAllocator>* pArray;

    uint32_t operator()(TESForm* apObj) const {
        if (apObj && TESContainer::ContainerCanHoldForm(apObj)) {
            bool added = false;
            if (apObj->formType == 0x2B) {
                InnerLambda inner = { &apObj, pArray, &added };
                SetShim shim = { &inner };
                BSTScatterTableBase_ForEachImpl_2(DAT_143759af8, &shim);
                if (added) {
                    return 1;
                }
            }
            pArray->push_back(apObj);
        }
        return 1;
    }
};

uint32_t (BuildABotFormCollector::*g_ForceEmit)(TESForm*) const = &BuildABotFormCollector::operator();
}   // namespace f4m_1409eda90

// @f4 0x1409edc10
// <lambda_a26676419067b21917aaf99eca75ac33>::operator()   buildabot.cpp:2469
namespace f4m_1409edc20 {
// The polymorphic query object stored inline at offset 0x158 of the inner
// object.  Its second virtual slot is the predicate tested below.
struct Query158 {
    virtual void Unused();
    virtual bool Evaluate(void* context, void* reserved);
};

struct Inner158 {
    char pad[0x158];
    Query158 query;
};

struct Level0 {
    Inner158* inner;
};

// Receiver of lambda_a2667641_op_call: three pointers.
struct Holder {
    Level0* level0;
    void* array;
    bool* flag;
};

extern "C" void BSTArray_Insert(void* array, uint32_t index, void* source);

bool lambda_a2667641_op_call(Holder* self, void* context)
{
    if (self->level0->inner->query.Evaluate(context, 0)) {
        BSTArray_Insert(self->array, 0, self->level0);
        *self->flag = true;
    }
    return !*self->flag;
}
}   // namespace f4m_1409edc20

// @f4 0x1409edc70
// <lambda_d208a4e3dbbf0a925b7d6401f837365f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409edc80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_d208a4e3_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409edc80

// @f4 0x1409edcf0
// <lambda_2fc8691ba9d4bdf9cd9b9a0966db9a6b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409edd00 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_2fc8691b_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409edd00

// @f4 0x1409edd70
// <lambda_26932a30ce6409c50aa4cd7fa8a37bfc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409edd80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_26932a30_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409edd80

// @f4 0x1409ede00
// <lambda_3796fd18cbed2be2607185e9aeabe0af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409ede10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409ede10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409ede10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409ede10* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1409ede10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3796fd18_op_call(void* context, Entry1409ede10** item)
{
    EntryManager1409ede10* manager = DAT_1438ccfd0;
    Entry1409ede10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409ede10

// @f4 0x1409ede50
// <lambda_3796fd18cbed2be2607185e9aeabe0af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409ede60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3796fd18(ManagedObject* const& object)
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
}   // namespace f4m_1409ede60

// @f4 0x1409eded0
// <lambda_5819177236ca107d6e517d1d46c118fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409edee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_58191772_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409edee0

// @f4 0x1409edef0
// <lambda_5819177236ca107d6e517d1d46c118fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409edf00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_58191772(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409edf00

// @f4 0x1409edf20
// <lambda_41deef7d3169bc3cb82511502f55dc4d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409edf30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409edf30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409edf30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409edf30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409edf30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_41deef7d_op_call(void* context, Entry1409edf30** item)
{
    EntryManager1409edf30* manager = DAT_1458cd0a0;
    Entry1409edf30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409edf30

// @f4 0x1409edf70
// <lambda_41deef7d3169bc3cb82511502f55dc4d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409edf80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_41deef7d(ManagedObject* const& object)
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
}   // namespace f4m_1409edf80

// @f4 0x1409ee060
// <lambda_95d94ec2c3fddc31ca6725f36b362d2a>::operator()   aiprocess.h:1441
namespace f4m_1409ee070 {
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
int lambda_95d94ec2_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409ee070

// @f4 0x1409ee0a0
// <lambda_07226dc8b923b450aec51fc88f39f460>::operator()   aiprocess.h:1453
namespace f4m_1409ee0b0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_07226dc8_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_1409ee0b0

// @f4 0x1409ee2c0
// <lambda_4c7f5157e4f0d0b1296317260e262d8e>::operator()   aiprocess.h:1441
namespace f4m_1409ee2d0 {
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
int lambda_4c7f5157_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409ee2d0

// @f4 0x1409ee310
// <lambda_6698172e58550aaf5232b719c08ca633>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409ee320 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_afbc0fb9_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_afbc0fb9_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_6698172e_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_6698172e_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409ee320

// @f4 0x1409ee390
// <lambda_89f2ec480f88df49e710b9d573234395>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409ee3a0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_f3875e8c_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_f3875e8c_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_89f2ec48_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_89f2ec48_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409ee3a0

// @f4 0x1409ee410
// <lambda_878728b65e2b050df456ad379f30deb7>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409ee420 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_1ef4ff48_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option, uint8_t);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_1ef4ff48_op_call(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_878728b6_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_878728b6_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409ee420

// @f4 0x1409ee4a0
// <lambda_ad5a55a44fe1c0c45c9d4b484c8f61c2>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409ee4b0 {
__int64 BGSObjectInstanceExtra_GetModFromID(int);

int lambda_ad5a55a4_op_call(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1012;
    __int64 v1022;
    __int64 v1021;
    
    unsigned int v1023;
    
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1032;
    {
      unsigned int v1024;
    unsigned char t5;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (unsigned int)((int)1);
    v1012 = (__int64)BGSObjectInstanceExtra_GetModFromID((int)((int)(v1005)));
    
        if (v1012 != (__int64)0) {
          __int64 v1028;
            v1021 = (__int64)(*(__int64*)((char*)(v1004)));
            if ((unsigned char)*(unsigned char*)((char*)(v1006) + 6) == (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1021)));
                if ((unsigned char)*(unsigned char*)((char*)(v1022)) != (unsigned char)0) {
                    v1023 = (unsigned int)(*(int*)((char*)(v1012) + 16));
                    v1024 = (unsigned int)(v1023 >> (unsigned char)7);
                    t5 = (unsigned char)((unsigned char)(v1007) & (unsigned char)(v1024));
                    if (t5 != (unsigned char)0) {
                        ;
        v1032 = (unsigned int)(v1007);
        { ret_p2 = (int)((int)(v1032)); goto exit_p2;
                    }
                }
                }
              {
                auto t1 = *(__int64*)((char*)(v1021) + 8);
                v1025 = (__int64)(t1);
              }
                if (v1012 == (__int64)*(__int64*)((char*)(v1025))) {
                    v1026 = (__int64)(*(__int64*)((char*)(v1025) + 8));
                    v1027 = (unsigned int)(*(unsigned char*)((char*)(v1026)));
                    if ((unsigned char)*(unsigned char*)((char*)(v1006) + 4) == (unsigned char)(v1027)) {
                        v1028 = (__int64)(((*(__int64*)((char*)(v1025) + 16))));
                        *(unsigned char*)((char*)(v1028)) = (unsigned char)((unsigned char)(v1007));
                    }
                }
                v1029 = (__int64)(*(__int64*)((char*)(v1025) + 16));
                v1030 = (unsigned int)((unsigned int)0);
                v1007 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1029)) == (unsigned char)(v1030));
            }
        }
    } while (0);
    v1032 = (unsigned int)(v1007);
    ret_p2 = (int)((int)(v1032));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1409ee4b0

// @f4 0x1409ee560
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Add<std::nullptr_t>   bstarray.inl:629
namespace f4m_1409ee570 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_5(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_1409ee570

// @f4 0x1409ee5c0
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::Add<BSFadeNode *>   bstobjectarena.h:195
namespace f4m_1409ee5d0 {
// src: reasoned name. A counted object (count at +8).
class PushedCountedObject {
public:
    virtual ~PushedCountedObject();

    long refCount;  // 08
};

// src: reasoned name. A container whose item count is at +0x38.
struct PushContainer5D0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

PushedCountedObject** BSTObjectArena_Reserve_2(PushContainer5D0* container);  // makes room for one more item

// src: reasoned name (one instance of a push template). Appends a counted reference to the object and returns the
// new item's index.
uint32_t BSTObjectArena_Add_2(PushContainer5D0* container, PushedCountedObject* object)
{
    PushedCountedObject** slot = BSTObjectArena_Reserve_2(container);
    if (slot) {
        *slot = object;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    return container->count - 1;
}
}   // namespace f4m_1409ee5d0

// @f4 0x1409ee600
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::Add<BSGeometry *>   bstobjectarena.h:195
namespace f4m_1409ee610 {
// src: reasoned name. A counted object (count at +8).
class PushedCountedObject {
public:
    virtual ~PushedCountedObject();

    long refCount;  // 08
};

// src: reasoned name. A container whose item count is at +0x38.
struct PushContainer610 {
    char unk00[0x38];
    uint32_t count;  // 38
};

PushedCountedObject** BSTObjectArena_Reserve_4(PushContainer610* container);  // makes room for one more item

// src: reasoned name (one instance of a push template). Appends a counted reference to the object and returns the
// new item's index.
uint32_t BSTObjectArena_Add(PushContainer610* container, PushedCountedObject* object)
{
    PushedCountedObject** slot = BSTObjectArena_Reserve_4(container);
    if (slot) {
        *slot = object;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    return container->count - 1;
}
}   // namespace f4m_1409ee610

// @f4 0x1409ee640
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Add<BGSMod::Attachment::Mod *>   bstarray.inl:629
namespace f4m_1409ee650 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1409ee650

// @f4 0x1409ee6a0
// AddUnique<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1409ee6b0 {
// src: PC_PDB_2019 0x1409ee6b0

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSMod::Attachment::Mod const*, unsigned char> ModIndexPair;
typedef BSTArray<ModIndexPair, BSTArrayHeapAllocator> ModIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ModIndexPair, BSTArrayHeapAllocator>(
    ModIndexArray& arArray, ModIndexPair const& arValue);
}   // namespace f4m_1409ee6b0

// @f4 0x1409ee760
// BSCRC32::CRC<NiPointer<BSGeometry> >   bscrc32.h:107
namespace f4m_1409ee770 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1409ee770

// @f4 0x1409ee780
// BSCRC32::CRC<NiPointer<BSGeometry> >   bscrc32.h:96
namespace f4m_1409ee790 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_1409ee790

// @f4 0x1409ee7a0
// ClearArray<BuildABot::ModTreeNode,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1409ee7b0 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BuildABot_ModTreeNode_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_f(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            BuildABot_ModTreeNode_dtor(element);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1409ee7b0

// @f4 0x1409ee990
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_1409ee9a0 {
class Unknown1409ee9a0Mod;

// A pair of a mod and its index.  src: PC_PDB_2019 0x1409ee9a0 (BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>)
struct Unknown1409ee9a0Tuple {
    Unknown1409ee9a0Tuple(const Unknown1409ee9a0Tuple& other) : first(other.first), second(other.second) {}
    Unknown1409ee9a0Tuple& operator=(const Unknown1409ee9a0Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    const Unknown1409ee9a0Mod* first;
    uint8_t second;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1409ee9a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1409ee9a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSScrapArray of the tuples.
class Unknown1409ee9a0ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool BSTArray_SetSize(uint32_t auiSize);

    Unknown1409ee9a0Tuple& operator[](uint32_t index) { return static_cast<Unknown1409ee9a0Tuple*>(data)[index]; }
};

// A position in the array.
class Unknown1409ee9a0Iterator {
public:
    explicit Unknown1409ee9a0Iterator(Unknown1409ee9a0Tuple* item) : item(item) {}
    Unknown1409ee9a0Tuple& operator*() const { return *item; }
    Unknown1409ee9a0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409ee9a0Iterator& other) const { return item != other.item; }

    Unknown1409ee9a0Tuple* item;
};

// A BSTArray of the tuples on the heap allocator.
class Unknown1409ee9a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1409ee9a0Iterator begin() const
    {
        Unknown1409ee9a0Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1409ee9a0Tuple*>(data);
        }
        return Unknown1409ee9a0Iterator(first);
    }
    Unknown1409ee9a0Iterator end() const
    {
        Unknown1409ee9a0Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1409ee9a0Tuple*>(data) + size;
        }
        return Unknown1409ee9a0Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo(Unknown1409ee9a0ScrapArray& arDestArray) const;
};

bool Unknown1409ee9a0Array::BSTArray_CopyTo(Unknown1409ee9a0ScrapArray& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.BSTArray_SetSize(size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1409ee9a0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown1409ee9a0Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1409ee9a0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown1409ee9a0Tuple));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown1409ee9a0Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1409ee9a0

// @f4 0x1409eeb30
// Find<BSConnectPoint::ChildOrigin const *,ArrayEqualFunctor<BSConnectPoint::ChildOrigin const *,BSConnectPoint::ChildOrigin const *>,BSTObjectArenaScrapAlloc,BSConnectPoint::ChildOrigin const *,32>   bstarrayalg.h:226
namespace f4m_1409eeb40 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock1409eeb40 {
    void* items[32];
    PointerBlock1409eeb40* next;
};

struct SegmentIterator1409eeb40 {
    void** current;
    PointerBlock1409eeb40* block;

    SegmentIterator1409eeb40(void** position, PointerBlock1409eeb40* owner) : current(position), block(owner) {}
    SegmentIterator1409eeb40(const SegmentIterator1409eeb40& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray1409eeb40 {
    void* unk00;
    PointerBlock1409eeb40* readBlock;
    void* unk10;
    PointerBlock1409eeb40* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock1409eeb40* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1409eeb40 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1409eeb40(Normalize(writeCursor), 0)
                                         : SegmentIterator1409eeb40(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1409eeb40(SegmentedPointerArray1409eeb40* array, void* const* value)
{
    int index = 0;
    SegmentIterator1409eeb40 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock1409eeb40* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1409eeb40

// @f4 0x1409eec10
// Find<BGSMod::Attachment::Mod const *,ArrayEqualFunctor<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *>,BSTArrayHeapAllocator,BGSMod::Attachment::Mod const *>   bstarrayalg.h:197
namespace f4m_1409eec20 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409eec20

// @f4 0x1409eec60
// Find<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator,BGSMod::Attachment::Mod const *>   bstarrayalg.h:220
namespace f4m_1409eec70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409eec70

// @f4 0x1409eecf0
// Find<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,ArrayEqualFunctor<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >,BSTObje   bstarrayalg.h:226
namespace f4m_1409eed00 {
// 16-byte element: a pointer and a byte tag.  src: reasoned layout (both compared)
struct TaggedPointer1409eed00 {
    void* pointer;
    uint8_t tag;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1409eed00 {
    TaggedPointer1409eed00 items[32];
    Block1409eed00* next;
};

struct SegmentIterator1409eed00 {
    TaggedPointer1409eed00* current;
    Block1409eed00* block;

    SegmentIterator1409eed00(TaggedPointer1409eed00* position, Block1409eed00* owner) : current(position), block(owner) {}
    SegmentIterator1409eed00(const SegmentIterator1409eed00& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1409eed00 {
    void* unk00;
    Block1409eed00* readBlock;
    void* unk10;
    Block1409eed00* lastBlock;
    void* unk20;
    TaggedPointer1409eed00* writeCursor;
    TaggedPointer1409eed00* readCursor;

    inline TaggedPointer1409eed00* Normalize(TaggedPointer1409eed00* position) const
    {
        Block1409eed00* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (TaggedPointer1409eed00*)block->next;
        }
        return position;
    }

    inline SegmentIterator1409eed00 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1409eed00(Normalize(writeCursor), 0)
                                         : SegmentIterator1409eed00(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPairArray_IndexOf_1409eed00(SegmentedArray1409eed00* array, const TaggedPointer1409eed00* value)
{
    int index = 0;
    SegmentIterator1409eed00 it = array->Begin();
    TaggedPointer1409eed00* end = array->Normalize(array->writeCursor);
    TaggedPointer1409eed00* current = it.current;
    Block1409eed00* block = it.block;
    while (current != end) {
        if (current->pointer == value->pointer && current->tag == value->tag)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (TaggedPointer1409eed00*)block;
        }
    }
    return -1;
}
}   // namespace f4m_1409eed00

// @f4 0x1409eedd0
// Find<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,ArrayEqualFunctor<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >,BSTArra   bstarrayalg.h:197
namespace f4m_1409eede0 {
struct Object;

struct ObjectEntry
{
    Object* object;
    uint8_t kind;

    bool operator==(const ObjectEntry& other) const
    {
        return object == other.object && kind == other.kind;
    }
};

struct ObjectEntryArray
{
    ObjectEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    uint32_t Find_3(const ObjectEntry& key, uint32_t startIndex) const;
};

uint32_t ObjectEntryArray::Find_3(const ObjectEntry& key, uint32_t startIndex) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = startIndex; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1409eede0

// @f4 0x1409eee40
// Find<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator,BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >   bstarrayalg.h:220
namespace f4m_1409eee50 {
struct KeyedFlag {
    uint64_t key;
    uint8_t kind;
};

struct KeyedFlagArray {
    KeyedFlag* data;
    uint64_t unk08;
    uint32_t size;

    int32_t Find_4(const KeyedFlag& item) const;
};

// Index of the entry equal to item (key and kind), or -1.
int32_t KeyedFlagArray::Find_4(const KeyedFlag& item) const {
    int32_t found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (data[i].key == item.key && data[i].kind == item.kind) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1409eee50

// @f4 0x1409eeea0
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BuildABot::ModTreeNode> >   bstarray.h:676
namespace f4m_1409eeeb0 {
// BSTArray_ForEach_3: destroys every item an array points to with BuildABot_ModTreeNode_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void BuildABot_ModTreeNode_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_3(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BuildABot_ModTreeNode_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1409eeeb0

// @f4 0x1409eef30
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::ForEach<<lambda_00226b034d504f2f63cf0931873ac8ed> >   bstarray.h:712
namespace f4m_1409eef40 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker_1409eda90 {
public:
    uint32_t lambda_00226b03_op_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_4(WalkedElementArray* array, ElementWalker_1409eda90* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->lambda_00226b03_op_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409eef40

// @f4 0x1409eefa0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_0180d53094bc8a2d7c312d10ca0d9a79> >   bstarray.h:712
namespace f4m_1409eefb0 {
class TESFile;
class TBO_InstanceData;
class EquippedItemData;
class BGSKeyword;
class KeywordSet;

// src: PC_PDB_2019 (BSTArray).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: modding community (equip slot layout and flags).
class BGSEquipSlot : public TESForm
{
public:
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> parentSlots;
    uint32_t slotFlags;
};

// src: PC_PDB_2019 (EquippedItem); reasoned names for the item fields.
class EquippedItem
{
public:
    TESForm* form;
    const TBO_InstanceData* instanceData;
    const BGSEquipSlot* equipSlot;
    EquippedItemData* equippedData;
    uint32_t stackID;
};

// src: PC_PDB_2019 (BGSKeywordForm and its methods).
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* form);
    const BGSKeywordForm* GetInstanceKeywordData(const TBO_InstanceData* instanceData) const;

    // src: reasoned name for the form's keyword list.
    struct KeywordList
    {
        BGSKeyword** entries;
        uint32_t count;
    } keywords;
};

// src: reasoned names for the state captured during keyword iteration.
struct EquippedItemVisitor
{
    void* context;
};

struct EquippedKeywordVisitor
{
    void* context;
    const BGSKeywordForm::KeywordList* const& keywords;
};

struct KeywordSetVisitor
{
    const EquippedKeywordVisitor& visitor;
};

extern const KeywordSet DAT_143759af8;
void BSTScatterTableBase_ForEachImpl(const KeywordSet* set, const KeywordSetVisitor& visitor);

// src: PC_PDB_2019 (ForEachResult).
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 0x1409eefb0
BSContainer::ForEachResult BSTArray_ForEach_5(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>& items, const EquippedItemVisitor& functor)
{
    const EquippedItem* current = nullptr;
    if (items.size)
        current = static_cast<const EquippedItem*>(items.data);
    const EquippedItem* end;
    if (!items.size)
        end = nullptr;
    else
        end = static_cast<const EquippedItem*>(items.data) + items.size;
    for (; current != end; ++current)
    {
        if (current->equipSlot && (static_cast<uint8_t>(current->equipSlot->slotFlags >> 2) & 1))
        {
            const BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(current->form);
            const BGSKeywordForm* instanceKeywords =
                keywordForm ? keywordForm->GetInstanceKeywordData(current->instanceData) : nullptr;
            const BGSKeywordForm::KeywordList* keywords =
                instanceKeywords ? &instanceKeywords->keywords : nullptr;
            if (keywords)
            {
                const EquippedKeywordVisitor keywordVisitor = {functor.context, keywords};
                const KeywordSetVisitor visitor = {keywordVisitor};
                BSTScatterTableBase_ForEachImpl(&DAT_143759af8, visitor);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409eefb0

// @f4 0x1409ef080
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::ForEach<<lambda_02efe055be08771e6288b090d68af45a> >   bstarray.h:700
namespace f4m_1409ef090 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void** m0; // +0x0
    uint8_t pad8[0x8];
    uint32_t m10; // +0x10

    bool empty() const { return m10 == 0; }
    void** begin() const { return empty() ? 0 : m0; }
    void** end() const { return empty() ? 0 : m0 + m10; }
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    Object5* volatile m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

extern volatile int BSUntypedPointerHandle_hNull;
void MagicTarget_Dispel(void*, void*, void*, int);

int BSTArray_ForEach_6(Object* apArg1, Object3* apArg2)
{
    void** cur = apArg1->begin();
    void** last = apArg1->end();
    for (; cur != last; ++cur)
    {
        void* item = (*cur);
        int tmp = BSUntypedPointerHandle_hNull;
        MagicTarget_Dispel(&apArg2->m0->m0->m110, item, &tmp, 0);
    }
    return 1;
}
}   // namespace f4m_1409ef090

// @f4 0x1409ef100
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_059a822cefd8cca11f4031d6b6262ff6> >   bstarray.h:712
namespace f4m_1409ef110 {
struct Item;

// Arguments forwarded to each visit.
struct VisitArgs
{
    void* first;   // 0x00
    void* second;  // 0x08
};

uint32_t BGSEquipSlot_ForEachBaseSlot(Item* item, void* first, void* second);

// BSTArray<Item*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Item** items() const { return static_cast<Item**>(data); }
    Item** begin() const { return size == 0 ? 0 : items(); }
    Item** end() const { return size == 0 ? 0 : items() + size; }
};

// Holds the items being visited.
struct ItemOwner
{
    ItemArray items;  // 0x00

    uint32_t BSTArray_ForEach_7(const VisitArgs& args);
};

// Visits every item while the visit asks to continue (1); returns the result that stopped it.
uint32_t ItemOwner::BSTArray_ForEach_7(const VisitArgs& args)
{
    uint32_t result = 1;
    for (Item* item : items)
    {
        result = BGSEquipSlot_ForEachBaseSlot(item, args.first, args.second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef110

// @f4 0x1409ef1f0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::ForEach<<lambda_30e194a1260464a5089e5104ab4eda25> >   bstarray.h:700
namespace f4m_1409ef200 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t lambda_30e194a1_op_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_8(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = lambda_30e194a1_op_call(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef200

// @f4 0x1409ef260
// BSTSetBase<BSTSetTraits<BGSMod::Attachment::Mod const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_3981d10734893980a0e46d7b2f8411af> >   bstset.h:102
namespace f4m_1409ef270 {
void BSTScatterTableBase_ForEachImpl_3(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_3((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1409ef270

// @f4 0x1409ef280
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::ForEach<<lambda_5340594c33527e72138bd5e005fde7ac> >   bstarray.h:700
namespace f4m_1409ef290 {
class TESForm;
struct TESBoundObject;
class TBO_InstanceData;
class Actor;
class BGSEquipSlot;

struct RefObj
{
    virtual ~RefObj();
    long refCount;
};

class BGSObjectInstance
{
public:
    TESForm* form;
    RefObj* smart;
    BGSObjectInstance(TESForm* form_, TBO_InstanceData* data);
};

struct ActorEquipManager
{
    bool EquipObject(Actor* actor, const BGSObjectInstance& instance, unsigned int a3, unsigned int a4,
                     const BGSEquipSlot* slot, bool a6, bool a7, bool a8, bool a9, bool a10);
};

extern ActorEquipManager* DAT_1459d75c8;

struct Lambda
{
    Actor* actor;
};

struct BSTArrayStandin
{
    uint64_t field0;
    TESBoundObject** data;
    uint64_t field10;
    uint32_t count;
    int BSTArray_ForEach_9(const Lambda& functor);
};

// src: PC_PDB_2019 0x1409ef290
int BSTArrayStandin::BSTArray_ForEach_9(const Lambda& functor)
{
    struct Iter
    {
        TESBoundObject** pCurrent;
    };
    TESBoundObject** beginPtr = nullptr;
    if (count)
        beginPtr = data;
    Iter it;
    it.pCurrent = beginPtr;
    TESBoundObject** endPtr;
    if (!count)
        endPtr = nullptr;
    else
        endPtr = data + count;
    Iter e;
    e.pCurrent = endPtr;
    TESBoundObject*** itCur = &it.pCurrent;

    while (*itCur != e.pCurrent)
    {
        BGSObjectInstance instance((TESForm*)*(*itCur), nullptr);
        DAT_1459d75c8->EquipObject(functor.actor, instance, 0, 1, nullptr, false, false, false, true, false);
        RefObj* p = instance.smart;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
        ++(*itCur);
    }
    return 1;
}
}   // namespace f4m_1409ef290

// @f4 0x1409ef370
// BSTSetBase<BSTSetTraits<BGSKeyword const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_5b65a8b54432dcb9c63fc9a0e26454bf> >   bstset.h:102
namespace f4m_1409ef380 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach_2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1409ef380

// @f4 0x1409ef390
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::ForEach<<lambda_6fb9b56f6872c5efc59082ea3a5341c4> >   bstarray.h:700
namespace f4m_1409ef3a0 {
struct FormIdSet;
void BSTBTreePolicy_SetAtImpl(FormIdSet* forms, const uint32_t* key, const uint32_t* value);

struct Form
{
    void* dispatch;
    void* file;
    uint32_t flags;
    uint32_t id;
};

struct FormEntry
{
    Form* form;
    void* metadata;
};

struct FormArray
{
    void* allocator;
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    FormEntry* GetIterator(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }

    uint32_t BSTArray_ForEach_10(FormIdSet* const& output) const;
};

uint32_t FormArray::BSTArray_ForEach_10(FormIdSet* const& output) const
{
    FormEntry* current = GetIterator(0);
    FormEntry* end = GetIterator(count);
    for (; current != end; ++current)
    {
        if (Form* form = current->form)
        {
            const uint32_t id = form->id;
            BSTBTreePolicy_SetAtImpl(output, &id, &id);
        }
    }
    return 1;
}
}   // namespace f4m_1409ef3a0

// @f4 0x1409ef400
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::ForEach<<lambda_7de3b4a761200dacb87051375312a49a> >   bstarray.h:700
namespace f4m_1409ef410 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t lambda_7de3b4a7_op_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_11(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = lambda_7de3b4a7_op_call(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef410

// @f4 0x1409ef470
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::ForEach<<lambda_83eccdfc1702795ec98f7af9c1c9ac2b> >   bstarray.h:700
namespace f4m_1409ef480 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t lambda_83eccdfc_op_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_12(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = lambda_83eccdfc_op_call(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef480

// @f4 0x1409ef4e0
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_8f819832c70e5001b6921aa7c4e54cc2> >   bstobjectarena.h:401
namespace f4m_1409ef4f0 {
// src: PC_PDB_2019 0x1409ef4f0

extern "C" {
extern unsigned char BSConnectPoint_Parents_TagS;
void * TESForm_GetFormByNumericID(unsigned int formID);
void * BuildABot_FindModTreeNode(void * aBot, void * aTree, unsigned char aFlag);
struct Found_1409ef4f0;
struct CallbackArgs_1409ef4f0;
struct RefObject_1409ef4f0;
Found_1409ef4f0 * NiObjectNET_GetExtraData(void * aObject, void * aName);
int lambda_f1e3f634_op_call(CallbackArgs_1409ef4f0 * aArgs, RefObject_1409ef4f0 ** aItem);
}

struct RefObject_1409ef4f0
{
    long refCount;
};

struct CallbackArgs_1409ef4f0
{
    void ** first;
    void ** second;
    void * third;
};

struct Found_1409ef4f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefObject_1409ef4f0 ** items;
    uint64_t unk20;
    uint32_t count;
};

struct Entry_1409ef4f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void * owner;
    unsigned int key;
    unsigned char flag;
};

struct Chunk_1409ef4f0
{
    Entry_1409ef4f0 * entries[0x20];
    Chunk_1409ef4f0 * next;
};

struct Queue_1409ef4f0
{
    uint64_t unk00;
    Chunk_1409ef4f0 * chunk;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Entry_1409ef4f0 ** current;
    unsigned int remaining;
};

struct Context_1409ef4f0
{
    void * unk00;
    void * unk08;
};

int BSTObjectArena_ForEach(Queue_1409ef4f0 * queue, Context_1409ef4f0 * context)
{
    Chunk_1409ef4f0 * chunk = queue->chunk;
    unsigned int remaining = queue->remaining;
    Entry_1409ef4f0 ** current = queue->current;
    Entry_1409ef4f0 ** endOfChunk = reinterpret_cast<Entry_1409ef4f0 **>(&chunk->next);

    while (remaining != 0)
    {
        Entry_1409ef4f0 * __restrict entry = *current;
        --remaining;

        void * first = TESForm_GetFormByNumericID(entry->key);
        void * second = BuildABot_FindModTreeNode(context->unk00, first, entry->flag);
        if (second != 0 && entry->owner != 0)
        {
            Found_1409ef4f0 * found = NiObjectNET_GetExtraData(entry->owner, &BSConnectPoint_Parents_TagS);
            if (found != 0)
            {
                CallbackArgs_1409ef4f0 args;
                args.first = &first;
                args.second = &second;
                args.third = context->unk08;

                RefObject_1409ef4f0 ** items = found->count == 0 ? 0 : found->items;
                RefObject_1409ef4f0 ** end = found->count == 0 ? 0 : found->items + found->count;
                for (RefObject_1409ef4f0 ** it = items; it != end; ++it)
                {
                    RefObject_1409ef4f0 * object = *it;
                    if (object != 0)
                        _InterlockedIncrement(&object->refCount);
                    if (lambda_f1e3f634_op_call(&args, &object) != 1)
                        break;
                }
            }
        }

        ++current;
        if (current >= endOfChunk)
        {
            chunk = chunk->next;
            if (chunk != 0)
            {
                current = chunk->entries;
                endOfChunk = reinterpret_cast<Entry_1409ef4f0 **>(&chunk->next);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409ef4f0

// @f4 0x1409ef640
// BSTSetBase<BSTSetTraits<BGSKeyword const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_a26676419067b21917aaf99eca75ac33> >   bstset.h:102
namespace f4m_1409ef650 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach_3(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1409ef650

// @f4 0x1409ef660
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_a986462de792fbe2018eb71ec86ef940> >   bstarray.h:700
namespace f4m_1409ef670 {
struct BSTTuple1409ef670 {
    uint32_t first;
    uint32_t second;
};

struct TupleArray1409ef670 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTTuple1409ef670* begin()
    {
        if (base.size == 0)
            return nullptr;
        return static_cast<BSTTuple1409ef670*>(allocator.data);
    }

    BSTTuple1409ef670* end()
    {
        BSTTuple1409ef670* p = nullptr;
        if (base.size != 0)
            p = static_cast<BSTTuple1409ef670*>(allocator.data) + base.size;
        return p;
    }
};

extern "C" uint32_t lambda_a986462d_op_call(void* functor, BSTTuple1409ef670* pair);

// src: PC_PDB_2019 0x1409ef670
uint32_t BSTArray_ForEach_13(TupleArray1409ef670* array, void* functor)
{
    uint32_t result = 1;
    for (BSTTuple1409ef670* current = array->begin(), *end = array->end(); current != end; ++current) {
        BSTTuple1409ef670 pair = {current->first, current->second};
        result = lambda_a986462d_op_call(functor, &pair);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef670

// @f4 0x1409ef6e0
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::ForEach<<lambda_bb5ba120afa3d47dfd5fd926deefbf02> >   bstarray.h:712
namespace f4m_1409ef6f0 {
// A list of element pointers: the block, its capacity and the number of elements in use.
struct PointerList {
    void** items;
    uint64_t capacity;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : items; }
    void** end() const { return count == 0 ? 0 : items + count; }
};

void BuildABot_CollectModsUnderNode(void* element, void* value);

// Passes the value to every non-null element of the list.
int BSTArray_ForEach_14(PointerList* list, void** value)
{
    for (void* element : *list) {
        if (element != 0) {
            BuildABot_CollectModsUnderNode(element, *value);
        }
    }
    return 1;
}
}   // namespace f4m_1409ef6f0

// @f4 0x1409ef740
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::ForEach<<lambda_c0f20f60c65593d617e434fa10420cff> >   bstarray.h:700
namespace f4m_1409ef750 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t lambda_c0f20f60_op_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_15(ScrapItem10Array* array, ScrapItem10Visitor* visitor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = lambda_c0f20f60_op_call(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409ef750

// @f4 0x1409ef7b0
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_c18696e48fc760642239272b3fe9a815> >   bstarray.h:700
namespace f4m_1409ef7c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_c18696e4_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_16(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_c18696e4_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef7c0

// @f4 0x1409ef820
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::ForEach<<lambda_d4369bdd300b55d316418538380df682> >   bstarray.h:700
namespace f4m_1409ef830 {
struct Entry;
struct EntryVisitor;

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Entry** Iterator(uint32_t index, uint32_t size) const
    {
        Entry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

uint32_t lambda_d4369bdd_op_call(EntryVisitor* visitor, Entry* entry);

uint32_t BSTArray_ForEach_17(const EntryArray* array, EntryVisitor* visitor)
{
    uint32_t result = 1;
    const uint32_t count = array->count;
    Entry** entry = array->Iterator(0, count);
    Entry** end = array->Iterator(count, count);
    for (; entry != end; ++entry)
    {
        result = lambda_d4369bdd_op_call(visitor, *entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409ef830

// @f4 0x1409ef890
// BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_d84a282d2677b08028b729488a375301> >   bstset.h:102
namespace f4m_1409ef8a0 {
class NiAVObject
{
};
class BSGeometry : public NiAVObject
{
};
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};



class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* apObject, float afAlpha, bool abRecurse);
};

// The lambda passed to ForEach: restore full alpha on every geometry.
struct ResetAlphaFunctor
{
    BSContainer::ForEachResult operator()(const NiPointer<BSGeometry>& arspGeometry) const
    {
        BSShaderUtil::SetMaterialAlpha(arspGeometry, 1.0f, false);
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<ResetAlphaFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1409ef8a0
void BSTSetBase_ForEach_4(const TargetSet* apSet, const ResetAlphaFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_1409ef8a0

// @f4 0x1409ef930
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::ForEach<<lambda_e66688cdfe1a29012d1f37ff052c6d18> >   bstarray.h:700
namespace f4m_1409ef940 {
// One captured attachment entry: a 16-byte { pointer, byte flag } tuple.
struct Entry_1409ef940
{
    Entry_1409ef940() {}
    Entry_1409ef940(const Entry_1409ef940& other) : object(other.object), flag(other.flag) {}

    void* object;
    unsigned char flag;
};

// A 0x200-byte page holds 0x20 entries; the next-page link sits at its end.
struct Page_1409ef940
{
    Entry_1409ef940 entries[0x20];
    Page_1409ef940* next; // 0x200
};

struct Arena_1409ef940
{
    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);

    Entry_1409ef940* Allocate()
    {
        if (!current || cursor == current->entries + 0x20)
        {
            Page_1409ef940* page = freePages;
            if (page)
                freePages = page->next;
            else
                page = (Page_1409ef940*)BSTObjectArenaScrapAlloc_Allocate(0x208);
            if (page)
            {
                page->next = nullptr;
                *tail = page;
                tail = &page->next;
            }
            else
                page = nullptr;
            current = page;
            cursor = page->entries;
            if (!first)
                first = page;
        }
        Entry_1409ef940* entry = cursor;
        ++count;
        cursor = entry + 1;
        return entry;
    }

    void* unk00;
    void* unk08;
    Page_1409ef940** tail;   // 0x10
    Page_1409ef940* current; // 0x18
    Page_1409ef940* freePages; // 0x20
    Entry_1409ef940* cursor; // 0x28
    Page_1409ef940* first;   // 0x30
    uint32_t count;          // 0x38
};

struct Iter_1409ef940
{
    Entry_1409ef940* p;
    Iter_1409ef940& operator++() { p += 1; return *this; }
    bool operator!=(const Iter_1409ef940& o) const { return p != o.p; }
    Entry_1409ef940& operator*() const { return *p; }
};
struct EntryArray_1409ef940 : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    Entry_1409ef940* begin() { return base.size == 0 ? nullptr : (Entry_1409ef940*)data; }
    Entry_1409ef940* end() { return base.size == 0 ? nullptr : (Entry_1409ef940*)data + base.size; }
};

struct Source_1409ef940
{
    void* vtable;
    EntryArray_1409ef940 entries;

    int BSTArray_ForEach_2(Arena_1409ef940** arena);
};

int Source_1409ef940::BSTArray_ForEach_2(Arena_1409ef940** arena)
{
    Iter_1409ef940 it = { entries.begin() };
    Entry_1409ef940* last = entries.end();
    for (; it.p != last; ++it)
    {
        Arena_1409ef940* a = *arena;
        Entry_1409ef940* entry = a->Allocate();
        if (entry)
            new (entry) Entry_1409ef940(*it);
    }
    return 1;
}
}   // namespace f4m_1409ef940

// @f4 0x1409efa40
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_f1e3f634ed5110fef4b4f518c1662020> >   bstarray.h:712
namespace f4m_1409efa50 {
struct Shared {
    volatile long refCount;
};

struct SharedRef {
    __forceinline SharedRef(Shared* object) : object(object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    SharedRef(const SharedRef& other);
    ~SharedRef();

    Shared* object;
};

struct SharedVisitor {
    uint32_t lambda_f1e3f634_op_call(SharedRef value);
};

struct SharedIterator {
    __forceinline SharedIterator() : position(0) {}
    __forceinline bool operator!=(const SharedIterator& other) const {
        return position != other.position;
    }
    __forceinline SharedIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline Shared*& operator*() const {
        return *position;
    }

    Shared** position;
};

struct SharedArray {
    __forceinline SharedIterator begin() {
        SharedIterator it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline SharedIterator end() {
        SharedIterator it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t BSTArray_ForEach_18(SharedVisitor* visitor);

    Shared** data;
    uint64_t capacity;
    uint32_t size;
};

// Visits every element until the visitor stops.
uint32_t SharedArray::BSTArray_ForEach_18(SharedVisitor* visitor) {
    uint32_t result = 1;
    for (Shared* element : *this) {
        result = visitor->lambda_f1e3f634_op_call(SharedRef(element));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409efa50

// @f4 0x1409efad0
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::ForEach<<lambda_f469b7090e0e7d30a1eda196568530e4> >   bstarray.h:712
namespace f4m_1409efae0 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    unsigned int Add(T&& arItem);

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BuildABot
{
// src: PC_PDB_2019 (BuildABot::ModTreeNode: its child nodes at 0x8)
class ModTreeNode
{
public:
    void* unk00;                          // 0x00 (not read here)
    BSTArray<ModTreeNode*> ChildrenA;     // 0x08
};
}

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

inline void CollectNodes(BuildABot::ModTreeNode* apNode, BSScrapArray<BuildABot::ModTreeNode*>& arNodes);

// src: PC_PDB_2019 (<lambda_f469b7090e0e7d30a1eda196568530e4>, BuildABot.cpp: collects a child node and everything below it)
struct lambda_f469b7090e0e7d30a1eda196568530e4
{
    BSScrapArray<BuildABot::ModTreeNode*>& rNodes;   // 0x00

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode* apChild) const
    {
        if (apChild)
            CollectNodes(apChild, rNodes);
        return BSContainer::kContinue;
    }
};

// src: reasoned name (adds the node, then every node below it, depth first; takes the node by value and moves it into the list)
inline void CollectNodes(BuildABot::ModTreeNode* apNode, BSScrapArray<BuildABot::ModTreeNode*>& arNodes)
{
    arNodes.Add(std::move(apNode));
    const lambda_f469b7090e0e7d30a1eda196568530e4 kCollect = { arNodes };
    apNode->ChildrenA.ForEach(kCollect);
}

// src: PC_PDB_2019 0x1409efae0
template BSContainer::ForEachResult BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>::ForEach<lambda_f469b7090e0e7d30a1eda196568530e4>(
    const lambda_f469b7090e0e7d30a1eda196568530e4& arFunctor) const;
}   // namespace f4m_1409efae0

// @f4 0x1409efb60
// BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<BuildABot::ChangeRegistrationForTransformDelta> >   bsanimationgraphmanager.h:157
namespace f4m_1409efb70 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int BuildABot_ChangeRegistrationForTransformDelta_op_call(void* visitor, void* element);

struct ContextSave_FUN_1409efb70
{
    explicit ContextSave_FUN_1409efb70(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_FUN_1409efb70
{
    explicit LockGuard_FUN_1409efb70(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_1409efb70
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph(Owner_FUN_1409efb70* owner, void** visitor)
{
    ContextSave_FUN_1409efb70 save(0x73);
    LockGuard_FUN_1409efb70 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = BuildABot_ChangeRegistrationForTransformDelta_op_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_1409efb70

// @f4 0x1409efc80
// IAnimationGraphManagerHolder::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<BuildABot::ChangeRegistrationForTransformDelta> >   ianimationgraphmanagerholder.h:98
namespace f4m_1409efc90 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1409efc90 {
public:
    virtual ~Result_1409efc90();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_1409efc90* a_result, void* a_arg);

class Object_1409efc90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1409efc90** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_1409efc90::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_1409efc90* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_1409efc90* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1409efc90

// @f4 0x1409efcd0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_afbc0fb9bb830cc44bd7c5a9aa3df70f> >   bgsobjectinstanceextra.h:175
namespace f4m_1409efce0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_1409efce0

// @f4 0x1409efd00
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_f3875e8ca8916f1b55a4da74238955a4> >   bgsobjectinstanceextra.h:175
namespace f4m_1409efd10 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_1409efd10

// @f4 0x1409efd30
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_1ef4ff48b3b8297d2b183142e87ca39c> >   bgsobjectinstanceextra.h:188
namespace f4m_1409efd40 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_3(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_3(object, &holderPtr);
}
}   // namespace f4m_1409efd40

// @f4 0x1409efd60
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_6c918f0f1126c71d4bc54222a26fe95f> >   bgsobjectinstanceextra.h:188
namespace f4m_1409efd70 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_4(object, &holderPtr);
}
}   // namespace f4m_1409efd70

// @f4 0x1409efd90
// BGSEquipSlot::ForEachBaseSlot<<lambda_e0ef338884f31e7f366955213e223bc2>,<lambda_326af00f8c9295e6f7a60819cc327b4e> >   bgsequipslot.h:126
namespace f4m_1409efda0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1409efda0

// @f4 0x1409efef0
// TESDataHandler::ForEachFormOfType<<lambda_f618be34c4d5459a8216093a608140e5> >   tesdatahandler.h:413
namespace f4m_1409eff00 {
// src: PC_PDB_2019 0x1409eff00
template<class T> class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* current) : pCurrent(current) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() {
        ++this->pCurrent;
        return *this;
    }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() {
        return BSTArrayIterator<T>(empty() ? nullptr : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(empty() ? nullptr : static_cast<T*>(data) + size);
    }

    template<class U> unsigned Add(U item);
};

class BGSKeyword {
public:
    enum KeywordType { AttachPoint = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};
class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* form);
};

class BSFixedStringCS { BSStringPool::Entry* pData; };
class BGSLocalizedString { BSFixedStringCS StringData; };
class TESFullName : public BaseFormComponent { BGSLocalizedString strFullName; };
class BGSLocalizedStringDL { unsigned uiID; };
class TESDescription : public BaseFormComponent {
    unsigned uiFileOffset;
    unsigned uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};
namespace BSResource { class ID; }
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};
template<int Type> struct BGSTypedKeywordValue { unsigned short KeywordIndex; };
template<int Type> class BGSTypedKeywordValueArray {
    BGSTypedKeywordValue<Type>* pArray;
    unsigned uiSize;
};
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};
class BSDataBufferHeapAllocator;
template<unsigned Count, class Allocator> class BSTDataBuffer {
    char* pBuffer;
    unsigned uiSize;
};
namespace BGSMod {
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {};
namespace Attachment {
class Mod : public TESForm, public TESFullName, public TESDescription,
            public BGSModelMaterialSwap, public Container {
public:
    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
};
}
}

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }
namespace BuildABot {
using BGSMod::Attachment::Mod;
bool CanModBePlacedAtIdx(const Mod& mod, unsigned char index);

class ModTreeNode {
public:
    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const Mod*> AvailableModA;
};

struct AvailableModFilter {
    const BGSKeyword& arKeyword;
    unsigned char& aIdx;
    ModTreeNode* node;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        Mod* mod = static_cast<Mod*>(form);
        if (mod && mod->cTargetFormType == 0x2d &&
            BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint,
                mod->pAttachPoint.KeywordIndex) == &arKeyword &&
            BGSConstructibleObject::FindRecipe(mod) && CanModBePlacedAtIdx(*mod, aIdx))
            node->AvailableModA.Add(mod);
        return BSContainer::Continue;
    }
};
}

class BGSHotloadCompletedEvent;
template<class Event> class BSTEventSink;
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};
class TESObjectList;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits {};
template<class Traits> struct BSTSingletonSDMBase;
template<class T, class Storage>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Storage> > : BSTSDMTraits<T, Storage>, Storage {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
public:
    template<class F> void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc);
};

// src: PC_PDB_2019 0x1409eff00
template<class F> void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
{
    static_assert(offsetof(TESDataHandler, pFormArrayA) == 0x68, "form arrays");
    static_assert(offsetof(BGSMod::Attachment::Mod, cTargetFormType) == 0xc2, "mod target");
    static_assert(offsetof(BuildABot::ModTreeNode, AvailableModA) == 0x20, "available mods");
    for (TESForm* form : pFormArrayA[aeType])
        if (arFunc(form) == BSContainer::Stop)
            break;
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const BuildABot::AvailableModFilter&);
}   // namespace f4m_1409eff00

// @f4 0x1409effb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1505
namespace f4m_1409effc0 {
namespace BGSMod { namespace Attachment { struct Mod; } }

struct ModEntry {
    const BGSMod::Attachment::Mod* key;
    ModEntry* next;
};

struct ModTable {
    uint32_t pad0;
    uint32_t capacity;
    uint64_t pad8[3];
    ModEntry* entries;
    struct iterator {
        iterator(ModEntry* entry, ModEntry* end) : pEntry(entry), pEnd(end) {}
        explicit iterator(ModEntry* end) : pEntry(end), pEnd(end) {}
        iterator& operator++() { do { ++pEntry; } while (pEntry < pEnd && !pEntry->next); return *this; }
        bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }
        ModEntry* pEntry;
        ModEntry* pEnd;
    };
    iterator begin() const {
        ModEntry* pEntry = 0;
        ModEntry* pEnd = 0;
        if (entries) {
            pEntry = entries;
            pEnd = entries + capacity;
            while (entries && pEntry < pEnd && !pEntry->next)
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const {
        if (entries)
            return iterator(entries + capacity);
        return iterator(0);
    }
};

struct ModList {
    uint64_t pad0;
    ModEntry* data;
    uint64_t pad10;
    uint32_t count;
};

struct OuterLambda {
    ModList* owner;
    void* captured;
};

struct InnerLambda {
    const BGSMod::Attachment::Mod** keyRef;
    void* captured;
};

struct ShimFunctor {
    OuterLambda* lambda;
};

int lambda_30e194a1_op_call(InnerLambda* closure, ModEntry* element);

// src: PC_PDB_2019 0x1409effc0
void BSTScatterTableBase_ForEachImpl_3(ModTable* table, ShimFunctor* functor)
{
    ModTable::iterator it2 = table->begin();
    ModTable::iterator itEnd2 = table->end();
    ModEntry*& cur = it2.pEntry;
    const BGSMod::Attachment::Mod* key;
    InnerLambda inner;
    if (it2 != itEnd2) {
        inner.keyRef = &key;
    while (it2 != itEnd2) {
        OuterLambda* outer = functor->lambda;
        key = cur->key;
        inner.captured = outer->captured;
        ModList* list = outer->owner;
        ModEntry* it = !list->count ? 0 : list->data;
        ModEntry* itEnd = !list->count ? 0 : list->data + list->count;
        while (it != itEnd) {
            if (lambda_30e194a1_op_call(&inner, it) != 1)
                break;
            ++it;
        }
        ++it2;
    }
    }
}
}   // namespace f4m_1409effc0

// @f4 0x1409f00c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1505
namespace f4m_1409f00d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A keyword.  src: RTTI
class BGSKeyword;
// The data of one instance of an object.  src: RTTI
class TBO_InstanceData;

// The keywords of a form.  src: RTTI; virtual functions src: modding community (CommonLibF4, names)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data);
};

// A hash table: a set of keywords.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class KeywordSet {
public:
    struct Entry {
        BGSKeyword* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSKeyword*,BSTScatterTableDefaultHashPolicy,BSTScatte  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_5b65a8b54432dcb9c63fc9a0e26454bf_: stops at the first keyword the form has (its type has no name in C++).
struct FindKeyword {
    BSContainer::ForEachResult operator()(BGSKeyword* keyword) const
    {
        has = form->HasKeyword(keyword, 0);
        return has ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& has;
    IKeywordFormBase*& form;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSKeyword* const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void KeywordSet::BSTScatterTableBase_ForEachImpl<SetForEachConstShimFunctor<FindKeyword>>(SetForEachConstShimFunctor<FindKeyword>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1409f00d0

// @f4 0x1409f0180
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1505
namespace f4m_1409f0190 {
class BGSKeyword;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1409f0190Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& base, const Unknown1409f0190Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// The keyword component.  src: RTTI (BGSKeywordForm)
class Unknown1409f0190KeywordForm {
public:
    virtual ~Unknown1409f0190KeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apData) const;
};

// The part of the object before its keyword component.
class Unknown1409f0190ObjectHead {
public:
    virtual ~Unknown1409f0190ObjectHead();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
};

// The object whose keywords are tested; its keyword component sits at 0x158.
class Unknown1409f0190Object : public Unknown1409f0190ObjectHead, public Unknown1409f0190KeywordForm {
};

// A BSScrapArray of objects.
struct Unknown1409f0190Array {
    void InsertFirst(Unknown1409f0190Object* const& item)
    {
        Unknown1409f0190Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool inserted = BSTArrayBase_InsertUninitialized(base, functor, allocator.data, allocator.capacity, 0, sizeof(Unknown1409f0190Object*));
        functor.vtable = DAT_142c496c8;
        if (inserted) {
            new (static_cast<Unknown1409f0190Object**>(allocator.data)) Unknown1409f0190Object*(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda's captures: the object, the array and the found flag, all by reference.
struct Unknown1409f0190Lambda {
    Unknown1409f0190Object** object;
    Unknown1409f0190Array* objects;
    bool* found;
};

// BSTSetBase::SetForEachConstShimFunctor: holds the lambda by reference.
struct Unknown1409f0190Func {
    Unknown1409f0190Lambda* lambda;
};

// One entry of a BSTSet<const BGSKeyword*>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1409f0190Entry {
    const BGSKeyword* key;
    Unknown1409f0190Entry* next;
};

// A position in the set: the entry and the end of the table.
struct Unknown1409f0190Iterator {
    Unknown1409f0190Iterator(Unknown1409f0190Entry* entry, Unknown1409f0190Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown1409f0190Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown1409f0190Entry* other) const { return entry != other; }

    Unknown1409f0190Entry* entry;
    Unknown1409f0190Entry* last;
};

// A BSTSet<const BGSKeyword*>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown1409f0190 {
public:
    Unknown1409f0190Iterator begin()
    {
        Unknown1409f0190Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown1409f0190Entry* end()
    {
        Unknown1409f0190Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void BSTScatterTableBase_ForEachImpl_2(Unknown1409f0190Func& aFunctor);

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown1409f0190Entry* sentinel;
    uint64_t allocator;
    Unknown1409f0190Entry* table;
};

// Calls the functor on the keywords of the set until it asks to stop: the first keyword the object has puts the
// object at the front of the array.  src: PC_PDB_2019 0x1409f0190
void Unknown1409f0190::BSTScatterTableBase_ForEachImpl_2(Unknown1409f0190Func& aFunctor)
{
    Unknown1409f0190Iterator it = begin();
    Unknown1409f0190Entry* last = end();
    uint32_t result = 1;
    for (; it != last; ++it) {
        if (result != 1) {
            break;
        }
        Unknown1409f0190Lambda* lambda = aFunctor.lambda;
        if ((*lambda->object)->HasKeyword(it.entry->key, nullptr)) {
            lambda->objects->InsertFirst(*lambda->object);
            *lambda->found = true;
        }
        result = !*lambda->found;
    }
}
}   // namespace f4m_1409f0190

// @f4 0x1409f02d0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1505
namespace f4m_1409f02e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI
class NiAVObject {
};

// A piece of geometry.  src: RTTI
class BSGeometry : public NiAVObject {
};

namespace BSShaderUtil {
// BSShaderUtil::SetMaterialAlpha  // src: modding community (Buffout 4 PDB)
void BSShaderUtil_SetMaterialAlpha(NiAVObject* object, float alpha, bool recurse);
}

// A hash table: a set of geometries.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class GeometrySet {
public:
    struct Entry {
        NiPointer<BSGeometry> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>,BSTScatterTableDefaultHashPolicy  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_4(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_d84a282d2677b08028b729488a375301_>: makes each geometry fully opaque (the lambda's type has no name in C++).
struct Opaqued84a282d {
    BSContainer::ForEachResult operator()(const NiPointer<BSGeometry>& geometry)
    {
        BSShaderUtil::BSShaderUtil_SetMaterialAlpha(geometry, 1.0f, false);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void GeometrySet::BSTScatterTableBase_ForEachImpl_4<Opaqued84a282d>(Opaqued84a282d& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1409f02e0

// @f4 0x1409f0370
// BGSListForm::ForEachInList<<lambda_649289077383597c7ea50a892f113b34> >   bgslistform.h:75
namespace f4m_1409f0380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f0380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// Two form ids.
struct Unknown1409f0380Tuple {
    Unknown1409f0380Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409f0380Tuple(const Unknown1409f0380Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.
class Unknown1409f0380Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409f0380Tuple& item)
    {
        Unknown1409f0380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409f0380Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409f0380Tuple*>(data) + index) Unknown1409f0380Tuple(item);
    }
};

// The pairs of (original mod, replacement mod).
extern Unknown1409f0380Array BuildABot_ModExclusionA;

// A position in a BSTArray.
template <class T>
class Unknown1409f0380Iterator {
public:
    explicit Unknown1409f0380Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1409f0380Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409f0380Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown1409f0380Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown1409f0380Iterator<T>(first);
    }
    Unknown1409f0380Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown1409f0380Iterator<T>(last);
    }
};

// The capture of the lambda: the original mod.
struct Unknown1409f0380Lambda {
    const TESForm** original;
};

// A list of forms.  src: PC_PDB_2019 0x1409f0380
class BGSListForm : public TESForm {
public:
    // Pairs the original mod with each object mod of the list.  src: PC_PDB_2019 0x1409f0380 (BGSListForm::ForEachInList)
    void BGSListForm_ForEachInList_2(const Unknown1409f0380Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::BGSListForm_ForEachInList_2(const Unknown1409f0380Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 0x90) {
            BuildABot_ModExclusionA.Add(Unknown1409f0380Tuple((*arFunc.original)->iFormID, pListForm->iFormID));
        }
    }
}
}   // namespace f4m_1409f0380

// @f4 0x1409f0460
// BGSListForm::ForEachInList<<lambda_7f379cf01b7d5ad90e42155070ee54f9> >   bgslistform.h:75
namespace f4m_1409f0470 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t lambda_7f379cf0_op_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_3(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!lambda_7f379cf0_op_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0470

// @f4 0x1409f04c0
// BGSListForm::ForEachInList<<lambda_c21c5f34529991ea9027ebe831f07689> >   bgslistform.h:87
namespace f4m_1409f04d0 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t lambda_c21c5f34_op_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_4(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!lambda_c21c5f34_op_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f04d0

// @f4 0x1409f0520
// BGSListForm::ForEachInList<<lambda_c26b93d3d4f6d4bc5d334721f96b4edf> >   bgslistform.h:87
namespace f4m_1409f0530 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f0530Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Two form ids.  src: PC_PDB_2019 0x1409ead80 (BSTTuple<unsigned int, unsigned int>)
struct Unknown1409f0530Tuple {
    Unknown1409f0530Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409f0530Tuple(const Unknown1409f0530Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.  src: PC_PDB_2019 0x1409ead80
class Unknown1409f0530Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409f0530Tuple& item)
    {
        Unknown1409f0530Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409f0530Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409f0530Tuple*>(data) + index) Unknown1409f0530Tuple(item);
    }
};

// Adds (original mod, each mod of a replacement list) to the replacements.  src: PC_PDB_2019 0x1409f0530 (lambda)
struct Unknown1409f0530AddReplacement {
    Unknown1409f0530Array* replacements;
    const TESForm** original;
};

// A position in a BSTArray.
template <class T>
class Unknown1409f0530Iterator {
public:
    explicit Unknown1409f0530Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1409f0530Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1409f0530Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1409f0530FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1409f0530Iterator<TESForm*> begin() const
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1409f0530Iterator<TESForm*>(first);
    }
    Unknown1409f0530Iterator<TESForm*> end() const
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1409f0530Iterator<TESForm*>(last);
    }
};

// A form list.  src: f4decomp_symbols.json (BGSListForm), PC_PDB_2019 (ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc for every form of the list.  src: PC_PDB_2019 0x1409f0530 (BGSListForm::ForEachInList)
    void BGSListForm_ForEachInList(Unknown1409f0530AddReplacement& arFunc) const;

    Unknown1409f0530FormArray ArrayOfForms;
};

// Pairs the original mod with every object mod of the list.
void BGSListForm::BGSListForm_ForEachInList(Unknown1409f0530AddReplacement& arFunc) const
{
    for (auto form : ArrayOfForms) {
        if (form && form->cFormType == 0x90) {
            arFunc.replacements->Add(Unknown1409f0530Tuple((*arFunc.original)->iFormID, form->iFormID));
        }
    }
}
}   // namespace f4m_1409f0530

// @f4 0x1409f0600
// BGSListForm::ForEachInList<<lambda_d2a1c1bde77fe2027fcc9afbed727644> >   bgslistform.h:75
namespace f4m_1409f0610 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f0610Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// Two form ids.
struct Unknown1409f0610Tuple {
    Unknown1409f0610Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409f0610Tuple(const Unknown1409f0610Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.
class Unknown1409f0610Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409f0610Tuple& item)
    {
        Unknown1409f0610Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409f0610Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409f0610Tuple*>(data) + index) Unknown1409f0610Tuple(item);
    }
};

// The pairs of (original mod, replacement mod).
extern Unknown1409f0610Array BuildABot_ModExclusionA;

// A position in a BSTArray.
template <class T>
class Unknown1409f0610Iterator {
public:
    explicit Unknown1409f0610Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1409f0610Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409f0610Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown1409f0610Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown1409f0610Iterator<T>(first);
    }
    Unknown1409f0610Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown1409f0610Iterator<T>(last);
    }
};

// The capture of the lambda: the original mod.
struct Unknown1409f0610Lambda {
    const TESForm** original;
};

// A list of forms.  src: PC_PDB_2019 0x1409f0610
class BGSListForm : public TESForm {
public:
    // Pairs the original mod with each object mod of the list.  src: PC_PDB_2019 0x1409f0610 (BGSListForm::ForEachInList)
    void BGSListForm_ForEachInList_5(const Unknown1409f0610Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::BGSListForm_ForEachInList_5(const Unknown1409f0610Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 0x90) {
            BuildABot_ModExclusionA.Add(Unknown1409f0610Tuple((*arFunc.original)->iFormID, pListForm->iFormID));
        }
    }
}
}   // namespace f4m_1409f0610

// @f4 0x1409f06f0
// BGSListForm::ForEachInList<<lambda_f060e4654f0743dd57f5f0d73f67b8b3> >   bgslistform.h:87
namespace f4m_1409f0700 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t lambda_f060e465_op_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_6(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!lambda_f060e465_op_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0700

// @f4 0x1409f0750
// BGSListForm::ForEachInList<<lambda_f35643483ae1ce2f90b5ade107a267ca> >   bgslistform.h:75
namespace f4m_1409f0760 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t lambda_f3564348_op_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_7(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!lambda_f3564348_op_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0760

// @f4 0x1409f07b0
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_2c232a36b804c86527e0e71461cc63a9> >   bgskeyword.h:463
namespace f4m_1409f07c0 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint16_t b);
extern "C" void BuildABot_ModTreeNode_AddChild(void* a, void* b, uint8_t c, bool d);

struct Cls_1409f07c0 {
    uint16_t* data;
    uint32_t size;
};

struct Inner_1409f07c0 {
    uint8_t unk00[0x4c];
    uint8_t unk4c;
};

struct Out_1409f07c0 {
    Inner_1409f07c0** inner;
    uint8_t* flag;
};

extern "C" void BGSTypedKeywordValueArray_ForEachKeyword_2(Cls_1409f07c0* self, Out_1409f07c0* out)
{
    uint32_t i = 0;
    while (i < self->size) {
        uint16_t* data = self->data;
        uint16_t val = data[i];
        void* rax = BGSKeyword_GetTypedKeywordByIndex(2, val);
        if (rax != nullptr) {
            Inner_1409f07c0* inner = *out->inner;
            BuildABot_ModTreeNode_AddChild(inner, rax, inner->unk4c, true);
            out->flag[0] = 1;
        }
        ++i;
    }
}
}   // namespace f4m_1409f07c0

// @f4 0x1409f0820
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_375966a262e247eb0aec2329e09032ab> >   bgskeyword.h:463
namespace f4m_1409f0830 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t id);
extern "C" void BuildABot_ModTreeNode_AddChild(void* a, void* b, uint8_t c, bool d);

struct Cls_1409f0830 {
    uint16_t* data;
    uint32_t count;
};

extern "C" void BGSTypedKeywordValueArray_ForEachKeyword_3(Cls_1409f0830* self, void* arg)
{
    for (uint32_t i = 0; i < self->count; ++i) {
        void* p = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (p != nullptr) {
            void* owner = *static_cast<void**>(arg);
            BuildABot_ModTreeNode_AddChild(owner, p, *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(owner) + 0x4c), true);
        }
    }
}
}   // namespace f4m_1409f0830

// @f4 0x1409f0880
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_e651b5106138bc7ab100401f88bd5ab1> >   bgskeyword.h:463
namespace f4m_1409f0890 {
typedef uint64_t code_t(...);

int64_t BSstristr(int64_t, char *a2);
uint64_t BGSKeyword_GetTypedKeywordByIndex(int, int);
int64_t * BuildABot_ModTreeNode_AddChild(int64_t a1,int64_t a2,char a3, char a4);
uint64_t BuildABot_FindModTreeNode_2(uint64_t a1,int64_t a2,char a3);

void BGSTypedKeywordValueArray_ForEachKeyword(int64_t *a1,uint64_t *a2)
{
    uint32_t ebx = 0;
    uint64_t *rdi = a2;
    int64_t *r15 = a1;
    if (*(uint32_t*)(r15 + 1) <= ebx) return;
    do {
        auto t1 = *(uint16_t*)(*r15 + (uint64_t)ebx * 2);
        uint64_t r14 = BGSKeyword_GetTypedKeywordByIndex(2, t1);
        uint64_t rdx = *(uint64_t*)r14;
        uint64_t rax = ((uint64_t(*)(uint64_t))(*(uint64_t*)(rdx + 0x1d0)))(r14);
        int64_t l5 = BSstristr((int64_t)((char*)strrchr((char*)rax, 0x5f)), (char*)(*rdi));
        if (l5) {
            uint64_t rax2 = *(uint64_t*)(rdi + 2);
            uint8_t sil = *(uint8_t*)rax2;
            uint64_t rax3;
            rax3 = *(uint64_t*)(rdi + 1);
            uint64_t rbp = *(uint64_t*)rax3;
            if ((BuildABot_FindModTreeNode_2(rbp, r14, sil)) == 0) {
                BuildABot_ModTreeNode_AddChild(rbp, r14, sil, 1);
                *(uint8_t*)*(uint64_t*)(rdi + 3) = 1;
            }
        }
        ebx++;
    } while (ebx < *(uint32_t*)(r15 + 1));
}
}   // namespace f4m_1409f0890

// @f4 0x1409f0950
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_fb5de5767e050ffba051089f7cd823f6> >   bgskeyword.h:463
namespace f4m_1409f0960 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint32_t id);
void BuildABot_ModTreeNode_AddChild(void* target, void* object, uint32_t arg, bool flag);

struct IdArray_1409f0960
{
    void BGSTypedKeywordValueArray_ForEachKeyword_4(void*** context);

    uint16_t* data;     // 0x00
    uint32_t size;      // 0x08
};

void IdArray_1409f0960::BGSTypedKeywordValueArray_ForEachKeyword_4(void*** context)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        void* object = BGSKeyword_GetTypedKeywordByIndex(2, data[i]);
        if (object)
            BuildABot_ModTreeNode_AddChild(**context, object, 0, true);
    }
}
}   // namespace f4m_1409f0960

// @f4 0x1409f09c0
// BGSObjectInstanceExtra::ForEachMod<<lambda_471fe2f107f97276d2b145b81ce36692> >   bgsobjectinstanceextra.h:162
namespace f4m_1409f09d0 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_2(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &copy);
}
}   // namespace f4m_1409f09d0

// @f4 0x1409f09e0
// BGSObjectInstanceExtra::ForEachMod<<lambda_5f958e039afc521afea694123f5d28e4> >   bgsobjectinstanceextra.h:162
namespace f4m_1409f09f0 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_3(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_2(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_3(owner, &copy);
}
}   // namespace f4m_1409f09f0

// @f4 0x1409f0a00
// BGSObjectInstanceExtra::ForEachMod<<lambda_6ab004c501e6176cd44bcafca2902578> >   bgsobjectinstanceextra.h:162
namespace f4m_1409f0a10 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_3(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &copy);
}
}   // namespace f4m_1409f0a10

// @f4 0x1409f0a20
// BGSObjectInstanceExtra::ForEachMod<<lambda_c19da63145bba1492f184eca866f8773> >   bgsobjectinstanceextra.h:162
namespace f4m_1409f0a30 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_4(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_4(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_4(owner, &copy);
}
}   // namespace f4m_1409f0a30

// @f4 0x1409f0a40
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_6698172e58550aaf5232b719c08ca633> >   bgsobjectinstanceextra.h:144
namespace f4m_1409f0a50 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_afbc0fb9_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_afbc0fb9_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409f0a50

// @f4 0x1409f0b30
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_878728b65e2b050df456ad379f30deb7> >   bgsobjectinstanceextra.h:144
namespace f4m_1409f0b40 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_1ef4ff48_op_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_3(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!lambda_1ef4ff48_op_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0b40

// @f4 0x1409f0c20
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_89f2ec480f88df49e710b9d573234395> >   bgsobjectinstanceextra.h:144
namespace f4m_1409f0c30 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_f3875e8c_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_2(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_f3875e8c_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409f0c30

// @f4 0x1409f0d10
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_ad5a55a44fe1c0c45c9d4b484c8f61c2> >   bgsobjectinstanceextra.h:144
namespace f4m_1409f0d20 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

// src: PC_PDB_2019 0x1409f0d20 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>, Game/Interface/BuildABot.cpp)
// Walks the mod-index chunk of the instance data buffer and hands each entry to the functor until it says stop.

// src: PC_PDB_2019 (BSDataBufferHeapAllocator)
struct BSDataBufferHeapAllocator
{
    char* pBuffer;            // 00
    uint32_t uiHeaderOffset;  // 08: the chunk headers start here
};

// One chunk header of a data buffer: bits 0-23 the chunk size, byte 3 the chunk type (0xff ends the list).
union BSDataBufferChunkHeader
{
    uint32_t uiValue;
    struct
    {
        unsigned char ucSize[3];
        unsigned char ucType;
    };
};

// src: PC_PDB_2019 (BSTDataBuffer<N, Allocator>)
template <unsigned int N, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    template <class T>
    struct ChunkView
    {
        ChunkView(const T* apData, uint32_t auiCount) : pData(apData), uiCount(auiCount) {}

        const T* pData;
        uint32_t uiCount;
    };

    template <class T>
    ChunkView<T> GetChunk(unsigned char aucType) const
    {
        const BSDataBufferChunkHeader* pHeader;
        if (this->pBuffer && (pHeader = (const BSDataBufferChunkHeader*)(this->pBuffer + this->uiHeaderOffset)) != 0)
        {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < N; ++i, ++pHeader)
            {
                unsigned char ucType = pHeader->ucType;
                if (ucType == aucType)
                    return ChunkView<T>((const T*)(this->pBuffer + uiOffset), (pHeader->uiValue & 0xffffff) / sizeof(T));
                if (ucType == 0xff)
                    break;
                uiOffset += pHeader->uiValue & 0xffffff;
            }
        }
        return ChunkView<T>(0, 0);
    }
};

namespace BGSMod { namespace Attachment {
// Only the TESForm flags word is needed here.
class Mod
{
public:
    void* vtable;
    char pad_08[8];
    uint32_t iFormFlags;  // 10

    bool IsFormFlag7Set() const { return (iFormFlags >> 7) & 1; }
};
}}

// One attached mod of an object instance (8 bytes).
struct ModIndexData
{
    uint32_t uiModFormID;    // 00
    uint8_t ucAttachIndex;   // 04
    uint8_t ucRank;          // 05
    bool bDisabled;          // 06
};

// What the Build-a-Bot menu is looking for: one mod at one attach index.
struct BuildABotModSearch
{
    const BGSMod::Attachment::Mod* pMod;  // 00
    const uint8_t* pAttachIndex;          // 08
    bool* pFound;                         // 10

    __forceinline BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        if (apMod == pMod && arData.ucAttachIndex == *pAttachIndex)
            *pFound = true;
        return *pFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct BuildABotModFilter
{
    const bool* pSkipFlagged;          // 00
    const BuildABotModSearch* pSearch; // 08

    __forceinline BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        if (!arData.bDisabled && (!*pSkipFlagged || !apMod->IsFormFlag7Set()))
            return (*pSearch)(apMod, arData);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t auiFormID);

    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    char unk00[0x18];
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;  // 18
    unsigned short usItemIndex;                                   // 20
};

// The Build-a-Bot lambda this instance was made for.
struct BuildABotModFunctor
{
    const BuildABotModFilter* pFilter;

    __forceinline BSContainer::ForEachResult operator()(const ModIndexData& arData) const
    {
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(arData.uiModFormID);
        if (pMod)
            return (*pFilter)(pMod, arData);
        return BSContainer::kContinue;
    }
};


template <class F>
void BGSObjectInstanceExtra::ForEachModIndexData(const F& arFunctor) const
{
    if (pValues)
    {
        BSTDataBuffer<1, BSDataBufferHeapAllocator>::ChunkView<ModIndexData> mods = pValues->GetChunk<ModIndexData>(0);
        for (uint32_t i = 0; i < mods.uiCount; ++i)
        {
            if (arFunctor(mods.pData[i]) == BSContainer::kStop)
                break;
        }
    }
}

template void BGSObjectInstanceExtra::ForEachModIndexData<BuildABotModFunctor>(const BuildABotModFunctor&) const;
}   // namespace f4m_1409f0d20

// @f4 0x1409f0ed0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_1409f0ee0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_1409f0ee0

// @f4 0x1409f0f90
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_1409f0fa0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1409f0fa0

// @f4 0x1409f1050
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:962
namespace f4m_1409f1060 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_3(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1409f1060

// @f4 0x1409f1110
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:962
namespace f4m_1409f1120 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Entry_1409f1120
{
    NiRefObject* key;               // 0x00
    Entry_1409f1120* next;          // 0x08
};

typedef void (*Functor_1409f1120)(const Entry_1409f1120&, const Entry_1409f1120&);

struct Table_1409f1120
{
    void BSTScatterTableBase_KillTable_4(Functor_1409f1120 aFunctor, bool abFreeMemory);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t mask;                  // 0x0c
    char pad10[0x10];
    Entry_1409f1120* pTable;        // 0x20
};

void Table_1409f1120::BSTScatterTableBase_KillTable_4(Functor_1409f1120 aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        Entry_1409f1120* entry = pTable;
        int32_t remaining = capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    aFunctor(*entry, *entry);
                    NiRefObject* object = entry->key;
                    entry->next = 0;
                    if (object)
                    {
                        long count = _InterlockedDecrement(&object->refCount);
                        if (count == 0)
                            object->DeleteThis();
                    }
                }
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            Entry_1409f1120* memory = pTable;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
            capacity = 0;
            pTable = 0;
        }
    }
    else
        capacity = 0;
    freeCount = capacity;
    mask = capacity;
}
}   // namespace f4m_1409f1120

// @f4 0x1409f11e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_1409f11f0 {
struct ScatterEntry_1409f11f0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1409f11f0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1409f11f0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1409f11f0;
extern ScatterEntry_1409f11f0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1409f11f0* table, ScatterEntry_1409f11f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1409f11f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f11f0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1409f11f0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1409f11f0::InsertEntry(ScatterEntry_1409f11f0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f11f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f11f0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f11f0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1409f11f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f11f0), entry, sizeof(ScatterEntry_1409f11f0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f11f0

// @f4 0x1409f1350
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:438
namespace f4m_1409f1360 {
struct ScatterEntry_1409f1360 {
    uint64_t key;
    ScatterEntry_1409f1360* next;

    ScatterEntry_1409f1360(const uint64_t& newKey, ScatterEntry_1409f1360* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1409f1360;
extern ScatterEntry_1409f1360* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1409f1360* table, ScatterEntry_1409f1360* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1409f1360 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f1360* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1409f1360* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1409f1360::InsertEntry(ScatterEntry_1409f1360* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f1360* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1409f1360(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f1360* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f1360* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1409f1360* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1409f1360(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f1360), entry, sizeof(ScatterEntry_1409f1360));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1409f1360(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1360

// @f4 0x1409f1480
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:438
namespace f4m_1409f1490 {
struct ScatterEntry_1409f1490 {
    uint64_t key;
    ScatterEntry_1409f1490* next;

    ScatterEntry_1409f1490(const uint64_t& newKey, ScatterEntry_1409f1490* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1409f1490;
extern ScatterEntry_1409f1490* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1409f1490* table, ScatterEntry_1409f1490* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1409f1490 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f1490* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1409f1490* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1409f1490::InsertEntry(ScatterEntry_1409f1490* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f1490* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1409f1490(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f1490* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f1490* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1409f1490* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1409f1490(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f1490), entry, sizeof(ScatterEntry_1409f1490));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1409f1490(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1490

// @f4 0x1409f15b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:438
namespace f4m_1409f15c0 {
struct NiGeom_1409f15c0 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_1409f15c0 {
    NiGeom_1409f15c0* ptr;
    NiPtr_1409f15c0(const NiPtr_1409f15c0& other) : ptr(other.ptr) {
        NiGeom_1409f15c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1409f15c0 {
    NiPtr_1409f15c0 key;
    ScatterEntry_1409f15c0* next;
    ScatterEntry_1409f15c0(const NiPtr_1409f15c0& newKey, ScatterEntry_1409f15c0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1409f15c0;
extern ScatterEntry_1409f15c0* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_1409f15c0* table, ScatterEntry_1409f15c0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, NiGeom_1409f15c0* key, uint32_t seed);

struct ScatterTable_1409f15c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f15c0* sentinel;
    bool SetAt(ScatterEntry_1409f15c0* entries, uint32_t hash, const NiPtr_1409f15c0* key);
};

// src: PC_PDB_2019 0x1409f15c0
bool ScatterTable_1409f15c0::SetAt(ScatterEntry_1409f15c0* entries, uint32_t hash, const NiPtr_1409f15c0* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f15c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1409f15c0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f15c0* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1409f15c0* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_1409f15c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1409f15c0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f15c0), entry, sizeof(ScatterEntry_1409f15c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1409f15c0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f15c0

// @f4 0x1409f1710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_1409f1720 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1409f1720

// @f4 0x1409f17a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1058
namespace f4m_1409f17b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1409f17b0

// @f4 0x1409f1830
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1058
namespace f4m_1409f1840 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_1409f1840

// @f4 0x1409f18c0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_1409f18d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1409f18d0

// @f4 0x1409f1950
// BSVisit::TraverseScenegraphAVObjects<<lambda_0d46497f6be8c4887b0506352216eb60> >   bsnodevisitation.h:431
namespace f4m_1409f1960 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_0d46497f_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_0d46497f_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1960

// @f4 0x1409f1a20
// BSVisit::TraverseScenegraphGeometries<<lambda_50dbdd85e3dafa30265a8c888d5dc18c> >   bsnodevisitation.h:165
namespace f4m_1409f1a30 {
struct Node_1409f1a30;
struct Leaf_1409f1a30;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1409f1a30 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1409f1a30* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1409f1a30* AsLeaf();
};

struct Node_1409f1a30 {
    uint8_t unk00[0x128];
    Object_1409f1a30** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_50dbdd85_op_call(void* visitor, Leaf_1409f1a30* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1409f1a30* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1409f1a30* leaf = object->AsLeaf()) {
            result = lambda_50dbdd85_op_call(visitor, leaf);
        } else if (Node_1409f1a30* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1409f1a30* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1a30

// @f4 0x1409f1ae0
// BSVisit::TraverseScenegraphGeometries<<lambda_87b840ec8ae3dde552d1244bb67683b9> >   bsnodevisitation.h:165
namespace f4m_1409f1af0 {
struct Node_1409f1af0;
struct Leaf_1409f1af0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1409f1af0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1409f1af0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1409f1af0* AsLeaf();
};

struct Node_1409f1af0 {
    uint8_t unk00[0x128];
    Object_1409f1af0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_87b840ec_op_call(void* visitor, Leaf_1409f1af0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1409f1af0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1409f1af0* leaf = object->AsLeaf()) {
            result = lambda_87b840ec_op_call(visitor, leaf);
        } else if (Node_1409f1af0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1409f1af0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f1af0

// @f4 0x1409f1bd0
// BSScrapArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >::BSScrapArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >   bsscraparray.inl:35
namespace f4m_1409f1be0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSScrapArray_ctor(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409f1be0

// @f4 0x1409f1c40
// BSScrapArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >::BSScrapArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >   bsscraparray.inl:23
namespace f4m_1409f1c50 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f1c50 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409f1c50* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1409f1c50* Cls1409f1c50::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409f1c50

// @f4 0x1409f1c70
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1409f1c80 {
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
}   // namespace f4m_1409f1c80

// @f4 0x1409f1c90
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1409f1ca0 {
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
}   // namespace f4m_1409f1ca0

// @f4 0x1409f1cb0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1409f1cc0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSTArray_ctor_3(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409f1cc0

// @f4 0x1409f1d20
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1409f1d30 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f1d30 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409f1d30* BSTArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls1409f1d30* Cls1409f1d30::BSTArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409f1d30

// @f4 0x1409f1d50
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1409f1d60 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_1409f1d60(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1409f1d60

// @f4 0x1409f1e70
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1409f1e80 {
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

void* BSTObjectArena_ctor(void* apArg1)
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
}   // namespace f4m_1409f1e80

// @f4 0x1409f1eb0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1409f1ec0 {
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
}   // namespace f4m_1409f1ec0

// @f4 0x1409f1ef0
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1409f1f00 {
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

void* BSTObjectArena_ctor_3(void* apArg1)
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
}   // namespace f4m_1409f1f00

// @f4 0x1409f1f30
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1409f1f40 {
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

void* BSTObjectArena_ctor_4(void* apArg1)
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
}   // namespace f4m_1409f1f40

// @f4 0x1409f24c0
// BuildABot::ModTreeNode::ModTreeNode   buildabot.h:115
namespace f4m_1409f24d0 {
// A dynamically grown array of pointers with a heap allocator.  src: PDB 1.10.155
struct ArrayHeapBase {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// One slot of the weapon/robot mod tree.  src: PDB 1.10.155
struct ModTreeNode {
    char Name[8];                 // BSFixedString
    ArrayHeapBase ChildrenA;      // 0x08
    ArrayHeapBase AvailableModA;  // 0x20
    ModTreeNode* pParent;         // 0x38
    const void* pKeyword;         // 0x40
    uint32_t SelectedModIdx;      // 0x48
    unsigned char ucIndex;        // 0x4c
};

void BSFixedString_ctor(void* fixedString);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

// BuildABot::ModTreeNode::ModTreeNode  // src: PDB 1.10.155
ModTreeNode* BuildABot_ModTreeNode_ctor(ModTreeNode* self)
{
    ArrayHeapBase* pChildren = &self->ChildrenA;
    BSFixedString_ctor(&self->Name);
    BSTArrayHeapAllocator_ctor(&pChildren->allocator);
    BSTArrayBase_ctor(&pChildren->base);
    BSTArrayHeapAllocator_ctor(&self->AvailableModA.allocator);
    BSTArrayBase_ctor(&self->AvailableModA.base);
    self->pParent = nullptr;
    self->pKeyword = nullptr;
    self->SelectedModIdx = 0;
    self->ucIndex = 0;
    return self;
}
}   // namespace f4m_1409f24d0

// @f4 0x1409f25a0
// BSScrapArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >::~BSScrapArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >
namespace f4m_1409f25b0 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSMod_Attachment_ModUcharArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1409f25b0

// @f4 0x1409f25d0
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::~BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1409f25e0 {
struct BuildABot_ModTreeNode;  // BuildABot::ModTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>
struct BuildABot_ModTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BuildABot_ModTreeNodePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1409f25e0

// @f4 0x1409f2610
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::~BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1409f2620 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMod::Attachment::Mod*, BSTArrayHeapAllocator>
struct BGSMod_Attachment_ModPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMod_Attachment_ModPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1409f2620

// @f4 0x1409f2650
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1409f2660 {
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

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1409f2660

// @f4 0x1409f2680
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1409f2690 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSMod_Attachment_ModUcharArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1409f2690

// @f4 0x1409f2730
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1409f2740 {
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
}   // namespace f4m_1409f2740

// @f4 0x1409f2850
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32   bstobjectarena.h:149
namespace f4m_1409f2860 {
typedef uint64_t ArenaSlot[2];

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
void BSTObjectArena_dtor_2(ObjectArena* arena)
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
}   // namespace f4m_1409f2860

// @f4 0x1409f2970
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1409f2980 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_1409f2980 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1409f2980 {
    RefObj_1409f2980* ptr;

    ~Item_1409f2980() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page_1409f2980 {
    Item_1409f2980 items[32];
    Page_1409f2980* next;
};

struct ChunkQueue_1409f2980 {
    uint64_t unk00;
    Page_1409f2980* head;
    Page_1409f2980** tailNext;
    Page_1409f2980* tail;
    Page_1409f2980* freeList;
    Item_1409f2980* headPtr;
    Item_1409f2980* curItem;
    uint32_t count;

    void PopFrontPage(Page_1409f2980* cur, Page_1409f2980* next) {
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

    ~ChunkQueue_1409f2980();
};

// Releases remaining smart-pointer items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1409f2980::~ChunkQueue_1409f2980() {
    while (count != 0) {
        curItem->~Item_1409f2980();
        Page_1409f2980* cur = head;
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
        Page_1409f2980* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1409f2980

// @f4 0x1409f2aa0
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1409f2ab0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj_1409f2ab0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1409f2ab0 {
    RefObj_1409f2ab0* ptr;
    ~SmartPtr_1409f2ab0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1409f2ab0 { SmartPtr_1409f2ab0 items[32]; Page_1409f2ab0* next; };
struct ChunkQueue_1409f2ab0 {
    uint64_t unk00; Page_1409f2ab0* head; Page_1409f2ab0** tailNext; Page_1409f2ab0* tail;
    Page_1409f2ab0* freeList; SmartPtr_1409f2ab0* headPtr; SmartPtr_1409f2ab0* curItem; uint32_t count;
    void PopFront() {
        Page_1409f2ab0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue_1409f2ab0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1409f2ab0::~ChunkQueue_1409f2ab0() {
    while (count != 0) { curItem->~SmartPtr_1409f2ab0(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1409f2ab0* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1409f2ab0

// @f4 0x1409f2c10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_1409f2c20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor_3(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_3(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1409f2c20

// @f4 0x1409f2cd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1024
namespace f4m_1409f2ce0 {
struct MemoryManager;
struct TableEntry
{
    void* key;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_4(TableEntry* entry, void** key);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->key);
                entry->next = 0;
            }
        }

        TableEntry* allocation = table->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);

        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace f4m_1409f2ce0

// @f4 0x1409f2d90
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1024
namespace f4m_1409f2da0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1409f2da0

// @f4 0x1409f2e50
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1024
namespace f4m_1409f2e60 {
struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_dtor_4(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor(pTable, pTable);
                    Object3* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace f4m_1409f2e60

// @f4 0x1409f30e0
// BuildABot::ModTreeNode::~ModTreeNode   buildabot.h:75
namespace f4m_1409f30f0 {
// A heap array laid out as the engine's BSTArray: allocator block, then element count.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayPairOwner
{
    void* unk00;
    HeapArray first;
    HeapArray second;
};

void ClearArray_f(HeapArray* array, bool release);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSFixedString_dtor(ArrayPairOwner* owner);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

// Releases both arrays, destroys them, then runs the base teardown.
void BuildABot_ModTreeNode_dtor(ArrayPairOwner* owner)
{
    ClearArray_f(&owner->first, true);
    ClearArray(&owner->second);
    ClearArray(&owner->second);
    BSTArrayBase_dtor(&owner->second.base);
    BSTArrayHeapAllocator_dtor(&owner->second.allocator);
    ClearArray(&owner->first);
    BSTArrayBase_dtor(&owner->first.base);
    BSTArrayHeapAllocator_dtor(&owner->first.allocator);
    BSFixedString_dtor(owner);
}
}   // namespace f4m_1409f30f0

// @f4 0x1409f3500
// BSContainer::ArrayElementDeleter<BuildABot::ModTreeNode>::operator()   bstarrayalg.h:114
namespace f4m_1409f3510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BuildABot_ModTreeNode_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        BuildABot_ModTreeNode_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1409f3510

// @f4 0x1409f3590
// BSTSetBase<BSTSetTraits<BGSKeyword const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_5b65a8b54432dcb9c63fc9a0e26454bf> >::operator()   bstset.h:155
namespace f4m_1409f35a0 {
// The inner handler interface.  src: reasoned name
struct Handler {
    virtual void Unknown00();
    virtual bool Run(void* argument, uint32_t flags);  // +0x08
};

// The lookup record: a result byte and a handle to the handler.  src: reasoned name
struct LookupRecord {
    uint8_t* result;   // +0x00
    void** handle;     // +0x08
};

// An object that owns a lookup record.  src: reasoned name
struct LookupOwner {
    LookupRecord* record;  // +0x00
};

// Runs the handler and stores its verdict, returning whether it failed.
// src: reasoned name
bool RunLookup(LookupOwner* self, void** argument)
{
    LookupRecord* record = self->record;
    Handler* handler = *(Handler**)record->handle;

    bool value = handler->Run(*argument, 0);
    *record->result = value;
    return *record->result == 0;
}
}   // namespace f4m_1409f35a0

// @f4 0x1409f35d0
// BSTSetBase<BSTSetTraits<BGSKeyword const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_a26676419067b21917aaf99eca75ac33> >::operator()   bstset.h:155
namespace f4m_1409f35e0 {
class DispatchInterface1409f35e0_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t BSTArray_Insert(uint64_t, uint32_t, uint64_t);

bool BSTSetBase_SetForEachConstShimFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value151);
    const uint64_t callResult311 = reinterpret_cast<DispatchInterface1409f35e0_1f*>((value181 + 0x158))->Invoke(value91, 0);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value61);
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value61 + 0x8);
        BSTArray_Insert(value411, 0, value381);
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        *reinterpret_cast<uint8_t*>(value521) = 1;
    }
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
    const uint8_t value651 = *reinterpret_cast<const uint8_t*>(value591);
    return value651 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1409f35e0

// @f4 0x1409f3620
// BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_d84a282d2677b08028b729488a375301> >::operator()   bstset.h:155
namespace f4m_1409f3630 {
extern float DAT_142c48d60;  // the value passed

void BSShaderUtil_SetMaterialAlpha(void* object, float value, uint32_t flags);  // the call

// src: reasoned name (one instance of a functor template; the first parameter is the unused functor). Calls
// 0x14281a880 on the item with DAT_142c48d60 and 0; asks to continue.
uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call_2(void* functor, void* const* item)
{
    BSShaderUtil_SetMaterialAlpha(*item, DAT_142c48d60, 0);
    return 1;
}
}   // namespace f4m_1409f3630

// @f4 0x1409f3650
// AnimationSystemUtils::VisithkbGraphFunctor<BuildABot::ChangeRegistrationForTransformDelta>::operator()   animationsystemutils_visitor.h:28
namespace f4m_1409f3660 {
struct UnkTyped_1409f3660
{
    void* type;  // 00
};

struct UnkOwner_1409f3660
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped_1409f3660* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int BuildABot_ChangeRegistrationForTransformDelta_op_call(void* handler, void* object, UnkTyped_1409f3660* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_op_call(UnkOwner_1409f3660* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_1409f3660* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = BuildABot_ChangeRegistrationForTransformDelta_op_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_1409f3660

// @f4 0x1409f36b0
// BuildABot::ChangeRegistrationForTransformDelta::operator()   buildabot.cpp:105
namespace f4m_1409f36c0 {
// src: reasoned (the part of the source object at 0x140)
struct Part_1409f36c0
{
    uint8_t unk00[0x10];
};

void BSTEventSource_UnregisterSink(void* list, Part_1409f36c0* part);
void BSTEventSource_RegisterSink(void* list, Part_1409f36c0* part);

// src: reasoned
struct Source_1409f36c0
{
    uint8_t        unk000[0x140];
    Part_1409f36c0 part; // 0x140
};

// src: reasoned
struct Target_1409f36c0
{
    uint8_t unk000[0x170];
    uint8_t list[0x10]; // 0x170
};

// src: reasoned
struct Action_1409f36c0
{
    int32_t BuildABot_ChangeRegistrationForTransformDelta_op_call(Target_1409f36c0* target);

    Source_1409f36c0* source; // 0x00
    bool              add;    // 0x08
};

// Adds the source's part to the target's list, or removes it. Always succeeds.
int32_t Action_1409f36c0::BuildABot_ChangeRegistrationForTransformDelta_op_call(Target_1409f36c0* target)
{
    if (add)
    {
        BSTEventSource_UnregisterSink(target->list, source ? &source->part : NULL);
    }
    else
    {
        BSTEventSource_RegisterSink(target->list, source ? &source->part : NULL);
    }
    return 1;
}
}   // namespace f4m_1409f36c0

// @f4 0x1409f3740
// BSTScatterTableEntry<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1409f3750 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409f3750

// @f4 0x1409f3790
// BSTScatterTableEntry<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1409f37a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409f37a0

// @f4 0x1409f37e0
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1409f37f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f37f0 {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t f08;           // +0x08

    Cls1409f37f0* BSTScatterTableEntry_scalar_deleting_destructor_3(bool flags);
};

Cls1409f37f0* Cls1409f37f0::BSTScatterTableEntry_scalar_deleting_destructor_3(bool flags)
{
    f08 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1409f37f0

// @f4 0x1409f3830
// BSTScatterTableEntry<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1409f3840 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* BSTScatterTableEntry_scalar_deleting_destructor_4(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1409f3840

// @f4 0x1409f38a0
// NiPointer<BSFadeNode>::`scalar deleting destructor'
namespace f4m_1409f38b0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_scalar_deleting_destructor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409f38b0

// @f4 0x1409f3910
// BSInputEventSingleUser::`scalar deleting destructor'
namespace f4m_1409f3920 {
extern "C" void* DAT_142c5fba8;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct BSInputEventUser_1409f3920 {
    uint8_t unk00[0x10];
    void* vtable;
};

extern "C" BSInputEventUser_1409f3920* BSInputEventSingleUser_scalar_deleting_destructor(BSInputEventUser_1409f3920* self, uint32_t flags)
{
    self->vtable = &DAT_142c5fba8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1409f3920

// @f4 0x1409f3960
// BuildABot::InputHandler::`scalar deleting destructor'
namespace f4m_1409f3970 {
extern "C" void* DAT_142d11c98;
extern "C" void* DAT_142c5fba8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct InputHandler_1409f3970 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" InputHandler_1409f3970* BuildABot_InputHandler_scalar_deleting_destructor(InputHandler_1409f3970* self, uint32_t flags)
{
    self->vtable = &DAT_142d11c98;
    self->vtable10 = &DAT_142c5fba8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1409f3970

// @f4 0x1409f39c0
// BuildABot::ModTreeNode::`scalar deleting destructor'
namespace f4m_1409f39d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BuildABot_ModTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BuildABot_ModTreeNode_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BuildABot_ModTreeNode_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409f39d0

// @f4 0x1409f3a20
// BSTArray<BuildABot::ModTreeNode *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1409f3a30 {
// src: modding community (Buffout 4 PDB)
namespace BuildABot {
class ModTreeNode;
}

class ScrapHeap;

// BSTArray<BuildABot::ModTreeNode*, BSScrapArrayAllocator>
struct BuildABotModTreeNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BuildABot::ModTreeNode*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BuildABotModTreeNodePtrArrayScrap::Add(BuildABot::ModTreeNode*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BuildABot::ModTreeNode*));
    new (&static_cast<BuildABot::ModTreeNode**>(data)[index]) BuildABot::ModTreeNode*(static_cast<BuildABot::ModTreeNode*&&>(item));
    return index;
}
}   // namespace f4m_1409f3a30

// @f4 0x1409f3a80
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409f3a90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1409f3a90

// @f4 0x1409f3ae0
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1409f3af0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_7(ScrapArray* array, void** element)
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
}   // namespace f4m_1409f3af0

// @f4 0x1409f3b40
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1409f3b50 {
// The same machine code as BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Add(BSTTuple<hknpBodyId,hknpBodyId>&&) (0x14063a330); the declarations below are named after that copy's types.

// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_8(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::BSTArray_Add_8(BSTTupleHknpBodyIdHknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(static_cast<BSTTupleHknpBodyIdHknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_1409f3b50

// @f4 0x1409f3ba0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1409f3bb0 {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArrayScrap::Add(const BSTTupleBGSMod_Attachment_ModUchar& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(item);
    }
    return index;
}
}   // namespace f4m_1409f3bb0

// @f4 0x1409f3c10
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409f3c20 {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArray::Add(const BSTTupleBGSMod_Attachment_ModUchar& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(item);
    }
    return index;
}
}   // namespace f4m_1409f3c20

// @f4 0x1409f3c80
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1409f3c90 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_3(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1409f3c90

// @f4 0x1409f3cb0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1409f3cc0 {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

// src: reasoned name. A table with a count at +0x38.
struct CountedSlotTable {
    char unk00[0x38];
    int32_t count;  // 38
};

WordAndByte* BSTObjectArena_Reserve_3(CountedSlotTable* table);  // the slot to fill (null when none)

// src: reasoned name. Copies the value into the table's slot, if any; returns the last index.
int32_t BSTObjectArena_Add_4(CountedSlotTable* table, const WordAndByte* value)
{
    WordAndByte* slot = BSTObjectArena_Reserve_3(table);
    if (slot) {
        slot->word = value->word;
        slot->byte = value->byte;
    }
    return table->count - 1;
}
}   // namespace f4m_1409f3cc0

// @f4 0x1409f3d20
// BSTArray<BuildABot::ModTreeNode *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3d30 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409f3d30

// @f4 0x1409f3d60
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3d70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409f3d70

// @f4 0x1409f3da0
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3db0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409f3db0

// @f4 0x1409f3de0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3df0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_4(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409f3df0

// @f4 0x1409f3e20
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3e30 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409f3e30

// @f4 0x1409f3e60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1409f3e70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3e70

// @f4 0x1409f3eb0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1409f3ec0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3ec0

// @f4 0x1409f3f00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1409f3f10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3f10

// @f4 0x1409f3f50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1409f3f60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3f60

// @f4 0x1409f3fa0
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1409f3fb0 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f3fb0 : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_Begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f3fb0::BSTObjectArena_Begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f3fb0

// @f4 0x1409f4010
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1409f4020 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_1409f4020 : public ChunkedQueue200 {
public:
    QueuePosition200 BSTObjectArena_Begin_2();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader_1409f4020::BSTObjectArena_Begin_2()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4020

// @f4 0x1409f4080
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1409f4090 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f4090 : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_Begin_3();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f4090::BSTObjectArena_Begin_3()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4090

// @f4 0x1409f40f0
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1409f4100 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f4100 : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_Begin_4();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f4100::BSTObjectArena_Begin_4()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4100

// @f4 0x1409f4220
// BSTArray<BuildABot::ModTreeNode *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409f4230 {
struct BuildABot_ModTreeNode;  // BuildABot::ModTreeNode

// BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>
struct BuildABot_ModTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BuildABot_ModTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f4230

// @f4 0x1409f4250
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409f4260 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod

// BSTArray<BGSMod::Attachment::Mod*, BSTArrayHeapAllocator>
struct BGSMod_Attachment_ModPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMod_Attachment_ModPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f4260

// @f4 0x1409f4280
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409f4290 {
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
}   // namespace f4m_1409f4290

// @f4 0x1409f42b0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409f42c0 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSMod_Attachment_ModUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f42c0

// @f4 0x1409f42e0
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1409f42f0 {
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
}   // namespace f4m_1409f42f0

// @f4 0x1409f4430
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1409f4440 {
typedef uint64_t ArenaSlot[2];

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
}   // namespace f4m_1409f4440

// @f4 0x1409f4580
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1409f4590 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_1409f4590 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1409f4590 {
    RefObj_1409f4590* ptr;

    ~Item_1409f4590() {
        RefObj_1409f4590* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1409f4590 {
    Item_1409f4590 items[32];
    Page_1409f4590* next;
};

struct ChunkQueue_1409f4590 {
    uint64_t unk00;
    Page_1409f4590* head;
    Page_1409f4590** tailNext;
    Page_1409f4590* tail;
    Page_1409f4590* freeList;
    Item_1409f4590* headPtr;
    Item_1409f4590* curItem;
    uint32_t count;

    void PopFrontPage(Page_1409f4590* cur, Page_1409f4590* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1409f4590::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1409f4590();
        Page_1409f4590* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1409f4590* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1409f4590

// @f4 0x1409f46e0
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1409f46f0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_1409f46f0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1409f46f0 {
    RefObj_1409f46f0* ptr;

    ~Item_1409f46f0() {
        RefObj_1409f46f0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1409f46f0 {
    Item_1409f46f0 items[32];
    Page_1409f46f0* next;
};

struct ChunkQueue_1409f46f0 {
    uint64_t unk00;
    Page_1409f46f0* head;
    Page_1409f46f0** tailNext;
    Page_1409f46f0* tail;
    Page_1409f46f0* freeList;
    Item_1409f46f0* headPtr;
    Item_1409f46f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1409f46f0* cur, Page_1409f46f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1409f46f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1409f46f0();
        Page_1409f46f0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1409f46f0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1409f46f0

// @f4 0x1409f4880
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1409f4890 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1409f4890

// @f4 0x1409f4910
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1409f4920 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<BGSMod::Attachment::Mod*,uchar> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleBGSMod_Attachment_ModUcharItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBGSMod_Attachment_ModUcharItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleBGSMod_Attachment_ModUcharItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1409f4920

// @f4 0x1409f49a0
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1409f49b0 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1409f49b0;
void BSTObjectArena_RemoveHeadPage(SmartPointerQueue_1409f49b0* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1409f49b0
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_2(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1409f49b0::BSTObjectArena_ClearFront_2(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage(this, a_flag);
	--m_count;
}
}   // namespace f4m_1409f49b0

// @f4 0x1409f4a00
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1409f4a10 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1409f4a10;
void BSTObjectArena_RemoveHeadPage_2(SmartPointerQueue_1409f4a10* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1409f4a10
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_3(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1409f4a10::BSTObjectArena_ClearFront_3(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_2(this, a_flag);
	--m_count;
}
}   // namespace f4m_1409f4a10

// @f4 0x1409f4b10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1409f4b20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4b20

// @f4 0x1409f4b50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1409f4b60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4b60

// @f4 0x1409f4b90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1409f4ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4ba0

// @f4 0x1409f4bd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1409f4be0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4be0

// @f4 0x1409f4c90
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1409f4ca0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1409f4ca0

// @f4 0x1409f4ca0
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_1409f4cb0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End() const;
};

Position PagedBuffer::BSTObjectArena_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1409f4cb0

// @f4 0x1409f4ce0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_1409f4cf0 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1409f4cf0(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1409f4cf0

// @f4 0x1409f4d20
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_1409f4d30 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End_2() const;
};

Position PagedBuffer::BSTObjectArena_End_2() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1409f4d30

// @f4 0x1409f4d60
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_1409f4d70 {
struct Page_1409f4d70
{
    uint8_t unk000[0x100];
    void**  overflow; // 0x100
};

struct Position_1409f4d70
{
    Position_1409f4d70(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container_1409f4d70
{
    Position_1409f4d70 BSTObjectArena_End_3();

    uint8_t         unk00[0x18];
    Page_1409f4d70* page;  // 0x18
    uint64_t        unk20;
    void**          first; // 0x28
};

// Returns the position of the start of the storage in use, with no owner.
Position_1409f4d70 Container_1409f4d70::BSTObjectArena_End_3()
{
    void** item = first;
    if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
    {
        item = page->overflow;
    }
    return Position_1409f4d70(item, NULL);
}
}   // namespace f4m_1409f4d70

// @f4 0x1409f4da0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1340
namespace f4m_1409f4db0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4db0 : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4db0::BSTScatterTableBase_EndImpl()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4db0

// @f4 0x1409f4dd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1340
namespace f4m_1409f4de0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4de0 : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_2();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4de0::BSTScatterTableBase_EndImpl_2()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4de0

// @f4 0x1409f4e00
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1340
namespace f4m_1409f4e10 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4e10 : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_3();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4e10::BSTScatterTableBase_EndImpl_3()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4e10

// @f4 0x1409f4e30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned char,BSTDefaultScatterTable<unsigned int,unsigned char> > >::GetAt   bsthashmap.h:211
namespace f4m_1409f4e40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1409f4e40

// @f4 0x1409f4e40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_1409f4e50 {
struct HashEntry1581f0 {
    uint32_t key;                  
    uint32_t unk04;                
    HashEntry1581f0* next;         
};

struct HashTable1581f0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;                
    uint32_t unk0c;                
    HashEntry1581f0* end;          
};

HashEntry1581f0* BSTScatterTableKernel_GetAt(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1409f4e50

// @f4 0x1409f4e90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:301
namespace f4m_1409f4ea0 {
namespace BGSMod { namespace Attachment { class Mod; } }

struct BSTSetKeyValuePolicy {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue,
                       BGSMod::Attachment::Mod const* const& aKey) const;
};

template <class KeyT, class ValueT, class Policy, class HashPolicy, class Allocator, unsigned int Buckets>
struct BSTScatterTableTraits {
    typedef KeyT Key;
    typedef ValueT Value;
    typedef BSTScatterTableEntry<KeyT, ValueT, Policy> Entry;
};

// src: PC_PDB_2019 0x1409f4ea0
BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const*
BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> >, 8> >::GetAt(
    BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const* apTable,
    unsigned int aHashValue,
    BGSMod::Attachment::Mod const* const& aKey) const
{
    typedef BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> Entry;

    Entry const* result = nullptr;
    BSTScatterTableKernel const* table = this;
    if (apTable) {
        uint64_t index = (uint64_t)(*(uint32_t*)((uint8_t*)table + 4) - 1) & (uint64_t)aHashValue;
        Entry const* entry = apTable + index;
        if (entry && entry->next) {
            BGSMod::Attachment::Mod const* key = aKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != *(Entry const**)((uint8_t*)table + 0x10));
        }
    }
    return result;
}
}   // namespace f4m_1409f4ea0

// @f4 0x1409f4ee0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_1409f4ef0 {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void BSCRC32_GenerateCRC(uint32_t* hash, int key, int seed);

// BSTScatterTableBase_GetAtImpl: finds the entry for a key in the bucket table and copies its byte value out.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const int* keyRef, uint8_t* valueOut)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyRef, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *keyRef;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *valueOut = match->value;
    }
    return found;
}
}   // namespace f4m_1409f4ef0

// @f4 0x1409f4f70
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1133
namespace f4m_1409f4f80 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _1409f4f80_Entry {
    uint64_t val;
    _1409f4f80_Entry* next;
};

struct _1409f4f80_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _1409f4f80_Entry* sentinel;
    uint64_t f18;
    _1409f4f80_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_1409f4f80(const uint64_t* key, uint64_t* out);
};

bool _1409f4f80_Table::Find_1409f4f80(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, *key, 0);
    _1409f4f80_Entry* found = 0;
    if (entries) {
        _1409f4f80_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_1409f4f80

// @f4 0x1409f5040
// BSTSetBase<BSTSetTraits<BGSMod::Attachment::Mod const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_1409f5050 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1409f5050 { uint64_t key; ScatterEntry_1409f5050* next; };

struct ScatterTable_1409f5050 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1409f5050* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1409f5050* entries;

    __forceinline ScatterEntry_1409f5050* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry_1409f5050* result = 0;
        if (entries) {
            ScatterEntry_1409f5050* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1409f5050 {
    uint8_t pad0[0x8];
    ScatterTable_1409f5050 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_1409f5050(Owner_1409f5050* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_1409f5050

// @f4 0x1409f50d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_1409f50e0 {
struct HashEntry_1409f50e0
{
    uint64_t value;     // 00
    HashEntry_1409f50e0* next;    // 08
};

struct HashTable_1409f50e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f50e0* BSTScatterTableKernel_GetNewEntry(HashTable_1409f50e0* table, HashEntry_1409f50e0* entries)
{
    HashEntry_1409f50e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f50e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f50e0

// @f4 0x1409f5120
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:236
namespace f4m_1409f5130 {
struct HashEntry_1409f5130
{
    uint64_t value;     // 00
    HashEntry_1409f5130* next;    // 08
};

struct HashTable_1409f5130
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f5130* BSTScatterTableKernel_GetNewEntry_2(HashTable_1409f5130* table, HashEntry_1409f5130* entries)
{
    HashEntry_1409f5130* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f5130* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f5130

// @f4 0x1409f5170
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:236
namespace f4m_1409f5180 {
struct HashEntry_1409f5180
{
    uint64_t value;     // 00
    HashEntry_1409f5180* next;    // 08
};

struct HashTable_1409f5180
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f5180* BSTScatterTableKernel_GetNewEntry_3(HashTable_1409f5180* table, HashEntry_1409f5180* entries)
{
    HashEntry_1409f5180* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f5180* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f5180

// @f4 0x1409f51c0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:236
namespace f4m_1409f51d0 {
struct HashEntry_1409f51d0
{
    uint64_t value;     // 00
    HashEntry_1409f51d0* next;    // 08
};

struct HashTable_1409f51d0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f51d0* BSTScatterTableKernel_GetNewEntry_4(HashTable_1409f51d0* table, HashEntry_1409f51d0* entries)
{
    HashEntry_1409f51d0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f51d0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f51d0

// @f4 0x1409f5210
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:171
namespace f4m_1409f5220 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5220 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5220(const Entry_1409f5220* a_it, const Entry_1409f5220* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5220* BSTScatterTableKernel_GetOccupied(Entry_1409f5220* a_begin, Entry_1409f5220* a_end)
{
    while (IsEmpty_1409f5220(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5220

// @f4 0x1409f5230
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:171
namespace f4m_1409f5240 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5240 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5240(const Entry_1409f5240* a_it, const Entry_1409f5240* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5240* BSTScatterTableKernel_GetOccupied_2(Entry_1409f5240* a_begin, Entry_1409f5240* a_end)
{
    while (IsEmpty_1409f5240(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5240

// @f4 0x1409f5250
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:171
namespace f4m_1409f5260 {
// BSTScatterTableKernel_GetOccupied_3: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5260 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5260(const Entry_1409f5260* a_it, const Entry_1409f5260* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5260* BSTScatterTableKernel_GetOccupied_3(Entry_1409f5260* a_begin, Entry_1409f5260* a_end)
{
    while (IsEmpty_1409f5260(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5260

// @f4 0x1409f5270
// BSInputEventUser::HandleInputEvent   bsinputevent.h:381
namespace f4m_1409f5280 {
struct InputEvent_1409f5280 {
    char unk00[0x10];
    int type;
    char unk14[0x10];
    int handled;
};

struct BSInputEventUser_1409f5280 {
    virtual void v00();
    virtual bool ShouldHandleEvent(const InputEvent_1409f5280* ev);
    virtual void On6(const InputEvent_1409f5280* ev);
    virtual void On5(const InputEvent_1409f5280* ev);
    virtual void On4(const InputEvent_1409f5280* ev);
    virtual void On2(const InputEvent_1409f5280* ev);
    virtual void On1(const InputEvent_1409f5280* ev);
    virtual void On3(const InputEvent_1409f5280* ev);
    virtual void On0(const InputEvent_1409f5280* ev);
    unsigned char enabled;

    void HandleInputEvent(const InputEvent_1409f5280* ev);
};

// src: PC_PDB_2019 0x1409f5280
void BSInputEventUser_1409f5280::HandleInputEvent(const InputEvent_1409f5280* ev) {
    if (enabled && ev && ev->handled != 2 && ShouldHandleEvent(ev)) {
        switch (ev->type) {
        case 0:
            On0(ev);
            break;
        case 3:
            On3(ev);
            break;
        case 1:
            On1(ev);
            break;
        case 2:
            On2(ev);
            break;
        case 4:
            On4(ev);
            break;
        case 5:
            On5(ev);
            break;
        case 6:
            On6(ev);
            break;
        default:
            break;
        }
    }
}
}   // namespace f4m_1409f5280

// @f4 0x1409f5390
// BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >::Hash   bstscattertable.h:1634
namespace f4m_1409f53a0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1409f53a0

// @f4 0x1409f54b0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409f54c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_1409f54c0

// @f4 0x1409f54f0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409f5500 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_2(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace f4m_1409f5500

// @f4 0x1409f55b0
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1409f55c0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_1409f55c0

// @f4 0x1409f5690
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1409f56a0 {
namespace BGSMod
{
namespace Attachment
{
struct Mod; // src: PDB 1.10.155
}
}

class ScrapHeap; // src: PDB 1.10.155

// BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>  // src: PDB 1.10.155
struct ModAttachmentTuple
{
    const BGSMod::Attachment::Mod* First;
    unsigned char Second;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModAttachmentTupleArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, ScrapArrayAllocatorFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
bool BSTArray_Insert_2(ModAttachmentTupleArray* pArray, uint32_t uiIndex, const ModAttachmentTuple* pValue)
{
    uint32_t uiAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    ScrapArrayAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &pArray->allocator;
    bool result = BSTArrayBase_InsertUninitialized(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 0x10u);
    if (result)
    {
        ModAttachmentTuple* pDest = &((ModAttachmentTuple*)pArray->allocator.data)[uiIndex];
        if (pDest != nullptr)
        {
            pDest->First = pValue->First;
            pDest->Second = pValue->Second;
        }
    }
    return result;
}
}   // namespace f4m_1409f56a0

// @f4 0x1409f5710
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1409f5720 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x8-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x8);
}
}   // namespace f4m_1409f5720

// @f4 0x1409f5750
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1409f5760 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x10-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized_2(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x10);
}
}   // namespace f4m_1409f5760

// @f4 0x1409f5790
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1409f57a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409f57a0

// @f4 0x1409f57c0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1409f57d0 {
struct ScratchHeap;
struct RecordBuffer;

struct ArrayState
{
    uint32_t count;
};

struct ScratchArrayStorage
{
    ScratchHeap* heap;
    RecordBuffer* buffer;
    uint32_t capacity;
};

struct RecordArray : ScratchArrayStorage
{
    ArrayState state;
};

int BSTArrayBase_MoveItems(ArrayState* state, RecordBuffer* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t count, uint32_t elementSize);

int BSTArray_MoveItems_2(RecordArray* array, uint32_t destinationIndex, uint32_t sourceIndex, uint32_t count)
{
    return BSTArrayBase_MoveItems(&array->state, array->buffer, destinationIndex, sourceIndex, count, 16);
}
}   // namespace f4m_1409f57d0

// @f4 0x1409f57f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_1409f5800 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1409f5800

// @f4 0x1409f5800
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:148
namespace f4m_1409f5810 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1409f5810

// @f4 0x1409f5810
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:148
namespace f4m_1409f5820 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1409f5820

// @f4 0x1409f5820
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:148
namespace f4m_1409f5830 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1409f5830

// @f4 0x1409f5830
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1409f5840 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5840

// @f4 0x1409f5840
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1409f5850 {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_2(MemberOwner200* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5850

// @f4 0x1409f5850
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1409f5860 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_3(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5860

// @f4 0x1409f5860
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1409f5870 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_4(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5870

// @f4 0x1409f5870
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1409f5880 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5880

// @f4 0x1409f5880
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1409f5890 {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_2(MemberOwner200* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5890

// @f4 0x1409f5890
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1409f58a0 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_3(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f58a0

// @f4 0x1409f58a0
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1409f58b0 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_4(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f58b0

// @f4 0x1409f58b0
// BSInputEventSingleUser::PerformInputProcessing   bsinputevent.h:420
namespace f4m_1409f58c0 {
// src: PC_PDB_2019 0x1409f58c0

extern uint8_t DAT_140000000;

class InputEvent
{
public:
    virtual ~InputEvent();

    uint8_t unk08[8];                        // eDevice, _DeviceID
    int eEventType;                          // 0x10
    uint8_t unk14[4];                        // 0x14
    InputEvent* pNext;                       // 0x18
    uint32_t uiTimeCode;                     // 0x20
    int eHandled;                            // 0x24
};

class BSInputEventReceiver
{
public:
    virtual void unk00();
    virtual bool AcceptEvent(InputEvent const* apEvent);
    virtual void HandleType6(InputEvent const* apEvent);
    virtual void HandleType5(InputEvent const* apEvent);
    virtual void HandleType4(InputEvent const* apEvent);
    virtual void HandleType2(InputEvent const* apEvent);
    virtual void HandleType1(InputEvent const* apEvent);
    virtual void HandleType3(InputEvent const* apEvent);
    virtual void HandleType0(InputEvent const* apEvent);
};

class BSInputEventSingleUser
{
protected:
    virtual void PerformInputProcessing(InputEvent const* apQueueHead);

public:
    uint8_t unk08[8];
    BSInputEventReceiver receiver;           // 0x10
    bool bEnabled;                           // 0x18
};

void BSInputEventSingleUser::PerformInputProcessing(InputEvent const* apQueueHead)
{
    if (!apQueueHead)
        return;

    InputEvent const* pEvent = apQueueHead;
    while (pEvent) {
        if (pEvent->eHandled != 2 && bEnabled && receiver.AcceptEvent(pEvent)) {
            switch (pEvent->eEventType) {
            case 0:
                receiver.HandleType0(pEvent);
                break;
            case 3:
                receiver.HandleType3(pEvent);
                break;
            case 1:
                receiver.HandleType1(pEvent);
                break;
            case 2:
                receiver.HandleType2(pEvent);
                break;
            case 4:
                receiver.HandleType4(pEvent);
                break;
            case 5:
                receiver.HandleType5(pEvent);
                break;
            case 6:
                receiver.HandleType6(pEvent);
                break;
            }
        }
        pEvent = pEvent->pNext;
    }
}
}   // namespace f4m_1409f58c0

// @f4 0x1409f5b90
// UserEvents::QLShoulder   usereventdefines.h:131
namespace f4m_1409f5ba0 {
extern int DAT_145a5fa18;
extern unsigned char DAT_145a5fa10[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QLShoulder_2_destroy_LShoulderStr();

void* UserEvents_QLShoulder()
{
    if ((DAT_145a5fa18 & 1) == 0)
    {
        DAT_145a5fa18 = DAT_145a5fa18 | 1;
        BSFixedString_ctor_2(DAT_145a5fa10, "LShoulder");
        atexit_f(QLShoulder_2_destroy_LShoulderStr);
    }
    return DAT_145a5fa10;
}
}   // namespace f4m_1409f5ba0

// @f4 0x1409f5bf0
// UserEvents::QLTrigger   usereventdefines.h:132
namespace f4m_1409f5c00 {
extern int DAT_145a5fa28;
extern unsigned char DAT_145a5fa20[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QLTrigger_2_destroy_LTriggerStr();

void* UserEvents_QLTrigger()
{
    if ((DAT_145a5fa28 & 1) == 0)
    {
        DAT_145a5fa28 = DAT_145a5fa28 | 1;
        BSFixedString_ctor_2(DAT_145a5fa20, "LTrigger");
        atexit_f(QLTrigger_2_destroy_LTriggerStr);
    }
    return DAT_145a5fa20;
}
}   // namespace f4m_1409f5c00

// @f4 0x1409f5c60
// UserEvents::QRTrigger   usereventdefines.h:195
namespace f4m_1409f5c70 {
extern int DAT_145a5fa58;
extern unsigned char DAT_145a5fa50[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QRTrigger_2_destroy_RTriggerStr();

void* UserEvents_QRTrigger()
{
    if ((DAT_145a5fa58 & 1) == 0)
    {
        DAT_145a5fa58 = DAT_145a5fa58 | 1;
        BSFixedString_ctor_2(DAT_145a5fa50, "RTrigger");
        atexit_f(QRTrigger_2_destroy_RTriggerStr);
    }
    return DAT_145a5fa50;
}
}   // namespace f4m_1409f5c70

// @f4 0x1409f5cd0
// UserEvents::QRotateLeft   usereventdefines.h:192
namespace f4m_1409f5ce0 {
extern int DAT_145a5fa38;
extern unsigned char DAT_145a5fa30[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QRotateLeft_2_destroy_RotateLeftStr();

void* UserEvents_QRotateLeft()
{
    if ((DAT_145a5fa38 & 1) == 0)
    {
        DAT_145a5fa38 = DAT_145a5fa38 | 1;
        BSFixedString_ctor_2(DAT_145a5fa30, "RotateLeft");
        atexit_f(QRotateLeft_2_destroy_RotateLeftStr);
    }
    return DAT_145a5fa30;
}
}   // namespace f4m_1409f5ce0

// @f4 0x1409f5d30
// UserEvents::QRotateRight   usereventdefines.h:193
namespace f4m_1409f5d40 {
extern int DAT_145a5fa48;
extern unsigned char DAT_145a5fa40[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void QRotateRight_2_destroy_RotateRightStr();

void* UserEvents_QRotateRight()
{
    if ((DAT_145a5fa48 & 1) == 0)
    {
        DAT_145a5fa48 = DAT_145a5fa48 | 1;
        BSFixedString_ctor_2(DAT_145a5fa40, "RotateRight");
        atexit_f(QRotateRight_2_destroy_RotateRightStr);
    }
    return DAT_145a5fa40;
}
}   // namespace f4m_1409f5d40

// @f4 0x1409f5f50
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::RRemoveAt   bstarray.inl:1098
namespace f4m_1409f5f60 {
// src: PC_PDB_2019 0x1409f5f60

// Private stand-ins until include/ has the types.

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, GetIndex, Remove, RRemoveAt with their
// parameters); the inline members with their bodies as the template defines them; an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (size == aiHowMany)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    BSTArrayIterator<T> RRemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >
BSTArray<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>, BSScrapArrayAllocator>::RRemoveAt(
    BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> > aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(0);
    return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(
        static_cast<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>*>(QBuffer()) + (uiIndex - 1));
}
}   // namespace f4m_1409f5f60

// @f4 0x1409f5ff0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
namespace f4m_1409f6000 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1409f6000
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_1409f6000* next;
};

struct Table_FUN_1409f6000
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1409f6000* entries;
};

void BSTScatterTableKernel_SetAt_5(Table_FUN_1409f6000* table, Entry_FUN_1409f6000* entries, unsigned int hash, Entry_FUN_1409f6000* source);

void BSTScatterTableBase_Rehash(Table_FUN_1409f6000* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1409f6000* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1409f6000* entries = (Entry_FUN_1409f6000*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1409f6000), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1409f6000* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_5(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1409f6000

// @f4 0x1409f6100
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:916
namespace f4m_1409f6110 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1409f6110
{
    unsigned __int64 key;
    Entry_FUN_1409f6110* next;
};

struct Table_FUN_1409f6110
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1409f6110* entries;
};

void BSTScatterTableKernel_SetAt_6(Table_FUN_1409f6110* table, Entry_FUN_1409f6110* entries, unsigned int hash, Entry_FUN_1409f6110* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_1409f6110* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1409f6110* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1409f6110* entries = (Entry_FUN_1409f6110*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1409f6110), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1409f6110* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1409f6110

// @f4 0x1409f6210
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:916
namespace f4m_1409f6220 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1409f6220
{
    unsigned __int64 key;
    Entry_FUN_1409f6220* next;
};

struct Table_FUN_1409f6220
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1409f6220* entries;
};

void BSTScatterTableKernel_SetAt_7(Table_FUN_1409f6220* table, Entry_FUN_1409f6220* entries, unsigned int hash, Entry_FUN_1409f6220* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_1409f6220* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1409f6220* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1409f6220* entries = (Entry_FUN_1409f6220*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1409f6220), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1409f6220* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_7(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1409f6220

// @f4 0x1409f6320
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:916
namespace f4m_1409f6330 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1409f6330
{
    unsigned __int64 key;
    Entry_FUN_1409f6330* next;
};

struct Table_FUN_1409f6330
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1409f6330* entries;
};

void BSTScatterTableKernel_SetAt_8(Table_FUN_1409f6330* table, Entry_FUN_1409f6330* entries, unsigned int hash, Entry_FUN_1409f6330* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_1409f6330* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1409f6330* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1409f6330* entries = (Entry_FUN_1409f6330*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1409f6330), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1409f6330* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_8(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1409f6330

// @f4 0x1409f6430
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1409f6440 {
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
}   // namespace f4m_1409f6440

// @f4 0x1409f6490
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1409f64a0 {
void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_1409f64a0

// @f4 0x1409f6500
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1409f6510 {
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
void BSTObjectArena_RemoveHeadPage_3(NodeQueue* queue, bool release)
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
}   // namespace f4m_1409f6510

// @f4 0x1409f6580
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1409f6590 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_4(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1409f6590

// @f4 0x1409f6600
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1409f6610 {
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
}   // namespace f4m_1409f6610

// @f4 0x1409f6680
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1409f6690 {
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
void BSTObjectArena_RemoveHeadPage_2(NodeQueue* queue, bool release)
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
}   // namespace f4m_1409f6690

// @f4 0x1409f6700
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1409f6710 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace f4m_1409f6710

// @f4 0x1409f6790
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1409f67a0 {
void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint64_t size);

struct Chunk_1409f67a0
{
    uint8_t items[0x200];
    Chunk_1409f67a0* next;      // 0x200
};

struct ChunkQueue_1409f67a0
{
    void* BSTObjectArena_Reserve_3();

    uint8_t pad[0x10];
    Chunk_1409f67a0** tailLink; // 0x10
    Chunk_1409f67a0* chunk;     // 0x18
    Chunk_1409f67a0* freeList;  // 0x20
    uint8_t* cursor;            // 0x28
    Chunk_1409f67a0* first;     // 0x30
    uint32_t count;             // 0x38
};

void* ChunkQueue_1409f67a0::BSTObjectArena_Reserve_3()
{
    if (!chunk || cursor == chunk->items + 0x200) {
        Chunk_1409f67a0* newChunk = freeList;
        if (newChunk) {
            freeList = newChunk->next;
        } else {
            newChunk = (Chunk_1409f67a0*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk_1409f67a0));
        }
        if (newChunk) {
            newChunk->next = 0;
            *tailLink = newChunk;
            tailLink = &newChunk->next;
        }
        chunk = newChunk;
        cursor = newChunk->items;
        if (!first)
            first = newChunk;
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 0x10;
    return result;
}
}   // namespace f4m_1409f67a0

// @f4 0x1409f6820
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1409f6830 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve_2(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace f4m_1409f6830

// @f4 0x1409f68b0
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1409f68c0 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve_4(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace f4m_1409f68c0

// @f4 0x1409f6960
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1409f6970 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1409f6970

// @f4 0x1409f69b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_1409f69c0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_5(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1409f69c0

// @f4 0x1409f6b40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:370
namespace f4m_1409f6b50 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1409f6b50

// @f4 0x1409f6ce0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:370
namespace f4m_1409f6cf0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_7(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1409f6cf0

// @f4 0x1409f6e80
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:370
namespace f4m_1409f6e90 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_8(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1409f6e90

// @f4 0x1409f7020
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_1409f7030 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1409f7030
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1409f7030* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1409f7030* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_1409f7030* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1409f7030

// @f4 0x1409f70b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSKeyword const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_1409f70c0 {
struct HashMap_1409f70c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1409f70c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1409f70c0* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_1409f70c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1409f70c0

// @f4 0x1409f7140
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1077
namespace f4m_1409f7150 {
struct HashMap_1409f7150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1409f7150* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_1409f7150* map);

void BSTScatterTableBase_SetAtImpl_7(HashMap_1409f7150* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_1409f7150

// @f4 0x1409f71d0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1077
namespace f4m_1409f71e0 {
struct HashMap_1409f71e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1409f71e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_1409f71e0* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_1409f71e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_1409f71e0

// @f4 0x1409f7270
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1409f7280 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSMod_Attachment_ModUcharArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1409f7280

// @f4 0x1409f7450
// BSTObjectArena<BSConnectPoint::ChildOrigin const *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1409f7460 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f7460 : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f7460::BSTObjectArena_begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f7460

// @f4 0x1409f74c0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1409f74d0 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_1409f74d0 : public ChunkedQueue200 {
public:
    QueuePosition200 BSTObjectArena_begin_2();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader_1409f74d0::BSTObjectArena_begin_2()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f74d0

// @f4 0x1409f7530
// BSTObjectArena<NiPointer<BSFadeNode>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1409f7540 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f7540 : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_begin_3();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f7540::BSTObjectArena_begin_3()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f7540

// @f4 0x1409f75a0
// BSTObjectArena<NiPointer<BSGeometry>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1409f75b0 {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader_1409f75b0 : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_begin_4();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader_1409f75b0::BSTObjectArena_begin_4()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f75b0

// @f4 0x142a75820
// BuildABot::`dynamic initializer for 'AnimLoadFormBuffer''   buildabot.cpp:565
namespace f4m_142a75830 {
extern unsigned char DAT_142c56c68[];
extern unsigned char DAT_145a5f9a8[];
extern void* BuildABot_AnimLoadFormBuffer;
void BGSLoadFormData_ctor(void*);
void BGSLoadGameBuffer_ctor(void*);
void atexit_f(void (*)());
void BuildABot_destroy_AnimLoadFormBuffer();

void BuildABot_init_AnimLoadFormBuffer()
{
    BGSLoadGameBuffer_ctor(&BuildABot_AnimLoadFormBuffer);
    BGSLoadFormData_ctor(DAT_145a5f9a8);
    BuildABot_AnimLoadFormBuffer = DAT_142c56c68;
    atexit_f(BuildABot_destroy_AnimLoadFormBuffer);
}
}   // namespace f4m_142a75830

// @f4 0x142a75860
// BuildABot::`dynamic initializer for 'AssignedModToIndexMap''   buildabot.cpp:522
namespace f4m_142a75870 {
void atexit_f(void* object);
extern char BuildABot_destroy_AssignedModToIndexMap;

void BuildABot_init_AssignedModToIndexMap()
{
    atexit_f(&BuildABot_destroy_AssignedModToIndexMap);
}
}   // namespace f4m_142a75870

// @f4 0x142a75870
// BuildABot::`dynamic initializer for 'CodsworthReplacementA''   buildabot.cpp:525
namespace f4m_142a75880 {
extern unsigned char BuildABot_CodsworthReplacementA[];
extern unsigned char DAT_145a5f920[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BuildABot_destroy_CodsworthReplacementA();

void BuildABot_init_CodsworthReplacementA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_CodsworthReplacementA);
    BSTArrayBase_ctor(DAT_145a5f920);
    atexit_f(BuildABot_destroy_CodsworthReplacementA);
}
}   // namespace f4m_142a75880

// @f4 0x142a758a0
// BuildABot::`dynamic initializer for 'CurieReplacementA''   buildabot.cpp:526
namespace f4m_142a758b0 {
extern unsigned char BuildABot_CurieReplacementA[];
extern unsigned char DAT_145a5f938[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BuildABot_destroy_CurieReplacementA();

void BuildABot_init_CurieReplacementA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_CurieReplacementA);
    BSTArrayBase_ctor(DAT_145a5f938);
    atexit_f(BuildABot_destroy_CurieReplacementA);
}
}   // namespace f4m_142a758b0

// @f4 0x142a758d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a758e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a758e0

// @f4 0x142a758f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a75900 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a75900

// @f4 0x142a75910
// BuildABot::`dynamic initializer for 'DirectionalExclusionA''   buildabot.cpp:533
namespace f4m_142a75920 {
extern unsigned char BuildABot_DirectionalExclusionA[];
extern unsigned char DAT_145a5f968[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BuildABot_destroy_DirectionalExclusionA();

void BuildABot_init_DirectionalExclusionA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_DirectionalExclusionA);
    BSTArrayBase_ctor(DAT_145a5f968);
    atexit_f(BuildABot_destroy_DirectionalExclusionA);
}
}   // namespace f4m_142a75920

// @f4 0x142a75940
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a75950 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a75950

// @f4 0x142a75950
// BuildABot::`dynamic initializer for 'EquipWeapFirstKeywords''   buildabot.cpp:543
namespace f4m_142a75960 {
void atexit_f(void* object);
extern char BuildABot_destroy_EquipWeapFirstKeywords;

void BuildABot_init_EquipWeapFirstKeywords()
{
    atexit_f(&BuildABot_destroy_EquipWeapFirstKeywords);
}
}   // namespace f4m_142a75960

// @f4 0x142a75960
// BuildABot::VATSHighlightUtils::`dynamic initializer for 'FadedGeometrySet''   buildabot.cpp:1481
namespace f4m_142a75970 {
void atexit_f(void* object);
extern char BuildABot_VATSHighlightUtils_destroy_FadedGeometrySet;

void BuildABot_VATSHighlightUtils_init_FadedGeometrySet()
{
    atexit_f(&BuildABot_VATSHighlightUtils_destroy_FadedGeometrySet);
}
}   // namespace f4m_142a75970

// @f4 0x142a75970
// BuildABot::`dynamic initializer for 'ModAndIdxRemovedFromCurrentNodeA''   buildabot.cpp:569
namespace f4m_142a75980 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char BuildABot_ModAndIdxRemovedFromCurrentNodeA[];
extern unsigned char DAT_145a5f9e0[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BuildABot_destroy_ModAndIdxRemovedFromCurrentNodeA();

void BuildABot_init_ModAndIdxRemovedFromCurrentNodeA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_ModAndIdxRemovedFromCurrentNodeA);
    BSTArrayBase_ctor(DAT_145a5f9e0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = BuildABot_ModAndIdxRemovedFromCurrentNodeA;
        BSTArrayBase_InitialReserve(DAT_145a5f9e0, &tmp, 0x10 + 4, 0x10);
    }
    atexit_f(BuildABot_destroy_ModAndIdxRemovedFromCurrentNodeA);
}
}   // namespace f4m_142a75980

// @f4 0x142a759d0
// BuildABot::`dynamic initializer for 'ModExclusionA''   buildabot.cpp:529
namespace f4m_142a759e0 {
extern unsigned char BuildABot_ModExclusionA[];
extern unsigned char DAT_145a5f950[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BuildABot_destroy_ModExclusionA();

void BuildABot_init_ModExclusionA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_ModExclusionA);
    BSTArrayBase_ctor(DAT_145a5f950);
    atexit_f(BuildABot_destroy_ModExclusionA);
}
}   // namespace f4m_142a759e0

// @f4 0x142a75a00
// BuildABot::`dynamic initializer for 'ModFormToRaceFormMap''   buildabot.cpp:519
namespace f4m_142a75a10 {
void atexit_f(void* object);
extern char BuildABot_destroy_ModFormToRaceFormMap;

void BuildABot_init_ModFormToRaceFormMap()
{
    atexit_f(&BuildABot_destroy_ModFormToRaceFormMap);
}
}   // namespace f4m_142a75a10

// @f4 0x142a75a10
// BuildABot::`dynamic initializer for 'SelectionDirectionalExcludedMods''   buildabot.cpp:539
namespace f4m_142a75a20 {
void atexit_f(void* object);
extern char BuildABot_destroy_SelectionDirectionalExcludedMods;

void BuildABot_init_SelectionDirectionalExcludedMods()
{
    atexit_f(&BuildABot_destroy_SelectionDirectionalExcludedMods);
}
}   // namespace f4m_142a75a20

// @f4 0x142a75a20
// BuildABot::`dynamic initializer for 'SelectionExcludedMods''   buildabot.cpp:536
namespace f4m_142a75a30 {
void atexit_f(void* object);
extern char BuildABot_destroy_SelectionExcludedMods;

void BuildABot_init_SelectionExcludedMods()
{
    atexit_f(&BuildABot_destroy_SelectionExcludedMods);
}
}   // namespace f4m_142a75a30

// @f4 0x142a75a30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a75a40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a75a40

// @f4 0x142a75ac0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a75ad0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a75ad0

// @f4 0x142a75ae0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a75af0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a75af0

// @f4 0x142a75b00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a75b10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a75b10

// @f4 0x142a75b20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a75b30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a75b30

// @f4 0x142a75b40
// BuildABot::`dynamic initializer for 'hBuildRobot''   buildabot.cpp:546
namespace f4m_142a75b50 {
extern int BSUntypedPointerHandle_hNull;
extern int BuildABot_hBuildRobot;

void BuildABot_init_hBuildRobot()
{
	BuildABot_hBuildRobot = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142a75b50

// @f4 0x142a75b50
// BuildABot::`dynamic initializer for 'inputHandler''   buildabot.cpp:128
namespace f4m_142a75b60 {
void BuildABot_destroy_inputHandler();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object BuildABot_inputHandler is statically initialised with the BuildABot::InputHandler vtable)
// Registers the exit-time destructor of that BuildABot::InputHandler object.
int RegisterExitDestructor_BuildABot_InputHandler()
{
    return atexit_f(BuildABot_destroy_inputHandler);
}
}   // namespace f4m_142a75b60

// @f4 0x142a75b60
// BuildABot::`dynamic initializer for 'spInputLayer''   buildabot.cpp:129
namespace f4m_142a75b70 {
void atexit_f(void* object);
extern char BuildABot_destroy_spInputLayer;

void BuildABot_init_spInputLayer()
{
    atexit_f(&BuildABot_destroy_spInputLayer);
}
}   // namespace f4m_142a75b70

// @f4 0x142a75b70
// BuildABot::`dynamic initializer for 'spOriginalInstanceData''   buildabot.cpp:500
namespace f4m_142a75b80 {
void atexit_f(void* object);
extern char BuildABot_destroy_spOriginalInstanceData;

void BuildABot_init_spOriginalInstanceData()
{
    atexit_f(&BuildABot_destroy_spOriginalInstanceData);
}
}   // namespace f4m_142a75b80

// @f4 0x142a75b80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a75b90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fa04;
extern float DAT_145a5fa08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fa04 = fBS2HkScaleSC_f;
	DAT_145a5fa08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a75b90

// @f4 0x142a75bb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a75bc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5f9f4;
extern float DAT_145a5f9f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5f9f4 = fHk2BSScaleSC;
	DAT_145a5f9f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a75bc0

// @f4 0x142bc6dc0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc6dd0 {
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
void DestroyNiPtrArray_142bc6dd0() {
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
}   // namespace f4m_142bc6dd0

// @f4 0x142bc6e60
// BuildABot::`dynamic atexit destructor for 'AnimLoadFormBuffer''
namespace f4m_142bc6e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_AnimLoadFormBuffer;
void BGSLoadGameBuffer_dtor(void *object);

void BuildABot_destroy_AnimLoadFormBuffer() { BGSLoadGameBuffer_dtor(&BuildABot_AnimLoadFormBuffer); }
}   // namespace f4m_142bc6e70

// @f4 0x142bc6e70
// BuildABot::`dynamic atexit destructor for 'AssignedModToIndexMap''
namespace f4m_142bc6e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759a68;
void BSTScatterTableBase_dtor(void *object);

void BuildABot_destroy_AssignedModToIndexMap_2() { BSTScatterTableBase_dtor(&DAT_143759a68); }
}   // namespace f4m_142bc6e80

// @f4 0x142bc6e80
// BuildABot::`dynamic atexit destructor for 'CodsworthReplacementA''
namespace f4m_142bc6e90 {
extern BSTArrayHeapAllocator BuildABot_CodsworthReplacementA;
extern BSTArrayBase DAT_145a5f920;

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t firstIndex, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Clears the global heap-backed array, then rebuilds its bookkeeping and releases the allocator.
void BuildABot_destroy_CodsworthReplacementA()
{
    if (BuildABot_CodsworthReplacementA.data) {
        BSTArray_DestructItems_2(&BuildABot_CodsworthReplacementA, 0, DAT_145a5f920.size);
        BuildABot_CodsworthReplacementA.Deallocate();
        DAT_145a5f920.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a5f920);
    BSTArrayHeapAllocator_dtor(&BuildABot_CodsworthReplacementA);
}
}   // namespace f4m_142bc6e90

// @f4 0x142bc6ee0
// BuildABot::`dynamic atexit destructor for 'CurieReplacementA''
namespace f4m_142bc6ef0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_CurieReplacementA;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BuildABot_destroy_CurieReplacementA()
{
    if (BuildABot_CurieReplacementA.heap.data) {
        BSTArray_DestructItems_2(&BuildABot_CurieReplacementA, 0, BuildABot_CurieReplacementA.base.size);
        BuildABot_CurieReplacementA.heap.Deallocate();
        BuildABot_CurieReplacementA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_CurieReplacementA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_CurieReplacementA.heap);
}
}   // namespace f4m_142bc6ef0

// @f4 0x142bc6f40
// BuildABot::`dynamic atexit destructor for 'DirectionalExclusionA''
namespace f4m_142bc6f50 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_DirectionalExclusionA;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BuildABot_destroy_DirectionalExclusionA()
{
    if (BuildABot_DirectionalExclusionA.heap.data) {
        BSTArray_DestructItems_2(&BuildABot_DirectionalExclusionA, 0, BuildABot_DirectionalExclusionA.base.size);
        BuildABot_DirectionalExclusionA.heap.Deallocate();
        BuildABot_DirectionalExclusionA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_DirectionalExclusionA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_DirectionalExclusionA.heap);
}
}   // namespace f4m_142bc6f50

// @f4 0x142bc6fa0
// BuildABot::`dynamic atexit destructor for 'EquipWeapFirstKeywords''
namespace f4m_142bc6fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759af8;
void BSTScatterTableBase_dtor_2(void *object);

void BuildABot_destroy_EquipWeapFirstKeywords_2() { BSTScatterTableBase_dtor_2(&DAT_143759af8); }
}   // namespace f4m_142bc6fb0

// @f4 0x142bc6fb0
// BuildABot::VATSHighlightUtils::`dynamic atexit destructor for 'FadedGeometrySet''
namespace f4m_142bc6fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759b40;
void BSTScatterTableBase_dtor_4(void *object);

void BuildABot_VATSHighlightUtils_destroy_FadedGeometrySet_2() { BSTScatterTableBase_dtor_4(&DAT_143759b40); }
}   // namespace f4m_142bc6fc0

// @f4 0x142bc6fc0
// `UserEvents::QLShoulder'::`2'::`dynamic atexit destructor for 'LShoulderStr''
namespace f4m_142bc6fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa10;
void BSFixedString_dtor(void *object);

void QLShoulder_2_destroy_LShoulderStr() { BSFixedString_dtor(&DAT_145a5fa10); }
}   // namespace f4m_142bc6fd0

// @f4 0x142bc6fd0
// `UserEvents::QLTrigger'::`2'::`dynamic atexit destructor for 'LTriggerStr''
namespace f4m_142bc6fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa20;
void BSFixedString_dtor(void *object);

void QLTrigger_2_destroy_LTriggerStr() { BSFixedString_dtor(&DAT_145a5fa20); }
}   // namespace f4m_142bc6fe0

// @f4 0x142bc6fe0
// BuildABot::`dynamic atexit destructor for 'ModAndIdxRemovedFromCurrentNodeA''
namespace f4m_142bc6ff0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_ModAndIdxRemovedFromCurrentNodeA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BuildABot_destroy_ModAndIdxRemovedFromCurrentNodeA()
{
    if (BuildABot_ModAndIdxRemovedFromCurrentNodeA.heap.data) {
        BSTArray_DestructItems(&BuildABot_ModAndIdxRemovedFromCurrentNodeA, 0, BuildABot_ModAndIdxRemovedFromCurrentNodeA.base.size);
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.heap.Deallocate();
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_ModAndIdxRemovedFromCurrentNodeA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_ModAndIdxRemovedFromCurrentNodeA.heap);
}
}   // namespace f4m_142bc6ff0

// @f4 0x142bc7040
// BuildABot::`dynamic atexit destructor for 'ModExclusionA''
namespace f4m_142bc7050 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_ModExclusionA;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BuildABot_destroy_ModExclusionA()
{
    if (BuildABot_ModExclusionA.heap.data) {
        BSTArray_DestructItems_2(&BuildABot_ModExclusionA, 0, BuildABot_ModExclusionA.base.size);
        BuildABot_ModExclusionA.heap.Deallocate();
        BuildABot_ModExclusionA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_ModExclusionA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_ModExclusionA.heap);
}
}   // namespace f4m_142bc7050

// @f4 0x142bc70a0
// BuildABot::`dynamic atexit destructor for 'ModFormToRaceFormMap''
namespace f4m_142bc70b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759a38;
void BSTScatterTableBase_dtor_5(void *object);

void BuildABot_destroy_ModFormToRaceFormMap_2() { BSTScatterTableBase_dtor_5(&DAT_143759a38); }
}   // namespace f4m_142bc70b0

// @f4 0x142bc70b0
// `UserEvents::QRTrigger'::`2'::`dynamic atexit destructor for 'RTriggerStr''
namespace f4m_142bc70c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa50;
void BSFixedString_dtor(void *object);

void QRTrigger_2_destroy_RTriggerStr() { BSFixedString_dtor(&DAT_145a5fa50); }
}   // namespace f4m_142bc70c0

// @f4 0x142bc70c0
// `UserEvents::QRotateLeft'::`2'::`dynamic atexit destructor for 'RotateLeftStr''
namespace f4m_142bc70d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa30;
void BSFixedString_dtor(void *object);

void QRotateLeft_2_destroy_RotateLeftStr() { BSFixedString_dtor(&DAT_145a5fa30); }
}   // namespace f4m_142bc70d0

// @f4 0x142bc70d0
// `UserEvents::QRotateRight'::`2'::`dynamic atexit destructor for 'RotateRightStr''
namespace f4m_142bc70e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5fa40;
void BSFixedString_dtor(void *object);

void QRotateRight_2_destroy_RotateRightStr() { BSFixedString_dtor(&DAT_145a5fa40); }
}   // namespace f4m_142bc70e0

// @f4 0x142bc70e0
// BuildABot::`dynamic atexit destructor for 'SelectionDirectionalExcludedMods''
namespace f4m_142bc70f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759ac8;
void BSTScatterTableBase_dtor_3(void *object);

void BuildABot_destroy_SelectionDirectionalExcludedMods_2() { BSTScatterTableBase_dtor_3(&DAT_143759ac8); }
}   // namespace f4m_142bc70f0

// @f4 0x142bc70f0
// BuildABot::`dynamic atexit destructor for 'SelectionExcludedMods''
namespace f4m_142bc7100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143759a98;
void BSTScatterTableBase_dtor_3(void *object);

void BuildABot_destroy_SelectionExcludedMods_2() { BSTScatterTableBase_dtor_3(&DAT_143759a98); }
}   // namespace f4m_142bc7100

// @f4 0x142bc7100
// BuildABot::`dynamic atexit destructor for 'fBuildABotMouseRotationScalar''
namespace f4m_142bc7110 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fBuildABotMouseRotationScalar:Interface".
extern SettingT<INISettingCollection> BuildABot_fBuildABotMouseRotationScalar;

// Exit-time destructor of the INI setting "fBuildABotMouseRotationScalar:Interface".  src: STRING "fBuildABotMouseRotationScalar:Interface" (the setting's key)
void DestroyINISetting_fBuildABotMouseRotationScalar_Interface()
{
    BuildABot_fBuildABotMouseRotationScalar.~SettingT();
}
}   // namespace f4m_142bc7110

// @f4 0x142bc7140
// BuildABot::`dynamic atexit destructor for 'inputHandler''
namespace f4m_142bc7150 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142c5fba8[];
extern unsigned char DAT_142d11c98[];
extern void* BuildABot_inputHandler;
extern void* DAT_143759a18;

void* BuildABot_destroy_inputHandler_2()
{
    BuildABot_inputHandler = DAT_142d11c98;
    DAT_143759a18 = DAT_142c5fba8;
    return DAT_142c5fba8;
}
}   // namespace f4m_142bc7150

// @f4 0x142bc7160
// BuildABot::`dynamic atexit destructor for 'spInputLayer''
namespace f4m_142bc7170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* BuildABot_spInputLayer;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void BuildABot_destroy_spInputLayer_2()
{
    void* value = BuildABot_spInputLayer;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
}
}   // namespace f4m_142bc7170

// @f4 0x142bc71c0
// BuildABot::`dynamic atexit destructor for 'spOriginalInstanceData''
namespace f4m_142bc71d0 {
struct Object_142bc71d0
{
    virtual ~Object_142bc71d0();
    volatile long refs;
};
extern Object_142bc71d0* BuildABot_spOriginalInstanceData;

void BuildABot_destroy_spOriginalInstanceData_2()
{
    Object_142bc71d0* object = BuildABot_spOriginalInstanceData;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace f4m_142bc71d0

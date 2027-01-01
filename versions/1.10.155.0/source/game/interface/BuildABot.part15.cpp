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

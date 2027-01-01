#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1413edd10
// GameScript::`anonymous namespace'::HasKeywordsImpl   bgstesformbindings.cpp:29
namespace f4m_1413edd20 {
class BGSKeyword;
class TBO_InstanceData;
class TESObjectREFR;

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    // src: PC_PDB_2019 (TESForm::IsReference, vtable slot 0x190)
    virtual const TESObjectREFR* IsReference() const;
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (TESObjectREFR: IKeywordFormBase base at +0x50)
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();
    void* pad08[9];
};

// src: PC_PDB_2019 (TESObjectREFR: IKeywordFormBase base at +0x50)
class TESObjectREFR : public TESObjectREFRBases, public IKeywordFormBase
{
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> KeywordArena;

// GameScript::`anonymous namespace'::HasKeywordsImpl
// src: PC_PDB_2019 0x1413edd20
bool GameScript_HasKeywordsImpl(const TESForm& aFormToTest, const KeywordArena& aKeywords)
{
    bool bResult = false;
    const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&aFormToTest);
    if (pKeywordForm)
    {
        for (KeywordArena::Iterator iter = aKeywords.begin(), iterEnd = aKeywords.end(); iter != iterEnd; ++iter)
        {
            bResult = pKeywordForm->HasKeyword(*iter, 0);
            if (bResult)
                break;
        }
    }
    else
    {
        const TESObjectREFR* pRef = aFormToTest.IsReference();
        if (pRef)
        {
            for (KeywordArena::Iterator iter = aKeywords.begin(), iterEnd = aKeywords.end(); iter != iterEnd; ++iter)
            {
                bResult = pRef->HasKeyword(*iter, 0);
                if (bResult)
                    break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1413edd20

// @f4 0x1413edf10
// GameScript::`anonymous namespace'::mem_Form_GetGoldValue   bgstesformbindings.cpp:68
namespace f4m_1413edf20 {
struct Inner_1413edf20 {
    uint8_t unk00[0xe0];
    void* unkE0;
    uint8_t unkE8[0x18];
    void* unk100;
};

struct Source_1413edf20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual Inner_1413edf20* unk198();
};

void* ExtraDataList_GetInstanceData(void* value);
void TESValueForm_GetFormValue(void* target, void* value);

void GameScript_mem_Form_GetGoldValue(void* unused, void* unused2, Source_1413edf20* source)
{
    void* target = source;
    void* value = 0;
    Inner_1413edf20* inner = source->unk198();
    if (inner != 0) {
        target = inner->unkE0;
        value = ExtraDataList_GetInstanceData(inner->unk100);
    }
    TESValueForm_GetFormValue(target, value);
}
}   // namespace f4m_1413edf20

// @f4 0x1413ee200
// <lambda_29ca3d0ab4f17bf9579d719075dae5c7>::operator()   bgstesformbindings.cpp:120
namespace f4m_1413ee210 {
extern "C" void* BSTObjectArena_Reserve(void* self);

extern "C" void* lambda_29ca3d0a_op_call(void* self, void* unused, void* r8)
{
    if (r8 != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r8) + 0x1A) == 4) {
        void* vtable = *reinterpret_cast<void**>(self);
        void* ptr = BSTObjectArena_Reserve(vtable);
        if (ptr != nullptr) {
            *reinterpret_cast<void**>(ptr) = r8;
            return reinterpret_cast<void*>(1);
        }
    }
    return reinterpret_cast<void*>(1);
}
}   // namespace f4m_1413ee210

// @f4 0x1413ee240
// GameScript::`anonymous namespace'::mem_Form_StartObjectProfiling   bgstesformbindings.cpp:140
namespace f4m_1413ee250 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObjectHandle {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct FormObject {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint16_t field_18;
    uint8_t formType_1a;
};

extern ScriptVirtualMachine* DAT_1458d3308;
extern char DAT_142d8dce0;
extern char DAT_142d93650;

ScriptObjectHandle* GameVM_GetProfiler(ScriptVirtualMachine* machine);
void GameScript_Profiler_RegisterObjectForProfile(ScriptObjectHandle* handle, void* value);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

// Papyrus native: forwards the call to the handler registered for this object's form type.
void GameScript_mem_Form_StartObjectProfiling(ScriptVirtualMachine* machine, uint32_t stackId, FormObject* form)
{
    ScriptObjectHandle* handle = GameVM_GetProfiler(DAT_1458d3308);
    if (handle != 0) {
        void** machineTable = machine->vtable;
        void* target = reinterpret_cast<void* (*)(ScriptVirtualMachine*)>(machineTable[51])(machine);
        void** targetTable = *reinterpret_cast<void***>(target);
        void* value = reinterpret_cast<void* (*)(void*, uint32_t, FormObject*)>(targetTable[7])(
            target, form->formType_1a, form);
        GameScript_Profiler_RegisterObjectForProfile(handle, value);
    } else {
        FixedString name;
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142d93650;
        BSFixedString_ctor(&name);
        void** machineTable = machine->vtable;
        reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(
            machine, &message, stackId, 1);
        BSFixedString_dtor(&name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413ee250

// @f4 0x1413ee310
// GameScript::`anonymous namespace'::mem_Form_StopObjectProfiling   bgstesformbindings.cpp:158
namespace f4m_1413ee320 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObjectHandle {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct FormObject {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint16_t field_18;
    uint8_t formType_1a;
};

extern ScriptVirtualMachine* DAT_1458d3308;
extern char DAT_142d8dce0;
extern char DAT_142d93650;

ScriptObjectHandle* GameVM_GetProfiler(ScriptVirtualMachine* machine);
void GameScript_Profiler_UnregisterObjectForProfile(ScriptObjectHandle* handle, void* value);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

// Papyrus native: forwards the call to the handler registered for this object's form type.
void GameScript_mem_Form_StopObjectProfiling(ScriptVirtualMachine* machine, uint32_t stackId, FormObject* form)
{
    ScriptObjectHandle* handle = GameVM_GetProfiler(DAT_1458d3308);
    if (handle != 0) {
        void** machineTable = machine->vtable;
        void* target = reinterpret_cast<void* (*)(ScriptVirtualMachine*)>(machineTable[51])(machine);
        void** targetTable = *reinterpret_cast<void***>(target);
        void* value = reinterpret_cast<void* (*)(void*, uint32_t, FormObject*)>(targetTable[7])(
            target, form->formType_1a, form);
        GameScript_Profiler_UnregisterObjectForProfile(handle, value);
    } else {
        FixedString name;
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142d93650;
        BSFixedString_ctor(&name);
        void** machineTable = machine->vtable;
        reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(
            machine, &message, stackId, 1);
        BSFixedString_dtor(&name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413ee320

// @f4 0x1413eeb50
// BGSListForm::ForEachIDAndItemInList<<lambda_29ca3d0ab4f17bf9579d719075dae5c7> >   bgslistform.h:130
namespace f4m_1413eeb60 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls_1413eeb60 {
    uint8_t unk00[0x20];
    void** unk20;
    uint8_t unk28[8];
    uint32_t unk30;
    uint8_t unk34[4];
    void* unk38;
};

struct Sub_1413eeb60 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct List_1413eeb60 {
    uint32_t* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint32_t unk10;
};

extern "C" void BGSListForm_ForEachIDAndItemInList(Cls_1413eeb60* self, void** out)
{
    uint32_t i = 0;
    if (self->unk30 > 0) {
        do {
            void** arr = self->unk20;
            Sub_1413eeb60* sub = static_cast<Sub_1413eeb60*>(arr[i]);
            if (sub != nullptr && sub->unk1a == 4) {
                void* r = BSTObjectArena_Reserve(*out);
                if (r != nullptr) {
                    *static_cast<void**>(r) = sub;
                }
            }
            ++i;
        } while (i < self->unk30);
    }
    List_1413eeb60* list = static_cast<List_1413eeb60*>(self->unk38);
    if (list != nullptr && list->unk10 > 0) {
        uint32_t j = 0;
        do {
            List_1413eeb60* l = static_cast<List_1413eeb60*>(self->unk38);
            uint32_t id = l->unk00[j];
            Sub_1413eeb60* sub = static_cast<Sub_1413eeb60*>(TESForm_GetFormByNumericID(id));
            if (sub != nullptr && sub->unk1a == 4) {
                void* r = BSTObjectArena_Reserve(*out);
                if (r != nullptr) {
                    *static_cast<void**>(r) = sub;
                }
            }
            ++j;
            list = static_cast<List_1413eeb60*>(self->unk38);
        } while (j < list->unk10);
    }
}
}   // namespace f4m_1413eeb60

// @f4 0x1413efc00
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1413efc10 {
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
}   // namespace f4m_1413efc10

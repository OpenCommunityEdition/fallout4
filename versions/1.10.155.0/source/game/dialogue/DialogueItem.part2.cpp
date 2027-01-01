#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include <stdio.h>
#include <stdarg.h>
#include "TESObjectREFR.h"
#include "MemoryManager.h"

// @f4 0x140ca07c0
// DialogueItem::DialogueItem   dialogueitem.cpp:41
namespace f4m_140ca07d0 {
// Default constructor of a query object: it initialises the two sub-objects,
// marks the index invalid and clears the four stored pointers and the trailing
// small fields.  src: reasoned name
struct QueryObject
{
    void* first;          // 0x00
    uint32_t count;       // 0x08
    unsigned char pad0c[4];
    uint32_t kind;        // 0x10
    unsigned char pad14[4];
    void* valueA;         // 0x18
    void* valueB;         // 0x20
    void* valueC;         // 0x28
    void* valueD;         // 0x30
    int32_t index;        // 0x38
    uint16_t flags;       // 0x3c
    uint8_t moreFlags;    // 0x3e
};

extern "C" void BSTArrayHeapAllocator_ctor(QueryObject* self);
extern "C" void BSTArrayBase_ctor(uint32_t* kind);

extern "C" void* DialogueItem_ctor(QueryObject* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->kind);
    self->index = -1;
    self->valueA = 0;
    self->valueB = 0;
    self->valueC = 0;
    self->valueD = 0;
    self->flags = 0;
    self->moreFlags = 0;
    return self;
}
}   // namespace f4m_140ca07d0

// @f4 0x140ca0810
// DialogueItem::DialogueItem   dialogueitem.cpp:54
namespace f4m_140ca0820 {
struct DialogueItem;
struct Object3;

struct DialogueItem
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
    uint8_t pad14[0x4];
    void* pInfo;
    void* pTopic;
    void* pQuest;
    void* pSpeaker;
    unsigned int CurrentResponse;
    unsigned char bEndResponse;
    unsigned char bCanSkip;
    unsigned char bSubtitle;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj70
{
    void* m0;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned char DAT_142c4a948[];
extern "C" uint8_t DAT_142c496c8;
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* ResponseListWrapper_ClearResponseList(void*);
void* TESTopicInfo_CloneResponseList(void*, void*);
void* DialogueResponse_ctor(void*, void*, void*, void*, void*, void*);

void* DialogueItem_ctor_2(DialogueItem* apThis, void* apQuest, void* apTopic, void* apInfo, void* apSpeaker)
{
    StackObj70 lResponseList;
    StackObj30 functor;
    BSTArrayHeapAllocator_ctor(apThis);
    BSTArrayBase_ctor(&apThis->size);
    apThis->CurrentResponse = 0xffffffff;
    apThis->pInfo = 0;
    apThis->pTopic = 0;
    apThis->pQuest = 0;
    apThis->pSpeaker = 0;
    apThis->bEndResponse = 0;
    apThis->bCanSkip = 0;
    apThis->bSubtitle = 0;
    if (apTopic != 0 && apInfo != 0 && apQuest != 0)
    {
        apThis->pInfo = apInfo;
        apThis->pTopic = apTopic;
        apThis->pSpeaker = apSpeaker;
        apThis->pQuest = apQuest;
        lResponseList.m0 = 0;
        TESTopicInfo_CloneResponseList(apInfo, &lResponseList);
        Object3* cur = (Object3*)lResponseList.m0;
        if (lResponseList.m0 != 0)
        {
            do
            {
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                void* result5 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0);
                void* value10;
                if (result5 != 0)
                {
                    value10 = DialogueResponse_ctor(result5, apThis->pTopic, apInfo, apSpeaker, cur, apQuest);
                }
                else
                {
                    value10 = 0;
                }
                functor.m0 = DAT_142c4a948;
                functor.m8 = apThis;
                auto t1 = apThis->capacity;
                int idx = BSTArrayBase_AddUninitialized(&apThis->size, &functor, t1, 8);
                functor.m0 = &DAT_142c496c8;
                if (idx != -1)
                {
                    unsigned int pos = (unsigned int)idx;
                    void** slot = &((void**)apThis->data)[pos];
                    if (slot != 0)
                    {
                        *slot = value10;
                    }
                }
                cur = (Object3*)cur->m8;
            } while (cur != 0);
        }
        if (apThis->size != 0)
        {
            apThis->CurrentResponse = 0;
        }
        ResponseListWrapper_ClearResponseList(&lResponseList);
    }
    return apThis;
}
}   // namespace f4m_140ca0820

// @f4 0x140ca09c0
// DialogueItem::DialogueItem   dialogueitem.cpp:109
namespace f4m_140ca09d0 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* p);

struct Array {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Obj {
    Array arr;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    volatile int32_t f38;
    uint8_t f3c;
    uint8_t f3d;
    uint8_t f3e;

    Obj& assign(Obj& other);
};

static inline void swap32(uint32_t& a, uint32_t& b)
{
    uint32_t t = a;
    a = b;
    b = t;
}

static inline void swapPtr(void*& a, void*& b)
{
    void* t = a;
    a = b;
    b = t;
}

Obj& Obj::assign(Obj& other)
{
    BSTArrayHeapAllocator_ctor(&arr.alloc);
    BSTArrayBase_ctor(&arr.base);
    f18 = other.f18;
    f20 = other.f20;
    f28 = other.f28;
    f30 = other.f30;
    f38 = other.f38;
    f3c = other.f3c;
    f3d = other.f3d;
    f3e = other.f3e;

    swap32(arr.base.size, other.arr.base.size);
    swap32(arr.alloc.capacity, other.arr.alloc.capacity);
    swapPtr(arr.alloc.data, other.arr.alloc.data);

    other.f18 = 0;
    other.f20 = 0;
    other.f28 = 0;
    other.f3c = 0;
    other.f3d = 0;
    other.f3e = 0;
    other.f38 = -1;

    return *this;
}
}   // namespace f4m_140ca09d0

// @f4 0x140ca0a80
// DialogueItem::~DialogueItem   dialogueitem.cpp:135
namespace f4m_140ca0a90 {
extern "C" void ClearArray_f(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct Container_1405f8e40 {
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" void DialogueItem_dtor(Container_1405f8e40* self)
{
    ClearArray_f(self, 1);
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->unk10 = 0;
    }
    BSTArrayBase_dtor(&self->unk10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140ca0a90

// @f4 0x140ca0ad0
// DialogueItem::operator=   dialogueitem.cpp:122
namespace f4m_140ca0ae0 {
struct Record_140ca0ae0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
    uint8_t unk3e;
};

template <class T>
static inline void Swap_140ca0ae0(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

Record_140ca0ae0* DialogueItem_op_assign(Record_140ca0ae0* self, Record_140ca0ae0* other)
{
    Swap_140ca0ae0(other->unk10, self->unk10);
    Swap_140ca0ae0(other->unk08, self->unk08);
    Swap_140ca0ae0(other->unk00, self->unk00);
    Swap_140ca0ae0(other->unk18, self->unk18);
    Swap_140ca0ae0(other->unk20, self->unk20);
    Swap_140ca0ae0(other->unk28, self->unk28);
    Swap_140ca0ae0(other->unk30, self->unk30);
    Swap_140ca0ae0(other->unk38, self->unk38);
    Swap_140ca0ae0(other->unk3c, self->unk3c);
    Swap_140ca0ae0(other->unk3d, self->unk3d);
    Swap_140ca0ae0(other->unk3e, self->unk3e);
    return self;
}
}   // namespace f4m_140ca0ae0

// @f4 0x140ca0b90
// DialogueItem::FirstResponse   dialogueitem.cpp:140
namespace f4m_140ca0ba0 {
struct Iter {
    void** data; char pad[8]; unsigned int count; char pad2[0x24]; unsigned int index;
    bool DialogueItem_FirstResponse();
};
bool Iter::DialogueItem_FirstResponse() {
    index = 0;
    return count != 0 && *data != 0;
}
}   // namespace f4m_140ca0ba0

// @f4 0x140ca0bc0
// DialogueItem::NextResponse   dialogueitem.cpp:151
namespace f4m_140ca0bd0 {
// name: cursor advance

// src: reasoned name (advances a cursor field while it is below a count field, returning whether it did)
bool TryAdvanceIndex_140ca0bd0(void* self)
{
    uint32_t index = *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x38);
    uint32_t count = *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10);
    bool advanced = index < count;
    if (advanced) {
        uint32_t next = index + 1;
        *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x38) = next;
        advanced = next < count;
    }
    return advanced;
}
}   // namespace f4m_140ca0bd0

// @f4 0x140ca0bf0
// DialogueItem::HasNextResponse   dialogueitem.cpp:146
namespace f4m_140ca0c00 {
// Reasoned: whether the cursor (0x38) is before the last item (size at 0x10).
struct FUN_140ca0c00_List
{
    bool DialogueItem_HasNextResponse() const;

    uint8_t  unk00[0x10];
    uint32_t size;   // 0x10
    uint8_t  unk14[0x24];
    uint32_t cursor; // 0x38
};

bool FUN_140ca0c00_List::DialogueItem_HasNextResponse() const
{
    if (size && cursor < size - 1)
        return true;
    return false;
}
}   // namespace f4m_140ca0c00

// @f4 0x140ca0c10
// DialogueItem::GetCurrentResponse   dialogueitem.cpp:161
namespace f4m_140ca0c20 {
// Reasoned: a list with a cursor (data at 0x00, size at 0x10, cursor at 0x38).
struct FUN_140ca0c20_List
{
    void* DialogueItem_GetCurrentResponse() const;

    void**   data;   // 0x00
    uint64_t unk08;
    uint32_t size;   // 0x10
    uint8_t  unk14[0x24];
    uint32_t cursor; // 0x38
};

// The item at the cursor, or NULL past the end.
void* FUN_140ca0c20_List::DialogueItem_GetCurrentResponse() const
{
    if (cursor < size)
        return data[cursor];
    return NULL;
}
}   // namespace f4m_140ca0c20

// @f4 0x140ca0c30
// DialogueItem::RunResult   dialogueitem.cpp:174
namespace f4m_140ca0c40 {
struct Form
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    uint32_t flags;
};

struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *target;
    void *field20;
    void *field28;
    Form *form;
};

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t *id, Form *form);
void TESTopicInfo_RunResult(void *target, uint32_t action, uint32_t *id, bool enabled);

void DialogueItem_RunResult(Object *object, uint32_t action, bool enabled)
{
    if (object->target) {
        Form *form = object->form;
        uint32_t id;
        if (form && !(form->flags & 0x3ff))
            id = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&id, form);
        TESTopicInfo_RunResult(object->target, action, &id, enabled);
    }
}
}   // namespace f4m_140ca0c40

// @f4 0x140ca0cb0
// DialogueItem::RunStartSceneOnEndResult   dialogueitem.cpp:180
namespace f4m_140ca0cc0 {
struct Ref_140ca0cc0
{
    uint8_t pad00[0x28];
    uint32_t refCount;      // 0x28
};

struct Target_140ca0cc0;

extern uint32_t BSUntypedPointerHandle_hNull;

void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out, Ref_140ca0cc0* ref) throw();
void TESTopicInfo_StartSceneOnEnd(Target_140ca0cc0* target, uint32_t* handle) throw();

struct Owner_140ca0cc0
{
    uint8_t pad00[0x18];
    Target_140ca0cc0* target;   // 0x18
    uint8_t pad20[0x10];
    Ref_140ca0cc0* ref;         // 0x30

    void DialogueItem_RunStartSceneOnEndResult();
};

void Owner_140ca0cc0::DialogueItem_RunStartSceneOnEndResult()
{
    if (target)
    {
        uint32_t handle;
        if (ref && (ref->refCount & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&handle, ref);
        TESTopicInfo_StartSceneOnEnd(target, &handle);
    }
}
}   // namespace f4m_140ca0cc0

// @f4 0x140ca0d20
// DialogueItem::SetCurrentResponse   dialogueitem.cpp:188
namespace f4m_140ca0d30 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
    uint8_t unknown014[0x24];
    uint32_t found;
};

void DialogueItem_SetCurrentResponse(SearchArray* array, void* target)
{
    if (target != 0)
    {
        uint32_t count = array->count;
        int index = -1;
        uint32_t i = 0;
        for (; i < count && index == -1; ++i)
        {
            if (array->entries[i] == target)
                index = i;
        }
        if (index != -1)
            array->found = index;
    }
    else
    {
        array->found = 0xffffffff;
    }
}
}   // namespace f4m_140ca0d30

// @f4 0x140ca0d80
// DialogueItem::GetDialogueResponseIndex   dialogueitem.cpp:212
namespace f4m_140ca0d90 {
struct PointerArray {
    void** data;
    void* reserved;
    unsigned size;
};

int DialogueItem_GetDialogueResponseIndex(PointerArray* self, void* target) {
    int found = -1;
    for (unsigned i = 0; i < self->size; i++) {
        if (found != -1)
            break;
        if (self->data[i] == target)
            found = i;
    }
    return found == -1 ? 0 : found;
}
}   // namespace f4m_140ca0d90

// @f4 0x140ca0df0
// DialogueItem::QOnLastResponse   dialogueitem.cpp:205
namespace f4m_140ca0e00 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x20];
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" bool DialogueItem_QOnLastResponse(TargetStruct* self)
{
    uint32_t val = self->unk10;
    if (val != 0)
    {
        if (self->unk38 == (val - 1))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ca0e00

// @f4 0x140ca0e10
// DialogueItem::QSpeakingFirstResponse   dialogueitem.cpp:167
namespace f4m_140ca0e20 {
// src: reasoned name — the only caller uses this object to decide whether an
// idle/teleport step may run; the layout is its own (non-shared) state block.
struct PredicateState
{
    void** m_ppOwner;          // 0x00
    uint8_t m_auGap08[8];      // 0x08
    uint32_t m_uiFlags10;      // 0x10
    uint8_t m_auGap14[0x24];   // 0x14
    uint32_t m_uiFlags38;      // 0x38
};

bool DialogueItem_QSpeakingFirstResponse(PredicateState* self)
{
    return self->m_uiFlags10 != 0
        && self->m_uiFlags38 == 0
        && *self->m_ppOwner != 0;
}
}   // namespace f4m_140ca0e20

// @f4 0x140ca0e40
// DialogueItem::LogDialogueItem   dialogueitem.cpp:241
namespace f4m_140ca0e50 {
// Does nothing (an empty override or callback).
void DialogueItem_LogDialogueItem()
{
}
}   // namespace f4m_140ca0e50

// @f4 0x140ca0e50
// DialogueItem::SaveGame   dialogueitem.cpp:265
namespace f4m_140ca0e60 {
class TESTopicInfo : public TESForm
{
};

class TESTopic : public TESForm
{
};

class TESQuest : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (DialogueResponse)
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (DialogueItem)
class DialogueItem
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSTArray<DialogueResponse*> lResponses;     // 00
    TESTopicInfo* pInfo;                        // 18
    TESTopic* pTopic;                           // 20
    TESQuest* pQuest;                           // 28
    TESObjectREFR* pSpeaker;                    // 30
    uint32_t CurrentResponse;                   // 38
    bool bEndResponse;                          // 3c
    bool bCanSkip;                              // 3d
    bool bSubtitle;                             // 3e
};

// src: PC_PDB_2019 0x140ca0e60
void DialogueItem::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    const BSTArray<DialogueResponse*>* responses = &lResponses;
    const uint32_t count = responses ? lResponses.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        (*responses)[i]->SaveGame(apSaveGameBuffer);
    int16_t scurrentResponse = CurrentResponse < lResponses.size ? (int16_t)CurrentResponse : -1;
    apSaveGameBuffer->Write(scurrentResponse);
    apSaveGameBuffer->SaveFormID(pInfo, 0);
    apSaveGameBuffer->SaveFormID(pTopic, 0);
    apSaveGameBuffer->SaveFormID(pQuest, 0);
    apSaveGameBuffer->SaveFormID(pSpeaker, 0);
    apSaveGameBuffer->Write(bEndResponse);
}
}   // namespace f4m_140ca0e60

// @f4 0x140ca0f60
// DialogueItem::LoadGame   dialogueitem.cpp:283
namespace f4m_140ca0f70 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: PC_PDB_2019
class TESTopicInfo : public TESForm
{
};

// src: PC_PDB_2019
class TESTopic : public TESForm
{
};

// src: PC_PDB_2019
class TESQuest : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    DialogueResponse* DialogueResponse_ctor_2();      // DialogueResponse::DialogueResponse (out of line)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

// src: PC_PDB_2019
class DialogueItem
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTArray<DialogueResponse*, BSTArrayHeapAllocator> lResponses;  // 00
    TESTopicInfo* pInfo;                // 18
    TESTopic* pTopic;                   // 20
    TESQuest* pQuest;                   // 28
    TESObjectREFR* pSpeaker;            // 30
    uint32_t CurrentResponse;           // 38
    bool bEndResponse;                  // 3c
    bool bCanSkip;                      // 3d
    bool bSubtitle;                     // 3e
};

// src: PC_PDB_2019 0x140ca0f70
void DialogueItem::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    lResponses.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        DialogueResponse*& rpResponse = lResponses[i];
        void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(DialogueResponse), 0, false);
        DialogueResponse* pResponse = pMemory ? static_cast<DialogueResponse*>(pMemory)->DialogueResponse_ctor_2() : 0;
        rpResponse = pResponse;
        pResponse->LoadGame(apLoadGameBuffer);
    }
    int16_t scurrentResponse = -1;
    apLoadGameBuffer->LoadDataEndian(&scurrentResponse, sizeof(scurrentResponse), sizeof(scurrentResponse));
    CurrentResponse = (scurrentResponse != -1 && scurrentResponse < (int16_t)lResponses.size) ? scurrentResponse : (uint32_t)-1;
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeaker = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndResponse, sizeof(bool), sizeof(bool));
}
}   // namespace f4m_140ca0f70

// @f4 0x140ca1160
// <lambda_1bceda6b19ae206d350437f8e4f3ef5c>::operator()   bgsbasealias.h:166
namespace f4m_140ca1170 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_1bceda6b_op_call: notify the optional object, then report success.
int lambda_1bceda6b_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ca1170

// @f4 0x140ca1190
// <lambda_1bceda6b19ae206d350437f8e4f3ef5c>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140ca11a0 {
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
int lambda_1bceda6b(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ca11a0

// @f4 0x140ca11d0
// <lambda_fef9c23c0a8f55f3508d2c95a774ade3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca11e0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fef9c23c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca11e0

// @f4 0x140ca1250
// <lambda_73dfd410a1e9a33f6e12e2c64244a63a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca1260 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_73dfd410_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ca1260

// @f4 0x140ca12e0
// <lambda_792f130ffa634c8cf57b5faa396633c5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca12f0 {
// The global registering table used by the update path.  src: modding community
extern "C" void* DAT_1438ccfd0;

// Registers an object with a table.  src: reasoned name
extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* table, void* object);

struct FlagsObject {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;
};

struct ObjectHolder {
    FlagsObject* object;
};

// Registers the object with the global table when its category bits are one of
// the two handled values, then reports the shared flags word was consulted.
bool lambda_792f130f_op_call(void* arg1, ObjectHolder* holder)
{
    FlagsObject* object = holder->object;
    void* table = DAT_1438ccfd0;
    unsigned int flags = object->flags;
    unsigned int category = flags & 0x70000000u;
    if (category == 0x10000000u || category == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry((char*)table + 0x100, object);
        return object->flags || true;
    }
    return true;
}
}   // namespace f4m_140ca12f0

// @f4 0x140ca1330
// <lambda_792f130ffa634c8cf57b5faa396633c5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca1340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_792f130f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ca1340

// @f4 0x140ca13b0
// <lambda_9d48eea35890707381ec9abebd0fa9ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca13c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9d48eea3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca13c0

// @f4 0x140ca13d0
// <lambda_9d48eea35890707381ec9abebd0fa9ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca13e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_9d48eea3(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca13e0

// @f4 0x142a9a810
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9a820 {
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
}   // namespace f4m_142a9a820

// @f4 0x142a9a840
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9a850 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9a850

// @f4 0x142a9a850
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9a860 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9a860

// @f4 0x142a9a860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9a870 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9a870

// @f4 0x142a9a870
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9a880 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9a880

// @f4 0x142bd7180
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7190 {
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
void DestroyNiPtrArray_142bd7190() {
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
}   // namespace f4m_142bd7190

// @f4 0x142bd71e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd71f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd71f0

// @f4 0x142bd71f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7200

#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405746b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405746c0 {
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
}   // namespace f4m_1405746c0

// @f4 0x140574700
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140574710 {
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
}   // namespace f4m_140574710

// @f4 0x140574750
// BGSQuestInstanceText::BGSQuestInstanceText   bgsquestinstancetext.cpp:37
namespace f4m_140574760 {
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

// The text of one quest instance.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSQuestInstanceText {
public:
    BGSQuestInstanceText();

    uint32_t instanceID;
    BSTArray stringData;
    BSTArray globalValues;
    uint16_t flags;
    uint8_t state;
};

// src: modding community (Buffout 4 PDB)
BGSQuestInstanceText::BGSQuestInstanceText() : instanceID(0), flags(0), state(0)
{
}
}   // namespace f4m_140574760

// @f4 0x1405747b0
// BGSQuestInstanceText::BGSQuestInstanceText   bgsquestinstancetext.cpp:44
namespace f4m_1405747c0 {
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

// The text of one quest instance.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSQuestInstanceText {
public:
    BGSQuestInstanceText(uint32_t instanceID);

    uint32_t instanceID;
    BSTArray stringData;
    BSTArray globalValues;
    uint16_t flags;
    uint8_t state;
};

// src: modding community (Buffout 4 PDB)
BGSQuestInstanceText::BGSQuestInstanceText(uint32_t instanceID) : instanceID(instanceID), flags(0), state(0)
{
}
}   // namespace f4m_1405747c0

// @f4 0x140574870
// BGSQuestInstanceText::SaveGame   bgsquestinstancetext.cpp:625
namespace f4m_140574880 {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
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


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class TESGlobal : public TESForm
{
};

// src: PC_PDB_2019 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 (BGSQuestInstanceText::StringData)
    struct StringData
    {
        uint32_t uiAliasID;             // 00
        uint32_t uiFullNameFormID;      // 04
    };

    // src: PC_PDB_2019 (BGSQuestInstanceText::GlobalValueData)
    struct GlobalValueData
    {
        const TESGlobal* pGlobal;       // 00
        float fValue;                   // 08
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint32_t uiID;                              // 00
    BSTArray<StringData> StringDataA;           // 08
    BSTArray<GlobalValueData> ValueDataA;       // 20
    uint16_t usJournalStage;                    // 38
    uint8_t ucJournalStageItem;                 // 3a
};

// src: PC_PDB_2019 0x140574880
void BGSQuestInstanceText::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(uiID);
    {
        const BSTArray<StringData>* strings = &StringDataA;
        const uint32_t count = strings ? StringDataA.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const StringData& data = (*strings)[i];
            apSaveGameBuffer->Write(data.uiAliasID);
            apSaveGameBuffer->SaveFormID(data.uiFullNameFormID, 0);
        }
    }
    {
        const BSTArray<GlobalValueData>* values = &ValueDataA;
        const uint32_t count = values ? ValueDataA.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const GlobalValueData& data = (*values)[i];
            apSaveGameBuffer->SaveFormID(data.pGlobal, 0);
            apSaveGameBuffer->Write(data.fValue);
        }
    }
    apSaveGameBuffer->Write(usJournalStage);
    apSaveGameBuffer->Write(ucJournalStageItem);
}
}   // namespace f4m_140574880

// @f4 0x140574a40
// BGSQuestInstanceText::LoadGame   bgsquestinstancetext.cpp:642
namespace f4m_140574a50 {
extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

// src: reasoned name (sets the thread's memory context form type, restored by hand)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& formID);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

class TESGlobal : public TESForm
{
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 (BGSQuestInstanceText::StringData)
    struct StringData
    {
        uint32_t uiAliasID;             // 00
        uint32_t uiFullNameFormID;      // 04
    };

    // src: PC_PDB_2019 (BGSQuestInstanceText::GlobalValueData)
    struct GlobalValueData
    {
        const TESGlobal* pGlobal;       // 00
        float fValue;                   // 08
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint32_t uiID;                              // 00
    BSTArray<StringData> StringDataA;           // 08
    BSTArray<GlobalValueData> ValueDataA;       // 20
    uint16_t usJournalStage;                    // 38
    uint8_t ucJournalStageItem;                 // 3a
};

// src: PC_PDB_2019 0x140574a50
void BGSQuestInstanceText::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x6c);
    apLoadGameBuffer->LoadDataEndian(&uiID, sizeof(uiID), sizeof(uiID));
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    StringDataA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        StringData& data = StringDataA[i];
        apLoadGameBuffer->LoadDataEndian(&data.uiAliasID, sizeof(data.uiAliasID), sizeof(data.uiAliasID));
        apLoadGameBuffer->LoadFormID(data.uiFullNameFormID);
    }
    count = apLoadGameBuffer->LoadVariableSizedValue();
    ValueDataA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        GlobalValueData& data = ValueDataA[i];
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        data.pGlobal = dynamic_cast<TESGlobal*>(TESForm::TESForm_GetFormByNumericID(formID));
        apLoadGameBuffer->LoadDataEndian(&data.fValue, sizeof(data.fValue), sizeof(data.fValue));
    }
    apLoadGameBuffer->LoadDataEndian(&usJournalStage, sizeof(usJournalStage), sizeof(usJournalStage));
    apLoadGameBuffer->LoadDataEndian(&ucJournalStageItem, sizeof(ucJournalStageItem), sizeof(ucJournalStageItem));
    scope.Restore();
}
}   // namespace f4m_140574a50

// @f4 0x140574fb0
// BGSQuestInstanceText::AddGlobal   bgsquestinstancetext.cpp:197
namespace f4m_140574fc0 {
// Adds an object and its value at +0x30 to the array at +0x20, with the thread's
// memory context (TLS +0x9c0) set to 0x6c while it runs.
extern __declspec(thread) uint32_t etMemContextS;

struct ValueSource_FUN_140574fc0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	float value;
};

struct ValueEntry_FUN_140574fc0
{
	ValueSource_FUN_140574fc0* source;
	float value;
};

struct ValueArray_FUN_140574fc0 : BSTArrayHeapAllocator, BSTArrayBase
{
	void push_back(const ValueEntry_FUN_140574fc0& a_entry)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
		uint32_t index = AddUninitialized(functor, capacity, sizeof(ValueEntry_FUN_140574fc0));
		if (index != 0xFFFFFFFF) {
			new (static_cast<ValueEntry_FUN_140574fc0*>(data) + index) ValueEntry_FUN_140574fc0(a_entry);
		}
	}
};

struct ContextSave_FUN_140574fc0
{
	explicit ContextSave_FUN_140574fc0(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct ValueList_FUN_140574fc0
{
	void BGSQuestInstanceText_AddGlobal(ValueSource_FUN_140574fc0* a_source);

	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	ValueArray_FUN_140574fc0 entries;
};

void ValueList_FUN_140574fc0::BGSQuestInstanceText_AddGlobal(ValueSource_FUN_140574fc0* a_source)
{
	ContextSave_FUN_140574fc0 save(0x6c);
	if (a_source) {
		ValueEntry_FUN_140574fc0 entry;
		entry.source = a_source;
		entry.value = a_source->value;
		entries.push_back(entry);
	}
	save.Restore();
}
}   // namespace f4m_140574fc0

// @f4 0x140575160
// BGSQuestInstanceText::GetFullNameFormIDForRef   bgsquestinstancetext.cpp:238
namespace f4m_140575170 {
__int64 TESObjectREFR_IsLeveledCreature();
__int64 ExtraDataList_GetLevCreaOriginalBase(__int64);
__int64 ExtraDataList_GetLevCreaTemplate(__int64, int);
bool TESActorBaseData_GetTemplateUseFlag(__int64, int);
__int64 TESActorBaseData_GetTemplateForm(__int64, int);
static __forceinline bool Cond_1(uint8_t* p)
{
    return p == 0 || p[0x1a] != 0x2d;
}

unsigned int BGSQuestInstanceText_GetFullNameFormIDForRef(__int64 arRef)
{
    uint8_t* p = *(uint8_t**)((uint8_t*)arRef + 0xe0);
    if (p[0x1a] != 0x2d)
        return *(uint32_t*)(p + 0x14);
    if ((uint8_t)TESObjectREFR_IsLeveledCreature() != 0)
    {
        p = (uint8_t*)ExtraDataList_GetLevCreaOriginalBase(*(__int64*)((uint8_t*)arRef + 0x100));
        if (p != 0 && TESActorBaseData_GetTemplateUseFlag((__int64)(p + 0x68), 7))
            p = (uint8_t*)ExtraDataList_GetLevCreaTemplate(*(__int64*)((uint8_t*)arRef + 0x100), 7);
    }
    while (p != 0 && TESActorBaseData_GetTemplateUseFlag((__int64)(p + 0x68), 7))
    {
        p = (uint8_t*)TESActorBaseData_GetTemplateForm((__int64)(p + 0x68), 7);
        if (Cond_1(p))
            return 0;
    }
    return p != 0 ? *(uint32_t*)(p + 0x14) : 0;
}
}   // namespace f4m_140575170

// @f4 0x1405752d0
// BGSQuestInstanceText::UpdateValueForGlobal   bgsquestinstancetext.cpp:386
namespace f4m_1405752e0 {
struct Entry {
    void* key;
    uint32_t value;
};

struct Table {
    uint8_t pad0[0x20];
    Entry* entries;
    uint8_t pad28[0x8];
    uint32_t count;
};

bool BGSQuestInstanceText_UpdateValueForGlobal(Table* table, void* key)
{
    bool found = false;
    Entry* it = table->count == 0 ? nullptr : table->entries;
    Entry* end = table->count == 0 ? nullptr : table->entries + table->count;
    while (it != end) {
        if (it->key == key) {
            it->value = *(uint32_t*)((char*)key + 0x30);
            found = true;
            break;
        }
        ++it;
    }
    return found;
}
}   // namespace f4m_1405752e0

// @f4 0x140575320
// BGSQuestInstanceText::UpdateValueForAlias   bgsquestinstancetext.cpp:177
namespace f4m_140575330 {
class TESQuest;

// src: PDB 1.10.155 (class BGSBaseAlias: vtable, members at their offsets)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    uint32_t uiAliasID;           // 0x18
    uint32_t uiFlags;             // 0x1C
};

// src: PDB 1.10.155 (class BGSQuestInstanceText: nested StringData, iterator stand-in, members)
class BGSQuestInstanceText
{
public:
    struct StringData
    {
        uint32_t uiAliasID;          // 0x00
        uint32_t uiFullNameFormID;   // 0x04
    };

    struct StringDataIterator
    {
        ~StringDataIterator() {}
        StringData* pCurrent;
    };

    void UpdateValueForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);
    void AddAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);
    static uint32_t GetFullNameFormIDForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);

    uint32_t uiID;                                                // 0x00
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;     // 0x08
};

// src: PC_PDB_2019 0x140575330
void BGSQuestInstanceText::UpdateValueForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest)
{
    if (!apQuest)
        return;
    if (!(static_cast<uint8_t>(apAlias->uiFlags >> 8) & 1))
        return;

    uint32_t uiAliasID = apAlias->uiAliasID;
    StringData* pEntry = 0;
    StringDataIterator it;
    it.pCurrent = 0;
    if (StringDataA.size != 0)
        it.pCurrent = static_cast<StringData*>(StringDataA.data);
    StringData* pFound = it.pCurrent;
    StringData* pEnd = StringDataA.size == 0 ? 0 : static_cast<StringData*>(StringDataA.data) + StringDataA.size;
    for (; it.pCurrent != pEnd; ++it.pCurrent, ++pFound)
    {
        if (it.pCurrent->uiAliasID == uiAliasID)
        {
            pEntry = pFound;
            break;
        }
    }
    if (pEntry)
        pEntry->uiFullNameFormID = GetFullNameFormIDForAlias(apAlias, apQuest);
    else
        AddAlias(apAlias, apQuest);
}
}   // namespace f4m_140575330

// @f4 0x1405753b0
// BGSQuestInstanceText::SetJournalText   bgsquestinstancetext.cpp:664
namespace f4m_1405753c0 {
struct Record_1405753c0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    unsigned short value;
    unsigned char flags;
};

// src: reasoned - assigns the record's 16-bit value and flag byte.
void SetRecordValueAndFlags(Record_1405753c0* record, unsigned short value, unsigned char flags)
{
    record->value = value;
    record->flags = flags;
}
}   // namespace f4m_1405753c0

// @f4 0x1405753c0
// BGSQuestInstanceText::GetJournalText   bgsquestinstancetext.cpp:673
namespace f4m_1405753d0 {
struct SaveBuffer;
struct SaveContext;

struct RecordHeader {
    uint32_t recordId;
    unsigned char recordData[0x34];
    uint16_t version;
    uint8_t flags;
};

extern "C" {
    void TESQuest_GetJournalTextForStageItem(SaveBuffer*, SaveContext*, uint16_t, uint8_t);
    void BGSQuestInstanceText_ParseString(SaveContext*, SaveBuffer*, uint32_t);
}

void BGSQuestInstanceText_GetJournalText(const RecordHeader* record, SaveBuffer* buffer, SaveContext* context)
{
    if (buffer) {
        TESQuest_GetJournalTextForStageItem(buffer, context, record->version, record->flags);
        BGSQuestInstanceText_ParseString(context, buffer, record->recordId);
    }
}
}   // namespace f4m_1405753d0

// @f4 0x140575420
// BGSQuestInstanceText::ParseString   bgsquestinstancetext.cpp:616
namespace f4m_140575430 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t DAT_1438cce00;

extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();
void* TESQuest_GetInstanceData(void* object, uint32_t arg) throw();

struct ScopedMemoryContext_140575430
{
    explicit ScopedMemoryContext_140575430(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140575430() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Request_140575430
{
    Request_140575430(void* source) throw() : source(source), resolved(0), buffer(0), count(0) {}
    ~Request_140575430() throw()
    {
        void* memory = buffer;
        if (memory)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
        }
    }

    void* source;
    void* resolved;
    void* buffer;
    uint32_t count;
};

struct Owner_140575430
{
    void ReplaceTagsWithText_f(Request_140575430* request) throw();
    void BGSQuestInstanceText_ParseString(void* source, uint32_t arg) throw();
};

void Owner_140575430::BGSQuestInstanceText_ParseString(void* source, uint32_t arg) throw()
{
    ScopedMemoryContext_140575430 scope(0x6c);
    Request_140575430 request(source);
    if (source)
        request.resolved = TESQuest_GetInstanceData(source, arg);
    ReplaceTagsWithText_f(&request);
}
}   // namespace f4m_140575430

// @f4 0x1405754e0
// <lambda_41165f27bff998e16db7df2735a342e6>::operator()   bgsbasealias.h:166
namespace f4m_1405754f0 {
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
int lambda_41165f27_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405754f0

// @f4 0x140575510
// <lambda_41165f27bff998e16db7df2735a342e6>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140575520 {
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
int lambda_41165f27(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140575520

// @f4 0x140575550
// <lambda_dc89395f87659fe2f80d09a03f7ca03e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140575560 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_dc89395f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140575560

// @f4 0x1405755d0
// <lambda_e2162cf5c6fae53d5884c9350a81f259>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405755e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e2162cf5_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405755e0

// @f4 0x140575660
// <lambda_7b9d454d664f90c41c75876aaed65eac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140575670 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_7b9d454d_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140575670

// @f4 0x140575680
// <lambda_7b9d454d664f90c41c75876aaed65eac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140575690 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7b9d454d(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140575690

// @f4 0x1405756f0
// <lambda_72cb55efa38f2f8e69240553a68312dd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140575700 {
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

bool lambda_72cb55ef_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140575700

// @f4 0x140575740
// <lambda_72cb55efa38f2f8e69240553a68312dd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140575750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_72cb55ef(ManagedObject* const& object)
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
}   // namespace f4m_140575750

// @f4 0x140575800
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<QuestInstanceDataCollectFunc>   bstarray.h:688
namespace f4m_140575810 {
struct Item;
struct Context;

uint32_t QuestInstanceDataCollectFunc_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = QuestInstanceDataCollectFunc_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140575810

// @f4 0x140575870
// BSTArray<TESGlobal *,BSTArrayHeapAllocator>::ForEach<QuestInstanceDataCollectFunc>   bstarray.h:676
namespace f4m_140575880 {
struct Item;
struct Context;

uint32_t QuestInstanceDataCollectFunc_op_call_2(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = QuestInstanceDataCollectFunc_op_call_2(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140575880

// @f4 0x1405758e0
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::ForEach<QuestInstanceTextFindFunc>   bstarray.h:688
namespace f4m_1405758f0 {
struct Pair_1405758f0
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
};

struct PairList_1405758f0
{
    Pair_1405758f0* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Pair_1405758f0* begin() { return size == 0 ? 0 : data; }
    Pair_1405758f0* end() { return size == 0 ? 0 : data + size; }
};

struct Request_1405758f0
{
    uint32_t key;               // 0x00
    char pad04[4];
    void* result;               // 0x08

    int Visit(const Pair_1405758f0* pair);
};

void* TESForm_GetFormByNumericID(uint32_t value) throw();

inline int Request_1405758f0::Visit(const Pair_1405758f0* pair)
{
    int status = 1;
    if (pair->key == key)
    {
        result = TESForm_GetFormByNumericID(pair->value);
        status = 0;
    }
    return status;
}

int BSTArray_ForEach_3(PairList_1405758f0* list, Request_1405758f0* request)
{
    Pair_1405758f0* it = list->begin();
    int result = 1;
    Pair_1405758f0* last = list->end();
    for (; it != last; ++it)
    {
        result = request->Visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405758f0

// @f4 0x140575ad0
// BGSLoadGameBuffer::LoadFormID<TESGlobal const >   bgsloadgamebuffer.h:123
namespace f4m_140575ae0 {
class TESGlobal : public TESForm
{
};

struct ScriptReader;

bool BGSLoadGameBuffer_LoadFormID(ScriptReader* a_reader, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);

// Reads a form ID and looks the form up as a global variable; returns whether the read succeeded.
bool BGSLoadGameBuffer_LoadFormID_2(ScriptReader* a_reader, TESGlobal** a_global)
{
	unsigned int formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_reader, &formID);
	*a_global = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace f4m_140575ae0

// @f4 0x140575b30
// ReplaceTagsWithText<InstanceDataParserFunc>   globalfunc.h:166
namespace f4m_140575b40 {
// ReplaceTagsWithText<InstanceDataParserFunc> (src: PC_PDB_2019 0x140575b40): copies the text into a scrap buffer, then rebuilds
// it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member capitalizes
// the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as it is.
// The body is the one of its sibling instance ReplaceTagsWithText<EffectItemReplaceTagsFunc> (0x14006da50).
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=, InstanceDataParserFunc::operator())
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140576270 (its operator(), defined in the game's BGSQuestInstanceText.cpp)
struct InstanceDataParserFunc
{
    const char* operator()(const char* apTag, const char* apMember, const char* apLabel);
};

template <class ReplaceFunc>
void ReplaceTagsWithText(BSString& aInOutText, ReplaceFunc& arReplaceFunc);

template <>
void ReplaceTagsWithText<InstanceDataParserFunc>(BSString& aInOutText, InstanceDataParserFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace f4m_140575b40

// @f4 0x140575e60
// BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>::BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140575e70 {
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
}   // namespace f4m_140575e70

// @f4 0x140575e80
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140575e90 {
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
}   // namespace f4m_140575e90

// @f4 0x140575f20
// InstanceDataParserFunc::InstanceDataParserFunc   bgsquestinstancetext.cpp:406
namespace f4m_140575f30 {
uint64_t TESQuest_GetInstanceData(uint64_t, uint64_t);

int64_t * InstanceDataParserFunc_ctor(int64_t *argument1,int64_t argument2,uint32_t argument3)



{

  int64_t value1;

  

  *argument1 = argument2;

  argument1[1] = 0;

  argument1[2] = 0;

  *(uint32_t *)(argument1 + 3) = 0;

  if (*argument1 != 0) {

    value1 = TESQuest_GetInstanceData((uint64_t)(*argument1),(uint64_t)(argument3));

    argument1[1] = value1;

  }

  return argument1;

}
}   // namespace f4m_140575f30

// @f4 0x140575fd0
// BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>::~BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140575fe0 {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceText_GlobalValueDataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140575fe0

// @f4 0x140576010
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::~BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140576020 {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceText_StringDataArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140576020

// @f4 0x1405760c0
// InstanceDataParserFunc::~InstanceDataParserFunc
namespace f4m_1405760d0 {
struct FUN_1405760d0_Object {
    uint8_t base[0x10];
    void* buffer;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Frees the object's buffer through the pool allocator and clears the pointer.
void InstanceDataParserFunc_dtor(FUN_1405760d0_Object* object)
{
    void* buffer = object->buffer;
    if (buffer) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buffer, 0);
        object->buffer = 0;
    }
}
}   // namespace f4m_1405760d0

// @f4 0x140576260
// InstanceDataParserFunc::operator()   bgsquestinstancetext.cpp:571
namespace f4m_140576270 {
struct Identifier_140576270 {
    void* data;
};

extern "C" void* DAT_1459da720;
extern "C" void* DAT_1459da728;
extern "C" void* DAT_1459da730;
extern "C" void* DAT_143715a90;

void BSFixedString_ctor(Identifier_140576270* self, const char* text);
void BSFixedString_dtor(Identifier_140576270* self);
void* InstanceDataParserFunc_GetAliasText(void* context, void* arg3, void* arg4);
void* InstanceDataParserFunc_GetGlobalText(void* context, void* arg3, void* arg4);
void* InstanceDataParserFunc_GetRelationshipText(void* context, void* arg3, void* arg4);

void* InstanceDataParserFunc_op_call(void* context, const char* name, void* arg3, void* arg4)
{
    void* result = 0;
    if (name != 0 && arg4 != 0) {
        Identifier_140576270 identifier;
        BSFixedString_ctor(&identifier, name);
        void* key = identifier.data;
        void* handler;
        bool found = true;
        if (key == DAT_1459da720)
            handler = InstanceDataParserFunc_GetAliasText(context, arg3, arg4);
        else if (key == DAT_1459da728)
            handler = InstanceDataParserFunc_GetGlobalText(context, arg3, arg4);
        else if (key == DAT_1459da730 && arg3 != 0)
            handler = InstanceDataParserFunc_GetRelationshipText(context, arg3, arg4);
        else
            found = false;
        if (found)
            result = handler == 0 ? DAT_143715a90 : handler;
        BSFixedString_dtor(&identifier);
    }
    return result;
}
}   // namespace f4m_140576270

// @f4 0x1405764b0
// QuestInstanceTextFindFunc::operator()   bgsquestinstancetext.cpp:281
namespace f4m_1405764c0 {
uint64_t TESForm_GetFormByNumericID(uint32_t);

uint32_t QuestInstanceTextFindFunc_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        const uint64_t callResult1 = TESForm_GetFormByNumericID(value3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1405764c0

// @f4 0x140576550
// BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140576560 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140576560

// @f4 0x1405765c0
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405765d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405765d0

// @f4 0x140576620
// BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140576630 {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceText_GlobalValueDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSQuestInstanceText::GlobalValueData) */);
}
}   // namespace f4m_140576630

// @f4 0x140576660
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140576670 {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceText_StringDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BGSQuestInstanceText::StringData) */);
}
}   // namespace f4m_140576670

// @f4 0x1405766a0
// BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405766b0 {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceText_GlobalValueDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405766b0

// @f4 0x1405766d0
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405766e0 {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceText_StringDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405766e0

// @f4 0x140576c70
// BGSRefAlias::IsRefAlias   bgsrefalias.h:109
namespace f4m_140576c80 {
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

class NiObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual const NiRTTI* GetRTTI() const;
};

extern NiRTTI BGSRefAlias_Type;
extern NiRTTI BGSRefAlias_CollType;



// Returns the object when its exact runtime type is one of two classes, else null.
NiObject* BGSRefAlias_IsRefAlias(NiObject* object)
{
    NiObject* result = 0;
    if (object)
    {
        if (object->GetRTTI()->name == BGSRefAlias_Type.name || object->GetRTTI()->name == BGSRefAlias_CollType.name)
            result = object;
    }
    return result;
}
}   // namespace f4m_140576c80

// @f4 0x140576cc0
// BGSRefAlias::IsRefAlias   bgsrefalias.h:118
namespace f4m_140576cd0 {
// src: PC_PDB_2019 0x140576cd0

// An interned string: the pointer alone identifies the text, so two fixed strings
// are equal when they name the same pooled text.
class BSFixedString
{
public:
    const char* data;

    bool operator==(const BSFixedString& arRhs) const { return data == arRhs.data; }
};

class TESQuest;

// The alias type names, shared by every alias of that kind.
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void InitItem(TESQuest* apOwningQuest);
    virtual void Unk02();
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;       // 0x18
    unsigned int uiFlags;         // 0x1c
    unsigned short eFillType;     // 0x20
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    static BGSRefAlias const* IsRefAlias(BGSBaseAlias const* apBase);
};

BGSRefAlias const* BGSRefAlias::IsRefAlias(BGSBaseAlias const* apBase)
{
    BGSRefAlias const* pResult = NULL;
    if (apBase != NULL)
    {
        if (apBase->QType() == BGSRefAlias_Type || apBase->QType() == BGSRefAlias_CollType)
            pResult = (BGSRefAlias const*)apBase;
    }
    return pResult;
}
}   // namespace f4m_140576cd0

// @f4 0x140576d30
// BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140576d40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BGSKeyword;

class BGSLocation {
public:
	// One keyword attached to a location and its value: 16 bytes, a keyword pointer then a float
	// (layout inferred from the element size and the default constructor this function inlines;
	// field names and the float type are not PDB facts).
	struct KEYWORD_DATA {
		KEYWORD_DATA() : pKeyword(NULL), fData(0.0f) {}

		BGSKeyword* pKeyword;
		float fData;
	};
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140576d40
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize_140576d40(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140576d40
template <>
bool KeywordDataArray::SetSize_140576d40(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BGSLocation::KEYWORD_DATA));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSLocation::KEYWORD_DATA));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_140576d40

// @f4 0x140576e20
// BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140576e30 {
struct Array_140576e30 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_140576e30(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_140576e30::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_140576e30(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_140576e30(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_140576e30

// @f4 0x1429d41f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d4200 {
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
}   // namespace f4m_1429d4200

// @f4 0x1429d4220
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d4230 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d4230

// @f4 0x1429d4230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d4240 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d4240

// @f4 0x1429d4240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d4250 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d4250

// @f4 0x1429d4250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d4260 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d4260

// @f4 0x1429d4260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d4270 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d4270

// @f4 0x1429d4270
// `anonymous namespace'::`dynamic initializer for 'AliasTag''   bgsquestinstancetext.cpp:395
namespace f4m_1429d4280 {
class BSFixedString;

extern BSFixedString DAT_1459da720;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_AliasTag();
extern int atexit_f(void (*cleanup)());

void init_AliasTag()
{
    BSFixedString_ctor(&DAT_1459da720, "Alias");
    atexit_f(destroy_AliasTag);
}
}   // namespace f4m_1429d4280

// @f4 0x1429d42a0
// `anonymous namespace'::`dynamic initializer for 'CurrentNameSubTag''   bgsquestinstancetext.cpp:399
namespace f4m_1429d42b0 {
class BSFixedString;

extern BSFixedString DAT_1459da740;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_CurrentNameSubTag();
extern int atexit_f(void (*cleanup)());

void init_CurrentNameSubTag()
{
    BSFixedString_ctor(&DAT_1459da740, "CurrentName");
    atexit_f(destroy_CurrentNameSubTag);
}
}   // namespace f4m_1429d42b0

// @f4 0x1429d42d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d42e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d42e0

// @f4 0x1429d42f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d4300 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d4300

// @f4 0x1429d4310
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d4320 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d4320

// @f4 0x1429d4320
// `anonymous namespace'::`dynamic initializer for 'GlobalTag''   bgsquestinstancetext.cpp:396
namespace f4m_1429d4330 {
class BSFixedString;

extern BSFixedString DAT_1459da728;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_GlobalTag();
extern int atexit_f(void (*cleanup)());

void init_GlobalTag()
{
    BSFixedString_ctor(&DAT_1459da728, "Global");
    atexit_f(destroy_GlobalTag);
}
}   // namespace f4m_1429d4330

// @f4 0x1429d4350
// `anonymous namespace'::`dynamic initializer for 'PlayerLabel''   bgsquestinstancetext.cpp:398
namespace f4m_1429d4360 {
extern const char* DAT_1459da738;

void BSFixedString_ctor(const char** storage, const char* text);
void destroy_PlayerLabel();
int atexit_f(void (*cleanup)());

int init_PlayerLabel()
{
    BSFixedString_ctor(&DAT_1459da738, "Player");
    return atexit_f(destroy_PlayerLabel);
}
}   // namespace f4m_1429d4360

// @f4 0x1429d4380
// `anonymous namespace'::`dynamic initializer for 'RelationshipTag''   bgsquestinstancetext.cpp:397
namespace f4m_1429d4390 {
class BSFixedString;

extern BSFixedString DAT_1459da730;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_RelationshipTag();
extern int atexit_f(void (*cleanup)());

void init_RelationshipTag()
{
    BSFixedString_ctor(&DAT_1459da730, "Relationship");
    atexit_f(destroy_RelationshipTag);
}
}   // namespace f4m_1429d4390

// @f4 0x1429d43b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d43c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d43c0

// @f4 0x1429d43d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d43e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d43e0

// @f4 0x1429d43f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d4400 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d4400

// @f4 0x1429d4410
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d4420 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d4420

// @f4 0x1429d4430
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d4440 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da764;
extern float DAT_1459da768;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da764 = fBS2HkScaleSC_f;
	DAT_1459da768 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d4440

// @f4 0x1429d4460
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d4470 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da754;
extern float DAT_1459da758;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da754 = fHk2BSScaleSC;
	DAT_1459da758 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d4470

// @f4 0x142b6d7a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6d7b0 {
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
void DestroyNiPtrArray_142b6d7b0() {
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
}   // namespace f4m_142b6d7b0

// @f4 0x142b6d800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6d810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6d810

// @f4 0x142b6d810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6d820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6d820

// @f4 0x142b6d820
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6d830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6d830

// @f4 0x142b6d830
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6d840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6d840

// @f4 0x142b6d840
// `anonymous namespace'::`dynamic atexit destructor for 'AliasTag''
namespace f4m_142b6d850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da720;
void BSFixedString_dtor(void *object);

void destroy_AliasTag() { BSFixedString_dtor(&DAT_1459da720); }
}   // namespace f4m_142b6d850

// @f4 0x142b6d850
// `anonymous namespace'::`dynamic atexit destructor for 'CurrentNameSubTag''
namespace f4m_142b6d860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da740;
void BSFixedString_dtor(void *object);

void destroy_CurrentNameSubTag() { BSFixedString_dtor(&DAT_1459da740); }
}   // namespace f4m_142b6d860

// @f4 0x142b6d860
// `anonymous namespace'::`dynamic atexit destructor for 'GlobalTag''
namespace f4m_142b6d870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da728;
void BSFixedString_dtor(void *object);

void destroy_GlobalTag() { BSFixedString_dtor(&DAT_1459da728); }
}   // namespace f4m_142b6d870

// @f4 0x142b6d870
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerLabel''
namespace f4m_142b6d880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da738;
void BSFixedString_dtor(void *object);

void destroy_PlayerLabel() { BSFixedString_dtor(&DAT_1459da738); }
}   // namespace f4m_142b6d880

// @f4 0x142b6d880
// `anonymous namespace'::`dynamic atexit destructor for 'RelationshipTag''
namespace f4m_142b6d890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da730;
void BSFixedString_dtor(void *object);

void destroy_RelationshipTag() { BSFixedString_dtor(&DAT_1459da730); }
}   // namespace f4m_142b6d890

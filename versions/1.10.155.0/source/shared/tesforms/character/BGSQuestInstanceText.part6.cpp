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

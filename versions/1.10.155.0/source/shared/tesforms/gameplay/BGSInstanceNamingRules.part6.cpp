#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <float.h>

// @f4 0x1402d2630
// BGSInstanceNamingRules::BGSInstanceNamingRules   bgsinstancenamingrules.cpp:44
namespace f4m_1402d2640 {
uint64_t TESForm_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char DAT_142c6d098[];

uint64_t BGSInstanceNamingRules_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    TESForm_ctor(arg1, arg2, arg3, arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d098);
    uint64_t loopValue1 = arg1 + 0x28;
    uint32_t loopValue2 = 9;
    for (;;) {
        BSTArrayHeapAllocator_ctor(loopValue1);
        BSTArrayBase_ctor(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
    BSTArrayHeapAllocator_ctor(arg1 + 0x118);
    BSTArrayBase_ctor(arg1 + 0x128);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x93;
    return arg1;
}
}   // namespace f4m_1402d2640

// @f4 0x1402d2bc0
// BGSInstanceNamingRules::Copy   bgsinstancenamingrules.cpp:175
namespace f4m_1402d2bd0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402d2bd0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::SetAllocSize)
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

// The localized text of a rule.  src: PC_PDB_2019 BGSLocalizedString
class Unknown1402d2bd0Name {
public:
    void* unk00;
};

// src: f4decomp_symbols.json (BSFixedStringCS::operator=)
void BSFixedStringCS_op_assign(Unknown1402d2bd0Name* name, const Unknown1402d2bd0Name* source);

// The keywords of a rule.  src: PC_PDB_2019 BGSKeywordForm
class Unknown1402d2bd0Keywords {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(const Unknown1402d2bd0Keywords* source);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// One naming rule.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleData
struct Unknown1402d2bd0Rule {
    Unknown1402d2bd0Rule& operator=(const Unknown1402d2bd0Rule& source)
    {
        BSFixedStringCS_op_assign(&strText, &source.strText);
        KeywordList.Unk30(&source.KeywordList);
        fCompareVal = source.fCompareVal;
        ucPropertyBridgeArrayIndex = source.ucPropertyBridgeArrayIndex;
        ucOperator = source.ucOperator;
        usIndex = source.usIndex;
        bRevert = source.bRevert;
        return *this;
    }

    Unknown1402d2bd0Name strText;
    Unknown1402d2bd0Keywords KeywordList;
    float fCompareVal;
    uint8_t ucPropertyBridgeArrayIndex;
    uint8_t ucOperator;
    uint16_t usIndex;
    bool bRevert;
};

// A BSTArray<BGSInstanceNamingRules::RuleData>.  src: PC_PDB_2019 BGSInstanceNamingRules::RuleSet
class Unknown1402d2bd0RuleSet {
public:
    Unknown1402d2bd0Rule& At(uint32_t index) { return static_cast<Unknown1402d2bd0Rule*>(unk00.data)[index]; }

    Unknown1402d2bd0Rule* begin()
    {
        Unknown1402d2bd0Rule* first;
        if (unk10.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown1402d2bd0Rule*>(unk00.data);
        }
        return first;
    }
    Unknown1402d2bd0Rule* end()
    {
        Unknown1402d2bd0Rule* last;
        if (unk10.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1402d2bd0Rule*>(unk00.data) + unk10.size;
        }
        return last;
    }

    void BSTArray_SetSize(uint32_t count);
    void BSTArray_Add(const Unknown1402d2bd0Rule* entry);

    // Copies the rules into dest.
    bool CopyTo(Unknown1402d2bd0RuleSet* dest)
    {
        if (dest->unk10.size >= unk10.size) {
            uint32_t index = 0;
            for (Unknown1402d2bd0Rule* it = begin(), *last = end(); it != last; ++it) {
                dest->At(index++) = *it;
            }
            dest->BSTArray_SetSize(unk10.size);
            return true;
        }
        if (dest->unk00.capacity < unk10.size) {
            Unknown1402d2bd0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &dest->unk00;
            bool ok = BSTArrayBase_SetAllocSize(&dest->unk10, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), dest->unk00.capacity, unk10.size, sizeof(Unknown1402d2bd0Rule));
            functor.vtable = DAT_142c496c8;
            if (!ok) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t destCount = dest->unk10.size;
        for (Unknown1402d2bd0Rule* it = begin(), *last = end(); it != last; ++it) {
            if (index < destCount) {
                dest->At(index++) = *it;
            } else {
                dest->BSTArray_Add(it);
            }
        }
        return true;
    }

    BSTArrayHeapAllocator unk00;
    BSTArrayBase unk10;
};

// The base of every form.  src: f4decomp_symbols.json (TESForm::CopyAllComponents)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();

    void CopyAllComponents(TESForm* apCopy);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019 BGSInstanceNamingRules
class BGSInstanceNamingRules : public TESForm {
public:
    virtual void Copy(TESForm* apCopy);

    uint32_t eType;
    Unknown1402d2bd0RuleSet pRuleSetA[10];
};

// Copies the components, the type and the ten rule sets of another naming-rules form.
// src: PC_PDB_2019 0x1402d2bd0
void BGSInstanceNamingRules::Copy(TESForm* apCopy)
{
    Unk40();
    CopyAllComponents(apCopy);
    if (apCopy && apCopy->formType == 0x93) {
        BGSInstanceNamingRules* source = static_cast<BGSInstanceNamingRules*>(apCopy);
        eType = source->eType;
        for (uint32_t i = 0; i < 10; ++i) {
            Unknown1402d2bd0RuleSet& dest = pRuleSetA[i];
            Unknown1402d2bd0RuleSet& src = source->pRuleSetA[i];
            src.CopyTo(&dest);
        }
    }
}
}   // namespace f4m_1402d2bd0

// @f4 0x1402d3040
// BGSInstanceNamingRules::RuleData::RuleData   bgsinstancenamingrules.cpp:228
namespace f4m_1402d3050 {
uint64_t BSFixedStringCS_ctor();
uint64_t BGSKeywordForm_ctor(uint64_t);
typedef uint64_t (*MemberCallback1402d3050_52)(uint64_t, uint64_t);

uint64_t BGSInstanceNamingRules_RuleData_ctor_3(uint64_t arg1, uint64_t arg2)
{
    BSFixedStringCS_ctor();
    BGSKeywordForm_ctor(arg1 + 0x8);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value351;
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2c) = static_cast<uint8_t>(static_cast<uint32_t>(value451));
    const uint8_t value561 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2d);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2d) = static_cast<uint8_t>(static_cast<uint32_t>(value561));
    const uint16_t value631 = *reinterpret_cast<const uint16_t*>(arg2 + 0x2e);
    *reinterpret_cast<uint16_t*>(arg1 + 0x2e) = static_cast<uint16_t>(static_cast<uint32_t>(value631));
    const uint8_t value711 = *reinterpret_cast<const uint8_t*>(arg2 + 0x30);
    *reinterpret_cast<uint8_t*>(arg1 + 0x30) = static_cast<uint8_t>(static_cast<uint32_t>(value711));
    const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    (*reinterpret_cast<const MemberCallback1402d3050_52*>(value781 + 0x30))(arg1 + 0x8, arg2 + 0x8);
    return arg1;
}
}   // namespace f4m_1402d3050

// @f4 0x1402d3410
// BGSInstanceNamingRules::SaveGame   bgsinstancenamingrules.cpp:410
namespace f4m_1402d3420 {
void BGSSaveGameBuffer_SaveFormID(void* stream, void* elem, int flag);
void BGSSaveGameBuffer_SaveVariableSizedValue(void* stream, uint32_t count);

class BGSInstanceNamingRules {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void BGSInstanceNamingRules_SaveGame(void* stream);

    char pad08[0x110];
    BSTArrayHeapAllocator storage;
    BSTArrayBase countInfo;
};
void BGSInstanceNamingRules::BGSInstanceNamingRules_SaveGame(void* stream)
{
    BSTArrayHeapAllocator* arr = &storage;
    uint32_t count = arr ? countInfo.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, count);
    size_t offset = 0;
    for (uint32_t i = 0; i < count; ++i, offset += sizeof(void*))
        BGSSaveGameBuffer_SaveFormID(stream, *reinterpret_cast<void**>(static_cast<char*>(storage.data) + offset), 0);
}
}   // namespace f4m_1402d3420

// @f4 0x1402d3d50
// BGSInstanceNamingRulesUtils::WriteToBuffer   bgsinstancenamingrules.cpp:463
namespace f4m_1402d3d60 {
// Current write position inside the shared instance-naming buffer.
extern char* BGSInstanceNamingRulesUtils_pCurrentTarget;

// Appends a piece of text to the shared instance-naming buffer, taking the
// length from the source when the caller passes none. Provenance: reasoned
// name from the nearby BGSInstanceNamingRules symbols.
void BGSInstanceNamingRulesUtils_WriteToBuffer(const char* apSource, rsize_t auiSourceLen,
                   bool abPrefixWithDelimiter)
{
    char* pcDestination;

    if (abPrefixWithDelimiter) {
        *BGSInstanceNamingRulesUtils_pCurrentTarget = 9;
        pcDestination = ++BGSInstanceNamingRulesUtils_pCurrentTarget;
    } else {
        pcDestination = BGSInstanceNamingRulesUtils_pCurrentTarget;
    }

    if (auiSourceLen == 0)
        auiSourceLen = strlen(apSource);

    memcpy_s(pcDestination, auiSourceLen, apSource, auiSourceLen);
    BGSInstanceNamingRulesUtils_pCurrentTarget += auiSourceLen;
}
}   // namespace f4m_1402d3d60

// @f4 0x1402d3dd0
// <lambda_24a47a5a9de3211060debabf5c36fa47>::operator()   bgsinstancenamingrules.cpp:496
namespace f4m_1402d3de0 {
// <lambda_24a47a5a9de3211060debabf5c36fa47>::operator()  // src: PDB 1.10.155
// Walks every rule of the ten instance-naming rule sets and stops as soon as
// the per-rule visitor reports that it no longer wants entries.

// BGSInstanceNamingRules::RuleData (56 bytes)  // src: PDB 1.10.155
struct RuleData
{
    char data[0x38];
};

// BGSInstanceNamingRules::RuleSet (BSTArray<RuleData, BSTArrayHeapAllocator>)  // src: PDB 1.10.155
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct BGSInstanceNamingRules
{
    char pad00[0x1a];
    unsigned char cFormType;   // 0x1a  src: PDB 1.10.155 (TESForm::cFormType)
    char pad1B[0x0d];
    RuleSet pRuleSetA[10];     // 0x28  src: PDB 1.10.155
};

struct TESForm
{
    void* __vftable;  // 0x00
};

// The state handed to each per-rule visitor.  src: reasoned
struct RulePieceVisit
{
    BGSInstanceNamingRules** ppInr;      // 0x00
    unsigned int* puiCurrentPiece;       // 0x08
    void* __vftable;                     // 0x10
};

// <lambda_eec7ad35124284c478f03556ad053f99>::operator()  // src: PDB 1.10.155
int lambda_eec7ad35_op_call(RulePieceVisit* apVisit, RuleData* apData);

int lambda_24a47a5a_op_call(TESForm* apForm, BGSInstanceNamingRules* apRules)
{
    unsigned int uiCurrentPiece = 0;
    if (apRules != nullptr && apRules->cFormType == 0x93)
    {
        BGSInstanceNamingRules* pInr = apRules;
        do
        {
            RulePieceVisit visit;
            visit.ppInr = &pInr;
            visit.puiCurrentPiece = &uiCurrentPiece;
            visit.__vftable = apForm->__vftable;

            RuleSet& rules = pInr->pRuleSetA[uiCurrentPiece];
            RuleData* pBuffer;
            if (rules.size == 0)
                pBuffer = nullptr;
            else
                pBuffer = static_cast<RuleData*>(rules.data);
            RuleData* pEnd;
            if (rules.size == 0)
                pEnd = nullptr;
            else
                pEnd = static_cast<RuleData*>(rules.data) + rules.size;
            for (; pBuffer != pEnd; ++pBuffer)
            {
                if (lambda_eec7ad35_op_call(&visit, pBuffer) != 1)
                    break;
            }
        } while (++uiCurrentPiece != 10);
    }
    return 1;
}
}   // namespace f4m_1402d3de0

// @f4 0x1402d3ee0
// <lambda_eec7ad35124284c478f03556ad053f99>::operator()   bgsinstancenamingrules.cpp:505
namespace f4m_1402d3ef0 {
// Writes one tab-separated text line for a record (form name, editor text,
// id, number, localized text, list entry, kind name, value) into a scratch
// buffer and sends it to the output stream, then a line break.

class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BSString
{
public:
    BSString() : data(0), size(0), capacity(0) {}
    char*    data;
    uint16_t size;
    uint16_t capacity;
};

int FormatBSString(BSString* out, const char* fmt, ...);
extern "C" __declspec(dllimport) char* _itoa(int value, char* buffer, int radix);
int FormatTextBuffer(char* buffer, uint64_t size, const char* fmt, ...);

namespace detail
{
    template <class T, bool I>
    class BSFixedString
    {
    public:
        void* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

struct ScrapBuffer
{
    char* data;
};

void MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint64_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);

class ListEntry
{
public:
    virtual uint32_t GetCount();
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual const char* GetName(uint32_t index);   // +0x38
};

class ListOwner
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual ListEntry* GetList();                    // +0x38
};

class NamedObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56();
    virtual uint32_t GetNameLength();               // +0x1C8
    virtual const char* GetName();                  // +0x1D0

    void*    owner;
    void*    files;
    uint64_t flags;
    uint8_t  kind;                                  // +0x20
};

class OutStream
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void Write(const void* data, uint64_t size, uint64_t* written);   // +0x40

    uint32_t mode;
    uint32_t flags;                                 // +0x0C
};

struct OutFile
{
    OutStream* stream;
};

struct LineContext
{
    NamedObject** object;
    uint32_t*     id;
    OutFile*      file;
};

struct RecordSub
{
    void*     vtable;
    void*     owner;
    void**    entries;
    uint32_t  entryCount;
};

struct Record
{
    detail::BSFixedString<char, true> text;   // +0x00
    RecordSub sub;                            // +0x08
    float     value;                          // +0x28
    uint8_t   entryIndex;                     // +0x2C
    uint8_t   kindIndex;                      // +0x2D
    uint16_t  number;                         // +0x2E
};

extern void* DAT_1458cf080;
extern char* BGSInstanceNamingRulesUtils_pCurrentTarget;
extern const char* BGSInstanceNamingRulesUtils_OperatorTextA[];
extern "C" const char DAT_142c4bde0[];
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142c6d088[];
extern "C" const char DAT_142c6d3b8[];

const char* TESDataHandler_GetFormName(void* handler, uint8_t kind);
ListOwner* IFormFactory_GetFormFactory(uint8_t kind);
void BGSKeywordForm_ForEachKeyword(RecordSub* sub, bool* out);

static inline void AddText(const char* text, uint64_t length)
{
    if (!length)
        length = strlen(text);
    memcpy_s(BGSInstanceNamingRulesUtils_pCurrentTarget, length, text, length);
    BGSInstanceNamingRulesUtils_pCurrentTarget += length;
}

static inline void AddField(const char* text, uint64_t length)
{
    *BGSInstanceNamingRulesUtils_pCurrentTarget = '\t';
    ++BGSInstanceNamingRulesUtils_pCurrentTarget;
    AddText(text, length);
}

static inline char* FormatValue(float number)
{
    BSString text;
    FormatBSString(&text, "%.4f", (double)number);
    return text.data;
}

int lambda_eec7ad35_op_call(LineContext* context, Record* record)
{
    uint64_t written;
    ScrapBuffer buffer;
    char numberText[8];
    MemoryManager_AutoScrapBuffer_ctor(&buffer, 0x200, 8);
    BGSInstanceNamingRulesUtils_pCurrentTarget = buffer.data;

    uint8_t kind = (*context->object)->kind;
    AddText(TESDataHandler_GetFormName(DAT_1458cf080, kind), 0);
    uint64_t length = (*context->object)->GetNameLength();
    AddField((*context->object)->GetName(), length);

    char idText[4] = { 0 };
    FormatTextBuffer(idText, 4, DAT_142c4bde0, *context->id);
    AddField(idText, 0);

    _itoa(record->number, numberText, 10);
    AddField(numberText, 0);

    AddField(GetTextAfterLocalizationId_1401b2e10(record->text), 0);

    ListOwner* owner = IFormFactory_GetFormFactory((*context->object)->kind);
    ListEntry* list;
    uint32_t index;
    if (owner && (list = owner->GetList()) != 0 && (index = record->entryIndex) < list->GetCount())
    {
        AddField(list->GetName(index), 0);
        AddField(BGSInstanceNamingRulesUtils_OperatorTextA[record->kindIndex], 0);
        char* data = FormatValue(record->value);
        AddField(data ? data : DAT_142c4bb83, 0);
        if (data)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, data, false);
        }
    }
    else
    {
        AddField(DAT_142c6d088, 1);
        AddField(DAT_142c6d088, 1);
        AddField(DAT_142c6d088, 1);
    }

    bool extra;
    BGSKeywordForm_ForEachKeyword(&record->sub, &extra);

    written = 0;
    OutStream* stream = context->file->stream;
    if (stream->flags & 1)
        stream->Write(buffer.data, BGSInstanceNamingRulesUtils_pCurrentTarget - buffer.data, &written);
    stream = context->file->stream;
    if (stream->flags & 1)
        stream->Write(DAT_142c6d3b8, 2, &written);

    MemoryManager_AutoScrapBuffer_dtor(&buffer);
    return 1;
}
}   // namespace f4m_1402d3ef0

// @f4 0x1402d43e0
// <lambda_58078e5e59719004ea5cd80b37c8b5b2>::operator()   bgsinstancenamingrules.cpp:555
namespace f4m_1402d43f0 {
struct SerializedValue;
struct StringValue;

struct StringValueDispatch
{
    void (*otherOperations[57])();
    uint32_t (*length)(StringValue* value);
    const char* (*text)(StringValue* value);
};

struct StringValue
{
    const StringValueDispatch* dispatch;
};

extern unsigned char* BGSInstanceNamingRulesUtils_pCurrentTarget;

int lambda_58078e5e_op_call(SerializedValue*, StringValue* value)
{
    size_t length = value->dispatch->length(value);
    const char* text = value->dispatch->text(value);

    const unsigned char stringTag = 9;
    *BGSInstanceNamingRulesUtils_pCurrentTarget = stringTag;
    ++BGSInstanceNamingRulesUtils_pCurrentTarget;

    if (!length)
    {
        length = strlen(text);
    }
    memcpy_s(BGSInstanceNamingRulesUtils_pCurrentTarget, length, text, length);
    BGSInstanceNamingRulesUtils_pCurrentTarget += length;
    return 1;
}
}   // namespace f4m_1402d43f0

// @f4 0x1402d4580
// BSTArray<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>::Add<TESFile &>   bstarray.inl:629
namespace f4m_1402d4590 {
// `vftable' of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];
// `vftable' of BSTArrayBase::IAllocatorFunctor  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c496c8[];

struct TESFile;  // src: PDB 1.10.155

// BSFixedStringCS  // src: PDB 1.10.155
struct BSFixedStringCS
{
    const char* pString;
};

// BGSLocalizedString  // src: PDB 1.10.155
struct BGSLocalizedString
{
    BSFixedStringCS StringData;
};

// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    void* __vftable;
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void* __vftable;
};

// BGSKeywordForm : BaseFormComponent, IKeywordFormBase  // src: PDB 1.10.155
struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase
{
    void** pKeywordsA;
    uint32_t uiNumKeywords;
};

// BGSInstanceNamingRules::RuleData  // src: PDB 1.10.155
struct RuleData
{
    BGSLocalizedString strText;             // 0x00
    BGSKeywordForm KeywordList;             // 0x08
    float fCompareVal;                      // 0x28
    uint8_t ucPropertyBridgeArrayIndex;     // 0x2c
    uint8_t ucOperator;                     // 0x2d
    uint16_t usIndex;                       // 0x2e
    bool bRevert;                           // 0x30
};

// BGSInstanceNamingRules::RuleSet : BSTArray<RuleData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RuleSet : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RuleSetFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// BGSLocalizedString::BGSLocalizedString  // src: PDB 1.10.155
void BGSLocalizedString_ctor(void* self);
// BGSKeywordForm::BGSKeywordForm  // src: PDB 1.10.155
void BGSKeywordForm_ctor(void* self);
// BGSLocalizedString::LoadChunk  // src: PDB 1.10.155
void BGSLocalizedString_LoadChunk(void* self, TESFile& file);

// BSTArray<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>::Add<TESFile &>  // src: PDB 1.10.155
uint32_t BSTArray_Add_2(RuleSet* rules, TESFile& file)
{
    RuleSetFunctor functor;
    functor.vftable = DAT_142c4a948;
    functor.allocator = rules;

    uint32_t index = rules->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), rules->capacity,
        sizeof(RuleData));
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        RuleData* pData = static_cast<RuleData*>(rules->data) + index;
        if (pData != nullptr)
        {
            BGSLocalizedString_ctor(&pData->strText);
            BGSKeywordForm_ctor(&pData->KeywordList);
            pData->ucPropertyBridgeArrayIndex = 0xFF;
            pData->ucOperator = 0;
            pData->usIndex = 0x2710;
            pData->bRevert = false;
            pData->fCompareVal = 0.0f;
            BGSLocalizedString_LoadChunk(&pData->strText, file);
        }
    }
    return index;
}
}   // namespace f4m_1402d4590

// @f4 0x1402d48f0
// BSTArray<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>::CopyTo<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1402d4900 {
class BGSKeyword;

// A string handle that is copied through the string pool.  // src: PDB 1.10.155
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);   // 0x141b42850

    BSStringPool::Entry* pData;   // 0x00
};

// A localized string, as the rule text of a naming rule.  // src: PDB 1.10.155
struct BGSLocalizedString
{
    BSFixedStringCS StringData;   // 0x00
};

// The keyword list a naming rule tests.  // src: PDB 1.10.155
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    // A keyword form is copied through the component's own virtual copy.  // src: reasoned
    BGSKeywordForm& operator=(const BGSKeywordForm& arOther)
    {
        CopyComponent(&const_cast<BGSKeywordForm&>(arOther));
        return *this;
    }

    BGSKeyword** pKeywordsA;       // 0x10
    unsigned int uiNumKeywords;    // 0x18
};

// The naming rules of a form: per rule a text, its keywords and the value it compares.  // src: PDB 1.10.155
class BGSInstanceNamingRules
{
public:
    class RuleData
    {
    public:
        BGSLocalizedString strText;               // 0x00
        BGSKeywordForm KeywordList;               // 0x08
        float fCompareVal;                        // 0x28
        uint8_t ucPropertyBridgeArrayIndex;       // 0x2c
        uint8_t ucOperator;                       // 0x2d
        uint16_t usIndex;                         // 0x2e
        bool bRevert;                             // 0x30
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// Copies every rule into the destination array, growing it only when its buffer is too small.
// src: PC_PDB_2019 0x1402d4900
template <>
template <>
bool BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>::CopyTo<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>(BSTArray<BGSInstanceNamingRules::RuleData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const BGSInstanceNamingRules::RuleData& rItem : *this)
        {
            arDestArray[uiIndex++] = rItem;
        }
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BGSInstanceNamingRules::RuleData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const BGSInstanceNamingRules::RuleData& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                {
                    arDestArray[uiIndex++] = rItem;
                }
                else
                {
                    arDestArray.Add(rItem);
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402d4900

// @f4 0x1402d4c60
// BSTArray<BGSInstanceNamingRules::RuleData,BSTArrayHeapAllocator>::ForEach<<lambda_eec7ad35124284c478f03556ad053f99> >   bstarray.h:700
namespace f4m_1402d4c70 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t lambda_eec7ad35_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_5(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_5(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_eec7ad35_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402d4c70

// @f4 0x1402d4cd0
// TESDataHandler::ForEachFormOfType<<lambda_24a47a5a9de3211060debabf5c36fa47> >   tesdatahandler.h:413
namespace f4m_1402d4ce0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_24a47a5a_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_24a47a5a_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1402d4ce0

// @f4 0x1402d4d40
// BGSKeywordForm::ForEachKeyword<<lambda_58078e5e59719004ea5cd80b37c8b5b2> >   bgskeywordform.h:81
namespace f4m_1402d4d50 {
// The game's shared instance-name buffer cursor.  src: PC_PDB_2019 0x1402d4d50
extern char* BGSInstanceNamingRulesUtils_pCurrentTarget;

// A keyword's editor string, reached through the keyword's vftable.
// src: PC_PDB_2019 0x1402d4d50
class BGSKeyword
{
public:
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void unused15() = 0;
    virtual void unused16() = 0;
    virtual void unused17() = 0;
    virtual void unused18() = 0;
    virtual void unused19() = 0;
    virtual void unused20() = 0;
    virtual void unused21() = 0;
    virtual void unused22() = 0;
    virtual void unused23() = 0;
    virtual void unused24() = 0;
    virtual void unused25() = 0;
    virtual void unused26() = 0;
    virtual void unused27() = 0;
    virtual void unused28() = 0;
    virtual void unused29() = 0;
    virtual void unused30() = 0;
    virtual void unused31() = 0;
    virtual void unused32() = 0;
    virtual void unused33() = 0;
    virtual void unused34() = 0;
    virtual void unused35() = 0;
    virtual void unused36() = 0;
    virtual void unused37() = 0;
    virtual void unused38() = 0;
    virtual void unused39() = 0;
    virtual void unused40() = 0;
    virtual void unused41() = 0;
    virtual void unused42() = 0;
    virtual void unused43() = 0;
    virtual void unused44() = 0;
    virtual void unused45() = 0;
    virtual void unused46() = 0;
    virtual void unused47() = 0;
    virtual void unused48() = 0;
    virtual void unused49() = 0;
    virtual void unused50() = 0;
    virtual void unused51() = 0;
    virtual void unused52() = 0;
    virtual void unused53() = 0;
    virtual void unused54() = 0;
    virtual void unused55() = 0;
    virtual void unused56() = 0;
    virtual uint32_t GetEditorIDLength() const = 0;
    virtual const char* GetEditorID() const = 0;
};

// The callback inlined into ForEachKeyword: append one keyword's editor ID,
// separated by a tab, to the shared name buffer.  src: PC_PDB_2019 0x1402d4d50
struct lambda_58078e5e59719004ea5cd80b37c8b5b2
{
    void operator()(BGSKeyword* keyword) const
    {
        size_t length = keyword->GetEditorIDLength();
        const char* text = keyword->GetEditorID();
        *BGSInstanceNamingRulesUtils_pCurrentTarget = 9;
        ++BGSInstanceNamingRulesUtils_pCurrentTarget;
        if (length == 0)
        {
            length = static_cast<size_t>(-1);
            while (text[++length])
                ;
        }
        memcpy_s(BGSInstanceNamingRulesUtils_pCurrentTarget, length, text, length);
        BGSInstanceNamingRulesUtils_pCurrentTarget += length;
    }
};

// A form that owns keywords.  src: PC_PDB_2019 0x1402d4d50
class BGSKeywordForm
{
public:
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual BGSKeyword* GetFallbackKeyword() const = 0;

    template <class T> void ForEachKeyword(const T& arFunc) const;

    void* reserved08;
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

// src: PC_PDB_2019 0x1402d4d50
template <> void BGSKeywordForm::ForEachKeyword<lambda_58078e5e59719004ea5cd80b37c8b5b2>(const lambda_58078e5e59719004ea5cd80b37c8b5b2& arFunc) const
{
    for (uint32_t i = 0; i < uiNumKeywords; ++i)
        arFunc(pKeywordsA[i]);
    BGSKeyword* fallback = GetFallbackKeyword();
    if (fallback)
        arFunc(fallback);
}
}   // namespace f4m_1402d4d50

// @f4 0x1402d52b0
// BGSInstanceNamingRules::RuleSet::RuleSet
namespace f4m_1402d52c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BGSInstanceNamingRules_RuleSet_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402d52c0

// @f4 0x1402d56c0
// BGSInstanceNamingRules::`scalar deleting destructor'
namespace f4m_1402d56d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct BGSInstanceNamingRules
{
    void BGSInstanceNamingRules_dtor();
    BGSInstanceNamingRules* BGSInstanceNamingRules_scalar_deleting_destructor(uint32_t destructionFlags);
};

BGSInstanceNamingRules* BGSInstanceNamingRules::BGSInstanceNamingRules_scalar_deleting_destructor(uint32_t destructionFlags)
{
    BGSInstanceNamingRules_dtor();
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402d56d0

// @f4 0x1429c0cc0
// `anonymous namespace'::`dynamic initializer for 'sInstNRFactory''   bgsinstancenamingrules.cpp:36
namespace f4m_1429c0cd0 {
extern void* sInstNRFactory_f;
extern void* DAT_142c6d348[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sInstNRFactory();
int atexit_f(void (*apFunc)());

void init_sInstNRFactory()
{
	IFormFactory_RegisterFormFactory(0x93, &sInstNRFactory_f);
	sInstNRFactory_f = DAT_142c6d348;
	atexit_f(destroy_sInstNRFactory);
}
}   // namespace f4m_1429c0cd0

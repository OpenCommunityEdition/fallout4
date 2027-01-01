#include "f4_common.h"
#include <algorithm>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x14278a9f0
// BSScript::UnlinkedTypes::InstructionStream::InstructionStream   bsscriptunlinkedtypes.cpp:459
namespace f4m_14278aa00 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void MemoryManager_AutoScrapBuffer_ctor(void* array, uint64_t count, uint32_t itemSize);

struct Container_14278aa00
{
    void* scrapHeap;              
    uint32_t count;               
    uint32_t unk0c;               
    uint32_t unk10;               
    uint32_t unk14;               
    void* unk18;                  
    void* begin;                  
    void* end;                    
    uint64_t unk30;               
    uint64_t unk38;               
    void* unk40;                  
};

Container_14278aa00* UnlinkedTypes_InstructionStream_ctor(Container_14278aa00* container, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);

    container->scrapHeap = heap;
    container->count = count;
    container->unk0c = 0;
    container->unk10 = 0;
    container->unk14 = 0;

    MemoryManager_AutoScrapBuffer_ctor(&container->unk18, (uint64_t)count * 12, 8);

    void* data = container->unk18;
    container->begin = data;
    container->end = data;
    container->unk38 = 0;
    container->unk30 = 0;
    container->unk40 = &container->unk30;

    return container;
}
}   // namespace f4m_14278aa00

// @f4 0x14278aa90
// BSScript::UnlinkedTypes::InstructionStream::InstructionStream   bsscriptunlinkedtypes.cpp:479
namespace f4m_14278aaa0 {
class ScrapHeap;

struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

struct SourceEntry14278aaa0
{
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
    uint32_t unk08;
};

struct SourceArray14278aaa0
{
    SourceEntry14278aaa0* data;
    uint64_t unk08;
    uint32_t count;
};

struct Node14278aaa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct ResultObject14278aaa0
{
    ScrapHeap* heap;
    uint32_t count;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    SourceEntry14278aaa0* buffer;
    SourceEntry14278aaa0* begin;
    SourceEntry14278aaa0* current;
    Node14278aaa0 node;
    void* head;
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_AutoScrapBuffer_ctor(SourceEntry14278aaa0** buffer, uint64_t size, uint32_t alignment);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void UnlinkedTypes_InstructionStream_AddArgument(ResultObject14278aaa0* object, const SourceEntry14278aaa0* entry);
}

// src: PC_PDB_2019 0x14278aaa0
ResultObject14278aaa0* UnlinkedTypes_InstructionStream_ctor_2(ResultObject14278aaa0* result,
                                     const SourceArray14278aaa0* first,
                                     const SourceArray14278aaa0* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    result->heap = heap;
    result->count = first->count;
    result->unk0c = 0;
    result->unk10 = 0;
    result->unk14 = 0;

    uint64_t size = (uint64_t)first->count * 12;
    MemoryManager_AutoScrapBuffer_ctor(&result->buffer, size, 8);

    SourceEntry14278aaa0* buffer = result->buffer;
    result->begin = buffer;
    result->current = buffer;
    result->node.unk00 = 0;
    result->node.unk08 = 0;
    result->head = &result->node;

    for (uint32_t i = 0; i < first->count; ++i) {
        const SourceEntry14278aaa0* src = &first->data[i];
        SourceEntry14278aaa0* dst = result->current;
        dst->unk00 = src->unk00;
        dst->unk04 = src->unk04;
        dst->unk08 = src->unk08;
        ++result->current;
    }

    for (uint32_t j = 0; j < second->count; ++j)
        UnlinkedTypes_InstructionStream_AddArgument(result, &second->data[j]);

    return result;
}
}   // namespace f4m_14278aaa0

// @f4 0x14278ac90
// BSScript::UnlinkedTypes::InstructionStream::Swap   bsscriptunlinkedtypes.cpp:511
namespace f4m_14278aca0 {
namespace BSScript
{
namespace UnlinkedTypes
{
struct InstructionStream
{
	void* pScrapHeap;
	unsigned int uiNumInstructions;
	unsigned int uiNumArguments;
	unsigned int uiLocalVarBitCount;
	unsigned int uiMemberVarBitCount;
	unsigned __int64 ScrapBuffer;
	void* pBaseIntruction;
	void* pCurrentInstruction;
	void* pHead;
	void* pCurrent;
	void* ppTail;

	void Swap(InstructionStream& arOther);
};
}
}

template<class T> inline void SwapValues(T& a, T& b)
{
	T t = a;
	a = b;
	b = t;
}

// src: PC_PDB_2019 0x14278aca0
void BSScript::UnlinkedTypes::InstructionStream::Swap(InstructionStream& arOther)
{
	SwapValues(arOther.pScrapHeap, pScrapHeap);
	SwapValues(arOther.uiNumInstructions, uiNumInstructions);
	SwapValues(arOther.uiNumArguments, uiNumArguments);
	SwapValues(arOther.ScrapBuffer, ScrapBuffer);
	SwapValues(arOther.pBaseIntruction, pBaseIntruction);
	SwapValues(arOther.pCurrentInstruction, pCurrentInstruction);
	SwapValues(arOther.pHead, pHead);
	SwapValues(arOther.pCurrent, pCurrent);
	SwapValues(arOther.ppTail, ppTail);
}
}   // namespace f4m_14278aca0

// @f4 0x14278ad30
// BSScript::UnlinkedTypes::InstructionStream::Clear   bsscriptunlinkedtypes.cpp:525
namespace f4m_14278ad40 {
// src: PC_PDB_2019 0x14278ad40

extern "C" __declspec(thread) unsigned int etMemContextS;

extern "C" {
    extern char   DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_AutoScrapBuffer_ctor(void* output, size_t count, size_t itemSize);
    void* MemoryManager_GetThreadScrapHeap(void* self);
    void UnlinkedTypes_InstructionStream_dtor(void* self);
}

namespace BSScript {
namespace UnlinkedTypes {

struct ArgumentSeqElem;

class InstructionStream {
public:
    void Clear() throw();

    void*       pScrapHeap;
    uint32_t    uiNumInstructions;
    uint32_t    uiNumArguments;
    uint32_t    uiLocalVarBitCount;
    uint32_t    uiMemberVarBitCount;
    void*       ScrapBuffer;
    void*       pBaseIntruction;
    void*       pCurrentInstruction;
    ArgumentSeqElem* pHead;
    ArgumentSeqElem* pCurrent;
    ArgumentSeqElem** ppTail;
};

} // namespace UnlinkedTypes
} // namespace BSScript

struct TlsGuard {
    unsigned int prev;
    TlsGuard() throw() { prev = etMemContextS; etMemContextS = 0x15; }
    ~TlsGuard() throw() { etMemContextS = prev; }
};

void BSScript::UnlinkedTypes::InstructionStream::Clear() throw()
{
    TlsGuard guard;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    BSScript::UnlinkedTypes::InstructionStream emptyToBeDestructed;
    emptyToBeDestructed.pScrapHeap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    emptyToBeDestructed.uiNumInstructions = 0;
    emptyToBeDestructed.uiNumArguments = 0;
    emptyToBeDestructed.uiLocalVarBitCount = 0;
    emptyToBeDestructed.uiMemberVarBitCount = 0;
    MemoryManager_AutoScrapBuffer_ctor(&emptyToBeDestructed.ScrapBuffer, 0, 8);
    emptyToBeDestructed.pBaseIntruction = emptyToBeDestructed.ScrapBuffer;
    emptyToBeDestructed.pCurrentInstruction = emptyToBeDestructed.ScrapBuffer;
    emptyToBeDestructed.pHead = 0;
    emptyToBeDestructed.pCurrent = 0;
    emptyToBeDestructed.ppTail = &emptyToBeDestructed.pHead;

    std::swap(emptyToBeDestructed.pScrapHeap, pScrapHeap);
    std::swap(emptyToBeDestructed.uiNumInstructions, uiNumInstructions);
    std::swap(emptyToBeDestructed.uiNumArguments, uiNumArguments);
    std::swap(emptyToBeDestructed.ScrapBuffer, ScrapBuffer);
    std::swap(emptyToBeDestructed.pBaseIntruction, pBaseIntruction);
    std::swap(emptyToBeDestructed.pCurrentInstruction, pCurrentInstruction);
    std::swap(emptyToBeDestructed.pHead, pHead);
    std::swap(emptyToBeDestructed.pCurrent, pCurrent);
    std::swap(emptyToBeDestructed.ppTail, ppTail);

    UnlinkedTypes_InstructionStream_dtor(&emptyToBeDestructed);
}
}   // namespace f4m_14278ad40

// @f4 0x14278ae60
// BSScript::UnlinkedTypes::InstructionStream::LookupVariables   bsscriptunlinkedtypes.cpp:547
namespace f4m_14278ae70 {
namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString() throw(); // Q14: The caller has no exception frame.
    ~BSFixedString() throw(); // Q14: The caller has no exception frame.

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed) throw(); // Q14: The caller has no exception frame.
}

// src: reasoned scatter-table layout and chained lookup
template <class Key, class Value>
class BSTScrapHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.pData), 0);

        const Entry* entry = FindEntry(key, crc);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindEntry(const Key& key, unsigned int crc) const
    {
        const Entry* match = nullptr;
        const Entry* entry = pEntries ? &pEntries[(uiCapacity - 1) & crc] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pEnd);
        }
        return match;
    }

    uint64_t tablePolicy;
    unsigned int uiGrowthCount;
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    const Entry* pEnd;
    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

namespace BSScript {

// src: RTTI identifies the cached diagnostic specialization.
struct CachedErrorMessageVTable;
extern const CachedErrorMessageVTable DAT_143082708;

class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message) throw();

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    explicit ICachedErrorMessage(const CachedErrorMessageVTable& dispatch)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pDispatch = &dispatch;
    }
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

private:
    const CachedErrorMessageVTable* pDispatch;
};

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };

    template <class Formatter>
    void PostError(const Formatter& formatter, Severity severity);

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw(); // Q14: The caller has no exception frame.
};

namespace Internal {

// src: PC_PDB_2019 0x14278ae70
class VDescTable {
public:
    struct Entry;
    Entry* pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
};

// src: PC_PDB_2019 0x1427943f0
class StackIndexMap {
public:
    bool GetIndex(const VDescTable& desc, const BSFixedString& name, unsigned int& index) const throw(); // Q14: The caller has no exception frame.
};

// src: RTTI
template <class Formatter>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    // Q14: Use the original diagnostic specialization for dispatch.
    explicit CachedErrorMessageImpl(const Formatter& formatter)
        : ICachedErrorMessage(DAT_143082708), formatter(formatter)
    {}

private:
    const Formatter& formatter;
    BSFixedString message;
};

} // namespace Internal

template <class Formatter>
inline void ErrorLogger::PostError(const Formatter& formatter, Severity severity)
{
    Internal::CachedErrorMessageImpl<Formatter> message(formatter);
    PostCachedError(message, severity);
}

namespace ByteCode {

// src: reasoned argument kinds and packed payload layout
#pragma pack(push, 4)
class Argument {
public:
    enum Kind {
        kVariable = 1,
        kString = 2,
        kTypeName = 8
    };

    ~Argument()
    {
        if (kind == kVariable || kind == kString || kind == kTypeName)
            reinterpret_cast<BSFixedString&>(payload).~BSFixedString();
    }

    void Swap(Argument& other) throw(); // Q14: The caller has no exception frame.
    void GetVarName(BSFixedString& name) const throw(); // Q14: The caller has no exception frame.

    Kind kind;
    union Payload {
        BSStringPool::Entry* pName;
        uint64_t data;
    } payload;
};
#pragma pack(pop)

class PackedInstructionStream {
public:
    struct InstructionInfo;
};

// src: PC_PDB_2019 identifies the argument factories
Argument ByteCode_Argument_CreateLocalVariable(unsigned int index) throw(); // Q14: The caller has no exception frame.
Argument ByteCode_Argument_CreateMemberVariable(unsigned int index) throw(); // Q14: The caller has no exception frame.

} // namespace ByteCode

namespace UnlinkedTypes {

// src: PC_PDB_2019 0x14278ae70
class InstructionStream {
public:
    void LookupVariables(const Internal::VDescTable& arLocalDesc,
                         const Internal::StackIndexMap& arLocalMap,
                         const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup,
                         ErrorLogger& arErrorLogger, const BSFixedString& asTypeName,
                         const BSFixedString& asFunctionName);

private:
    // src: reasoned argument block layout
    struct ArgumentSeqElem {
        ScrapHeap* pHeap;
        ArgumentSeqElem* pNext;
        unsigned int uiSize;
        ByteCode::Argument* pArguments;
    };

    ScrapHeap* pScrapHeap;
    unsigned int uiNumInstructions;
    unsigned int uiNumArguments;
    unsigned int uiLocalVarBitCount;
    unsigned int uiMemberVarBitCount;
    MemoryManager::AutoScrapBuffer ScrapBuffer;
    ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;
    ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;
    ArgumentSeqElem* pHead;
    ArgumentSeqElem* pCurrent;
    ArgumentSeqElem** ppTail;
};

} // namespace UnlinkedTypes
} // namespace BSScript

// src: reasoned captures for the executable's missing-variable diagnostic
struct MissingVariableFormatter {
    const BSFixedString& name;
    const BSFixedString& type;
    const BSFixedString& function;
};

extern const BSFixedString sStateVarNameC_f; // src: PC_PDB_2019 state variable name
extern const BSFixedString sSelfVarNameC_f; // src: PC_PDB_2019 self variable name

// src: PC_PDB_2019 0x14278ae70
void BSScript::UnlinkedTypes::InstructionStream::LookupVariables(
    const Internal::VDescTable& arLocalDesc, const Internal::StackIndexMap& arLocalMap,
    const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup,
    ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName)
{
    ArgumentSeqElem* block = pHead;
    unsigned int maxLocalIndex = 0;
    unsigned int maxMemberIndex = 0;

    for (; block; block = block->pNext) {
        for (unsigned int index = 0; index < block->uiSize; ++index) {
            ByteCode::Argument& argument = block->pArguments[index];
            if (argument.kind != ByteCode::Argument::kVariable)
                continue;

            BSFixedString svarName;
            argument.GetVarName(svarName);

            if (svarName == sSelfVarNameC_f) {
                argument.Swap(ByteCode::ByteCode_Argument_CreateMemberVariable(0));
            } else if (svarName == sStateVarNameC_f) {
                argument.Swap(ByteCode::ByteCode_Argument_CreateMemberVariable(1));
            } else {
                unsigned int uistackIndex = 0;
                unsigned int memberIndex;
                if (arLocalMap.GetIndex(arLocalDesc, svarName, uistackIndex)) {
                    maxLocalIndex = maxLocalIndex > uistackIndex ? maxLocalIndex : uistackIndex;
                    argument.Swap(ByteCode::ByteCode_Argument_CreateLocalVariable(uistackIndex));
                } else if (apMemberVariableLookup && apMemberVariableLookup->GetAt(svarName, memberIndex)) {
                    memberIndex += 2;
                    maxMemberIndex = maxMemberIndex > memberIndex ? maxMemberIndex : memberIndex;
                    argument.Swap(ByteCode::ByteCode_Argument_CreateMemberVariable(memberIndex));
                } else {
                    const MissingVariableFormatter formatter = {svarName, asTypeName, asFunctionName};
                    arErrorLogger.PostError(formatter, ErrorLogger::kError);
                }
            }
        }
    }

    uiLocalVarBitCount = 0;
    uiMemberVarBitCount = 0;
    if (arLocalDesc.usTotalEntries != 0) {
        const unsigned int count = maxLocalIndex + 1;
        unsigned int bits = 0;
        do {
            ++bits;
        } while ((1u << bits) < count);
        uiLocalVarBitCount = bits;
    }
    if (apMemberVariableLookup) {
        const unsigned int count = maxMemberIndex + 1;
        unsigned int bits = 0;
        do {
            ++bits;
        } while ((1u << bits) < count);
        uiMemberVarBitCount = bits;
    }
}
}   // namespace f4m_14278ae70

// @f4 0x14278b1a0
// BSScript::UnlinkedTypes::InstructionStream::UnpackVariableIndices   bsscriptunlinkedtypes.cpp:650
namespace f4m_14278b1b0 {
// BSScript::UnpackVariableIndices (0x14278b1b0): walks the instruction stream's argument lists and rewrites each
// identifier argument naming a member or local variable into its index literal; posts a cached error when a name
// resolves to neither.
// Q14: the two CachedErrorMessageImpl<lambda_...> vtables (0x143082720 for the member-variable error, 0x143082738
// for the local-variable error) cannot bind by name (VC2012 lambda hashes depend on the source path), so a novtable
// stand-in installs extern DAT_<vtable> as the vptr, as in the 0x14279b790 draft (user OK 2026-12-03).

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* asString) throw();
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString() throw();
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    const char* pData;
};

template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };
    void BSScript_ErrorLogger_PostCachedError(const class ICachedErrorMessage& arMsg, Severity aeSeverity) throw();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& aFunctor) : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const;

    const T& m_functor;
    BSFixedString m_msg;
};

class VDescTable {
public:
    struct Entry {
        BSFixedString name;
        uint64_t type;
    };
    Entry* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

namespace ByteCode {
#pragma pack(push, 4)
class Argument {
public:
    ~Argument() throw()
    {
        if (type == 1 || type == 2 || type == 8)
            reinterpret_cast<BSFixedString*>(&value)->~BSFixedString();
    }
    void Swap(Argument& arOther) throw();
    void ByteCode_Argument_GetMemberVarIndex(uint32_t& auiIndex) const throw();
    void ByteCode_Argument_GetLocalVarIndex(uint32_t& auiIndex) const throw();
    static Argument ByteCode_Argument_CreateVariable(const BSFixedString& asString) throw();

    uint32_t type;
    uint64_t value;
};
#pragma pack(pop)
}

namespace UnlinkedTypes {
class InstructionStream {
public:
    struct ArgumentSeqElem {
        void* unk00;
        ArgumentSeqElem* pNext;
        uint32_t uiCount;
        ByteCode::Argument* pArgs;
    };

    void UnpackVariableIndices(const Internal::VDescTable& arLocalDesc, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName);

    uint8_t unk00[0x30];
    ArgumentSeqElem* pHead;
};
}
}

namespace {
extern const void* const DAT_143082720[];   // CachedErrorMessageImpl<lambda> vtable (MemberVarError's)
extern const void* const DAT_143082738[];   // CachedErrorMessageImpl<lambda_2941130b797500212f7c3f53a9c0c1a2> vtable
struct MemberVarError { uint32_t& idx; const BSFixedString& type; const BSFixedString& func; static const void* const* Vtable() { return DAT_143082720; } };
struct LocalVarError { uint32_t& idx; const BSFixedString& type; const BSFixedString& func; static const void* const* Vtable() { return DAT_143082738; } };
}
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BSFixedString sStateVarNameC_f;
extern BSFixedString sSelfVarNameC_f;

// src: PC_PDB_2019 0x14278b1b0
void BSScript::UnlinkedTypes::InstructionStream::UnpackVariableIndices(const Internal::VDescTable& arLocalDesc, const BSScrapArray<BSFixedString>* apReverseMemberVariableLookup, ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName)
{
    for (ArgumentSeqElem* pElem = pHead; pElem; pElem = pElem->pNext) {
        for (uint32_t i = 0; i < pElem->uiCount; ++i) {
            ByteCode::Argument& arg = pElem->pArgs[i];
            if (arg.type == 7 && apReverseMemberVariableLookup) {
                bool bDone = false;
                uint32_t uiIndex = 0;
                arg.ByteCode_Argument_GetMemberVarIndex(uiIndex);
                if (uiIndex == 0) {
                    arg.Swap(ByteCode::Argument::ByteCode_Argument_CreateVariable(sSelfVarNameC_f));
                } else if (uiIndex == 1) {
                    arg.Swap(ByteCode::Argument::ByteCode_Argument_CreateVariable(sStateVarNameC_f));
                } else {
                    if (uiIndex >= 2 && uiIndex - 2 < apReverseMemberVariableLookup->size) {
                        BSFixedString svarName((*apReverseMemberVariableLookup)[uiIndex - 2]);
                        if (svarName != BSShaderDataEmptyPath()) {
                            arg.Swap(ByteCode::Argument::ByteCode_Argument_CreateVariable(svarName));
                            bDone = true;
                        }
                    }
                    if (!bDone) {
                        const MemberVarError f = { uiIndex, asTypeName, asFunctionName };
                        Internal::CachedErrorMessageImpl<MemberVarError> msg(f);
                        arErrorLogger.BSScript_ErrorLogger_PostCachedError(msg, ErrorLogger::kError);
                    }
                }
            } else if (arg.type == 6) {
                uint32_t uiIndex = 0;
                arg.ByteCode_Argument_GetLocalVarIndex(uiIndex);
                if (uiIndex < arLocalDesc.usTotalEntries) {
                    const Internal::VDescTable::Entry& kEntry = arLocalDesc.pEntries[uiIndex];
                    arg.Swap(ByteCode::Argument::ByteCode_Argument_CreateVariable(kEntry.name));
                } else {
                    const LocalVarError f = { uiIndex, asTypeName, asFunctionName };
                    Internal::CachedErrorMessageImpl<LocalVarError> msg(f);
                    arErrorLogger.BSScript_ErrorLogger_PostCachedError(msg, ErrorLogger::kError);
                }
            }
        }
    }
}
}   // namespace f4m_14278b1b0

// @f4 0x14278bc90
// BSScript::UnlinkedTypes::InstructionStream::UnpackStream   bsscriptunlinkedtypes.cpp:876
namespace f4m_14278bca0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_1438c29c4;
extern uint8_t DAT_143082168;
extern uint8_t DAT_143082148;

struct ScrapHeap_14278bca0;

extern ScrapHeap_14278bca0* MemoryManager_GetThreadScrapHeap(void* manager);
extern void MemoryManager_UpdateInitState(void* allocator, int* state);
extern void ByteCode_PackedInstructionStream_ForEachInstruction(void* packed, void* functor);
extern void UnlinkedTypes_InstructionBuilder_RevertAllArguments(void* instruction);
extern void BSTArray_dtor(void* array);
extern void ScrapHeap_Deallocate(void* heap, void* instruction);
extern void PackedInstructionStream_InstructionFunctor_dtor(void* functor);
extern void BSTScatterTableBase_dtor(void* table);

struct InstructionFunctor_14278bca0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ScatterTable_14278bca0 {
    uint32_t unk00;              
    uint32_t field04;            
    uint32_t field08;            
    uint32_t field0c;            
    void* allocator;             
};

static inline void SwapScatterTables_14278bca0(ScatterTable_14278bca0& first, ScatterTable_14278bca0& second)
{
    uint32_t count = first.field04;
    first.field04 = second.field04;
    second.field04 = count;
    count = first.field08;
    first.field08 = second.field08;
    second.field08 = count;
    count = first.field0c;
    first.field0c = second.field0c;
    second.field0c = count;
    void* allocator = first.allocator;
    first.allocator = second.allocator;
    second.allocator = allocator;
}

struct OffsetMapHolder_14278bca0 {
    uint64_t unk00;                        
    ScatterTable_14278bca0 offsetMap;      
    ScrapHeap_14278bca0* scrapHeap;        
    uint64_t unk28;                        
};

struct BuildInstructionOffsetMapFunctor_14278bca0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    ScatterTable_14278bca0 offsetMap;      
    ScrapHeap_14278bca0* scrapHeap;        
    uint64_t unk38;                        
};

struct InstructionData_14278bca0 {
    uint32_t count;      
    uint16_t field04;    
    uint16_t unk06;      
};

struct GeneratedInstruction_14278bca0 {
    uint64_t unk00;                        
    uint32_t count;                        
    uint16_t field0c;                      
    uint16_t unk0e;                        
    InstructionData_14278bca0* data;       
    uint8_t flag;                          
    uint8_t unk19;                         
    uint16_t unk1a;                        
    uint32_t unk1c;                        
    BSTArrayHeapAllocator argsAllocator;   
    BSTArrayBase argsBase;                 
};

struct UnpackInstructionsFunctor_14278bca0 {
    void* vtable;
    void* stream;
    OffsetMapHolder_14278bca0* holder;             
    uint32_t field18;                              
    uint32_t unk1c;                                
    ScrapHeap_14278bca0* scrapHeap;                
    GeneratedInstruction_14278bca0* instruction;   
    uint64_t unk30;                                
    uint64_t unk38;                                
};

struct InstructionStream_14278bca0 {
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
};

struct PackedStream_14278bca0 {
    uint8_t unk00;       
    uint8_t unk01;       
    uint8_t unk02;       
    uint8_t unk03;       
    uint8_t unk04;       
    uint8_t unk05;       
    uint8_t unk06;       
    uint8_t unk07;       
};

void UnlinkedTypes_InstructionStream_UnpackStream(InstructionStream_14278bca0* stream, PackedStream_14278bca0* packed)
{
    BuildInstructionOffsetMapFunctor_14278bca0 offsetFunctor;
    offsetFunctor.vtable = &DAT_143082148;
    offsetFunctor.unk08 = 0;
    offsetFunctor.offsetMap.field04 = 0;
    offsetFunctor.offsetMap.field08 = 0;
    offsetFunctor.offsetMap.field0c = 0;
    offsetFunctor.offsetMap.allocator = &DAT_1438c29c4;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    offsetFunctor.scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    offsetFunctor.unk38 = 0;

    ByteCode_PackedInstructionStream_ForEachInstruction(packed, &offsetFunctor);

    OffsetMapHolder_14278bca0 holder;
    holder.offsetMap.field04 = 0;
    holder.offsetMap.field08 = 0;
    holder.offsetMap.field0c = 0;
    holder.offsetMap.allocator = &DAT_1438c29c4;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    holder.scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);

    SwapScatterTables_14278bca0(holder.offsetMap, offsetFunctor.offsetMap);

    UnpackInstructionsFunctor_14278bca0 unpackFunctor;
    unpackFunctor.stream = stream;
    holder.unk28 = offsetFunctor.unk38;
    unpackFunctor.holder = &holder;
    unpackFunctor.field18 = stream->unk08;
    offsetFunctor.unk38 = 0;
    unpackFunctor.vtable = &DAT_143082168;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    unpackFunctor.scrapHeap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    unpackFunctor.instruction = 0;
    unpackFunctor.unk30 = 0;
    unpackFunctor.unk38 = 0;

    ByteCode_PackedInstructionStream_ForEachInstruction(packed, &unpackFunctor);

    stream->unk10 = packed->unk06;
    stream->unk14 = packed->unk07;
    unpackFunctor.vtable = &DAT_143082168;

    if (unpackFunctor.scrapHeap != 0 && unpackFunctor.instruction != 0)
    {
        GeneratedInstruction_14278bca0* instruction = unpackFunctor.instruction;
        if (instruction->flag == 0)
        {
            instruction->count = 0;
            UnlinkedTypes_InstructionBuilder_RevertAllArguments(instruction);
        }
        instruction->data->count = instruction->count;
        instruction->data->field04 = instruction->field0c;
        BSTArray_dtor(&instruction->argsAllocator);
        ScrapHeap_Deallocate(unpackFunctor.scrapHeap, unpackFunctor.instruction);
        unpackFunctor.instruction = 0;
    }

    PackedInstructionStream_InstructionFunctor_dtor(&unpackFunctor);
    BSTScatterTableBase_dtor(&holder.offsetMap);
    BSTScatterTableBase_dtor(&offsetFunctor.offsetMap);
    PackedInstructionStream_InstructionFunctor_dtor(&offsetFunctor);
}
}   // namespace f4m_14278bca0

// @f4 0x14278bec0
// BSScript::UnlinkedTypes::InstructionStream::ForEachInstruction   bsscriptunlinkedtypes.cpp:906
namespace f4m_14278bed0 {
namespace BSScript {
namespace ByteCode {

// One instruction argument (12 bytes).
struct Argument {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

class PackedInstructionStream {
public:
    // One opcode with its argument count (12 bytes).
    struct InstructionInfo {
        uint32_t opcode;
        uint16_t argCount;
        uint16_t unk06;
        uint32_t unk08;
    };
};

}  // namespace ByteCode

namespace UnlinkedTypes {

class InstructionStream {
public:

    // A block of arguments in the chained argument storage.
    struct ArgumentBlock {
        uint64_t unk00;
        ArgumentBlock* next;
        uint32_t count;
        uint32_t unk14;
        ByteCode::Argument* arguments;
    };

    class InstructionFunctor {
    public:
        virtual ~InstructionFunctor();
        virtual uint32_t VisitArgument(const ByteCode::Argument& argument) = 0;
        virtual uint32_t VisitInstruction(uint32_t opcode, uint16_t argCount) = 0;
    };

    void ForEachInstruction(InstructionFunctor& functor) const;

    uint64_t unk00;
    uint32_t instructionCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ByteCode::PackedInstructionStream::InstructionInfo* instructions;
    uint64_t unk28;
    ArgumentBlock* firstArgumentBlock;
};

// src: PC_PDB_2019 0x14278bed0
void InstructionStream::ForEachInstruction(InstructionFunctor& functor) const
{
    ArgumentBlock* block = firstArgumentBlock;
    uint32_t argIndex = 0;
    bool stop = false;
    for (uint32_t i = 0; i < instructionCount && !stop; ++i) {
        const ByteCode::PackedInstructionStream::InstructionInfo& info = instructions[i];
        stop = functor.VisitInstruction(info.opcode, info.argCount) == 0;
        if (!stop) {
            bool stopArgs = false;
            for (uint32_t a = 0; a < info.argCount; ++a) {
                if (!stopArgs) {
                    stopArgs = functor.VisitArgument(block->arguments[argIndex]) == 0;
                }
                ++argIndex;
                if (argIndex >= block->count) {
                    block = block->next;
                    argIndex = 0;
                }
            }
        }
    }
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace f4m_14278bed0

// @f4 0x14278bfc0
// BSScript::UnlinkedTypes::InstructionStream::AddToStringTable   bsscriptunlinkedtypes.cpp:897
namespace f4m_14278bfd0 {
extern void* DAT_143082188[];

// Reasoned: BSScript::UnlinkedTypes CollectStringsFunctor: vtable plus the captured string set.
struct FUN_14278bfd0_Functor
{
    void** vtable;  // 0x00
    void*  strings; // 0x08
};

struct FUN_14278bfd0_Types;
void UnlinkedTypes_InstructionStream_ForEachInstruction(FUN_14278bfd0_Types* types, FUN_14278bfd0_Functor* functor);

// Reasoned: collects the strings of the types into the set.
struct FUN_14278bfd0_Types
{
    void UnlinkedTypes_InstructionStream_AddToStringTable(void* strings);
};

void FUN_14278bfd0_Types::UnlinkedTypes_InstructionStream_AddToStringTable(void* strings)
{
    FUN_14278bfd0_Functor functor;
    functor.vtable = DAT_143082188;
    functor.strings = strings;
    UnlinkedTypes_InstructionStream_ForEachInstruction(this, &functor);
}
}   // namespace f4m_14278bfd0

// @f4 0x14278bff0
// BSScript::UnlinkedTypes::InstructionStream::WriteToStorage   bsscriptunlinkedtypes.cpp:938
namespace f4m_14278c000 {
extern "C" void* DAT_143082128;
extern "C" void UnlinkedTypes_InstructionStream_ForEachInstruction(void* self, void* functor);

struct WriteInstructionsFunctor_14278c000 {
    void* vtable;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern "C" uint8_t UnlinkedTypes_InstructionStream_WriteToStorage(void* self, void* a2, void* a3)
{
    WriteInstructionsFunctor_14278c000 functor;
    functor.vtable = &DAT_143082128;
    functor.unk08 = a2;
    functor.unk10 = a3;
    functor.unk18 = 0;
    functor.unk20 = 0;
    functor.unk24 = 1;
    UnlinkedTypes_InstructionStream_ForEachInstruction(self, &functor);
    return functor.unk24;
}
}   // namespace f4m_14278c000

// @f4 0x14278c7f0
// BSScript::UnlinkedTypes::InstructionStream::AddArgument   bsscriptunlinkedtypes.cpp:1202
namespace f4m_14278c800 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14278c800
{
    explicit ScopedMemoryContext_14278c800(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14278c800() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment) throw();
};

namespace BSScript {

namespace ByteCode {
class Argument
{
public:
    Argument(const Argument& arOther) throw();

    uint32_t kType;             // 0x00
    char cValBuffer[8];         // 0x04
};
}

namespace UnlinkedTypes {

class InstructionStream
{
public:
    struct ArgumentSeqElem
    {
        ArgumentSeqElem* pPrev;                 // 0x00
        ArgumentSeqElem* pNext;                 // 0x08
        uint32_t uiCount;                       // 0x10
        ByteCode::Argument* pArguments;         // 0x18
        char storage[32 * sizeof(ByteCode::Argument)];  // 0x20
    };

    void AddArgument(const ByteCode::Argument& arArgument);

    ScrapHeap* pScrapHeap;                      // 0x00
    uint32_t uiNumInstructions;                 // 0x08
    uint32_t uiNumArguments;                    // 0x0c
    char pad10[0x30 - 0x10];
    ArgumentSeqElem* pHead;                     // 0x30
    ArgumentSeqElem* pCurrent;                  // 0x38
    ArgumentSeqElem** ppTail;                   // 0x40
};

// src: PC_PDB_2019 0x14278c800
void InstructionStream::AddArgument(const ByteCode::Argument& arArgument)
{
    ScopedMemoryContext_14278c800 scope(0x15);
    if (!pCurrent || pCurrent->uiCount == 32)
    {
        ArgumentSeqElem* elem = (ArgumentSeqElem*)pScrapHeap->Allocate(sizeof(ArgumentSeqElem), 8);
        elem->pNext = 0;
        elem->pArguments = (ByteCode::Argument*)elem->storage;
        elem->uiCount = 0;
        elem->pPrev = pCurrent;
        *ppTail = elem;
        ppTail = &elem->pNext;
        pCurrent = elem;
    }
    if (!pHead)
        pHead = pCurrent;
    ArgumentSeqElem* current = pCurrent;
    new (&current->pArguments[current->uiCount++]) ByteCode::Argument(arArgument);
    ++uiNumArguments;
}

}
}
}   // namespace f4m_14278c800

// @f4 0x14278c8e0
// BSScript::UnlinkedTypes::InstructionBuilder::InstructionBuilder   bsscriptunlinkedtypes.cpp:1234
namespace f4m_14278c8f0 {
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

namespace BSScript
{
    namespace ByteCode
    {
        // src: PC_PDB_2019 0x14278c8f0
        enum Opcode
        {
        };

        struct InstructionInfo_14278c8f0
        {
            char pad00[12];
        };
    }

    namespace UnlinkedTypes
    {
        // src: PC_PDB_2019 BSScript::UnlinkedTypes::InstructionStream
        class InstructionStream
        {
        public:
            char pad00[0x28];
            ByteCode::InstructionInfo_14278c8f0* pCurrentInstruction;
        };

        struct ArgumentArray_14278c8f0
        {
            ArgumentArray_14278c8f0()
            {
                BSTArrayHeapAllocator_ctor(&allocator);
                BSTArrayBase_ctor(&base);
            }

            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;
        };

        // src: PC_PDB_2019 BSScript::UnlinkedTypes::InstructionBuilder
        class InstructionBuilder
        {
        public:
            InstructionBuilder(InstructionStream& arBuilder, ByteCode::Opcode aeOpcode);

            InstructionStream& rBuilder;
            ByteCode::Opcode eOpcode;
            unsigned int uiNumArguments;
            ByteCode::InstructionInfo_14278c8f0* pInstruction;
            bool bAllArgsValid;
            ArgumentArray_14278c8f0 AllArgumentsA;
        };

        // src: PC_PDB_2019 0x14278c8f0
        InstructionBuilder::InstructionBuilder(InstructionStream& arBuilder, ByteCode::Opcode aeOpcode)
            : rBuilder(arBuilder), eOpcode(aeOpcode), uiNumArguments(0), pInstruction(0), bAllArgsValid(true)
        {
            pInstruction = rBuilder.pCurrentInstruction++;
        }
    }
}
}   // namespace f4m_14278c8f0

// @f4 0x14278c940
// BSScript::UnlinkedTypes::InstructionBuilder::~InstructionBuilder   bsscriptunlinkedtypes.cpp:1241
namespace f4m_14278c950 {
struct Out_14278c950 {
    uint32_t a;  // 00
    uint16_t b;  // 04
};
struct Object_14278c950 {
    char pad00[8];
    uint32_t a;           // 08
    uint16_t b;           // 0C
    char pad0e[2];
    Out_14278c950* out;   // 10
    bool ready;           // 18
    char pad19[7];
    char member[8];       // 20
};
void UnlinkedTypes_InstructionBuilder_RevertAllArguments(Object_14278c950* object);
void BSTArray_dtor(void* member);

// Computes the values when not ready (UnlinkedTypes_InstructionBuilder_RevertAllArguments), copies them out, then runs BSTArray_dtor on +0x20.
void UnlinkedTypes_InstructionBuilder_dtor(Object_14278c950* object)
{
    if (!object->ready) {
        object->a = 0;
        UnlinkedTypes_InstructionBuilder_RevertAllArguments(object);
    }
    object->out->a = object->a;
    object->out->b = object->b;
    BSTArray_dtor(object->member);
}
}   // namespace f4m_14278c950

// @f4 0x14278c990
// BSScript::UnlinkedTypes::InstructionBuilder::AddArgument   bsscriptunlinkedtypes.cpp:1258
namespace f4m_14278c9a0 {
struct Object_14278c9a0 {
    void* target;    // 00
    char pad08[4];
    uint32_t count;  // 0C
};
void UnlinkedTypes_InstructionStream_AddArgument(void* target);

// Runs UnlinkedTypes_InstructionStream_AddArgument on the target and counts the call.
void UnlinkedTypes_InstructionBuilder_AddArgument(Object_14278c9a0* object)
{
    UnlinkedTypes_InstructionStream_AddArgument(object->target);
    ++object->count;
}
}   // namespace f4m_14278c9a0

// @f4 0x14278c9b0
// BSScript::UnlinkedTypes::InstructionBuilder::RevertAllArguments   bsscriptunlinkedtypes.cpp:1265
namespace f4m_14278c9c0 {
struct Record
{
    uint32_t type;
    uint32_t payload[2];
};

struct RecordBlock
{
    RecordBlock* previous;
    RecordBlock* next;
    uint32_t count;
    Record* records;
};

struct BlockAllocator;
struct RecordStack
{
    BlockAllocator* allocator;
    uint32_t blockCapacity;
    uint32_t count;
    void* storage;
    void* owner;
    RecordBlock* firstBlock;
    RecordBlock* spareBlocks;
    RecordBlock* activeBlock;
    RecordBlock* lastBlock;
    RecordBlock** appendLink;
};

void ScrapHeap_Deallocate(BlockAllocator* allocator, RecordBlock* block);
void BSFixedString_dtor(uint32_t* payload);

struct RecordScope
{
    RecordStack* stack;
    uint32_t startingCount;
    uint32_t count;
};

void UnlinkedTypes_InstructionBuilder_RevertAllArguments(RecordScope* scope)
{
    RecordBlock* block = scope->stack->lastBlock;
    if (!block)
        return;

    scope->stack->count -= scope->count;
    RecordBlock* exhausted = 0;
    while (scope->count)
    {
        if (exhausted)
        {
            block = exhausted->previous;
            block->next = 0;
            scope->stack->appendLink = &block->next;
            ScrapHeap_Deallocate(scope->stack->allocator, exhausted);
            scope->stack->lastBlock = block;
        }

        uint32_t removeCount = scope->count;
        uint32_t oldCount = block->count;
        if (removeCount >= oldCount)
        {
            exhausted = block;
            removeCount = oldCount;
        }

        Record* record = block->records + (oldCount - 1);
        block->count = oldCount - removeCount;
        scope->count -= removeCount;
        if (removeCount)
        {
            do
            {
                const uint32_t type = record->type;
                --removeCount;
                if (type - 1 <= 1 || type == 8)
                    BSFixedString_dtor(record->payload);
                --record;
            } while (removeCount);
        }
    }
}
}   // namespace f4m_14278c9c0

// @f4 0x14278caa0
// BSScript::UnlinkedTypes::Function::Clear   bsscriptunlinkedtypes.cpp:1312
namespace f4m_14278cab0 {
extern "C" void __cdecl BSScrapArrayAllocator_Deallocate(void* allocator);
extern "C" void __cdecl BSFixedString_ctor(void* str, const char* src);
extern "C" void __cdecl BSFixedString_dtor(void* str);
extern "C" void* __cdecl BSFixedString_op_assign(void* dst, const void* src);
extern "C" void __cdecl UnlinkedTypes_InstructionStream_Clear(void* stream);
extern "C" int __cdecl atexit_f(void(__cdecl* func)());
extern "C" void __cdecl QEmptyString_2_destroy_empty();

extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned DAT_1458d4178;

struct BSFixedString {  // src: PC_PDB_2019 0x14278cab0
    void* pData;        // src: PDB 1.10.155

    BSFixedString(const char* src) { BSFixedString_ctor(this, src); }
    ~BSFixedString() { BSFixedString_dtor(this); }
    BSFixedString& operator=(const BSFixedString& rhs) {
        BSFixedString_op_assign(this, &rhs);
        return *this;
    }

    static const BSFixedString& QEmptyString() {  // src: PDB 1.10.155
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(DAT_1458d4170, reinterpret_cast<const char*>(DAT_142c4bb83));
            atexit_f(QEmptyString_2_destroy_empty);
        }
        return *reinterpret_cast<const BSFixedString*>(DAT_1458d4170);
    }
};

struct BSScrapArrayAllocator {  // src: PDB 1.10.155
    void* pScrapHeap;
    void* pBuffer;
    uint32_t iCapacity;

    void Deallocate() { BSScrapArrayAllocator_Deallocate(this); }
};

template <class T>
struct BSScrapArray : public BSScrapArrayAllocator {  // src: PDB 1.10.155
    uint32_t iSize;

    void Clear() {
        T* p = static_cast<T*>(pBuffer);
        if (p != nullptr) {
            uint32_t count = iSize;
            if (count != 0) {
                uint64_t i = count;
                do {
                    p->~T();
                    ++p;
                } while (--i != 0);
            }
            Deallocate();
            iSize = 0;
        }
    }
};

namespace BSScript {
namespace IFunction {
enum FunctionType {  // src: PC_PDB_2019 0x14278cab0
    kFunctionType_Normal = 0
};
}  // namespace IFunction

namespace UnlinkedTypes {
struct InstructionStream {  // src: PC_PDB_2019 0x14278cab0
    uint8_t pad[0x48];

    void Clear() { UnlinkedTypes_InstructionStream_Clear(this); }
};

class Function {  // src: PC_PDB_2019 0x14278cab0
public:
    BSFixedString sReturnType;
    BSFixedString sDocString;
    bool bNative;
    bool bStatic;
    BSScript::IFunction::FunctionType eFunctionType;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> ArgumentNamesA;
    BSScrapArray<BSFixedString> ArgumentTypesA;
    BSScrapArray<BSFixedString> LocalNamesA;
    BSScrapArray<BSFixedString> LocalTypesA;
    InstructionStream FunctionCode;

    void Clear();
};
}  // namespace UnlinkedTypes
}  // namespace BSScript

extern "C" __declspec(thread) int etMemContextS;  // src: reasoned

namespace {
struct ScopedMemContext {  // src: reasoned
    int saved;
    ScopedMemContext(int ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~ScopedMemContext() { etMemContextS = saved; }
};
}  // namespace

// src: PC_PDB_2019 0x14278cab0
void BSScript::UnlinkedTypes::Function::Clear() {
    ScopedMemContext memContext(21);
    sReturnType = BSFixedString::QEmptyString();
    sDocString = BSFixedString::QEmptyString();
    uiUserFlags = 0;
    ArgumentNamesA.Clear();
    ArgumentTypesA.Clear();
    LocalNamesA.Clear();
    LocalTypesA.Clear();
    bNative = false;
    bStatic = false;
    FunctionCode.Clear();
}
}   // namespace f4m_14278cab0

// @f4 0x14278cc80
// BSScript::UnlinkedTypes::Function::GetArgument   bsscriptunlinkedtypes.cpp:1331
namespace f4m_14278cc90 {
struct FixedString
{
    const char* text;
};

struct FixedStringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
    uint64_t allocationState;
};

void BSFixedString_op_assign(FixedString* output, const FixedString* source);

struct StringPairTable
{
    uint8_t tableState[0x28];
    FixedStringArray keys;
    FixedStringArray values;

    void UnlinkedTypes_Function_GetArgument(uint32_t index, FixedString* key, FixedString* value) const;
};

void StringPairTable::UnlinkedTypes_Function_GetArgument(uint32_t index, FixedString* key, FixedString* value) const
{
    BSFixedString_op_assign(key, &keys.entries[index]);
    BSFixedString_op_assign(value, &values.entries[index]);
}
}   // namespace f4m_14278cc90

// @f4 0x14278cce0
// BSScript::UnlinkedTypes::Function::SetArgument   bsscriptunlinkedtypes.cpp:1342
namespace f4m_14278ccf0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14278ccf0
{
    explicit ScopedMemoryContext_14278ccf0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14278ccf0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSFixedString_op_assign(void* dest, void* value) throw();

struct Holder_14278ccf0
{
    char pad00[0x28];
    char* first;            // 0x28
    char pad30[0x18];
    char* second;           // 0x48

    void UnlinkedTypes_Function_SetArgument(uint32_t index, void* a, void* b);
};

void Holder_14278ccf0::UnlinkedTypes_Function_SetArgument(uint32_t index, void* a, void* b)
{
    ScopedMemoryContext_14278ccf0 scope(0x15);
    BSFixedString_op_assign(first + (uint64_t)index * 8, a);
    BSFixedString_op_assign(second + (uint64_t)index * 8, b);
}
}   // namespace f4m_14278ccf0

// @f4 0x14278cd70
// BSScript::UnlinkedTypes::Function::GetLocal   bsscriptunlinkedtypes.cpp:1353
namespace f4m_14278cd80 {
extern uint64_t BSFixedString_op_assign(uint64_t, uint64_t);

uint64_t UnlinkedTypes_Function_GetLocal(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  BSFixedString_op_assign((uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument1 + 0x68) + (argument2 & 0xffffffff) * 8));
  return BSFixedString_op_assign((uint64_t)(argument4), (uint64_t)(*(int64_t *)(argument1 + 0x88) + (argument2 & 0xffffffff) * 8));
}
}   // namespace f4m_14278cd80

// @f4 0x14278cdd0
// BSScript::UnlinkedTypes::Function::SetLocal   bsscriptunlinkedtypes.cpp:1364
namespace f4m_14278cde0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14278cde0
{
    explicit ScopedMemoryContext_14278cde0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14278cde0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other) throw();

    const char* pData;
};

struct ScrapArray_14278cde0
{
    void* allocator;            // 0x00
    BSFixedString* data;        // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
    char pad18[8];
};

namespace BSScript { namespace UnlinkedTypes {

// src: PC_PDB_2019 0x14278cde0
class Function
{
public:
    void SetLocal(unsigned int auiIndex, const BSFixedString& arsName, const BSFixedString& arsType);

    char pad00[0x60];
    ScrapArray_14278cde0 LocalNamesA;       // 0x60
    ScrapArray_14278cde0 LocalTypesA;       // 0x80
};

void Function::SetLocal(unsigned int auiIndex, const BSFixedString& arsName, const BSFixedString& arsType)
{
    ScopedMemoryContext_14278cde0 scope(0x15);
    LocalNamesA.data[auiIndex] = arsName;
    LocalTypesA.data[auiIndex] = arsType;
}

}}
}   // namespace f4m_14278cde0

// @f4 0x14278ce70
// BSScript::UnlinkedTypes::Function::SignatureMatches   bsscriptunlinkedtypes.cpp:1374
namespace f4m_14278ce80 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

void BSFixedString_ctor_2(BSFixedString_FUN_141b41e60* self) throw();

struct FixedStringDefault_14278ce80 : BSFixedString_FUN_141b41e60
{
    FixedStringDefault_14278ce80() throw() { BSFixedString_ctor_2(this); }
};

struct Record_14278ce80
{
    void* key;                  // 0x00
    char pad08[9];
    uint8_t kind;               // 0x11
    char pad12[0x26];
    uint32_t count;             // 0x38
    char pad3c[0xc];
    void** items;               // 0x48

    bool UnlinkedTypes_Function_SignatureMatches(const Record_14278ce80& other) const;
};

bool Record_14278ce80::UnlinkedTypes_Function_SignatureMatches(const Record_14278ce80& other) const
{
    bool equal = key == other.key && kind == other.kind && count == other.count;
    FixedStringDefault_14278ce80 a;
    FixedStringDefault_14278ce80 b;
    FixedStringDefault_14278ce80 c;
    for (uint32_t i = 0; equal && i < count; ++i)
        equal = equal && items[i] == other.items[i];
    return equal;
}
}   // namespace f4m_14278ce80

// @f4 0x14278dbf0
// BSScript::UnlinkedTypes::Function::AddToStringTable   bsscriptunlinkedtypes.cpp:1576
namespace f4m_14278dc00 {
struct FixedString
{
    void* data;
};

struct ScrapArray
{
    void* allocator;
    FixedString* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct Object
{
    FixedString sReturnType;
    FixedString sDocString;
    uint8_t bNative;
    uint8_t bStatic;
    uint16_t pad12;
    uint32_t eFunctionType;
    uint32_t uiUserFlags;
    uint32_t pad1c;
    ScrapArray ArgumentNamesA;
    ScrapArray ArgumentTypesA;
    ScrapArray LocalNamesA;
    ScrapArray LocalTypesA;
    uint8_t FunctionCode;
};

struct Functor
{
    void* vftable;
    void* stringTable;
};

extern unsigned char DAT_143082188[];
void BSFixedString_ctor_2(void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign(void*, void*);
extern "C" void Internal_WritableStringTable_AddToStringTable(void* a, void* b);
void UnlinkedTypes_InstructionStream_ForEachInstruction(void*, void*);

void UnlinkedTypes_Function_AddToStringTable(Object* apArg1, void* arStringTable)
{
    FixedString stype;
    FixedString sname;

    Internal_WritableStringTable_AddToStringTable(arStringTable, apArg1);
    Internal_WritableStringTable_AddToStringTable(arStringTable, &apArg1->sDocString);

    for (uint32_t i = 0; i < apArg1->ArgumentNamesA.size; i++)
    {
        BSFixedString_ctor_2(&stype);
        BSFixedString_ctor_2(&sname);
        BSFixedString_op_assign(&stype, &apArg1->ArgumentNamesA.data[i]);
        BSFixedString_op_assign(&sname, &apArg1->ArgumentTypesA.data[i]);
        Internal_WritableStringTable_AddToStringTable(arStringTable, &stype);
        Internal_WritableStringTable_AddToStringTable(arStringTable, &sname);
        BSFixedString_dtor(&sname);
        BSFixedString_dtor(&stype);
    }

    if (apArg1->bNative == 0)
    {
        for (uint32_t i = 0; i < apArg1->LocalNamesA.size; i++)
        {
            BSFixedString_ctor_2(&stype);
            BSFixedString_ctor_2(&sname);
            BSFixedString_op_assign(&stype, &apArg1->LocalNamesA.data[i]);
            BSFixedString_op_assign(&sname, &apArg1->LocalTypesA.data[i]);
            Internal_WritableStringTable_AddToStringTable(arStringTable, &stype);
            Internal_WritableStringTable_AddToStringTable(arStringTable, &sname);
            BSFixedString_dtor(&sname);
            BSFixedString_dtor(&stype);
        }
        Functor functor;
        functor.vftable = DAT_143082188;
        functor.stringTable = arStringTable;
        UnlinkedTypes_InstructionStream_ForEachInstruction(&apArg1->FunctionCode, &functor);
    }
}
}   // namespace f4m_14278dc00

// @f4 0x14278eaf0
// BSScript::UnlinkedTypes::Property::Clear   bsscriptunlinkedtypes.cpp:1798
namespace f4m_14278eb00 {
struct FixedString14278eb00 {
    const char* data;
};

// The function-local static empty BSFixedString and its guard bits.
extern FixedString14278eb00 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
// BSFixedString constructor from a C string, and assignment.
void BSFixedString_ctor(FixedString14278eb00* string, const char* text);
FixedString14278eb00* BSFixedString_op_assign(FixedString14278eb00* string, const FixedString14278eb00* source);
// At-exit destructor of the static string.
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*function)());

inline const FixedString14278eb00* EmptyString14278eb00()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return &DAT_1458d4170;
}

struct Entry14278eb00;
// Entry destructor; entries are allocated with an 8-byte header holding their heap.
void UnlinkedTypes_Function_dtor(Entry14278eb00* entry);
void ScrapHeap_Deallocate(void* heap, void* block);

inline void FreeEntry14278eb00(Entry14278eb00* entry)
{
    if (entry != NULL)
    {
        UnlinkedTypes_Function_dtor(entry);
        void** header = reinterpret_cast<void**>(entry) - 1;
        ScrapHeap_Deallocate(*header, header);
    }
}

struct Record14278eb00 {
    void* vftable;               // 00
    FixedString14278eb00 name;   // 08
    Entry14278eb00* first;       // 10
    Entry14278eb00* second;      // 18
    FixedString14278eb00 path;   // 20
    FixedString14278eb00 extra;  // 28
    uint32_t count;              // 30

    void UnlinkedTypes_Property_Clear();
};

// Clear the record: empty names, no count, free both entries.
void Record14278eb00::UnlinkedTypes_Property_Clear()
{
    BSFixedString_op_assign(&name, BSFixedString_op_assign(&path, EmptyString14278eb00()));
    BSFixedString_op_assign(&extra, EmptyString14278eb00());
    count = 0;
    FreeEntry14278eb00(first);
    FreeEntry14278eb00(second);
    second = NULL;
    first = NULL;
}
}   // namespace f4m_14278eb00

// @f4 0x14278ed10
// BSScript::UnlinkedTypes::Object::~Object   bsscriptunlinkedtypes.cpp:1821
namespace f4m_14278ed20 {
extern void BSFixedString_dtor(uint64_t);
extern void BSTScatterTableBase_dtor_2(uint64_t);
extern void BSTScatterTableBase_dtor_3(uint64_t);
extern void BSTScatterTableBase_dtor_4(uint64_t);
extern void BSTScatterTableBase_dtor_5(uint64_t);
extern void BSTScatterTableBase_dtor_6(uint64_t);
extern void BSTScatterTableBase_dtor_7(uint64_t);
extern void UnlinkedTypes_Object_ClearClassInfo(void);
extern void BSTScatterTableBase_dtor_8(uint64_t);
extern void UnlinkedTypes_DebugInfo_dtor(uint64_t);

void UnlinkedTypes_Object_dtor(int64_t argument1)
{
  UnlinkedTypes_Object_ClearClassInfo();
  BSFixedString_dtor((uint64_t)(argument1 + 0x238));
  BSTScatterTableBase_dtor_7((uint64_t)(argument1 + 0x210));
  BSTScatterTableBase_dtor_4((uint64_t)(argument1 + 0x1d8));
  BSTScatterTableBase_dtor_5((uint64_t)(argument1 + 0x1a8));
  BSTScatterTableBase_dtor_2((uint64_t)(argument1 + 0x178));
  BSTScatterTableBase_dtor_5((uint64_t)(argument1 + 0x148));
  BSTScatterTableBase_dtor_3((uint64_t)(argument1 + 0x118));
  BSTScatterTableBase_dtor_6((uint64_t)(argument1 + 0xe8));
  BSFixedString_dtor((uint64_t)(argument1 + 0xd0));
  BSFixedString_dtor((uint64_t)(argument1 + 200));
  BSFixedString_dtor((uint64_t)(argument1 + 0xc0));
  BSTScatterTableBase_dtor_8((uint64_t)(argument1 + 0x98));
  UnlinkedTypes_DebugInfo_dtor((uint64_t)(argument1 + 0x28));
  BSFixedString_dtor((uint64_t)(argument1 + 0x18));
  BSFixedString_dtor((uint64_t)(argument1 + 0x10));
  BSFixedString_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14278ed20

// @f4 0x14278f280
// BSScript::UnlinkedTypes::`anonymous namespace'::CountInstructionInfo::operator()   bsscriptunlinkedtypes.cpp:68
namespace f4m_14278f290 {
uint32_t UnlinkedTypes_CountInstructionInfo_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 6);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0;
    if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) < static_cast<int32_t>(0x14))) {
        if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) <= static_cast<int32_t>(0x16))) {
            if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) > static_cast<int32_t>(0x19))) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8) + 9);
                return 1;
            }
            return 1;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (*reinterpret_cast<const uint32_t*>(arg1 + 0xc) + 1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(arg3 - 0x1);
        return 1;
    }
    return 1;
}
}   // namespace f4m_14278f290

// @f4 0x14278f2c0
// BSScript::UnlinkedTypes::`anonymous namespace'::CountInstructionInfo::operator()   bsscriptunlinkedtypes.cpp:106
namespace f4m_14278f2d0 {
namespace BSScript {
namespace ByteCode {

class Argument {
public:
    unsigned int GetBitStreamSize(unsigned int aFirst, unsigned int aSecond) const;
};

}  // namespace ByteCode

namespace BSContainer {

enum class ForEachResult : unsigned int {
    kContinue = 1,
};

}  // namespace BSContainer

namespace UnlinkedTypes {

// Accumulates bit-stream sizes while the unlinked-type walker visits bytecode.
class CountInstructionInfo {
public:
    unsigned int vptrLow;         // +0x0
    unsigned int vptrHigh;        // +0x4
    unsigned int totalSize;       // +0x8
    unsigned int reservedC;       // +0xc
    unsigned int instructionLimit;// +0x10
    unsigned int instructionIndex;// +0x14
    unsigned int firstArg;        // +0x18
    unsigned int secondArg;       // +0x1c

    BSContainer::ForEachResult operator()(ByteCode::Argument const& aArgument);
};

}  // namespace UnlinkedTypes
}  // namespace BSScript

namespace BSScript {

// src: PC_PDB_2019 0x14278f2d0
BSContainer::ForEachResult UnlinkedTypes::CountInstructionInfo::operator()(ByteCode::Argument const& aArgument)
{
    if (instructionIndex < instructionLimit) {
        totalSize += aArgument.GetBitStreamSize(firstArg, secondArg);
    }
    ++instructionIndex;
    return BSContainer::ForEachResult::kContinue;
}

}  // namespace BSScript
}   // namespace f4m_14278f2d0

// @f4 0x14278f3b0
// BSScript::UnlinkedTypes::`anonymous namespace'::WriteInstructionsFunctor::operator()   bsscriptunlinkedtypes.cpp:175
namespace f4m_14278f3c0 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    // Writes one value; true when it was written.
    template <class T>
    bool Write(const T& arValue)
    {
        bool bWritten = true;
        if (UseStreamBuffer && upStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                bWritten = false;
            else
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else if (WriteBytes(sizeof(T), &arValue) != BSStorageDefs::kSuccess)
            bWritten = false;
        return bWritten;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSScript
{
    namespace ByteCode
    {
        enum Opcode
        {
        };
    }

    namespace UnlinkedTypes
    {
        namespace
        {
            // Writes each instruction's opcode to the storage (the storage at 0x10, the current opcode and its argument
            // counters at 0x18-0x20, the success flag at 0x24).
            class WriteInstructionsFunctor
            {
            public:
                virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments);

                char cFunctorData[0x10 - 0x08];
                BSStorage* pStorage;               // 0x10
                ByteCode::Opcode eOpcode;          // 0x18
                unsigned int uiArgIndex;           // 0x1c
                unsigned int uiArgCount;           // 0x20
                bool bSuccess;                     // 0x24
            };

            // src: PC_PDB_2019 0x14278f3c0
            BSContainer::ForEachResult WriteInstructionsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int auiNumArguments)
            {
                eOpcode = aeOpcode;
                uiArgIndex = 0;
                uiArgCount = auiNumArguments;
                bSuccess = bSuccess && pStorage->Write(static_cast<unsigned char>(aeOpcode));
                return bSuccess ? BSContainer::Continue : BSContainer::Stop;
            }
        }
    }
}
}   // namespace f4m_14278f3c0

// @f4 0x14278f460
// BSScript::UnlinkedTypes::`anonymous namespace'::WriteInstructionsFunctor::operator()   bsscriptunlinkedtypes.cpp:190
namespace f4m_14278f470 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

namespace BSScript {
namespace ByteCode {
enum Opcode : int32_t {
    CallMethod = 0x17,
    CallParent = 0x18,
    CallStatic = 0x19,
};

struct Argument {
    enum Type : int32_t {
        Var = 0x1,
        StringLit = 0x2,
        IntLit = 0x3,
        FloatLit = 0x4,
        BoolLit = 0x5,
        LocalVar = 0x6,
        MemberVar = 0x7,
        TypeName = 0x8,
    };

    Type kType;
    char cValBuffer[8];
};
}  // namespace ByteCode

namespace Internal {
struct WritableStringTable;
}  // namespace Internal
}  // namespace BSScript

struct BSStorage;

// src: PDB 1.10.155
void BSFixedString_dtor(void* string);

// src: PDB 1.10.155
BSScript::ByteCode::Argument* ByteCode_Argument_CreateIntLiteral(BSScript::ByteCode::Argument* aArg, int aVal);

// src: PDB 1.10.155
bool ByteCode_Argument_WriteToStorage(const BSScript::ByteCode::Argument* aArgument,
                   const BSScript::Internal::WritableStringTable* aStringTable,
                   BSStorage* aOutput);

namespace BSScript {
namespace UnlinkedTypes {

struct InstructionFunctor {  // src: PDB 1.10.155
    virtual ~InstructionFunctor();
    virtual BSContainer::ForEachResult operator()(const ByteCode::Argument* aArgument);
    virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aOpcode, unsigned int aNumArgs);
};

struct WriteInstructionsFunctor : InstructionFunctor {  // src: PDB 1.10.155
    const Internal::WritableStringTable* StringTable;
    BSStorage* rOutput;
    ByteCode::Opcode eOpcode;
    uint32_t uiCurArgument;
    uint32_t uiNumArguments;
    bool bValid;

    BSContainer::ForEachResult UnlinkedTypes_WriteInstructionsFunctor_op_call(const ByteCode::Argument* aArgument);
};

}  // namespace UnlinkedTypes
}  // namespace BSScript

// BSScript::UnlinkedTypes::WriteInstructionsFunctor::operator()  // src: PDB 1.10.155
BSContainer::ForEachResult BSScript::UnlinkedTypes::WriteInstructionsFunctor::UnlinkedTypes_WriteInstructionsFunctor_op_call(
    const ByteCode::Argument* aArgument)
{
    BSContainer::ForEachResult result = BSContainer::kStop;

    this->bValid = this->bValid && ByteCode_Argument_WriteToStorage(aArgument, this->StringTable, this->rOutput);

    if (this->bValid) {
        int count;
        if (this->eOpcode == ByteCode::CallParent) {
            if (this->uiCurArgument != 1) {
                goto done;
            }
            count = this->uiNumArguments - 2;
        } else {
            if ((this->eOpcode != ByteCode::CallMethod && this->eOpcode != ByteCode::CallStatic) || this->uiCurArgument != 2) {
                goto done;
            }
            count = this->uiNumArguments - 3;
        }

        ByteCode::Argument arg;
        ByteCode::Argument* literal = ByteCode_Argument_CreateIntLiteral(&arg, count);
        this->bValid = ByteCode_Argument_WriteToStorage(literal, this->StringTable, this->rOutput);

        if ((unsigned int)(arg.kType - 1) <= 1 || arg.kType == ByteCode::Argument::TypeName) {
            BSFixedString_dtor(arg.cValBuffer);
        }
    }

done:
    ++this->uiCurArgument;
    result = this->bValid ? BSContainer::kContinue : BSContainer::kStop;
    return result;
}
}   // namespace f4m_14278f470

// @f4 0x14278f520
// BSScript::UnlinkedTypes::`anonymous namespace'::BuildInstructionOffsetMapFunctor::operator()   bsscriptunlinkedtypes.cpp:247
namespace f4m_14278f530 {
struct Object2 {
    uint8_t pad0[0x20];
    void* m20;
};

struct Object {
    uint8_t pad0[8];
    uint32_t m8;
    uint8_t padC[0xC];
    Object2 m18;
};

void BSCRC32_GenerateCRC(void*, int, int);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);

int UnlinkedTypes_BuildInstructionOffsetMapFunctor_op_call(Object* apArg1, int aeOpCode, int auiArg1, int auiArg2)
{
    int crc;
    uint8_t functor;
    Object2* table = &apArg1->m18;
    BSCRC32_GenerateCRC(&crc, auiArg1, 0);
    int value = crc;
    if (!BSTScatterTableKernel_SetAt(table, table->m20, crc, &auiArg1, &apArg1->m8, &functor))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->m20, value, &auiArg1, &apArg1->m8, &functor));
    }
    (&apArg1->m8)[0] += 1;
    return 1;
}
}   // namespace f4m_14278f530

// @f4 0x14278f5d0
// BSScript::UnlinkedTypes::`anonymous namespace'::BuildInstructionOffsetMapFunctor::operator()   bsscriptunlinkedtypes.cpp:259
namespace f4m_14278f5e0 {
// Returns zero.
int UnlinkedTypes_BuildInstructionOffsetMapFunctor_op_call_2() { return 0; }
}   // namespace f4m_14278f5e0

// @f4 0x14278f5e0
// BSScript::UnlinkedTypes::`anonymous namespace'::UnpackInstructionsFunctor::~UnpackInstructionsFunctor   bsscriptunlinkedtypes.cpp:299
namespace f4m_14278f5f0 {
// The inner helper that is reset and freed.
struct Inner
{
    unsigned char pad08[8];
    uint32_t field08;         // 0x08
    uint16_t field0c;         // 0x0c
    unsigned char pad0e[2];
    void* field10;            // 0x10
    uint8_t field18;          // 0x18
    unsigned char pad19[7];
    void* field20;            // 0x20
};

// The functor being destroyed.
struct Self
{
    void* vtable;             // 0x00
    unsigned char pad08[0x18];
    void* field20;            // 0x20
    void* field28;            // 0x28
};

extern "C" void* DAT_143082168[];
extern "C" void UnlinkedTypes_InstructionBuilder_RevertAllArguments(void* inner);
extern "C" void BSTArray_dtor(void* field);
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);
extern "C" void PackedInstructionStream_InstructionFunctor_dtor(void* self);

// Releases the inner helper and then the base object.
extern "C" void UnlinkedTypes_UnpackInstructionsFunctor_dtor(Self* self)
{
    self->vtable = DAT_143082168;
    if (self->field20 != 0)
    {
        Inner* inner = (Inner*)self->field28;
        if (inner != 0)
        {
            if (inner->field18 == 0)
            {
                inner->field08 = 0;
                UnlinkedTypes_InstructionBuilder_RevertAllArguments(inner);
            }

            *(uint32_t*)inner->field10 = inner->field08;
            *(uint16_t*)((char*)inner->field10 + 4) = inner->field0c;
            BSTArray_dtor(&inner->field20);

            ScrapHeap_Deallocate(self->field20, self->field28);
            self->field28 = 0;
        }
    }

    PackedInstructionStream_InstructionFunctor_dtor(self);
}
}   // namespace f4m_14278f5f0

// @f4 0x14278f670
// BSScript::UnlinkedTypes::`anonymous namespace'::UnpackInstructionsFunctor::operator()   bsscriptunlinkedtypes.cpp:314
namespace f4m_14278f680 {
namespace BSContainer
{
    enum ForEachResult { kContinue = 1 }; // src: reasoned from the iteration callback
}

class ScrapHeap // src: PC_PDB_2019 0x141b13f70
{
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* block);
};

namespace BSScript
{
namespace ByteCode
{
    enum Opcode { kNop = 0 }; // src: reasoned from the reverted instruction
    class Argument; // src: PC_PDB_2019 0x142791980
}
}

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray // src: RTTI
{
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase array;
};

namespace BSScript
{
namespace UnlinkedTypes
{
    // src: reasoned from the instruction stream's record layout
    struct Instruction
    {
        ByteCode::Opcode opcode;
        uint16_t argumentCount;
        uint32_t firstArgument;
    };

    // src: PC_PDB_2019 0x14278c8f0
    class InstructionStream
    {
    public:
        BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> arguments;
        Instruction* instructionStorage;
        Instruction* instructionBegin;
        Instruction* instructionEnd;
    };

    // src: PC_PDB_2019 0x14278c8f0
    class InstructionBuilder
    {
    public:
        void Finish()
        {
            if (!committed)
            {
                opcode = ByteCode::kNop;
                RevertAllArguments();
            }
            instruction->opcode = opcode;
            instruction->argumentCount = static_cast<uint16_t>(argumentCount);
            savedArguments.~BSTArray();
        }

        InstructionStream* stream;
        ByteCode::Opcode opcode;
        uint32_t argumentCount;
        Instruction* instruction;
        bool committed;
        BSTArray<ByteCode::Argument, BSTArrayHeapAllocator> savedArguments;

    private:
        void RevertAllArguments();
    };

    // src: PC_PDB_2019 0x14278f680
    class UnpackInstructionsFunctor
    {
    public:
        virtual BSContainer::ForEachResult operator()(ByteCode::Opcode aeOpcode, unsigned int,
                                                      unsigned int auiNumArguments);

    private:
        InstructionStream* stream;
        const void* argumentSource; // src: reasoned from the unpacking context
        void* argumentDestination; // src: reasoned from the unpacking context
        ScrapHeap* scrapHeap;
        InstructionBuilder* builder;
        unsigned int instructionCount;
        ByteCode::Opcode opcode;
        unsigned int argumentIndex;
        unsigned int argumentCount;
    };

    // src: PC_PDB_2019 0x14278f680
    BSContainer::ForEachResult UnpackInstructionsFunctor::operator()(ByteCode::Opcode aeOpcode, unsigned int,
                                                                    unsigned int auiNumArguments)
    {
        if (scrapHeap != nullptr)
        {
            if (builder != nullptr)
            {
                builder->Finish();
                scrapHeap->Deallocate(builder);
            }

            InstructionBuilder* next = static_cast<InstructionBuilder*>(
                scrapHeap->Allocate(sizeof(InstructionBuilder), __alignof(InstructionBuilder)));
            builder = next;
            if (next != nullptr)
            {
                InstructionStream* output = stream;
                next->opcode = aeOpcode;
                next->argumentCount = 0;
                next->stream = output;
                next->instruction = nullptr;
                next->committed = true;
                BSTArray<ByteCode::Argument, BSTArrayHeapAllocator>& savedArguments = next->savedArguments;
                BSTArrayHeapAllocator_ctor(&savedArguments.allocator);
                BSTArrayBase_ctor(&savedArguments.array);
                output = next->stream;
                next->instruction = output->instructionEnd;
                ++output->instructionEnd;
            }
        }

        ++instructionCount;
        opcode = aeOpcode;
        argumentIndex = 0;
        argumentCount = auiNumArguments;
        return BSContainer::kContinue;
    }
}
}
}   // namespace f4m_14278f680

// @f4 0x14278f8d0
// BSScript::UnlinkedTypes::`anonymous namespace'::CollectStringsFunctor::operator()   bsscriptunlinkedtypes.cpp:398
namespace f4m_14278f8e0 {
// Returns the fixed value 0x1; what the value means is not known yet.
int UnlinkedTypes_CollectStringsFunctor_op_call()
{
    return 0x1;
}
}   // namespace f4m_14278f8e0

// @f4 0x14278f8e0
// BSScript::UnlinkedTypes::`anonymous namespace'::CollectStringsFunctor::operator()   bsscriptunlinkedtypes.cpp:407
namespace f4m_14278f8f0 {
struct Value_14278f8f0
{
    uint32_t kind;
};

struct Holder_14278f8f0
{
    void* unk00;
    void* target;
};

void BSFixedString_ctor_2(void* output);
void ByteCode_Argument_GetVarName(Value_14278f8f0* value, BSFixedString* name);
void ByteCode_Argument_GetStringLiteral(Value_14278f8f0* value, BSFixedString* name);
void ByteCode_Argument_GetTypeName(Value_14278f8f0* value, BSFixedString* name);
void Internal_WritableStringTable_AddToStringTable(void* target, BSFixedString* name);
void BSFixedString_dtor(BSFixedString* str);

int UnlinkedTypes_CollectStringsFunctor_op_call_2(Holder_14278f8f0* holder, Value_14278f8f0* value)
{
    BSFixedString name;
    uint32_t kind = value->kind;

    if (kind == 1) {
        BSFixedString_ctor_2(&name);
        ByteCode_Argument_GetVarName(value, &name);
    } else if (kind == 2) {
        BSFixedString_ctor_2(&name);
        ByteCode_Argument_GetStringLiteral(value, &name);
    } else if (kind == 8) {
        BSFixedString_ctor_2(&name);
        ByteCode_Argument_GetTypeName(value, &name);
    } else {
        return 1;
    }

    Internal_WritableStringTable_AddToStringTable(holder->target, &name);
    BSFixedString_dtor(&name);
    return 1;
}
}   // namespace f4m_14278f8f0

// @f4 0x14278f9a0
// <lambda_642ffadad618b8545202d33d495fd0b1>::operator()   bsscriptunlinkedtypes.cpp:600
namespace f4m_14278f9b0 {
extern uint8_t DAT_1430821a0[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSScript_FormatError(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_642ffada_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  uint8_t value5 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[2]));
  value2 = BSFixedString_QString((uint64_t)(argument1[1]));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_1430821a0),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSScript_FormatError((uint64_t)(value4),(uint64_t)(2),(uint64_t)(value5),(uint64_t)(0x400));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value5));
  return;
}
}   // namespace f4m_14278f9b0

// @f4 0x14278fa70
// <lambda_101df2fa8f221612756e26cbcc27a354>::operator()   bsscriptunlinkedtypes.cpp:693
namespace f4m_14278fa80 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(const char* src, int mode, char* dest, uint32_t size);
extern "C" void BSFixedString_op_shift_left(void* self, const char* str);
extern "C" char DAT_1430821d0;

struct Cls_14278fa80 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void lambda_101df2fa_op_call(Cls_14278fa80* self, void* out)
{
    char buffer[0x400];
    char dest[0x400];
    void* a = BSFixedString_QString(self->unk10);
    void* b = BSFixedString_QString(self->unk08);
    uint32_t id = *static_cast<uint32_t*>(self->unk00);
    BSsprintf(buffer, 0x400, &DAT_1430821d0, id, b, a);
    BSScript_FormatError(buffer, 2, dest, 0x400);
    BSFixedString_op_shift_left(out, dest);
}
}   // namespace f4m_14278fa80

// @f4 0x14278fb30
// <lambda_2941130b797500212f7c3f53a9c0c1a2>::operator()   bsscriptunlinkedtypes.cpp:719
namespace f4m_14278fb40 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError(const char* src, int mode, char* dest, uint32_t size);
extern "C" void BSFixedString_op_shift_left(void* self, const char* str);
extern "C" char DAT_143082208;

struct Cls_14278fa80 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void lambda_2941130b_op_call(Cls_14278fa80* self, void* out)
{
    char buffer[0x400];
    char dest[0x400];
    void* a = BSFixedString_QString(self->unk10);
    void* b = BSFixedString_QString(self->unk08);
    uint32_t id = *static_cast<uint32_t*>(self->unk00);
    BSsprintf(buffer, 0x400, &DAT_143082208, id, b, a);
    BSScript_FormatError(buffer, 2, dest, 0x400);
    BSFixedString_op_shift_left(out, dest);
}
}   // namespace f4m_14278fb40

// @f4 0x14278fbe0
// <lambda_9fbbb53dc6d5854a1653d642e704e0b8>::operator()   bsscriptunlinkedtypes.cpp:974
namespace f4m_14278fbf0 {
struct Reader_14278fbf0 {
    const uint8_t* position;
};
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the "Unknown opcode" message for the byte at the reader's position.
void lambda_9fbbb53d_op_call(Reader_14278fbf0* reader, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, "Unknown opcode: 0x%Xh", *reader->position);
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14278fbf0

// @f4 0x14278fc40
// <lambda_3f09d96fbe7085a8947d5854f0bcc050>::operator()   bsscriptunlinkedtypes.cpp:991
namespace f4m_14278fc50 {
struct InstructionCursor
{
    const uint8_t* instruction;
};

struct FixedString;

int BSsprintf(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_op_shift_left(FixedString* text, const char* value);

void lambda_3f09d96f_op_call(const InstructionCursor* cursor, FixedString* error)
{
    char message[1024];
    BSsprintf(message, sizeof(message), "Opcode too new for file version: 0x%Xh",
                  static_cast<unsigned int>(*cursor->instruction));
    BSFixedString_op_shift_left(error, message);
}
}   // namespace f4m_14278fc50

// @f4 0x14278fcb0
// <lambda_3e02586ccc052d8695ffe8150ef6ce94>::operator()   bsscriptunlinkedtypes.cpp:1014
namespace f4m_14278fcc0 {
// The interned string type assigned from a character buffer.  src: RTTI
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
};

// A record with an id, a label and a nested value pointer.  src: reasoned name
struct LabelSource {
    void* m_field00;   // +0x00 -> int32 id
    void* m_field08;   // +0x08 -> int32 value
    void* m_field10;   // +0x10 -> object with a pointer at +0x08
};

// Formats up to 0x400 characters using the engine's shared formatter.
// src: reasoned name
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The format string used for the label.  src: string in the executable
extern "C" char DAT_1430823e0[];

// Formats the source's label into the destination string.  src: reasoned name
void FormatLabel(LabelSource* self, BSFixedString* out)
{
    char buffer[0x400];

    FormatTextBuffer(buffer, 0x400, DAT_1430823e0,
                     *(int32_t*)self->m_field00,
                     *(int32_t*)self->m_field08,
                     *(void**)((char*)self->m_field10 + 8));

    *out = buffer;
}
}   // namespace f4m_14278fcc0

// @f4 0x14278fd20
// <lambda_f2b91fcc51bda1a5cc954202e5edc4a8>::operator()   bsscriptunlinkedtypes.cpp:1156
namespace f4m_14278fd30 {
extern "C" int BSsprintf(char* buffer, uint64_t size, const char* format, ...);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_143082418[];

extern "C" void* lambda_f2b91fcc_op_call(void** self, void* out)
{
    char buffer[0x400];
    int value = *reinterpret_cast<int*>(*self);
    BSsprintf(buffer, 0x400, DAT_143082418, value, 0x1FF);
    return BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_14278fd30

// @f4 0x14278fd90
// <lambda_3215cdc43d63422065bc965ccdcf40a9>::operator()   bsscriptunlinkedtypes.cpp:1177
namespace f4m_14278fda0 {
extern "C" int BSsprintf(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSFixedString_op_shift_left(void* self, const char* text);
extern "C" const char DAT_143082458[];

struct Cls_14278fda0 {
    uint32_t* unk00;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void lambda_3215cdc4_op_call(Cls_14278fda0* self, void* arg2)
{
    uint32_t* p0 = self->unk00;
    void* p8 = *reinterpret_cast<void**>(self->unk08);
    void* p10 = self->unk10;
    uint32_t val0 = *p0;
    void* p8_8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p8) + 8);
    char buffer[0x400];
    BSsprintf(buffer, 0x400, DAT_143082458, val0, p8_8, p10);
    BSFixedString_op_shift_left(arg2, buffer);
}
}   // namespace f4m_14278fda0

// @f4 0x14278fe10
// <lambda_a2cee0234ecbf2d8c13b486af0d9b806>::operator()   bsscriptunlinkedtypes.cpp:1429
namespace f4m_14278fe20 {
extern uint8_t DAT_143082490[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSScript_FormatError(uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_a2cee023_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [1024];
  uint8_t value4 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[1]));
  value2 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value3),(uint64_t)(0x400),(uint64_t)(DAT_143082490),(uint64_t)(value2),(uint64_t)(value1));
  BSScript_FormatError((uint64_t)(value3),(uint64_t)(2),(uint64_t)(value4),(uint64_t)(0x400));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14278fe20

// @f4 0x14278feb0
// <lambda_aa2e68666048b4a19d900243b117fde3>::operator()   bsscriptunlinkedtypes.cpp:1842
namespace f4m_14278fec0 {
extern void ScrapHeap_Deallocate(void* heap, void* block);
extern void BSFixedString_dtor(void* fixedString);
extern void UnlinkedTypes_Function_dtor(void* func);
extern void BSTScatterTableBase_dtor_5(void* scatterTableBase);

namespace {

inline void ScrapDeallocateObject(void* obj) {
    void** header = reinterpret_cast<void**>(obj) - 1;
    ScrapHeap_Deallocate(*header, header);
}

struct FunctionEntry {
    void* key;
    void* value;
    FunctionEntry* next;

    void Clear() {
        void* fn = value;
        if (fn) {
            UnlinkedTypes_Function_dtor(fn);
            ScrapDeallocateObject(fn);
        }
        next = nullptr;
        BSFixedString_dtor(&key);
    }
};

struct StateFunctionsTable {
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FunctionEntry* chainEnd;
    void* scrapHeap;
    FunctionEntry* entries;
};

struct UnlinkedState {
    uint64_t pad0;
    StateFunctionsTable functions;
};

} // namespace

// src: PC_PDB_2019 0x14278fec0
uint32_t lambda_aa2e6866_op_call(void* self, void* key, UnlinkedState* apState) {
    (void)self;
    (void)key;
    if (apState) {
        StateFunctionsTable& table = apState->functions;
        FunctionEntry* entry = table.entries;
        if (entry) {
            uint32_t remaining = table.capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    entry->Clear();
                }
                ++entry;
            }
            ScrapHeap_Deallocate(table.scrapHeap, table.entries);
            table.capacity = 0;
            table.entries = nullptr;
        } else {
            table.capacity = 0;
        }
        table.freeCount = table.capacity;
        table.freeSearchIndex = table.capacity;
        BSTScatterTableBase_dtor_5(&table);
        ScrapDeallocateObject(apState);
    }
    return 1;
}
}   // namespace f4m_14278fec0

// @f4 0x142790010
// ClearArray<BSScript::UnlinkedTypes::FunctionDebugInfo,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_142790020 {
struct Object_142790020 {
    char pad00[8];
    void* data;      // 08
    char pad10[8];
    uint32_t count;  // 18
};
void BSTArray_ForEach(Object_142790020* object, void** result);
void BSScrapArrayAllocator_Deallocate(Object_142790020* object);

// Runs BSTArray_ForEach, then, when there is data, frees it (BSScrapArrayAllocator_Deallocate) if asked and empties the object.
void ClearArray_f(Object_142790020* object, bool release)
{
    void* result;
    BSTArray_ForEach(object, &result);
    if (object->data) {
        if (release) {
            BSScrapArrayAllocator_Deallocate(object);
        }
        object->count = 0;
    }
}
}   // namespace f4m_142790020

// @f4 0x142790050
// ClearArray<BSScript::UnlinkedTypes::PropertyGroupInfo,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_142790060 {
struct OwnedObject;

struct ObjectList_142790060 {
    void* unk00;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void UnlinkedTypes_PropertyGroupInfo_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, OwnedObject* object, int mode);
void BSScrapArrayAllocator_Deallocate(void* array);

void ClearArray_2(ObjectList_142790060* list, bool release)
{
    OwnedObject** cursor;
    if (list->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)list->allocator.data;
    OwnedObject** end;
    if (list->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)list->allocator.data + list->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            UnlinkedTypes_PropertyGroupInfo_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (list->allocator.data != 0) {
        if (release)
            BSScrapArrayAllocator_Deallocate(list);
        list->base.size = 0;
    }
}
}   // namespace f4m_142790060

// @f4 0x142790120
// ClearArray<BSScript::UnlinkedTypes::StructOrderInfo,BSScrapArrayAllocator>   bstarrayalg.h:137
namespace f4m_142790130 {
struct OwnedObject;

struct ObjectList_142790130 {
    void* unk00;
    BSTArrayHeapAllocator allocator;   // 0x08
    BSTArrayBase base;                 // 0x18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void UnlinkedTypes_StructOrderInfo_dtor(OwnedObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, OwnedObject* object, int mode);
void BSScrapArrayAllocator_Deallocate(void* array);

void ClearArray_3(ObjectList_142790130* list, bool release)
{
    OwnedObject** cursor;
    if (list->base.size == 0)
        cursor = 0;
    else
        cursor = (OwnedObject**)list->allocator.data;
    OwnedObject** end;
    if (list->base.size == 0)
        end = 0;
    else
        end = (OwnedObject**)list->allocator.data + list->base.size;
    for (; cursor != end; ++cursor) {
        OwnedObject* object = *cursor;
        if (object != 0) {
            UnlinkedTypes_StructOrderInfo_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }
    if (list->allocator.data != 0) {
        if (release)
            BSScrapArrayAllocator_Deallocate(list);
        list->base.size = 0;
    }
}
}   // namespace f4m_142790130

// @f4 0x142790370
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo> >   bstarray.h:676
namespace f4m_142790380 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name and destructor)
        struct PropertyGroupInfo {
            ~PropertyGroupInfo();

            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
        };
    }
}

// src: PC_PDB_2019 0x142790380
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>&);
}   // namespace f4m_142790380

// @f4 0x142790400
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> >   bstarray.h:676
namespace f4m_142790410 {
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

// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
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

namespace BSScript {
namespace UnlinkedTypes {
// The member order of a script struct being loaded.  src: modding community (Buffout 4 PDB)
struct StructOrderInfo {
    ~StructOrderInfo() { UnlinkedTypes_StructOrderInfo_dtor(); }

    // BSScript::UnlinkedTypes::StructOrderInfo::~StructOrderInfo  // src: modding community (Buffout 4 PDB)
    void UnlinkedTypes_StructOrderInfo_dtor();

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    void* data;
};
}
}

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo> >(
    BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>& functor)
{
    for (BSScript::UnlinkedTypes::StructOrderInfo*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_142790410

// @f4 0x1427904f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:962
namespace f4m_142790500 {
// Allocator-shaped member: the engine heap manager followed by its block.
struct Allocator {
    void* heap;   // +0
    void* data;   // +8
};

// One 0x10-byte slot: a key pair and an owned pointer that the callback releases.
struct Item {
    uint32_t unknown00;
    uint32_t unknown04;
    void* unknown08;
};

struct Container {
    uint32_t unknown00;
    uint32_t count;      // +0x04
    uint32_t unknown08;  // +0x08
    uint32_t unknown0C;  // +0x0c
    void* unknown10;     // +0x10
    Allocator allocator; // heap +0x18, data +0x20
};

typedef void (*ItemCallback)(Item* item, uint32_t* field);

void ScrapHeap_Deallocate(void* heap, void* block);

void BSTScatterTableBase_KillTable(Container* self, ItemCallback callback, bool freeMemory)
{
    Item* item = (Item*)self->allocator.data;
    if (item != 0) {
        uint32_t n = self->count;
        while (n) {
            --n;
            if (item->unknown08 != 0) {
                callback(item, &item->unknown04);
                item->unknown08 = 0;
            }
            ++item;
        }
        if (freeMemory) {
            ScrapHeap_Deallocate(self->allocator.heap, self->allocator.data);
            self->count = 0;
            self->allocator.data = 0;
        }
    } else {
        self->count = 0;
    }
    self->unknown08 = self->count;
    self->unknown0C = self->count;
}
}   // namespace f4m_142790500

// @f4 0x142790590
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:962
namespace f4m_1427905a0 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_2(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427905a0

// @f4 0x142790790
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_1427907a0 {
// Clears a table of owned entries: destroys each live entry's object and key,
// then frees the entry block when asked to.
// src: reasoned name (table clear)

struct OwnedObject;
struct RefSlot;

void BSTScatterTableBase_dtor_9(void*);
void BSTScatterTableBase_dtor_7(void*);
void BSTScatterTableBase_dtor_6(void*);
void MemoryManager_Deallocate(void*, OwnedObject*, int);
void MemoryManager_UpdateInitState(void*, int*);
void ScrapHeap_Deallocate(void*, void*);
void BSFixedString_dtor(RefSlot*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct EntryObject_1427907a0 {
    uint64_t unk00;
    uint8_t unk08[0x30];  // 0x08
    uint8_t unk38[0x30];  // 0x38
    uint8_t unk68[0x20];  // 0x68
};

struct Entry_1427907a0 {
    RefSlot* key;                 // 0x00
    EntryObject_1427907a0* object;  // 0x08
    int64_t unk10;                // 0x10
};

struct Table_1427907a0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    Entry_1427907a0* entries;      // 0x20
};

int BSTScatterTableBase_KillTable_3(Table_1427907a0* table, void* unused, bool freeAll)
{
    Entry_1427907a0* entry = table->entries;
    if (entry != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    EntryObject_1427907a0* object = entry->object;
                    if (object != 0) {
                        BSTScatterTableBase_dtor_9(object->unk68);
                        BSTScatterTableBase_dtor_7(object->unk38);
                        BSTScatterTableBase_dtor_6(object->unk08);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)object, 0);
                    }
                    entry->unk10 = 0;
                    BSFixedString_dtor((RefSlot*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeAll) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
    return table->count;
}
}   // namespace f4m_1427907a0

// @f4 0x142790880
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_142790890 {
void UnlinkedTypes_Property_Clear(void* obj);
void BSFixedString_dtor(void* obj);
void ScrapHeap_Deallocate(void* allocator, void* block);

struct SubFirst { uint64_t m_a; uint64_t m_b; uint64_t m_c; };
struct SubSecond { uint64_t m_value; };
struct SubThird { uint64_t m_value; };
struct WorkNode { uint64_t m_slot0; SubFirst m_first; SubSecond m_second; SubThird m_third; };
struct WorkBlock { void* m_block; WorkNode m_node; };
struct Bucket { uint64_t m_slot0; WorkNode* m_nodes; uint64_t m_count; };
struct Ctx {
    uint32_t m_slot0;
    uint32_t m_count;
    uint32_t m_a;
    uint32_t m_b;
    uint64_t m_slot10;
    void* m_allocator;
    Bucket* m_buckets;
};

void BSTScatterTableBase_KillTable_4(Ctx* self, void* unused, bool flag)
{
    Bucket* bucket = self->m_buckets;
    if (bucket != nullptr) {
        uint32_t i = self->m_count;
        while (i != 0) {
            --i;
            if (bucket->m_count != 0) {
                WorkNode* node = bucket->m_nodes;
                if (node != nullptr) {
                    UnlinkedTypes_Property_Clear(node);
                    BSFixedString_dtor(&node->m_third);
                    BSFixedString_dtor(&node->m_second);
                    BSFixedString_dtor(&node->m_first);
                    WorkBlock* blk = reinterpret_cast<WorkBlock*>(reinterpret_cast<char*>(node) - sizeof(void*));
                    ScrapHeap_Deallocate(blk->m_block, blk);
                }
                bucket->m_count = 0;
                BSFixedString_dtor(bucket);
            }
            bucket = reinterpret_cast<Bucket*>(reinterpret_cast<char*>(bucket) + sizeof(Bucket));
        }
        if (flag) {
            ScrapHeap_Deallocate(self->m_allocator, self->m_buckets);
            self->m_count = 0;
            self->m_buckets = nullptr;
        }
    } else {
        self->m_count = 0;
    }
    uint32_t v = self->m_count;
    self->m_a = v;
    self->m_b = v;
}
}   // namespace f4m_142790890

// @f4 0x142790950
// BSScript::ErrorLogger::PostError<char const [50]>   bsscripterrorlogger.h:249
namespace f4m_142790960 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d8dce0[];
void BSFixedString_ctor_2(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*, void*, void*, int);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSScript_ErrorLogger_PostCachedError_2(void*, void*, void*, int);

void BSScript_ErrorLogger_PostError(void* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    BSScript_ICachedErrorMessage_ctor(&tmp, apArg2, apArg3, apArg4);
    tmp.m8 = apArg2;
    tmp.m0 = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp2);
    BSScript_ErrorLogger_PostCachedError_2(apArg1, &tmp, apArg3, apArg4);
    BSFixedString_dtor(tmp2);
    BSScript_ICachedErrorMessage_dtor(&tmp);
}
}   // namespace f4m_142790960

// @f4 0x1427909e0
// BSScript::ErrorLogger::PostError<<lambda_101df2fa8f221612756e26cbcc27a354> >   bsscripterrorlogger.h:236
namespace f4m_1427909f0 {
extern char DAT_143082720;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143082720;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427909f0

// @f4 0x142790a60
// BSScript::ErrorLogger::PostError<<lambda_2941130b797500212f7c3f53a9c0c1a2> >   bsscripterrorlogger.h:236
namespace f4m_142790a70 {
extern char DAT_143082738;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143082738;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142790a70

// @f4 0x142790ae0
// BSScript::ErrorLogger::PostError<<lambda_3215cdc43d63422065bc965ccdcf40a9> >   bsscripterrorlogger.h:249
namespace f4m_142790af0 {
struct CachedScriptErrorStorage
{
    const void* vtable;
    void* capture;
    void* cachedText;
};

extern const void* DAT_1430827b0[];
extern void BSScript_ICachedErrorMessage_ctor(CachedScriptErrorStorage* message);
extern void BSScript_ICachedErrorMessage_dtor(CachedScriptErrorStorage* message);
extern void BSFixedString_ctor_2(void* text);
extern void BSFixedString_dtor(void* text);
extern void BSScript_ErrorLogger_PostCachedError_2(void* receiver, CachedScriptErrorStorage* message,
                         void* context, unsigned int severity);

// src: RTTI BSScript::Internal::CachedErrorMessageImpl; reasoned reporting name.
void ReportCachedScriptError(void* receiver, void* capture, void* context,
                             unsigned int severity)
{
    CachedScriptErrorStorage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = DAT_1430827b0;
    message.capture = capture;
    BSFixedString_ctor_2(&message.cachedText);
    BSScript_ErrorLogger_PostCachedError_2(receiver, &message, context, severity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142790af0

// @f4 0x142790c00
// BSScript::ErrorLogger::PostError<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >   bsscripterrorlogger.h:249
namespace f4m_142790c10 {
extern "C" {
    extern void* DAT_143082768[];
    void BSScript_ICachedErrorMessage_ctor(void* p);
    void BSFixedString_ctor_2(void* dst);
    void BSScript_ErrorLogger_PostCachedError_2(void* self, void* pkt, void* r8, uint32_t r9);
    void BSFixedString_dtor(void* s);
    void BSScript_ICachedErrorMessage_dtor(void* p);
}

struct Str_142790c10 {
    void* ptr;
    void Init() { BSFixedString_ctor_2(this); }
    ~Str_142790c10() { BSFixedString_dtor(this); }
};

struct BaseMsg_142790c10 {
    const void* vtbl;
    BaseMsg_142790c10() { BSScript_ICachedErrorMessage_ctor(this); }
    ~BaseMsg_142790c10() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet_142790c10 {
    BaseMsg_142790c10 base;
    void* arg;
    Str_142790c10 name;
    Packet_142790c10(void* b) {
        base.vtbl = DAT_143082768;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg_142790c10(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg_142790c10(void* self, void* payload, void* r8, uint32_t r9)
{
    Packet_142790c10 pkt(payload);
    BSScript_ErrorLogger_PostCachedError_2(self, &pkt, r8, r9);
}
}   // namespace f4m_142790c10

// @f4 0x142790c90
// BSScript::ErrorLogger::PostError<<lambda_642ffadad618b8545202d33d495fd0b1> >   bsscripterrorlogger.h:236
namespace f4m_142790ca0 {
extern char DAT_143082708;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_4(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143082708;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142790ca0

// @f4 0x142790d10
// BSScript::ErrorLogger::PostError<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >   bsscripterrorlogger.h:249
namespace f4m_142790d20 {
extern "C" {
    extern void* DAT_143082750[];
    void BSScript_ICachedErrorMessage_ctor(void* p);
    void BSFixedString_ctor_2(void* dst);
    void BSScript_ErrorLogger_PostCachedError_2(void* self, void* pkt, void* r8, uint32_t r9);
    void BSFixedString_dtor(void* s);
    void BSScript_ICachedErrorMessage_dtor(void* p);
}

struct Str_142790d20 {
    void* ptr;
    void Init() { BSFixedString_ctor_2(this); }
    ~Str_142790d20() { BSFixedString_dtor(this); }
};

struct BaseMsg_142790d20 {
    const void* vtbl;
    BaseMsg_142790d20() { BSScript_ICachedErrorMessage_ctor(this); }
    ~BaseMsg_142790d20() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet_142790d20 {
    BaseMsg_142790d20 base;
    void* arg;
    Str_142790d20 name;
    Packet_142790d20(void* b) {
        base.vtbl = DAT_143082750;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg_142790d20(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg_142790d20(void* self, void* payload, void* r8, uint32_t r9)
{
    Packet_142790d20 pkt(payload);
    BSScript_ErrorLogger_PostCachedError_2(self, &pkt, r8, r9);
}
}   // namespace f4m_142790d20

// @f4 0x142790da0
// BSScript::ErrorLogger::PostError<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >   bsscripterrorlogger.h:236
namespace f4m_142790db0 {
extern char DAT_1430827c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_5(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430827c8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142790db0

// @f4 0x142790e20
// BSScript::ErrorLogger::PostError<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >   bsscripterrorlogger.h:249
namespace f4m_142790e30 {
extern "C" {
    extern void* DAT_143082798[];
    void BSScript_ICachedErrorMessage_ctor(void* p);
    void BSFixedString_ctor_2(void* dst);
    void BSScript_ErrorLogger_PostCachedError_2(void* self, void* pkt, void* r8, uint32_t r9);
    void BSFixedString_dtor(void* s);
    void BSScript_ICachedErrorMessage_dtor(void* p);
}

struct Str_142790e30 {
    void* ptr;
    void Init() { BSFixedString_ctor_2(this); }
    ~Str_142790e30() { BSFixedString_dtor(this); }
};

struct BaseMsg_142790e30 {
    const void* vtbl;
    BaseMsg_142790e30() { BSScript_ICachedErrorMessage_ctor(this); }
    ~BaseMsg_142790e30() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct Packet_142790e30 {
    BaseMsg_142790e30 base;
    void* arg;
    Str_142790e30 name;
    Packet_142790e30(void* b) {
        base.vtbl = DAT_143082798;
        arg = b;
        name.Init();
    }
};


// src: reasoned name
void SendMsg_142790e30(void* self, void* payload, void* r8, uint32_t r9);


// Constructs a message packet with base vtable, payload, and string token, then dispatches it.
void SendMsg_142790e30(void* self, void* payload, void* r8, uint32_t r9)
{
    Packet_142790e30 pkt(payload);
    BSScript_ErrorLogger_PostCachedError_2(self, &pkt, r8, r9);
}
}   // namespace f4m_142790e30

// @f4 0x142790eb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_142790ec0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_142790ec0

// @f4 0x142791020
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_142791030 {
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
}   // namespace f4m_142791030

// @f4 0x142791130
// BSTArray<BSScript::ByteCode::Argument,BSTArrayHeapAllocator>::BSTArray<BSScript::ByteCode::Argument,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142791140 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_142791140

// @f4 0x1427911b0
// BSTDefaultScrapScatterTable<unsigned int,unsigned int>::BSTDefaultScrapScatterTable<unsigned int,unsigned int>   bstscraphashmap.h:61
namespace f4m_1427911c0 {
extern const char DAT_1438c29c4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_1438c29c4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427911c0

// @f4 0x142791210
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScrapScatterTable<unsigned int,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScrapScatterTa   bsthashmap.h:151
namespace f4m_142791220 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438c29c4;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1438c29c4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142791220

// @f4 0x142791270
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1004
namespace f4m_142791280 {
extern const char DAT_1438c29c4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_1438c29c4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142791280

// @f4 0x1427912f0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,unsigned int,BSTScatter   bstscraphashmap.h:32
namespace f4m_142791300 {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool142791300
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_GetThreadScrapHeap();
};

extern HeapPool142791300 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct HeapHandle142791300
{
	HeapHandle142791300();

	void* heap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
HeapHandle142791300::HeapHandle142791300()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	heap = DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
}   // namespace f4m_142791300

// @f4 0x142791330
// BSTScrapHashMap<unsigned int,unsigned int>::BSTScrapHashMap<unsigned int,unsigned int>   bstscraphashmap.h:81
namespace f4m_142791340 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern char DAT_1438c29c4;  // shared end-of-chain sentinel

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);

struct ScatterTableScrapHeap {
    ScatterTableScrapHeap()
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    }
    void* heap;
};

struct ScrapScatterTable {
    ScrapScatterTable();

    char pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterTableScrapHeap scrapHeap;
    void* entries;
};

// src: reasoned name (scatter table on the thread scrap heap: empty table, heap fetched from the pool)
ScrapScatterTable::ScrapScatterTable()
    : capacity(0), freeCount(0), freeIndex(0), sentinel(&DAT_1438c29c4), entries(0)
{
}
}   // namespace f4m_142791340

// @f4 0x142791390
// BSScript::Internal::CachedErrorMessageImpl<<lambda_101df2fa8f221612756e26cbcc27a354> >::CachedErrorMessageImpl<<lambda_101df2fa8f221612756e26cbcc27a354> >   bsscripterrorlogger.h:159
namespace f4m_1427913a0 {
extern void* DAT_143082720[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082720;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427913a0

// @f4 0x1427913d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2941130b797500212f7c3f53a9c0c1a2> >::CachedErrorMessageImpl<<lambda_2941130b797500212f7c3f53a9c0c1a2> >   bsscripterrorlogger.h:159
namespace f4m_1427913e0 {
extern void* DAT_143082738[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082738;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427913e0

// @f4 0x142791410
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3215cdc43d63422065bc965ccdcf40a9> >::CachedErrorMessageImpl<<lambda_3215cdc43d63422065bc965ccdcf40a9> >   bsscripterrorlogger.h:159
namespace f4m_142791420 {
extern void* DAT_1430827b0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_3(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430827b0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791420

// @f4 0x142791450
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3e02586ccc052d8695ffe8150ef6ce94> >::CachedErrorMessageImpl<<lambda_3e02586ccc052d8695ffe8150ef6ce94> >   bsscripterrorlogger.h:159
namespace f4m_142791460 {
extern void* DAT_143082780[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082780;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791460

// @f4 0x142791490
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >::CachedErrorMessageImpl<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >   bsscripterrorlogger.h:159
namespace f4m_1427914a0 {
extern void* DAT_143082768[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082768;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427914a0

// @f4 0x1427914d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_642ffadad618b8545202d33d495fd0b1> >::CachedErrorMessageImpl<<lambda_642ffadad618b8545202d33d495fd0b1> >   bsscripterrorlogger.h:159
namespace f4m_1427914e0 {
extern void* DAT_143082708[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082708;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427914e0

// @f4 0x142791510
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >::CachedErrorMessageImpl<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >   bsscripterrorlogger.h:159
namespace f4m_142791520 {
extern void* DAT_143082750[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_7(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082750;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791520

// @f4 0x142791550
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >::CachedErrorMessageImpl<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >   bsscripterrorlogger.h:159
namespace f4m_142791560 {
extern void* DAT_1430827c8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_8(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430827c8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791560

// @f4 0x142791590
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >::CachedErrorMessageImpl<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >   bsscripterrorlogger.h:159
namespace f4m_1427915a0 {
extern void* DAT_143082798[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_9(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082798;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427915a0

// @f4 0x1427915d0
// BSScript::UnlinkedTypes::`anonymous namespace'::BuildInstructionOffsetMapFunctor::BuildInstructionOffsetMapFunctor   bsscriptunlinkedtypes.cpp:216
namespace f4m_1427915e0 {
// src: PC_PDB_2019 0x1427915e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_143082148[];
extern uint8_t DAT_1438c29c4[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_GetThreadScrapHeap(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint64_t UnlinkedTypes_BuildInstructionOffsetMapFunctor_ctor(uint8_t* a0)
{
    uint8_t* r0;
    *(uint64_t*)(a0) = (uint64_t)DAT_143082148;
    ((uint32_t*)(a0 + 0x8))[0] = 0;
    *(uint64_t*)(a0 + 0x1c) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x24) = 0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)DAT_1438c29c4;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)r0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace f4m_1427915e0

// @f4 0x142791660
// BSScript::Internal::NativeFunctionStub::CreationParameters::CreationParameters   bsscriptutilities.h:252
namespace f4m_142791670 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    unsigned char m38; // +0x38
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_ctor_3(void*, void*);
void* Internal_VDescTable_ctor(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* NativeFunctionStub_CreationParameters_ctor(Object* apArg1)
{
    BSFixedString_ctor_2(apArg1);
    BSFixedString_ctor_2(&apArg1->m8);
    BSFixedString_ctor_2(&apArg1->m10);
    apArg1->m18 = 0;
    (*(int*)&apArg1->m18) = 0;
    Internal_VDescTable_ctor(&apArg1->m20);
    apArg1->m30 = 0;
    apArg1->m34 = 0;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_ctor_3(&apArg1->m38, DAT_1458d4170);
    return apArg1;
}
}   // namespace f4m_142791670

// @f4 0x142791710
// BSScript::Internal::NativeFunctionStub::NativeFunctionStub   bsscriptutilities.h:288
namespace f4m_142791720 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0xf];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
    uint8_t pad42[0x2];
    int m44; // +0x44
    unsigned char m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    unsigned char m38; // +0x38
};

extern unsigned char DAT_143082038[];
void BSFixedString_ctor_3(void*, void*);
void Internal_VDescTable_ctor(void*);
void Internal_VDescTable_Adopt(void*, void*);

Object* Internal_NativeFunctionStub_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_143082038;
    BSFixedString_ctor_3(&apArg1->m10, apArg2);
    BSFixedString_ctor_3(&apArg1->m18, &apArg2->m8);
    BSFixedString_ctor_3(&apArg1->m20, &apArg2->m10);
    apArg1->m28 = apArg2->m18;
    Internal_VDescTable_ctor(&apArg1->m30);
    apArg1->m40 = apArg2->m30;
    apArg1->m41 = 0;
    apArg1->m44 = apArg2->m34;
    BSFixedString_ctor_3(&apArg1->m48, &apArg2->m38);
    Internal_VDescTable_Adopt(&apArg1->m30, &apArg2->m20);
    return apArg1;
}
}   // namespace f4m_142791720

// @f4 0x1427917b0
// BSScript::UnlinkedTypes::`anonymous namespace'::UnpackInstructionsFunctor::UnpackInstructionsFunctor   bsscriptunlinkedtypes.cpp:272
namespace f4m_1427917c0 {
extern uint8_t DAT_143082168[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);

uint64_t *
UnlinkedTypes_UnpackInstructionsFunctor_ctor(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)

{
  uint64_t value1;
  
  argument1[1] = argument2;
  argument1[2] = argument3;
  *(uint32_t *)(argument1 + 3) = argument4;
  *argument1 = (uint64_t)DAT_143082168;
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  argument1[4] = value1;
  argument1[5] = 0;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace f4m_1427917c0

// @f4 0x142791850
// BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *>::~BSScrapArray<BSScript::UnlinkedTypes::FunctionDebugInfo *>
namespace f4m_142791860 {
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

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142791860

// @f4 0x142791880
// BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *>::~BSScrapArray<BSScript::UnlinkedTypes::PropertyGroupInfo *>
namespace f4m_142791890 {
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

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142791890

// @f4 0x1427918b0
// BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *>::~BSScrapArray<BSScript::UnlinkedTypes::StructOrderInfo *>
namespace f4m_1427918c0 {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSScrapArray of any element type.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArray_dtor_3();
};

// Destroys the array: frees the block, empties the count, then destroys the base.
void ScrapArray::BSScrapArray_dtor_3()
{
    if (data)
    {
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1427918c0

// @f4 0x1427918e0
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::~BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427918f0 {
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

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1427918f0

// @f4 0x142791910
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::~BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142791920 {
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
}   // namespace f4m_142791920

// @f4 0x142791940
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::~BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_142791950 {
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

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_142791950

// @f4 0x142791970
// BSTArray<BSScript::ByteCode::Argument,BSTArrayHeapAllocator>::~BSTArray<BSScript::ByteCode::Argument,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142791980 {
// BSTArray_dtor: destructor body of an array of 12-byte variant values. Releases the string held
// by string-typed values (types 1, 2 and 8), frees the storage and tears down the array parts.

void BSFixedString_dtor(void* a_string);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

#pragma pack(push, 4)
struct Variant12
{
    ~Variant12()
    {
        if (type - 1 <= 1 || type == 8) {
            BSFixedString_dtor(&string);
        }
    }

    uint32_t type;
    void* string;
};
#pragma pack(pop)

struct VariantArray
{
    void BSTArray_dtor();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void VariantArray::BSTArray_dtor()
{
    Variant12* items = static_cast<Variant12*>(allocator.data);
    if (items) {
        uint32_t count = base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                items->~Variant12();
                ++items;
            }
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace f4m_142791980

// @f4 0x142791a90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1024
namespace f4m_142791aa0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_142791aa0

// @f4 0x142791b30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1024
namespace f4m_142791b40 {
struct ScrapHeap;

struct FixedString
{
    const char* text;
};

struct TableEntry
{
    FixedString key;
    void* value;
    TableEntry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct StringTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    TableEntry* chainEnd;
    ScrapHeap* heap;
    TableEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(FixedString* key, void** value);
void BSFixedString_dtor(FixedString* string);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* entries);

void BSTScatterTableBase_dtor_8(StringTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_2(&entry->key, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, table->entries);
        table->size.capacity = 0;
        table->size.freeCount = 0;
        table->entries = 0;
    }
    else
    {
        table->size.capacity = 0;
        table->size.freeCount = 0;
    }
    table->nextFree = 0;
}
}   // namespace f4m_142791b40

// @f4 0x142791c40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_101df2fa8f221612756e26cbcc27a354> >::~CachedErrorMessageImpl<<lambda_101df2fa8f221612756e26cbcc27a354> >
namespace f4m_142791c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791c50

// @f4 0x142791c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2941130b797500212f7c3f53a9c0c1a2> >::~CachedErrorMessageImpl<<lambda_2941130b797500212f7c3f53a9c0c1a2> >
namespace f4m_142791c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791c70

// @f4 0x142791c80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3215cdc43d63422065bc965ccdcf40a9> >::~CachedErrorMessageImpl<<lambda_3215cdc43d63422065bc965ccdcf40a9> >
namespace f4m_142791c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791c90

// @f4 0x142791ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3e02586ccc052d8695ffe8150ef6ce94> >::~CachedErrorMessageImpl<<lambda_3e02586ccc052d8695ffe8150ef6ce94> >
namespace f4m_142791cb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791cb0

// @f4 0x142791cc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >::~CachedErrorMessageImpl<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >
namespace f4m_142791cd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791cd0

// @f4 0x142791ce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_642ffadad618b8545202d33d495fd0b1> >::~CachedErrorMessageImpl<<lambda_642ffadad618b8545202d33d495fd0b1> >
namespace f4m_142791cf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791cf0

// @f4 0x142791d00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >::~CachedErrorMessageImpl<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >
namespace f4m_142791d10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791d10

// @f4 0x142791d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >::~CachedErrorMessageImpl<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >
namespace f4m_142791d30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791d30

// @f4 0x142791d40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >::~CachedErrorMessageImpl<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >
namespace f4m_142791d50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_142791d50

// @f4 0x142791d60
// BSScript::UnlinkedTypes::`anonymous namespace'::BuildInstructionOffsetMapFunctor::~BuildInstructionOffsetMapFunctor
namespace f4m_142791d70 {
// UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor: runs BSTScatterTableBase_dtor on its part at +0x18, then PackedInstructionStream_InstructionFunctor_dtor on itself.
// src: reasoned (name unknown)
struct Inner_142791d70 {
    uint64_t unk00;  // 00

    void BSTScatterTableBase_dtor();
};

struct Object_142791d70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_142791d70 part;  // 18

    void PackedInstructionStream_InstructionFunctor_dtor();
    void UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor();
};

void Object_142791d70::UnlinkedTypes_BuildInstructionOffsetMapFunctor_dtor()
{
    part.BSTScatterTableBase_dtor();
    PackedInstructionStream_InstructionFunctor_dtor();
}
}   // namespace f4m_142791d70

// @f4 0x142791d80
// BSScript::Internal::NativeFunctionStub::CreationParameters::~CreationParameters
namespace f4m_142791d90 {
struct Object_142791d90 {
    char a[8];     // 00
    char b[8];     // 08
    char c[0x10];  // 10
    char d[0x18];  // 20
    char e[8];     // 38
};
void BSFixedString_dtor(void* member);
void Internal_VDescTable_dtor(void* member);

// Tears down the members at +0x38, +0x20, +0x10, +8 and +0.
void NativeFunctionStub_CreationParameters_dtor(Object_142791d90* object)
{
    BSFixedString_dtor(object->e);
    Internal_VDescTable_dtor(object->d);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace f4m_142791d90

// @f4 0x142791dc0
// BSScript::Internal::ScriptFunction::CreationParameters::~CreationParameters
namespace f4m_142791dd0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

class Member_FUN_14278a060
{
public:
    ~Member_FUN_14278a060() throw();
    char pad[0x10];
};

class Member_FUN_1427940a0
{
public:
    ~Member_FUN_1427940a0() throw();
    char pad[0x20];
};

struct ScrapArray_142791dd0
{
    ~ScrapArray_142791dd0() throw()
    {
        if (alloc.data)
        {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator alloc;    // 0x60
    BSTArrayBase base;              // 0x78
};

class Holder_FUN_142791dd0
{
public:
    ~Holder_FUN_142791dd0() throw();

    BSFixedString name0;            // 0x00
    BSFixedString name8;            // 0x08
    BSFixedString name10;           // 0x10
    char pad18[8];
    Member_FUN_1427940a0 m20;       // 0x20
    BSFixedString name40;           // 0x40
    Member_FUN_14278a060 m48;       // 0x48
    BSFixedString name58;           // 0x58
    ScrapArray_142791dd0 array;     // 0x60
};

Holder_FUN_142791dd0::~Holder_FUN_142791dd0() throw()
{
}
}   // namespace f4m_142791dd0

// @f4 0x142791f00
// BSScript::Internal::NativeFunctionStub::~NativeFunctionStub
namespace f4m_142791f10 {
// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string) throw();
};

// Parameter list of a script function.
struct FunctionParams
{
    uint8_t bytes[0x18];

    ~FunctionParams() { Internal_VDescTable_dtor(this); }
    static void Internal_VDescTable_dtor(FunctionParams* params) throw();
};

namespace BSScript
{
// Script-callable function interface.
class IFunction
{
public:
    virtual ~IFunction() {}
};

// Common part of native script functions: names and parameters.
class __declspec(novtable) NativeFunctionBase : public IFunction
{
public:
    void Internal_NativeFunctionStub_dtor();

    uint64_t unk08;
    BSFixedString name;        // 0x10
    BSFixedString className;   // 0x18
    BSFixedString stateName;   // 0x20
    uint64_t unk28;
    FunctionParams params;     // 0x30
    BSFixedString docString;   // 0x48
};

// Destroys the function's names and parameters.
void NativeFunctionBase::Internal_NativeFunctionStub_dtor()
{
    this->NativeFunctionBase::~NativeFunctionBase();
}
}  // namespace BSScript
}   // namespace f4m_142791f10

// @f4 0x142791f50
// BSScript::UnlinkedTypes::ObjStruct::~ObjStruct
namespace f4m_142791f60 {
struct Object_142791f60 {
    char pad00[8];
    char a[0x30];   // 08
    char b[0x30];   // 38
    char c[1];      // 68
};
void BSTScatterTableBase_dtor_9(void* member);
void BSTScatterTableBase_dtor_7(void* member);
void BSTScatterTableBase_dtor_6(void* member);

// Tears down the members at +0x68, +0x38 and +8.
void UnlinkedTypes_ObjStruct_dtor(Object_142791f60* object)
{
    BSTScatterTableBase_dtor_9(object->c);
    BSTScatterTableBase_dtor_7(object->b);
    BSTScatterTableBase_dtor_6(object->a);
}
}   // namespace f4m_142791f60

// @f4 0x142792130
// BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::PropertyGroupInfo>::operator()   bstarrayalg.h:114
namespace f4m_142792140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_PropertyGroupInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        UnlinkedTypes_PropertyGroupInfo_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_142792140

// @f4 0x142792180
// BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::StructOrderInfo>::operator()   bstarrayalg.h:114
namespace f4m_142792190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_StructOrderInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_op_call_2(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        UnlinkedTypes_StructOrderInfo_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_142792190

// @f4 0x1427921d0
// BSContainer::HashMapDeleter<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::operator()   bsthashmaputils.h:36
namespace f4m_1427921e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427921e0 {
    char pad00[8];
    char a[0x30];  // 08
    char b[0x30];  // 38
    char c[8];     // 68
};
void BSTScatterTableBase_dtor_9(void* member);
void BSTScatterTableBase_dtor_7(void* member);
void BSTScatterTableBase_dtor_6(void* member);

// Deletes the object (members at +0x68, +0x38, +8, then the block on the engine heap); always 1.
uint32_t BSContainer_HashMapDeleter_op_call(void* a, void* b, Object_1427921e0* object)
{
    if (object) {
        BSTScatterTableBase_dtor_9(object->c);
        BSTScatterTableBase_dtor_7(object->b);
        BSTScatterTableBase_dtor_6(object->a);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return 1;
}
}   // namespace f4m_1427921e0

// @f4 0x142792240
// BSContainer::HashMapDeleter<BSFixedString,BSScript::UnlinkedTypes::Property *>::operator()   bsthashmaputils.h:36
namespace f4m_142792250 {
// A fixed string member: one pointer, eight bytes.  src: symbol (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
    void* m_pData;
public:
    ~BSFixedString();
};

// The block header in front of the subobject.  src: reasoned name
class BlockHeader;

// The object being torn down; it starts eight bytes into its block.
// src: reasoned name
class ScriptObject
{
public:
    char pad0[8];           // +0x08
    BSFixedString m_s08;    // +0x08
    char pad10[0x10];       // +0x10
    BSFixedString m_s20;    // +0x20
    BSFixedString m_s28;    // +0x28
};

void UnlinkedTypes_Property_Clear(ScriptObject* aObject);
void ScrapHeap_Deallocate(void* aBlock, BlockHeader* aHeader);

// Destroys the script object and returns the block to its pool.
// src: reasoned name
int BSContainer_HashMapDeleter_op_call_2(void* aUnused1, void* aUnused2, ScriptObject* aObject)
{
    if (aObject)
    {
        UnlinkedTypes_Property_Clear(aObject);
        aObject->m_s28.~BSFixedString();
        aObject->m_s20.~BSFixedString();
        aObject->m_s08.~BSFixedString();
        ScrapHeap_Deallocate(*(void**)((char*)aObject - 8), (BlockHeader*)((char*)aObject - 8));
    }
    return 1;
}
}   // namespace f4m_142792250

// @f4 0x142792290
// std::_Func_class<bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_1427922a0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_op_call(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1427922a0

// @f4 0x1427922b0
// BSTScatterTableEntry<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1427922c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint64_t attributes;
};

struct HandleOwner : HandleState
{
    void* owner;

    HandleOwner* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t deleteFlags);
};

void BSFixedString_dtor(HandleState* state);

HandleOwner* HandleOwner::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t deleteFlags)
{
    owner = 0;
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427922c0

// @f4 0x142792310
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *>::`scalar deleting destructor'
namespace f4m_142792320 {
void BSTScatterTableBase_dtor_5(void* apArg1, int apArg2);
void ScrapHeap_Deallocate(void*, void*);

void* BSTScrapHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_5((uint8_t*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        ScrapHeap_Deallocate(*(void**)((uint8_t*)apArg1 - 8), (uint8_t*)apArg1 - 8);
    }
    return apArg1;
}
}   // namespace f4m_142792320

// @f4 0x142792350
// BSScript::Internal::CachedErrorMessageImpl<<lambda_101df2fa8f221612756e26cbcc27a354> >::`scalar deleting destructor'
namespace f4m_142792360 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_101df2fa8f221612756e26cbcc27a354>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_101df2fa : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_101df2fa* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_101df2fa...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_101df2fa* CachedErrorMessageImpl_101df2fa::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_101df2fa::~CachedErrorMessageImpl_101df2fa();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792360

// @f4 0x1427923c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2941130b797500212f7c3f53a9c0c1a2> >::`scalar deleting destructor'
namespace f4m_1427923d0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_2941130b797500212f7c3f53a9c0c1a2>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_2941130b : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_2941130b* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_2941130b...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_2941130b* CachedErrorMessageImpl_2941130b::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_2941130b::~CachedErrorMessageImpl_2941130b();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427923d0

// @f4 0x142792430
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3215cdc43d63422065bc965ccdcf40a9> >::`scalar deleting destructor'
namespace f4m_142792440 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3215cdc43d63422065bc965ccdcf40a9>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3215cdc4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3215cdc4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3215cdc4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3215cdc4* CachedErrorMessageImpl_3215cdc4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3215cdc4::~CachedErrorMessageImpl_3215cdc4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792440

// @f4 0x1427924a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3e02586ccc052d8695ffe8150ef6ce94> >::`scalar deleting destructor'
namespace f4m_1427924b0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3e02586ccc052d8695ffe8150ef6ce94>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3e02586c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3e02586c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3e02586c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3e02586c* CachedErrorMessageImpl_3e02586c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3e02586c::~CachedErrorMessageImpl_3e02586c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427924b0

// @f4 0x142792510
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >::`scalar deleting destructor'
namespace f4m_142792520 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3f09d96fbe7085a8947d5854f0bcc050>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3f09d96f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3f09d96f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3f09d96f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3f09d96f* CachedErrorMessageImpl_3f09d96f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3f09d96f::~CachedErrorMessageImpl_3f09d96f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792520

// @f4 0x142792580
// BSScript::Internal::CachedErrorMessageImpl<<lambda_642ffadad618b8545202d33d495fd0b1> >::`scalar deleting destructor'
namespace f4m_142792590 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_642ffadad618b8545202d33d495fd0b1>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_642ffada : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_642ffada* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_642ffada...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_642ffada* CachedErrorMessageImpl_642ffada::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_642ffada::~CachedErrorMessageImpl_642ffada();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792590

// @f4 0x1427925f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >::`scalar deleting destructor'
namespace f4m_142792600 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9fbbb53dc6d5854a1653d642e704e0b8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9fbbb53d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9fbbb53d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9fbbb53d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9fbbb53d* CachedErrorMessageImpl_9fbbb53d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9fbbb53d::~CachedErrorMessageImpl_9fbbb53d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792600

// @f4 0x142792660
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >::`scalar deleting destructor'
namespace f4m_142792670 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a2cee0234ecbf2d8c13b486af0d9b806>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a2cee023 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a2cee023* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a2cee023...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a2cee023* CachedErrorMessageImpl_a2cee023::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a2cee023::~CachedErrorMessageImpl_a2cee023();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142792670

// @f4 0x1427926d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >::`scalar deleting destructor'
namespace f4m_1427926e0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f2b91fcc51bda1a5cc954202e5edc4a8>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f2b91fcc : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f2b91fcc* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f2b91fcc...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f2b91fcc* CachedErrorMessageImpl_f2b91fcc::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f2b91fcc::~CachedErrorMessageImpl_f2b91fcc();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427926e0

// @f4 0x142792740
// BSScript::ByteCode::Argument::`scalar deleting destructor'
namespace f4m_142792750 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PackedString {
    uint32_t pointerLow;
    uint32_t pointerHigh;
};

struct TaggedValue {
    enum Kind {
        String = 1,
        LocalizedString = 2,
        InternedString = 8
    };

    Kind kind;
    PackedString text;
};

void BSFixedString_dtor(PackedString* text);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

TaggedValue* ByteCode_Argument_scalar_deleting_destructor(TaggedValue* value, uint32_t deleteFlags)
{
    const TaggedValue::Kind kind = value->kind;
    if (kind == TaggedValue::String || kind == TaggedValue::LocalizedString ||
        kind == TaggedValue::InternedString)
        BSFixedString_dtor(&value->text);

    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, value, false);
    }
    return value;
}
}   // namespace f4m_142792750

// @f4 0x1427927b0
// BSScript::UnlinkedTypes::`anonymous namespace'::BuildInstructionOffsetMapFunctor::`scalar deleting destructor'
namespace f4m_1427927c0 {
struct MemoryManager;
struct ScriptScratchHeap;
struct InstructionEntry;

struct InstructionFunctor
{
    const void* vtable;
};

struct InstructionTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    InstructionEntry* chainEnd;
    ScriptScratchHeap* heap;
    InstructionEntry* entries;
};

struct TrackingInstructionFunctor
{
    InstructionFunctor base;
    void* output;
    void* context;
    InstructionTable instructions;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTScatterTableBase_dtor(InstructionTable* instructions);
void PackedInstructionStream_InstructionFunctor_dtor(InstructionFunctor* functor);

TrackingInstructionFunctor* UnlinkedTypes_BuildInstructionOffsetMapFunctor_scalar_deleting_destructor(TrackingInstructionFunctor* functor, uint32_t flags)
{
    BSTScatterTableBase_dtor(&functor->instructions);
    PackedInstructionStream_InstructionFunctor_dtor(&functor->base);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, functor, false);
    }
    return functor;
}
}   // namespace f4m_1427927c0

// @f4 0x142792820
// BSScript::UnlinkedTypes::`anonymous namespace'::CollectStringsFunctor::`scalar deleting destructor'
namespace f4m_142792830 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* UnlinkedTypes_CollectStringsFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792830

// @f4 0x142792870
// BSScript::UnlinkedTypes::`anonymous namespace'::CountInstructionInfo::`scalar deleting destructor'
namespace f4m_142792880 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_1430820e8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink142792880 {
    const void* const* vftable;

    EventSink142792880* UnlinkedTypes_CountInstructionInfo_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink142792880* EventSink142792880::UnlinkedTypes_CountInstructionInfo_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_1430820e8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142792880

// @f4 0x1427928c0
// BSScript::UnlinkedTypes::FunctionDebugInfo::`scalar deleting destructor'
namespace f4m_1427928d0 {
struct MemoryManager;
struct FixedString;
struct BufferStorage;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSScrapArrayAllocator_Deallocate(BufferStorage* storage) throw();
void BSTArrayBase_dtor(uint32_t* count) throw();
void BSFixedString_dtor(FixedString* string) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const char* text;

    __forceinline ~FixedString() throw()
    {
        BSFixedString_dtor(this);
    }
};

struct BufferStorage
{
    void* allocator;
    void* buffer;
    uint32_t capacity;
};

struct BufferArray
{
    BufferStorage storage;
    uint32_t count;

    __forceinline ~BufferArray() throw()
    {
        if (storage.buffer)
        {
            BSScrapArrayAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct StringBufferRecord
{
    void* dispatchTable;
    FixedString name;
    FixedString type;
    FixedString path;
    BufferArray buffers;

    __forceinline ~StringBufferRecord() throw() {}
    StringBufferRecord* UnlinkedTypes_FunctionDebugInfo_scalar_deleting_destructor(uint32_t flags);
};

StringBufferRecord* StringBufferRecord::UnlinkedTypes_FunctionDebugInfo_scalar_deleting_destructor(uint32_t flags)
{
    this->StringBufferRecord::~StringBufferRecord();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427928d0

// @f4 0x142792960
// BSScript::UnlinkedTypes::InstructionBuilder::`scalar deleting destructor'
namespace f4m_142792970 {
struct OwnedObject;

class MemoryManager;

struct Storage_142792970 {
    uint32_t value;    
    uint16_t size;     
    uint16_t unk06;    
};

struct Target_142792970 {
    uint64_t unk00;    
};

struct Object_142792970 {
    uint64_t unk00;                 
    uint32_t value;                 
    uint16_t size;                  
    uint16_t unk0e;                 
    Storage_142792970* storage;     
    uint8_t initialized;            
    uint8_t unk19[7];               
    Target_142792970 target;        
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,OwnedObject*,int);
void UnlinkedTypes_InstructionBuilder_RevertAllArguments(Object_142792970* object);
void BSTArray_dtor(Target_142792970* target, Storage_142792970* storage);

Object_142792970* UnlinkedTypes_InstructionBuilder_scalar_deleting_destructor(Object_142792970* object, uint32_t flags)
{
    if (!object->initialized) {
        object->value = 0;
        UnlinkedTypes_InstructionBuilder_RevertAllArguments(object);
    }

    object->storage->value = object->value;
    Storage_142792970* storage = object->storage;
    storage->size = object->size;
    BSTArray_dtor(&object->target, storage);

    if (flags & 1) {
        if ((*reinterpret_cast<int32_t*>(&DAT_1438cce00)) != 2)
            MemoryManager_UpdateInitState((void*)(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), (int*)(reinterpret_cast<int32_t*>(&DAT_1438cce00)));
        MemoryManager_Deallocate((void*)(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace f4m_142792970

// @f4 0x1427929f0
// BSScript::UnlinkedTypes::InstructionStream::InstructionFunctor::`scalar deleting destructor'
namespace f4m_142792a00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* InstructionStream_InstructionFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792a00

// @f4 0x142792a40
// BSScript::Internal::NativeFunctionStub::`scalar deleting destructor'
namespace f4m_142792a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_14307b7c8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* Internal_VDescTable_dtor(void*);

void* Internal_NativeFunctionStub_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m48);
    Internal_VDescTable_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m20);
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    apArg1->m0 = DAT_14307b7c8;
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
}   // namespace f4m_142792a50

// @f4 0x142792ad0
// BSScript::UnlinkedTypes::ObjStruct::`scalar deleting destructor'
namespace f4m_142792ae0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableAllocator;
struct TableEntry;

struct StateTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
    const TableEntry* sentinel;
    TableAllocator* allocator;
    TableEntry* entries;
    uint64_t tableState;
};

void BSTScatterTableBase_dtor_9(StateTable* table);
void BSTScatterTableBase_dtor_6(StateTable* table);
void BSTScatterTableBase_dtor_7(StateTable* table);

struct RenderState
{
    const void* vtable;
    StateTable primary;
    StateTable secondary;
    StateTable auxiliary;

    RenderState* UnlinkedTypes_ObjStruct_scalar_deleting_destructor(uint32_t flags);
};

RenderState* RenderState::UnlinkedTypes_ObjStruct_scalar_deleting_destructor(uint32_t flags)
{
    BSTScatterTableBase_dtor_9(&auxiliary);
    BSTScatterTableBase_dtor_7(&secondary);
    BSTScatterTableBase_dtor_6(&primary);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142792ae0

// @f4 0x142792b40
// BSScript::UnlinkedTypes::Property::`scalar deleting destructor'
namespace f4m_142792b50 {
struct Object_142792b50 {
    char pad00[8];
    char a[0x18];  // 08
    char b[8];     // 20
    char c[8];     // 28
};
void UnlinkedTypes_Property_Clear(Object_142792b50* object);
void BSFixedString_dtor(void* member);
void ScrapHeap_Deallocate(void* heap, void* block);

// Tears the object down, freeing its block (header 8 bytes before it) when flags bit 0 is set.
Object_142792b50* UnlinkedTypes_Property_scalar_deleting_destructor(Object_142792b50* object, uint32_t flags)
{
    UnlinkedTypes_Property_Clear(object);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
    if ((flags & 1) && object) {
        char* block = reinterpret_cast<char*>(object) - 8;
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(block), block);
    }
    return object;
}
}   // namespace f4m_142792b50

// @f4 0x142792ba0
// BSScript::UnlinkedTypes::PropertyGroupInfo::`scalar deleting destructor'
namespace f4m_142792bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_PropertyGroupInfo_dtor(void*, int);

void* UnlinkedTypes_PropertyGroupInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UnlinkedTypes_PropertyGroupInfo_dtor(apArg1, apArg2);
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
}   // namespace f4m_142792bb0

// @f4 0x142792c00
// BSScript::UnlinkedTypes::StructOrderInfo::`scalar deleting destructor'
namespace f4m_142792c10 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class StringTableRecord
{
public:
    StringTableRecord* UnlinkedTypes_StructOrderInfo_scalar_deleting_destructor(uint32_t deleteFlags);
};

void UnlinkedTypes_StructOrderInfo_dtor(StringTableRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

StringTableRecord* StringTableRecord::UnlinkedTypes_StructOrderInfo_scalar_deleting_destructor(uint32_t deleteFlags)
{
    UnlinkedTypes_StructOrderInfo_dtor(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142792c10

// @f4 0x142792c60
// BSScript::UnlinkedTypes::`anonymous namespace'::UnpackInstructionsFunctor::`scalar deleting destructor'
namespace f4m_142792c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UnlinkedTypes_UnpackInstructionsFunctor_dtor(void*, int);

void* UnlinkedTypes_UnpackInstructionsFunctor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    UnlinkedTypes_UnpackInstructionsFunctor_dtor(apArg1, apArg2);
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
}   // namespace f4m_142792c70

// @f4 0x142792cc0
// BSScript::UnlinkedTypes::`anonymous namespace'::WriteInstructionsFunctor::`scalar deleting destructor'
namespace f4m_142792cd0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1430820e8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* UnlinkedTypes_WriteInstructionsFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_1430820e8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142792cd0

// @f4 0x142792d30
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142792d40 {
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
}   // namespace f4m_142792d40

// @f4 0x142792d60
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142792d70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142792d70

// @f4 0x142792d90
// BSTArray<BSScript::ByteCode::Argument,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142792da0 {
// src: RTTI (mangled name ??1BSFixedString@@QEAA@XZ in the target's call)
struct BSFixedString {
    ~BSFixedString();
    uint32_t hash;
    uint32_t index;
};

namespace BSScript {
namespace ByteCode {
struct Argument {
    uint32_t type;
    BSFixedString text;
};
}  // namespace ByteCode
}  // namespace BSScript

// The game's array layout: heap-block header at 0, element count at 0x10.
struct ArgumentArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BSTArray_Clear_3(ArgumentArray* array, bool deallocate)
{
    BSScript::ByteCode::Argument* element =
        (BSScript::ByteCode::Argument*)array->data;
    if (element) {
        uint32_t size = array->size;
        if (size) {
            uint64_t remaining = size;
            do {
                uint32_t type = element->type;
                if (type == 1 || type == 2 || type == 8) {
                    element->text.~BSFixedString();
                }
                ++element;
                --remaining;
            } while (remaining);
        }
        if (deallocate) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_142792da0

// @f4 0x142792ee0
// BSTArray<BSScript::ByteCode::Argument,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142792ef0 {
// An entry in the dispatch table: a kind tag followed by the two words of the
// object it describes.
struct TaggedEntry {
    uint32_t kind;
    uint32_t value0;
    uint32_t value1;
};

// A dynamic array whose first member is its element storage.
struct TaggedEntryArray {
    TaggedEntry* entries;
};

extern "C" void BSFixedString_dtor(uint32_t* value);

// Walks the range [first, first + count) of the table and releases the object
// attached to every entry of a kind that owns one.
void BSTArray_DestructItems(TaggedEntryArray* table, uint32_t first, uint32_t count)
{
    TaggedEntry* entry = table->entries + first;
    for (uint32_t i = 0; i < count; ++i, ++entry)
    {
        if (entry->kind == 1 || entry->kind == 2 || entry->kind == 8)
            BSFixedString_dtor(&entry->value0);
    }
}
}   // namespace f4m_142792ef0

// @f4 0x142792f90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_142792fa0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_142792fa0

// @f4 0x142793020
// BSScript::Internal::CachedErrorMessageImpl<<lambda_101df2fa8f221612756e26cbcc27a354> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142793030 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_101df2fa_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_101df2fa_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142793030

// @f4 0x1427930a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2941130b797500212f7c3f53a9c0c1a2> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427930b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_2941130b_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_2941130b_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427930b0

// @f4 0x142793120
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3215cdc43d63422065bc965ccdcf40a9> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142793130 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, void*, void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_3(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Argument %u on instruction %s must be %s", apArg1->m8->m0->m0, apArg1->m8->m8->m8, apArg1->m8->m10);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_142793130

// @f4 0x1427931e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3e02586ccc052d8695ffe8150ef6ce94> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427931f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, int, void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_4(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Failed to read argument %u on instruction %u (%s)", apArg1->m8->m0->m0, apArg1->m8->m8->m0, apArg1->m8->m10->m8);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_1427931f0

// @f4 0x1427932a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3f09d96fbe7085a8947d5854f0bcc050> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427932b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_5(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Opcode too new for file version: 0x%Xh", apArg1->m8->m0->m0);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_1427932b0

// @f4 0x142793350
// BSScript::Internal::CachedErrorMessageImpl<<lambda_642ffadad618b8545202d33d495fd0b1> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142793360 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_642ffada_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_6(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_642ffada_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142793360

// @f4 0x1427933d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9fbbb53dc6d5854a1653d642e704e0b8> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427933e0 {
extern "C" void BSFixedString_ctor(void* string, const char* text);
extern "C" void* BSFixedString_op_shift_left(void* string, const char* text);
extern "C" void* BSFixedString_op_assign(void* destination, const void* source);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void atexit_f(void* function);

extern "C" char DAT_142c4bb83[];
extern "C" uint8_t QEmptyString_2_destroy_empty_2[];

// An interned fixed string.  src: reasoned name
struct BSFixedString
{
    const void* m_pData;  // 0x00
};

extern "C" BSFixedString DAT_1458d4170;
extern "C" uint32_t DAT_1458d4178;

// The opcode description.  src: reasoned name
struct OpcodeInfo
{
    uint8_t m_auGap00[8];
    uint8_t** m_pField08;   // 0x08
    BSFixedString m_kStr10; // 0x10
};

// src: reasoned name — returns the opcode name, formatting it on first use.
void Internal_CachedErrorMessageImpl_GetErrorMsg_7(OpcodeInfo* info, BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }

    if (info->m_kStr10.m_pData == DAT_1458d4170.m_pData)
    {
        char buffer[0x400];
        BSsprintf(buffer, 0x400, "Unknown opcode: 0x%Xh", **info->m_pField08);
        BSFixedString_op_shift_left(&info->m_kStr10, buffer);
    }

    BSFixedString_op_assign(out, &info->m_kStr10);
}
}   // namespace f4m_1427933e0

// @f4 0x142793480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2cee0234ecbf2d8c13b486af0d9b806> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142793490 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_a2cee023_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_8(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_a2cee023_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142793490

// @f4 0x142793500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f2b91fcc51bda1a5cc954202e5edc4a8> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142793510 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_9(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Function call has %u parameters, and we only support up to %d", apArg1->m8->m0->m0, 0x1ff);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_142793510

// @f4 0x1427935b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_1427935c0 {
struct HashEntry_1427935c0
{
    uint64_t value;     // 00
    HashEntry_1427935c0* next;    // 08
};

struct HashTable_1427935c0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1427935c0* BSTScatterTableKernel_GetNewEntry(HashTable_1427935c0* table, HashEntry_1427935c0* entries)
{
    HashEntry_1427935c0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1427935c0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1427935c0

// @f4 0x142793600
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:217
namespace f4m_142793610 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142793610

// @f4 0x142793620
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:215
namespace f4m_142793630 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_142793630

// @f4 0x142793640
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:213
namespace f4m_142793650 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_142793650

// @f4 0x142793650
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:701
namespace f4m_142793660 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_142793660(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_142793660

// @f4 0x142793670
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:148
namespace f4m_142793680 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_142793680

// @f4 0x142793680
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:148
namespace f4m_142793690 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_142793690

// @f4 0x142793690
// BSBitReader::Peek   bsbitstream.h:91
namespace f4m_1427936a0 {
struct Reader_1427936a0 {
    const uint64_t* words;  // 00
    uint64_t shift;         // 08
};

// The next count bits at the reader's position (spanning into the following word when needed).
uint64_t BSBitReader_Peek(const Reader_1427936a0* reader, uint64_t count)
{
    const uint64_t* words = reader->words;
    uint64_t shift = reader->shift;
    uint64_t value = words[0] >> shift;
    if (shift + count > 0x40) {
        value += words[1] << static_cast<uint8_t>(0x40 - shift);
    }
    return value & ((static_cast<uint64_t>(1) << count) - 1);
}
}   // namespace f4m_1427936a0

// @f4 0x1427936d0
// BSBitWriter::Poke   bsbitstream.h:234
namespace f4m_1427936e0 {
struct BitWriter_1427936e0
{
    uint64_t* words;  
    uint64_t bitPos;  
};

void BSBitWriter_Poke(BitWriter_1427936e0* writer, uint64_t value, uint64_t bitCount)
{
    uint64_t mask = (1ULL << bitCount) - 1;
    value &= mask;
    uint64_t* words = writer->words;
    uint64_t shift = writer->bitPos;
    words[0] = (words[0] & ~(mask << shift)) | (value << shift);
    if (writer->bitPos + bitCount > 64)
    {
        uint64_t remaining = 64 - writer->bitPos;
        writer->words[1] = (writer->words[1] & ~(mask >> remaining)) | (value >> remaining);
    }
}
}   // namespace f4m_1427936e0

// @f4 0x142793800
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:916
namespace f4m_142793810 {
// BSTScatterTableBase_Rehash: grows a scatter table with 32-bit keys and values: the capacity doubles (8 when it was 0), a new entry
// block comes from the table's scrap allocator (ScrapHeap_Allocate, 16-byte aligned), every new entry's chain link is
// cleared, each used entry of the old block is hashed (BSCRC32_GenerateCRC) and inserted again (BSTScatterTableKernel_SetAt_2), and the old
// block goes back to the allocator (ScrapHeap_Deallocate). The table (BSTScatterTable in CommonLibF4 BSTHashMap.h), its
// entries and the allocator are private stand-ins with field names in own words until include/ has them.

class ScrapAllocator
{
public:
    void* ScrapHeap_Allocate(uint64_t size, uint32_t alignment);
    void ScrapHeap_Deallocate(void* block);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry
{
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

class ScatterTable
{
public:
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableKernel_SetAt_2(ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x8];
    ScrapAllocator* allocator;
    ScatterEntry* entries;
};

void ScatterTable::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    ScatterEntry* newEntries =
        static_cast<ScatterEntry*>(allocator->ScrapHeap_Allocate(newCapacity * sizeof(ScatterEntry), 0x10));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        ScatterEntry* entry = newEntries;
        for (uint32_t count = newCapacity; count; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries)
    {
        ScatterEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(entries, hash, entry);
            }
            ++entry;
        }
        allocator->ScrapHeap_Deallocate(oldEntries);
    }
}
}   // namespace f4m_142793810

// @f4 0x1427938d0
// BSScript::UnlinkedTypes::Function::SetArgumentCount   bsscriptunlinkedtypes.h:240
namespace f4m_1427938e0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1427938e0
{
    explicit ScopedMemoryContext_1427938e0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1427938e0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSTArray_SetSize(void* array, uint32_t count) throw();

struct Holder_1427938e0
{
    char pad00[0x20];
    char first[0x20];       // 0x20
    char second[0x20];      // 0x40

    void UnlinkedTypes_Function_SetArgumentCount(uint32_t count);
};

void Holder_1427938e0::UnlinkedTypes_Function_SetArgumentCount(uint32_t count)
{
    ScopedMemoryContext_1427938e0 scope(0x15);
    BSTArray_SetSize(first, count);
    BSTArray_SetSize(second, count);
}
}   // namespace f4m_1427938e0

// @f4 0x142793980
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_142793990 {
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
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_142793990

// @f4 0x142793b10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_142793b20 {
struct FormIdEntry
{
    uint32_t id;
    uint32_t value;
    FormIdEntry* next;
};

struct FormIdSet;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FormIdSet* set, FormIdEntry* buckets, uint32_t hash,
                   const uint32_t& id, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash(FormIdSet* set);

struct FormIdSet
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;

    void BSTScatterTableBase_SetAtImpl_2(const uint32_t& id, const uint32_t& value);
};

void FormIdSet::BSTScatterTableBase_SetAtImpl_2(const uint32_t& id, const uint32_t& value)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC(&hashOutput, id, 0);
    uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(this, buckets, hash, id, value, &inserted))
        BSTScatterTableBase_Rehash(this);
}
}   // namespace f4m_142793b20

// @f4 0x142793bb0
// BSScript::UnlinkedTypes::Function::SetLocalCount   bsscriptunlinkedtypes.h:264
namespace f4m_142793bc0 {
// UnlinkedTypes_Function_SetLocalCount: applies a_value to both halves at +0x60 and +0x80 with the thread's context value
// set to 0x15.

extern __declspec(thread) uint32_t etMemContextS;

struct ValueHalf
{
    void BSTArray_SetSize(uint32_t a_value);
};

struct ValuePair
{
    void UnlinkedTypes_Function_SetLocalCount(uint32_t a_value);

    unsigned char pad00[0x60];
    ValueHalf first;
    unsigned char pad61[0x1f];
    ValueHalf second;
};

void ValuePair::UnlinkedTypes_Function_SetLocalCount(uint32_t a_value)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x15;
    first.BSTArray_SetSize(a_value);
    second.BSTArray_SetSize(a_value);
    etMemContextS = saved;
}
}   // namespace f4m_142793bc0

// @f4 0x142b491e0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b491f0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b491f0

// @f4 0x142b49210
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b49220 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b49220

// @f4 0x142b49240
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b49250 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b49250

// @f4 0x142b49270
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b49280 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b49280

// @f4 0x142b492a0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b492b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b492b0

// @f4 0x142c07bd0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07be0

// @f4 0x142c07be0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07bf0

// @f4 0x142c07bf0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07c00

// @f4 0x142c07c00
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07c10

// @f4 0x142c07c10
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07c20

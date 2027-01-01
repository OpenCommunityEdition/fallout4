#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x14279bcc0
// BSScript::LinkerProcessor::TypeCheckParents   bsscriptlinkerprocessor.cpp:1171
namespace f4m_14279bcd0 {
extern const BSFixedString sEmptyStateNameC_f; // sEmptyStateNameC

namespace BSScript {
class ObjectTypeInfo;
class LinkerProcessor;
struct ParentFunctionCheck;

class ParentTypeRef {
public:
    ParentTypeRef(const ParentTypeRef& other);
    ~ParentTypeRef();
    ObjectTypeInfo* get() const { return ptr; }

private:
    ObjectTypeInfo* ptr;
};

class ObjectTypeInfo {
public:
    enum ParentTraversalOrder { ThisTypeOnly = 2 };
    virtual ~ObjectTypeInfo();
    // ForEachStateFunction specialized for the parent-check visitor.
    int BSScript_ObjectTypeInfo_ForEachStateFunction(const BSFixedString&, ParentFunctionCheck&, ParentTraversalOrder) const;

    long refCount;
    BSFixedString sName;
    ParentTypeRef pParentTypeInfo;
};

inline ParentTypeRef::ParentTypeRef(const ParentTypeRef& other) : ptr(0)
{
    if (ObjectTypeInfo* parent = other.get()) {
        _InterlockedIncrement(&parent->refCount);
        ptr = parent;
    }
}

inline ParentTypeRef::~ParentTypeRef()
{
    ObjectTypeInfo* parent = ptr;
    if (parent && !_InterlockedDecrement(&parent->refCount))
        delete parent;
}

class LinkerProcessor {
protected:
    bool TypeCheckParents(const ObjectTypeInfo& aObjectType);
};

struct ParentFunctionCheck {
    LinkerProcessor* processor;
    ParentTypeRef& parent;
    const ObjectTypeInfo& child;
    bool& success;
};
}

// src: PC_PDB_2019 0x14279bcd0
bool BSScript::LinkerProcessor::TypeCheckParents(const ObjectTypeInfo& aObjectType)
{
    bool bsuccess = true;
    ParentTypeRef pparent(aObjectType.pParentTypeInfo);
    if (pparent.get()) {
        ParentFunctionCheck check = { this, pparent, aObjectType, bsuccess };
        aObjectType.BSScript_ObjectTypeInfo_ForEachStateFunction(sEmptyStateNameC_f, check, ObjectTypeInfo::ThisTypeOnly);
    }
    return bsuccess;
}
}   // namespace f4m_14279bcd0

// @f4 0x14279bda0
// BSScript::LinkerProcessor::InheritedFunctionMatch   bsscriptlinkerprocessor.cpp:1240
namespace f4m_14279bdb0 {
extern "C" const BSFixedString sEmptyStateNameC_f;

struct BSIntrusiveRefCounted
{
    volatile long m_uiRefCount;

    void IncRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <typename T>
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRef();
        }
    }

    template <typename T>
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
        {
            delete apObject;
        }
    }
};

template <typename T, typename RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;

    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        RefCount::Acquire(m_pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        RefCount::Acquire(m_pObject);
    }
    ~BSTSmartPointer()
    {
        RefCount::Release(m_pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = arOther.m_pObject;
            RefCount::Acquire(m_pObject);
            RefCount::Release(pOld);
        }
        return *this;
    }

    T& operator*() const { return *m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

namespace BSScript
{
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
    };

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool GetStateFunction(
            const BSFixedString& arStateName,
            const BSFixedString& arFuncName,
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& arOutFunc,
            bool abCheckEmptyState) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
    };

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor
    {
    protected:
        bool InheritedFunctionMatch(
            const IFunction& aFunc,
            const ObjectTypeInfo& aObjectTypeInfo,
            bool abMustExist);

        bool FunctionSignaturesMatch(
            const IFunction& aFunc1,
            const IFunction& aFunc2);
    };
}

// src: PC_PDB_2019 0x14279bdb0
bool BSScript::LinkerProcessor::InheritedFunctionMatch(
    const IFunction& aFunc,
    const ObjectTypeInfo& aObjectTypeInfo,
    bool abMustExist)
{
    bool bFound = false;
    bool bMatch = false;

    BSTSmartPointer<IFunction> potherFunc;
    BSTSmartPointer<ObjectTypeInfo> pParent;
    if (aObjectTypeInfo.GetStateFunction(sEmptyStateNameC_f, aFunc.GetName(), potherFunc, true))
    {
        bFound = true;
        bMatch = potherFunc && FunctionSignaturesMatch(aFunc, *potherFunc);
    }

    pParent = aObjectTypeInfo.pParentTypeInfo;
    if (!bFound && pParent)
    {
        bFound = bMatch = InheritedFunctionMatch(aFunc, *pParent, abMustExist);
    }

    if (abMustExist)
    {
        return bFound && bMatch;
    }

    return bFound ? bMatch : true;
}
}   // namespace f4m_14279bdb0

// @f4 0x14279bed0
// BSScript::LinkerProcessor::FunctionSignaturesMatch   bsscriptlinkerprocessor.cpp:1269
namespace f4m_14279bee0 {
struct String_142796a40;

class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ident_14279bee0
{
    uint64_t value;            
};

union Slot_14279bee0
{
    uint64_t all;              
    uint32_t low;              
};

struct Comparable_14279bee0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Ident_14279bee0* unk20(void* out) = 0;
    virtual uint32_t unk28() = 0;
    virtual void unk30(uint32_t index, BSFixedString* key, uint32_t* out) = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;
};

extern "C" void BSFixedString_ctor(String_142796a40*);

bool BSScript_LinkerProcessor_FunctionSignaturesMatch(void* unused, Comparable_14279bee0* first, Comparable_14279bee0* second)
{
    Slot_14279bee0 slotFirst;
    Slot_14279bee0 slotSecond;
    Ident_14279bee0* identSecond = second->unk20(&slotFirst);
    Ident_14279bee0* identFirst = first->unk20(&slotSecond);

    bool same = (identSecond->value == identFirst->value)
             && (first->unk48() == second->unk48())
             && (first->unk28() == second->unk28());

    for (uint32_t index = 0; same && index < first->unk28(); ++index)
    {
        BSFixedString key;
        BSFixedString_ctor(reinterpret_cast<String_142796a40*>(&key));

        slotFirst.all = 0;
        slotSecond.all = 0;
        slotFirst.low = 0;
        slotSecond.low = 0;

        first->unk30(index, &key, &slotFirst.low);
        second->unk30(index, &key, &slotSecond.low);

        same = (slotSecond.all == slotFirst.all);
    }

    return same;
}
}   // namespace f4m_14279bee0

// @f4 0x14279d600
// <lambda_61338f74f586bda617c214665a009445>::operator()   bsscriptlinkerprocessor.cpp:520
namespace f4m_14279d610 {
// <lambda_61338f74f586bda617c214665a009445>::operator() in BSScript::LinkerProcessor (BSScriptLinkerProcessor.cpp):
// the per-function callback while linking an object's functions. Converts the unlinked function (empty state); on
// failure posts an error naming the function and object (kError) and clears the shared result flag; when the
// result is still good and a function was built, inserts it into the type's function map (hash, SetAt, rehash and
// retry until it fits). Always continues the walk.
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_143083328 as the vptr (user OK 2026-12-03).
// The lambda itself is written as a closure struct with a FUN_ placeholder member for the same reason.

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    operator bool() const { return ptr != 0; }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity);

private:
    void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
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
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

template <class T>
inline void ErrorLogger::PostError(const T& arFunctor, Severity aeSeverity) {
    PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
}

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function;
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct ConvertFunctionClosure_14279d610;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};

// BSTScatterTableKernel<...BSFixedString -> BSTSmartPointer<IFunction>...> stand-in: the SetAt/Rehash instantiations
// bind as placeholders.
struct FunctionMapEntry_14279d610;
struct NoOpPreviousValueFunctor_14279d610 {};
class FunctionMap_14279d610 {
public:
    bool BSTScatterTableKernel_SetAt(FunctionMapEntry_14279d610* apEntries, unsigned int auiHash, const BSFixedString& arKey,
                       const BSTSmartPointer<IFunction>& arValue, NoOpPreviousValueFunctor_14279d610& arFunctor);   // SetAt
    void BSTScatterTableBase_Rehash();   // Rehash

    static unsigned int CalculateHash(const BSFixedString& arKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    void Insert(const BSFixedString& arKey, const BSTSmartPointer<IFunction>& arValue) {
        const unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor_14279d610 kFunctor;
        while (!BSTScatterTableKernel_SetAt(pEntries, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash();
    }

    char pad00[0x20];
    FunctionMapEntry_14279d610* pEntries;   // 20
};

class ObjectTypeInfo {
public:
    char pad00[0x140];
    FunctionMap_14279d610 FunctionMap;   // 140
};
}

extern BSFixedString sEmptyStateNameC_f;   // sEmptyStateNameC
extern const void* const DAT_143083328[];   // vtable of CachedErrorMessageImpl<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>

namespace BSScript {
// the error lambda's closure: [&arFunctionName, &arObject]
struct ConvertFunctionErrorClosure_14279d610 {
    ConvertFunctionErrorClosure_14279d610(const BSFixedString& arName, const UnlinkedTypes::Object& arObj) : arFunctionName(arName), arObject(arObj) {}
    static const void* const* Vtable() { return DAT_143083328; }

    const BSFixedString& arFunctionName;
    const UnlinkedTypes::Object& arObject;
};

enum ForEachResult_14279d610 { kStop = 0, kContinue = 1 };

// the per-function lambda's closure: [this, &arObject, &bResult, &arTypeInfo]
struct ConvertFunctionClosure_14279d610 {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    bool& bResult;
    ObjectTypeInfo& arTypeInfo;

    ForEachResult_14279d610 lambda_61338f74_op_call(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const;
};
}

// src: PC_PDB_2019 0x14279d610
BSScript::ForEachResult_14279d610 BSScript::ConvertFunctionClosure_14279d610::lambda_61338f74_op_call(const BSFixedString& arFunctionName, UnlinkedTypes::Function& arFunction) const {
    BSTSmartPointer<IFunction> spFunction;
    if (!pThis->ConvertFunction(arObject, arFunction, arFunctionName, sEmptyStateNameC_f, 0, spFunction)) {
        pThis->rErrorHandler.PostError(ConvertFunctionErrorClosure_14279d610(arFunctionName, arObject), ErrorLogger::kError);
        bResult = false;
    }
    if (bResult && spFunction)
        arTypeInfo.FunctionMap.Insert(arFunctionName, spFunction);
    return kContinue;
}
}   // namespace f4m_14279d610

// @f4 0x14279dc10
// <lambda_d986a7f59f74b108b5ca7506c17bff68>::operator()   bsscriptlinkerprocessor.cpp:651
namespace f4m_14279dc20 {
// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

public:
    static MemoryManager& Get();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* allocation, bool aligned);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::Get() // src: reasoned from lazy initialization
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
}

bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

namespace BSScript {

// src: reasoned from allocation and insertion
template <class T, class Allocator>
struct PropertyArray {
    Allocator allocator;
    BSTArrayBase header;

    const T* end() const
    {
        return header.size ? static_cast<const T*>(allocator.data) + header.size : nullptr;
    }

    template <class Function>
    void ForEach(Function& function) const
    {
        const T* current = nullptr;
        if (header.size)
            current = static_cast<const T*>(allocator.data);
        const T* end = this->end();

        for (; current != end; ++current) {
            if (function.lambda_ce12eb3e_op_call(*current) != 1)
                break;
        }
    }

    void Reserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&header, functor, allocator.capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        const uint32_t index = header.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != UINT32_MAX) {
            T* entry = static_cast<T*>(allocator.data) + index;
            if (entry)
                new (entry) T(value);
        }
    }
};

// src: PC_PDB_2019
class PropertyGroupInfo {
    friend struct ConvertPropertyGroup;
    PropertyGroupInfo(const BSFixedString& name, const BSFixedString& documentation, unsigned int flags);

public:
    ~PropertyGroupInfo();

    static void* operator new(size_t size)
    {
        return MemoryManager::Get().Allocate(size, 0, false);
    }

    static void operator delete(void* allocation)
    {
        MemoryManager::Get().Deallocate(allocation, false);
    }

    void AddRef() { _InterlockedIncrement(&refCount); }

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~PropertyGroupInfo();
            operator delete(this);
        }
    }

    long refCount;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSTArrayHeapAllocator> properties;
};

// src: reasoned from intrusive ownership of property groups
struct PropertyGroupPtr {
    PropertyGroupInfo* info;

    explicit PropertyGroupPtr(PropertyGroupInfo* value) : info(value)
    {
        if (info)
            info->AddRef();
    }

    PropertyGroupPtr(const PropertyGroupPtr& other) : info(other.info)
    {
        if (other.info)
            other.info->AddRef();
    }

    ~PropertyGroupPtr()
    {
        PropertyGroupInfo* retained = info;
        if (retained)
            retained->Release();
    }

    PropertyGroupPtr& operator=(const PropertyGroupPtr& other)
    {
        PropertyGroupInfo* incoming = other.info;
        PropertyGroupInfo* previous = info;
        if (incoming != previous) {
            if (incoming)
                incoming->AddRef();
            info = incoming;
            if (previous)
                previous->Release();
        }
        return *this;
    }
};

namespace UnlinkedTypes {

// src: PC_PDB_2019
struct PropertyGroupInfo {
    uint64_t unknown00;
    BSFixedString name;
    BSFixedString documentation;
    unsigned int flags;
    PropertyArray<void*, BSScrapArrayAllocator> properties;
};

} // namespace UnlinkedTypes

namespace Internal {

// src: PC_PDB_2019
struct LinkedType {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    PropertyArray<PropertyGroupPtr, BSScrapArrayAllocator> propertyGroups;
};

} // namespace Internal

// src: PC_PDB_2019
class ICachedErrorMessage;
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage*);

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* dispatchTable;
};

// src: PC_PDB_2019
class ErrorLogger {
    enum class Severity : int { Warning = 1 };

    void PostCachedError(const ICachedErrorMessage& message, Severity severity);

public:
    void PostWarning(const ICachedErrorMessage& message)
    {
        PostCachedError(message, Severity::Warning);
    }
};

// src: PC_PDB_2019
class LinkerProcessor {
public:
    uint64_t unknown00;
    uint64_t unknown08;
    ErrorLogger* errorLogger;
};

// src: reasoned from property group error captures
struct EmptyPropertyGroupMessage {
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;
};

extern const void* DAT_143083388;

// src: reasoned from cached error dispatch and string storage
struct CachedPropertyGroupMessage {
    ICachedErrorMessage base;
    const EmptyPropertyGroupMessage* formatter;
    BSFixedString text;

    CachedPropertyGroupMessage(const EmptyPropertyGroupMessage& message)
        : formatter(SetFormatter(message))
    {
    }

    const EmptyPropertyGroupMessage* SetFormatter(const EmptyPropertyGroupMessage& message)
    {
        base.dispatchTable = &DAT_143083388;
        return &message;
    }
};

// src: reasoned from property conversion captures
struct ConvertProperty {
    Internal::LinkedType& linkedType;
    PropertyGroupPtr& newGroupInfo;
    const void* properties;
    LinkerProcessor* const& processor;
    UnlinkedTypes::PropertyGroupInfo*& group;
    const BSFixedString& objectName;

    int lambda_ce12eb3e_op_call(void* const& entry) const;
};

// src: reasoned from property group conversion captures
struct ConvertPropertyGroup {
    PropertyGroupPtr& ungrouped;
    Internal::LinkedType& linkedType;
    const void* properties;
    LinkerProcessor* processor;
    const BSFixedString& objectName;

    int lambda_d986a7f5_op_call(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const;
};

} // namespace BSScript

extern const BSFixedString sUngroupedPropertyGroupNameC;

// src: PC_PDB_2019 0x14279dc20
int BSScript::ConvertPropertyGroup::lambda_d986a7f5_op_call(UnlinkedTypes::PropertyGroupInfo* apCurInfo) const
{
    if (apCurInfo) {
        if (apCurInfo->properties.header.size > 0) {
            PropertyGroupPtr pnewGroupInfo(new PropertyGroupInfo(apCurInfo->name, apCurInfo->documentation,
                                                                   apCurInfo->flags));
            pnewGroupInfo.info->properties.Reserve(apCurInfo->properties.header.size);
            if (apCurInfo->name.data == sUngroupedPropertyGroupNameC.data)
                ungrouped = pnewGroupInfo;

            ConvertProperty convert = {linkedType, pnewGroupInfo, properties, processor,
                                       apCurInfo, objectName};
            apCurInfo->properties.ForEach(convert);
            linkedType.propertyGroups.Add(pnewGroupInfo);
        } else {
            EmptyPropertyGroupMessage format = {apCurInfo, objectName};
            ErrorLogger* logger = processor->errorLogger;
            CachedPropertyGroupMessage message(format);
            logger->PostWarning(message.base);
        }
    }
    return 1;
}
}   // namespace f4m_14279dc20

// @f4 0x1427a2110
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_1427a2120 {
// BSTScatterTableBase<BSFixedString -> UnlinkedTypes::Function*, scrap allocator>::KillTable<lambda> as used by
// BSScript::LinkerProcessor while linking a state's functions: for every used entry the lambda converts the unlinked
// function (posting an error naming function, state and object and clearing the shared result on failure), adds the
// converted function to the linked type while the result is still good, and frees the unlinked function; then the
// entry is emptied. With abFreeMemory the entry block goes back to the scrap heap. The free counts are reset.
// No exception frame in the game: builds without /EHsc.
// Q14: KillTable's own name and CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>'s vtable carry VC2012
// lambda hashes (they depend on the source path), so the table is a stand-in with a FUN_ placeholder member and a
// novtable stand-in installs extern DAT_143083370 as the vptr (user OK 2026-12-03). The lambda body is __forceinline
// (the game inlines it into KillTable).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class ScrapHeap {
public:
    void Deallocate(void* apMemory);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    T* ptr;
};

template <class Key, class T>
class BSTScrapHashMap;

// objects built with the thread scrap heap keep the heap pointer in the 8 bytes before them
template <class T>
inline void ScrapHeapDelete_1427a2120(T* apObject) {
    apObject->~T();
    ScrapHeap** ppBlock = reinterpret_cast<ScrapHeap**>(apObject) - 1;
    (*ppBlock)->Deallocate(ppBlock);
}

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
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
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};

struct LinkedType {
    char pad00[0xd8];
    char kPropertyMap[0x30];   // d8: BSTScrapHashMap<BSFixedString, unsigned int>
    const BSTScrapHashMap<BSFixedString, unsigned int>* GetPropertyMap() const {
        return reinterpret_cast<const BSTScrapHashMap<BSFixedString, unsigned int>*>(kPropertyMap);
    }
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IFunction {
public:
    virtual ~IFunction();
    volatile long uiRefCount;   // 08
};

namespace UnlinkedTypes {
struct Object;
class Function {
public:
    ~Function();
};
}

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct LinkStateFunctionsClosure_1427a2120;
protected:
    bool ConvertFunction(const UnlinkedTypes::Object& arObject, UnlinkedTypes::Function& arFunction, const BSFixedString& arFunctionName,
                         const BSFixedString& arStateName, const BSTScrapHashMap<BSFixedString, unsigned int>* apPropertyMap,
                         BSTSmartPointer<IFunction>& arConvertedFunction);
    bool AddFunction(const BSTSmartPointer<IFunction>& aspFunction, Internal::LinkedType& arType);

    void* pVM;                     // 08
    ErrorLogger& rErrorHandler;    // 10
};
}

extern const void* const DAT_143083370[];   // vtable of CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>

namespace BSScript {
// the conversion-error lambda's closure: [&arFunctionName, &arStateName, &arObject]
struct ConvertStateFunctionErrorClosure_1427a2120 {
    ConvertStateFunctionErrorClosure_1427a2120(const BSFixedString& arName, const BSFixedString& arState, const UnlinkedTypes::Object& arObj)
        : arFunctionName(arName), arStateName(arState), arObject(arObj) {}
    static const void* const* Vtable() { return DAT_143083370; }

    const BSFixedString& arFunctionName;
    const BSFixedString& arStateName;
    const UnlinkedTypes::Object& arObject;
};

// the per-function lambda's closure: [this, &arObject, &arStateName, &arLinkedType, &bResult]
struct LinkStateFunctionsClosure_1427a2120 {
    LinkerProcessor* pThis;
    const UnlinkedTypes::Object& arObject;
    const BSFixedString& arStateName;
    Internal::LinkedType& arLinkedType;
    bool& bResult;

    __forceinline void operator()(const BSFixedString& arFunctionName, UnlinkedTypes::Function* apFunction) const {
        if (apFunction) {
            BSTSmartPointer<IFunction> spFunction;
            if (!pThis->ConvertFunction(arObject, *apFunction, arFunctionName, arStateName, arLinkedType.GetPropertyMap(), spFunction)) {
                pThis->rErrorHandler.PostError(ConvertStateFunctionErrorClosure_1427a2120(arFunctionName, arStateName, arObject), ErrorLogger::kError);
                bResult = false;
            }
            if (bResult)
                pThis->AddFunction(spFunction, arLinkedType);
            ScrapHeapDelete_1427a2120(apFunction);
        }
    }
};
}

// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UnlinkedTypes::Function*, ..., BSTScatterTableScrapAllocator<...>, 8>>
struct FunctionTableEntry_1427a2120 {
    BSFixedString kKey;                          // 00
    BSScript::UnlinkedTypes::Function* pValue;   // 08
    FunctionTableEntry_1427a2120* pNext;         // 10
};

class FunctionTable_1427a2120 {
public:
    template <class F>
    void BSTScatterTableBase_KillTable(F& aFunctor, bool abFreeMemory);

    unsigned int uiPad00;                     // 00
    unsigned int uiCapacity;                  // 04
    unsigned int uiFree;                      // 08
    unsigned int uiLastFree;                  // 0c
    FunctionTableEntry_1427a2120* pSentinel;  // 10
    ScrapHeap* pHeap;                         // 18
    FunctionTableEntry_1427a2120* pEntries;   // 20
};

// src: PC_PDB_2019 0x1427a2120 (KillTable<lambda>)
template <>
void FunctionTable_1427a2120::BSTScatterTableBase_KillTable<BSScript::LinkStateFunctionsClosure_1427a2120>(BSScript::LinkStateFunctionsClosure_1427a2120& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        FunctionTableEntry_1427a2120* pEntry = pEntries;
        for (unsigned int uiCount = uiCapacity; uiCount != 0; ++pEntry) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->kKey, pEntry->pValue);
                pEntry->pNext = 0;
                pEntry->kKey.~BSFixedString();
            }
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
}
}   // namespace f4m_1427a2120

// @f4 0x1427a69f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::PropertyTypeInfo>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::PropertyTypeInfo>
namespace f4m_1427a6a00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* pPtr;
};

struct PropertyTypeInfo {
    BSFixedString parentObjName;
    BSFixedString propertyName;
    uint64_t type;
    uint64_t pad18;
    BSTSmartPointer<IFunction> getFunction;
    BSTSmartPointer<IFunction> setFunction;
    uint64_t autoVarIndex;
    BSFixedString docString;
};

class ObjectTypeInfo {
public:
    struct PropertyInfo_1427a6a00 {
        ~PropertyInfo_1427a6a00();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1427a6a00
ObjectTypeInfo::PropertyInfo_1427a6a00::~PropertyInfo_1427a6a00() {
}

} // namespace BSScript
}   // namespace f4m_1427a6a00

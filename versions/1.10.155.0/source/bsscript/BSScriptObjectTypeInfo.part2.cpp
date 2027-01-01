#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x1426f45c0
// BSScript::ObjectTypeInfo::ConstructObjectMemberVars   bsscriptobjecttypeinfo.cpp:1416
namespace f4m_1426f45d0 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

namespace BSScript {

class TypeInfo {
public:
    TypeInfo(const TypeInfo& arType) : uiRawType(arType.uiRawType) {}
    uint64_t uiRawType;
};

namespace { struct InitObjectMembersFunctor; }
class ObjectTypeInfo;

class Variable {
public:
    Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    TypeInfo VarType;
    uint64_t uiValue;
private:
    friend class ObjectTypeInfo;
    void Assign(const Variable& arSrc);
};

class IComplexType {
public:
    virtual ~IComplexType();
    uint32_t uiRefCount;
};

struct UserFlagInfo { BSFixedString sName; };
struct VariableInfo { BSFixedString sName; TypeInfo kType; uint64_t uiPad; };
struct InitialValue { uint32_t uiVariableIndex; Variable kValue; };

class ObjectTypeInfo : public IComplexType {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    enum ParentTraversalOrder { kParentsFirst = 0, kParentsLast = 1 };

    template <class F>
    BSContainer::ForEachResult ForEachVariable(F& arFunctor, ParentTraversalOrder aeOrder) const;
    BSContainer::ForEachResult BSScript_ObjectTypeInfo_ForEachVariable(InitObjectMembersFunctor& arFunctor, ParentTraversalOrder aeOrder) const;

    void ConstructObjectMemberVars(Variable* apVars) const;

    VariableInfo* GetVariableIter() const { return reinterpret_cast<VariableInfo*>(static_cast<UserFlagInfo*>(pData) + uiUserFlagCount); }
    InitialValue* GetInitialValueIter() const { return reinterpret_cast<InitialValue*>(GetVariableIter() + uiVariableCount); }

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    char kPropertyGroups[0x18];
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

namespace {
struct InitObjectMembersFunctor {
    InitObjectMembersFunctor(Variable* apVars) : pVars(apVars) {}
    __forceinline BSContainer::ForEachResult operator()(const VariableInfo& arInfo, uint64_t auiFlags) {
        __assume(auiFlags < 64);
        new (pVars) Variable(arInfo.kType);
        ++pVars;
        return BSContainer::kContinue;
    }
    Variable* pVars;
};
}

template <class F>
__forceinline BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(F& arFunctor, ParentTraversalOrder aeOrder) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (eLinkedValid == kLinkedValid) {
        if (pParentTypeInfo)
            eResult = pParentTypeInfo->BSScript_ObjectTypeInfo_ForEachVariable(arFunctor, aeOrder);
        uint64_t uiFlagIndex = 0;
        VariableInfo* pIter = GetVariableIter();
        VariableInfo* pEnd = pIter + uiVariableCount;
        for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter) {
            if (uiVariableUserFlagCount > 0) {
                if (uiVariableUserFlagCount < 32)
                    uiFlagIndex += uiVariableUserFlagCount;
                else
                    uiFlagIndex += 32;
                uiFlagIndex &= 0x3f;
            }
            eResult = arFunctor(*pIter, uiFlagIndex);
        }
    }
    return eResult;
}

// src: PC_PDB_2019 0x1426f45d0
void ObjectTypeInfo::ConstructObjectMemberVars(Variable* apVars) const
{
    MemoryContextScope kScope(0x14);
    InitObjectMembersFunctor functor(apVars);
    ForEachVariable(functor, kParentsFirst);
    for (const ObjectTypeInfo* pType = this; pType && pType->eLinkedValid == kLinkedValid; pType = pType->pParentTypeInfo) {
        uint32_t uiCount = pType->uiInitialValueCount;
        if (uiCount) {
            InitialValue* pIter = pType->GetInitialValueIter();
            InitialValue* pEnd = pIter + uiCount;
            for (; pIter != pEnd; ++pIter)
                apVars[pIter->uiVariableIndex].Assign(pIter->kValue);
        }
    }
}

}
}   // namespace f4m_1426f45d0

// @f4 0x1426f4770
// BSScript::ObjectTypeInfo::GetVariableIndex   bsscriptobjecttypeinfo.cpp:1345
namespace f4m_1426f4780 {
class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSScript
{
class PropertyGroupInfo;

class IComplexType
{
public:
    virtual ~IComplexType();
    unsigned int uiRefCount;
};

class ObjectTypeInfo : public IComplexType
{
public:
    unsigned int GetVariableIndex(const BSFixedString& asName) const;

private:
    // One user flag entry (8 bytes in the data block).
    struct UserFlagInfo
    {
        BSFixedString sName;
    };

    // One script variable entry (24 bytes in the data block).
    struct VariableInfo
    {
        BSFixedString sName;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
    };

    template <class T>
    const T* BinarySearch(const T* apArray, unsigned int auiCount, const char* apName) const;

    // The data block starts with the user flags; the variables follow them.
    const UserFlagInfo* GetUserFlagIter() const { return static_cast<const UserFlagInfo*>(pData); }
    const VariableInfo* GetVariableIter() const { return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount); }

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1426f4780
unsigned int ObjectTypeInfo::GetVariableIndex(const BSFixedString& asName) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
    unsigned int uiIndex = (unsigned int)-1;
    for (const ObjectTypeInfo* pType = this; pType && pType->eLinkedValid == 3; pType = pType->pParentTypeInfo.pPtr)
    {
        const char* pName = asName.QString();
        const VariableInfo* pVariable = pType->BinarySearch(pType->GetVariableIter(), pType->uiVariableCount, pName);
        if (pVariable)
        {
            unsigned int uiLocalIndex = (unsigned int)(pVariable - pType->GetVariableIter());
            unsigned int uiParentCount = 0;
            for (const ObjectTypeInfo* pParent = pType->pParentTypeInfo.pPtr; pParent && pParent->eLinkedValid == 3;
                 pParent = pParent->pParentTypeInfo.pPtr)
            {
                uiParentCount += pParent->uiVariableCount;
            }
            uiIndex = uiParentCount + uiLocalIndex;
        }
    }
    return uiIndex;
}
}
}   // namespace f4m_1426f4780

// @f4 0x1426f4a10
// BSScript::ObjectTypeInfo::Clear   bsscriptobjecttypeinfo.cpp:175
namespace f4m_1426f4a20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global new over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_VM_TYPES = 0x15
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code. The
// thread's present context is etMemContextS in the PDB: the shared Setting header declares it as a thread-local word
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, its member and QString; the kit's BSFixedString.h is flag-only and
// declares no member, so this private stand-in carries the PDB's)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// BSFixedString::QEmptyString in the 1.10.155 PDB (src: PC_PDB_2019 for the name BSShaderDataEmptyPath, the shared map's name for
// it): the function and its function-local static `empty` bind under that name
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, its member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr, the constructors, the destructor, the
// assignments and the dereference, with their parameters)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefCountPolicy<T>::Acquire(apObject); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        if (apRhs != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the destructor and Clear with its body as
// the template defines it, and its parameter)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

namespace BSScript
{
    class IFunction;
    class ObjectTypeInfo;
    class PropertyGroupInfo;
    class Stack;
    class StackFrame;

    class ErrorLogger;

    namespace Internal
    {
        class VirtualMachine;
    }

    class IComplexType;

    // src: PDB 1.10.155 (class TypeInfo, its enumeration; the size, 0x8, the union at 0 left as a gap)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };

        unsigned char unknown000[0x8];
    };

    // src: PDB 1.10.155 (class IComplexType, its base and virtual slots; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class IFunction, its base, virtual slots and the size, 0x10)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        enum CallResult;
        enum FunctionType;

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual TypeInfo GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam(unsigned int, BSFixedString&, TypeInfo&) const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual FunctionType GetFunctionType() const = 0;
        virtual unsigned int GetUserFlags() const = 0;
        virtual const BSFixedString& GetDocString() const = 0;
        virtual void InsertLocals(StackFrame&) const = 0;
        virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>&, ErrorLogger&,
                                Internal::VirtualMachine&, bool) const = 0;
        virtual const BSFixedString& GetSourceFilename() const = 0;
        virtual bool TranslateIPToLineNumber(unsigned int, unsigned int&) const = 0;
        virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString&) const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool) = 0;
    };

    class StackFrame;

    // src: PDB 1.10.155 (class Variable, its members and destructor, and its private Cleanup; the size, 0x10)
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Cleanup();
    };

    // src: PDB 1.10.155 (class PropertyGroupInfo, its base, members and destructor; the size, 0x38)
    class PropertyGroupInfo : public BSIntrusiveRefCounted
    {
    public:
        ~PropertyGroupInfo() {}

        BSFixedString sGroupName;
        BSFixedString sDocString;
        unsigned int uiUserFlags;
        BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
    };

    // src: PDB 1.10.155 (class PropertyTypeInfo, its nested enumeration and members; the size, 0x40)
    class PropertyTypeInfo
    {
    public:
        enum Permissions
        {
            NONE = 0,
            READ_ONLY = 1,
            WRITE_ONLY = 2,
            READ_WRITE = 3
        };

        ~PropertyTypeInfo() {}

        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        Permissions ePermissions;
        uint8_t unknown01c[4];
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members, the nested structs and enumeration, the methods
    // QValid, QLinked, the Q accessors and Clear; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        enum ParentTraversalOrder
        {
            PARENTS_FIRST = 0,
            THIS_TYPE_ONLY = 1,
            PARENTS_LAST = 2
        };

        // src: PDB 1.10.155 (class UserFlagInfo, its member and destructor; the size, 0x8)
        class UserFlagInfo
        {
        public:
            ~UserFlagInfo()
            {
                // the low bit of uiData is the set-on-object flag (QSetOnObject), the rest is the name's pooled string: clear the flag, then release the string
                uiData &= ~1ULL;
                reinterpret_cast<BSFixedString*>(this)->~BSFixedString();
            }

            unsigned __int64 uiData;
        };

        // src: PDB 1.10.155 (struct VariableInfo, its members; the size, 0x18)
        struct VariableInfo
        {
            ~VariableInfo() {}

            BSFixedString name;
            TypeInfo type;
            bool isConst;
            uint8_t unknown011[7];
        };

        // src: PDB 1.10.155 (struct InitialValueInfo, its members; the size, 0x18)
        struct InitialValueInfo
        {
            ~InitialValueInfo() {}

            unsigned int uiVariableIndex;
            uint8_t unknown004[4];
            Variable initialValue;
        };

        // src: PDB 1.10.155 (struct PropertyInfo, its members; the size, 0x48)
        struct PropertyInfo
        {
            ~PropertyInfo() {}

            BSFixedString name;
            PropertyTypeInfo info;
        };

        // src: PDB 1.10.155 (struct NamedStateInfo, its members; the size, 0x10)
        struct NamedStateInfo
        {
            ~NamedStateInfo() {}

            const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QMemberFunctions() const
            {
                return reinterpret_cast<const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                    reinterpret_cast<const char*>(this) + uiMemberFunctionOffset);
            }

            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QMemberFunctions()
            {
                return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                    reinterpret_cast<char*>(this) + uiMemberFunctionOffset);
            }

            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
        };

        // src: PDB 1.10.155 (struct UnlinkedNativeFunction, its members and constructor; the size, 0x10)
        struct UnlinkedNativeFunction
        {
            UnlinkedNativeFunction(UnlinkedNativeFunction* apNext, IFunction* apFunc) : pNext(apNext), spFunc(apFunc) {}

            UnlinkedNativeFunction* pNext;
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> spFunc;
        };

        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool QLinked() const { return eLinkedValid == LINKED_VALID; }
        bool QValid() const { return eLinkedValid == LINKED_INVALID || eLinkedValid == LINKED_VALID; }

        void Clear(bool abForReload);

        UserFlagInfo* QUserFlags()
        {
            return reinterpret_cast<UserFlagInfo*>(pData);
        }
        const UserFlagInfo* QUserFlags() const;

        VariableInfo* QVariables()
        {
            return reinterpret_cast<VariableInfo*>(reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo));
        }
        const VariableInfo* QVariables() const;

        InitialValueInfo* QInitialValues()
        {
            return reinterpret_cast<InitialValueInfo*>(reinterpret_cast<char*>(pData) +
                                                       uiUserFlagCount * sizeof(UserFlagInfo) +
                                                       uiVariableCount * sizeof(VariableInfo));
        }
        const InitialValueInfo* QInitialValues() const;

        PropertyInfo* QProperties()
        {
            return reinterpret_cast<PropertyInfo*>(reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                                                   uiVariableCount * sizeof(VariableInfo) +
                                                   uiInitialValueCount * sizeof(InitialValueInfo));
        }
        const PropertyInfo* QProperties() const;

        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QStaticFunctions()
        {
            return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                uiPropertyCount * sizeof(PropertyInfo));
        }
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QStaticFunctions() const;

        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QEmptyStateMemberFunctions()
        {
            return reinterpret_cast<BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(
                reinterpret_cast<char*>(pData) + uiUserFlagCount * sizeof(UserFlagInfo) +
                uiVariableCount * sizeof(VariableInfo) + uiInitialValueCount * sizeof(InitialValueInfo) +
                uiPropertyCount * sizeof(PropertyInfo) +
                uiStaticFunctionCount * sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>));
        }
        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QEmptyStateMemberFunctions() const;

        NamedStateInfo* QNamedStates()
        {
            return reinterpret_cast<NamedStateInfo*>(reinterpret_cast<char*>(pData) +
                                                     uiUserFlagCount * sizeof(UserFlagInfo) +
                                                     uiVariableCount * sizeof(VariableInfo) +
                                                     uiInitialValueCount * sizeof(InitialValueInfo) +
                                                     uiPropertyCount * sizeof(PropertyInfo) +
                                                     uiStaticFunctionCount *
                                                         sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>) +
                                                     uiEmptyStateMemberFunctionCount *
                                                         sizeof(BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>));
        }
        const NamedStateInfo* QNamedStates() const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

// src: PC_PDB_2019 0x1426f4a20
void ObjectTypeInfo::Clear(bool abForReload)
{
    AutoMemContext memContext(MC_VM_TYPES, false, __FILE__, __LINE__);

    if (QValid())
    {
        UnlinkedNativeFunction* pUnlinkedFunctions = 0;

        for (UserFlagInfo* pUserFlag = QUserFlags(), *pEndUserFlags = pUserFlag + uiUserFlagCount; pUserFlag < pEndUserFlags; ++pUserFlag)
            pUserFlag->~UserFlagInfo();

        for (VariableInfo* pVariable = QVariables(), *pEndVariables = pVariable + uiVariableCount; pVariable < pEndVariables; ++pVariable)
            pVariable->~VariableInfo();

        for (InitialValueInfo* pInitialValue = QInitialValues(), *pEndInitialValues = pInitialValue + uiInitialValueCount; pInitialValue < pEndInitialValues; ++pInitialValue)
            pInitialValue->~InitialValueInfo();

        for (PropertyInfo* pProperty = QProperties(), *pEndProperties = pProperty + uiPropertyCount; pProperty < pEndProperties; ++pProperty)
            pProperty->~PropertyInfo();

        for (BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* pStaticFunction = QStaticFunctions(),
             *pEndStaticFunctions = pStaticFunction + uiStaticFunctionCount;
             pStaticFunction < pEndStaticFunctions; ++pStaticFunction)
        {
            if (abForReload && pStaticFunction->GetPtr()->GetIsNative())
                pUnlinkedFunctions = new UnlinkedNativeFunction(pUnlinkedFunctions, pStaticFunction->GetPtr());
            pStaticFunction->~BSTSmartPointer();
        }

        for (BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* pEmptyStateMemberFunction =
                 QEmptyStateMemberFunctions(),
             *pEndEmptyStateMemberFunctions = pEmptyStateMemberFunction + uiEmptyStateMemberFunctionCount;
             pEmptyStateMemberFunction < pEndEmptyStateMemberFunctions; ++pEmptyStateMemberFunction)
        {
            if (abForReload && pEmptyStateMemberFunction->GetPtr()->GetIsNative())
                pUnlinkedFunctions = new UnlinkedNativeFunction(pUnlinkedFunctions, pEmptyStateMemberFunction->GetPtr());
            pEmptyStateMemberFunction->~BSTSmartPointer();
        }

        for (NamedStateInfo* pNamedState = QNamedStates(),
             *pEndNamedStates = pNamedState + uiNamedStateCount;
             pNamedState < pEndNamedStates; ++pNamedState)
        {
            for (BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* pMemberFunction =
                     pNamedState->QMemberFunctions(),
                 *pEndMemberFunctions = pMemberFunction + pNamedState->uiMemberFunctionCount;
                 pMemberFunction < pEndMemberFunctions; ++pMemberFunction)
            {
                if (abForReload && pMemberFunction->GetPtr()->GetIsNative())
                    pUnlinkedFunctions = new UnlinkedNativeFunction(pUnlinkedFunctions, pMemberFunction->GetPtr());
                pMemberFunction->~BSTSmartPointer();
            }
            pNamedState->~NamedStateInfo();
        }

        void* pAllocatedData = pData; // Q14: a copy of pData for the Deallocate call, kept for the bytes (the PDB lists no such local; Deallocate(pData, false) written straight makes the target DIFFER)
        MemoryManager::Instance().Deallocate(pAllocatedData, false);
        pData = pUnlinkedFunctions;
    }
    else if (!abForReload)
    {
        UnlinkedNativeFunction* pUnlinkedFunction = reinterpret_cast<UnlinkedNativeFunction*>(pData);
        while (pUnlinkedFunction)
        {
            UnlinkedNativeFunction* pNext = pUnlinkedFunction->pNext;
            delete pUnlinkedFunction;
            pUnlinkedFunction = pNext;
        }
        pData = 0;
    }

    sDocString = BSShaderDataEmptyPath();
    eLinkedValid = NOT_LINKED;
    uiUserFlagCount = 0;
    uiVariableCount = 0;
    uiVariableUserFlagCount = 0;
    uiInitialValueCount = 0;
    uiPropertyCount = 0;
    uiStaticFunctionCount = 0;
    uiEmptyStateMemberFunctionCount = 0;
    uiNamedStateCount = 0;
    uiInitialState = 0;
    kPropertyGroups.Clear(true);

    if (!abForReload)
    {
        sName = BSShaderDataEmptyPath();
        pParentTypeInfo = 0;
    }
}
}
}   // namespace f4m_1426f4a20

// @f4 0x1426f7b50
// <lambda_dfe4d123cbe843d1537e9e7e0e255800>::operator()   bsscriptobjecttypeinfo.cpp:458
namespace f4m_1426f7b60 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class BSFixedString
{
public:
    unsigned int QLength() const;
    BSFixedString& operator=(const BSFixedString& arOther);

    const char* pData;
};

extern BSFixedString sUngroupedPropertyGroupNameC_f;   // sUngroupedPropertyGroupNameC

// A private BSTArray: the shared header has the base types only.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    template <class U, class OtherAllocator>
    bool AppendTo(BSTArray<U, OtherAllocator>& arDest) const;

    Allocator kAllocator;
};

// Intrusive reference policy: the object holds its own count.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(&apObject->iRefCount);
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::GetSingleton().Deallocate(apObject, false);
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {

class PropertyGroupInfo
{
public:
    ~PropertyGroupInfo();

    long iRefCount;
    unsigned int uiUnknown04;                    // meaning unknown
    BSFixedString sUnknown08;                    // meaning unknown
    BSFixedString sGroupName;
    unsigned int uiFlags;                        // meaning unknown
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

struct PropertyGroupData
{
    unsigned long long uiUnknown00;              // meaning unknown
    BSFixedString sObjectName;
    BSFixedString sGroupName;
    unsigned int uiFlags;                        // meaning unknown
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

typedef BSTSmartPointer<PropertyGroupInfo> PropertyGroupInfoPtr;

class ObjectTypeInfo
{
private:
    static void FindOrCreatePropertyGroupForMerge(BSTArray<PropertyGroupInfoPtr, BSTArrayHeapAllocator>& akGroups,
                                                  const BSFixedString& asObjectName,
                                                  const BSFixedString& asGroupName,
                                                  PropertyGroupInfoPtr& arResult);

public:
    // src: PC_PDB_2019 0x1426f7b60
    // The PDB names this a lambda in BSScriptObjectTypeInfo.cpp; written here as a named functor with its captures.
    struct MergePropertyGroupLambda
    {
        BSTArray<PropertyGroupInfoPtr, BSTArrayHeapAllocator>* pGroups;
        PropertyGroupInfoPtr* pExistingGroup;
        int iMode;

        int operator()(PropertyGroupData* const& akNewData) const;
    };
};


int ObjectTypeInfo::MergePropertyGroupLambda::operator()(PropertyGroupData* const& akNewData) const
{
    if (akNewData)
    {
        PropertyGroupInfoPtr spFound;
        FindOrCreatePropertyGroupForMerge(*pGroups, akNewData->sObjectName, akNewData->sGroupName, spFound);
        akNewData->kPropertyNames.AppendTo(spFound.pPtr->kPropertyNames);

        if (iMode == 0)
        {
            if (akNewData->sGroupName.QLength())
                spFound.pPtr->sGroupName = akNewData->sGroupName;
            spFound.pPtr->uiFlags = akNewData->uiFlags;
        }

        if (akNewData->sObjectName.pData == sUngroupedPropertyGroupNameC_f.pData)
            *pExistingGroup = spFound;
    }
    return true;
}

}
}   // namespace f4m_1426f7b60

// @f4 0x1426f8190
// BSSwap<BSScript::ObjectTypeInfo::PropertyInfo>   bscoreutils.h:112
namespace f4m_1426f81a0 {
// A script function object with an intrusive reference count.
class ScriptFunction
{
public:
    void** vftable;          // 0x00
    volatile long refCount;  // 0x08
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class ScriptFunctionPtr
{
public:
    ScriptFunction* pPtr;

    ScriptFunctionPtr() : pPtr(nullptr) {}
    ~ScriptFunctionPtr()
    {
        ScriptFunction* ptr = pPtr;
        if (ptr != nullptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ((void (__fastcall *)(ScriptFunction*, int))ptr->vftable[0])(ptr, 1);
    }
};

namespace BSScript
{
    class PropertyTypeInfo
    {
    public:
        BSFixedString sParentObjName;    // 0x00
        BSFixedString sPropertyName;     // 0x08
        uint64_t kType;                  // 0x10
        uint64_t ePermissions;           // 0x18
        ScriptFunctionPtr kGetFunction;  // 0x20
        ScriptFunctionPtr kSetFunction;  // 0x28
        uint64_t uiAutoVarIndex;         // 0x30
        BSFixedString sDocString;        // 0x38

        PropertyTypeInfo();
        PropertyTypeInfo(const PropertyTypeInfo& other);
        PropertyTypeInfo& operator=(const PropertyTypeInfo& other);
    };

    struct ObjectTypeInfo
    {
        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };
    };
}

// src: PC_PDB_2019 0x1426f81a0
template <typename T>
void BSSwap(T& at1, T& at2)
{
    T temp(at2);
    at2 = at1;
    at1 = temp;
}

template void BSSwap<BSScript::ObjectTypeInfo::PropertyInfo>(
    BSScript::ObjectTypeInfo::PropertyInfo& at1, BSScript::ObjectTypeInfo::PropertyInfo& at2);
}   // namespace f4m_1426f81a0

// @f4 0x1426f9280
// BSScript::ObjectTypeInfo::QuickSortRecursive<BSScript::ObjectTypeInfo::NamedStateInfo>   bsscriptobjecttypeinfo.cpp:1498
namespace f4m_1426f9290 {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern char const* BSFixedString_QString(BSFixedString const* self);
extern void BSSwap_f(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct NamedStateInfo {
        BSFixedString name;
        unsigned memberFunctionCount : 9;
        unsigned memberFunctionOffset : 23;
    };
private:
    template<class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template<>
// src: PC_PDB_2019 0x1426f9290
void ObjectTypeInfo::QuickSortRecursive< ObjectTypeInfo::NamedStateInfo >(NamedStateInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* leftName = BSFixedString_QString(&apBase[0].name);
        const char* rightName = BSFixedString_QString(&apBase[1].name);
        if (_stricmp(leftName, rightName) > 0)
            BSSwap_f(apBase, apBase + 1);
        return;
    }

    NamedStateInfo* middle = apBase + static_cast<int>(auiCount / 2);
    const char* pivot = BSFixedString_QString(&middle->name);
    BSSwap_f(apBase, middle);
    NamedStateInfo* left = apBase + 1;
    NamedStateInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, BSFixedString_QString(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, BSFixedString_QString(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        NamedStateInfo temporary(*right);
        *right = *left;
        *left = temporary;
    }
    BSSwap_f(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace f4m_1426f9290

// @f4 0x1426f95d0
// BSScript::ObjectTypeInfo::QuickSortRecursive<BSScript::ObjectTypeInfo::VariableInfo>   bsscriptobjecttypeinfo.cpp:1498
namespace f4m_1426f95e0 {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern char const* BSFixedString_QString(BSFixedString const* self);
extern void BSSwap_2(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct VariableInfo {
        BSFixedString name;
        unsigned __int64 type;
        bool isConst;
    };
private:
    template<class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template<>
// src: PC_PDB_2019 0x1426f95e0
void ObjectTypeInfo::QuickSortRecursive< ObjectTypeInfo::VariableInfo >(VariableInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* leftName = BSFixedString_QString(&apBase[0].name);
        const char* rightName = BSFixedString_QString(&apBase[1].name);
        if (_stricmp(leftName, rightName) > 0)
            BSSwap_2(apBase, apBase + 1);
        return;
    }

    int midpoint = auiCount / 2;
    const char* pivot = BSFixedString_QString(&apBase[midpoint].name);
    BSSwap_2(apBase, &apBase[midpoint]);
    VariableInfo* left = apBase + 1;
    VariableInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, BSFixedString_QString(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, BSFixedString_QString(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        VariableInfo temporary(*right);
        *right = *left;
        *left = temporary;
    }
    BSSwap_2(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace f4m_1426f95e0

// @f4 0x1426fa1f0
// BSScript::ObjectTypeInfo::PropertyInfo::~PropertyInfo
namespace f4m_1426fa200 {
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
    struct PropertyInfo {
        ~PropertyInfo();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1426fa200
ObjectTypeInfo::PropertyInfo::~PropertyInfo() {
}

} // namespace BSScript
}   // namespace f4m_1426fa200

// @f4 0x1426fab00
// BSTArray<BSFixedString,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_1426fab10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add();
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString();

    uint64_t unk00;
};

// src: PC_PDB_2019 0x1426fab10
template <>
uint32_t BSTArray<BSFixedString, BSScrapArrayAllocator>::Add()
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(data) + index) BSFixedString();
    }
    return index;
}
}   // namespace f4m_1426fab10

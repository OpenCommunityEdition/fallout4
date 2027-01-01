#pragma once
#include "bscore/bsassert.h"
#include "bsscript/bsscriptobjecttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptObject.h"

class BSFixedString;
class BSStorage;
template <class T> class BSTScrapSet;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class ObjectTypeInfo;
class Stack;
class Variable;
struct IObjectHandlePolicy;
}

namespace BSScript {
namespace Internal {
class CodeTasklet;
}}

namespace BSScript {

class Object {
    template <class T> friend struct TypeTraits;
    friend class Internal::CodeTasklet;

public:
    typedef unsigned __int64 HandleType;
    ~Object();
private:
    static void operator delete(void *, unsigned int);
public:
    static void operator delete(void *apMem) {
        if (apMem)
            ourFree(apMem);
    }

    bool QConstructed() const { return bConstructed; }
    bool QInitialized() const { return bInitialized; }
    bool QValid() const { return bValid; }
    const BSFixedString &QState() const { return sCurrentState; }
    void QObjectType(BSTSmartPointer<ObjectTypeInfo> &arType) const { arType = pType; }
    bool GetBoundToCObject() const;
    bool GetBoundToSameCObject(const Object &akOther) const;
    void BoundCObjectToString(BSFixedString &arsString) const;
    void CastToString(char *asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
    unsigned __int64 GetHandle() const;
    void PreSave(IVMSaveLoadInterface &akSaveLoadInterface) const;
    bool SaveObject(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface, const IVirtualMachine &akVM) const;
    static bool SaveEmptyObject(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface);
    static bool LoadObject(Object *apObjectToLoad, const BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface,
                           IVirtualMachine &arkVM, bool &arbDataValid, unsigned int &aruiLockedToStackID);
    void IncRef();
    unsigned int DecRef();
    bool GetInUse(unsigned int aExtraRefs) const;
private:
    Object(const Object &);
    Object(const BSTSmartPointer<ObjectTypeInfo> &apType, IObjectHandlePolicy &arHandlePolicy, unsigned int auiRemainingPropsToInit);
    Object &operator=(const Object &);

    static void *operator new(unsigned __int64 auiObjectSize, unsigned int auiVarCount) {
        return ourMalloc(auiObjectSize + auiVarCount * sizeof(Variable));
    }

    bool TryLockForRunning(Stack *apStack);
    void UnlockForRunning(Stack *apStack);
    void LockForReset();
    void UnlockForReset();
    bool QLockedForRunning() const { return QOwningStack() != 0; }
    bool QLockedForReset() const { return (reinterpret_cast<unsigned __int64>(pLockStructure) & uiLockFlagC) != 0; }

    Stack *QOwningStack() {
        return reinterpret_cast<Stack *>(reinterpret_cast<unsigned __int64>(pLockStructure) & ~static_cast<unsigned __int64>(uiLockFlagC));
    }

    const Stack *QOwningStack() const {
        return reinterpret_cast<const Stack *>(reinterpret_cast<unsigned __int64>(pLockStructure) &
                                               ~static_cast<unsigned __int64>(uiLockFlagC));
    }

    void Construct();
    void Reset(unsigned int auiRemainingPropsToInit);
    void FlagAsInitialized() { bInitialized = true; }
    void SetInvalid();
    bool QHasPropInitsRemaining() const { return uiRemainingPropsToInit > 0; }

    unsigned int DecrementPropInitCounter() {
        if (uiRemainingPropsToInit > 0)
            uiRemainingPropsToInit--;
        return uiRemainingPropsToInit;
    }

    void DestructVariables();
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> &arCountedRefs, unsigned int auiRecursionLeft) const;
    void ClearCircularRefsToSelf();
    void ClearRefVariables();
    void DumpVarsPointingAtObjToLog(const char *apLinePrefix, unsigned __int64 aObject, ErrorLogger &arLogger) const;
    const Variable *QVariables() const { return reinterpret_cast<const Variable *>(this + 1); }
    Variable *QVariables() { return reinterpret_cast<Variable *>(this + 1); }

    Variable &GetVariableViaIndex(unsigned int auiIndex) {
        BSASSERT(212, auiIndex < pType->GetVariableCount(), "Script member variable index out of range");
        return QVariables()[auiIndex];
    }

    const Variable &GetVariableViaIndex(unsigned int auiIndex) const {
        BSASSERT(221, auiIndex < pType->GetVariableCount(), "Script member variable index out of range");
        return QVariables()[auiIndex];
    }

    void SetHandle(unsigned __int64 ahNewHandle);
    static IObjectHandlePolicy *pHandlePolicy;
    static const unsigned int uiLockFlagC = 1;
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo> pType;
    BSFixedString sCurrentState;
    void *pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy() {}
    virtual bool HandleIsType(unsigned int, unsigned __int64) const = 0;
    virtual bool GetHandleType(unsigned __int64, unsigned int &) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
    virtual unsigned __int64 GetHandleForObject(unsigned int, const void *) const = 0;
    virtual bool HasParent(unsigned __int64) const = 0;
    virtual unsigned __int64 GetParentHandle(unsigned __int64) const = 0;
    virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64) const = 0;
    virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64) const = 0;
    virtual void *GetObjectForHandle(unsigned int, unsigned __int64) const = 0;
    virtual void PersistHandle(unsigned __int64) = 0;
    virtual void ReleaseHandle(unsigned __int64) = 0;
    virtual void ConvertHandleToString(unsigned __int64, BSFixedString &) const = 0;
};

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual unsigned short GetHandleVersion() const = 0;
    virtual bool WriteHandle(BSStorage &, unsigned __int64) const = 0;
    virtual bool ReadHandle(const BSStorage &, unsigned __int64 &) const = 0;
    virtual bool ReadHandleNoRemap(const BSStorage &, unsigned __int64 &) const = 0;
};

inline bool Object::GetBoundToCObject() const {
    return GetHandle() != pHandlePolicy->EmptyHandle();
}

inline void Object::BoundCObjectToString(BSFixedString &arsString) const {
    pHandlePolicy->ConvertHandleToString(GetHandle(), arsString);
}

inline bool Object::GetBoundToSameCObject(const Object &akOther) const {
    unsigned __int64 hThis = GetHandle();
    return hThis != pHandlePolicy->EmptyHandle() && hThis == akOther.GetHandle();
}

}  // namespace BSScript

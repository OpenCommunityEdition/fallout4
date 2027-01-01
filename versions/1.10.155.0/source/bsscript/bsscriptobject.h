#pragma once
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T> class BSTScrapSet;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class ObjectTypeInfo; class Stack; class Variable; struct IObjectHandlePolicy; }

namespace BSScript {

class Object {
public:
    typedef unsigned __int64 HandleType;
    ~Object();
private:
    static void operator delete(void *, unsigned int);
public:
    static void operator delete(void * apMem);
    bool QConstructed() const;
    bool QInitialized() const;
    bool QValid() const;
    const BSFixedString & QState() const;
    void QObjectType(BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arType) const;
    bool GetBoundToCObject() const;
    bool GetBoundToSameCObject(const BSScript::Object & akOther) const;
    void BoundCObjectToString(BSFixedString & arsString) const;
    void CastToString(char * asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
    unsigned __int64 GetHandle() const;
    void PreSave(BSScript::IVMSaveLoadInterface & akSaveLoadInterface) const;
    bool SaveObject(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, const BSScript::IVirtualMachine & akVM) const;
    static bool SaveEmptyObject(BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface);
    static bool LoadObject(BSScript::Object * apObjectToLoad, const BSStorage & arkStorage, const BSScript::IVMSaveLoadInterface & akSaveLoadInterface, BSScript::IVirtualMachine & arkVM, bool & arbDataValid, unsigned int & aruiLockedToStackID);
    void IncRef();
    unsigned int DecRef();
    bool GetInUse(unsigned int aExtraRefs) const;
private:
    Object(const BSScript::Object &);
    Object(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & apType, BSScript::IObjectHandlePolicy & arHandlePolicy, unsigned int auiRemainingPropsToInit);
    BSScript::Object & operator=(const BSScript::Object &);
    static void * operator new(unsigned __int64 auiObjectSize, unsigned int auiVarCount);
    bool TryLockForRunning(BSScript::Stack * apStack);
    void UnlockForRunning(BSScript::Stack * apStack);
    void LockForReset();
    void UnlockForReset();
    bool QLockedForRunning() const;
    bool QLockedForReset() const;
    BSScript::Stack * QOwningStack();
    const BSScript::Stack * QOwningStack() const;
    void Construct();
    void Reset(unsigned int auiRemainingPropsToInit);
    void FlagAsInitialized();
    void SetInvalid();
    bool QHasPropInitsRemaining() const;
    unsigned int DecrementPropInitCounter();
    void DestructVariables();
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> & arCountedRefs, unsigned int auiRecursionLeft) const;
    void ClearCircularRefsToSelf();
    void ClearRefVariables();
    void DumpVarsPointingAtObjToLog(const char * apLinePrefix, unsigned __int64 aObject, BSScript::ErrorLogger & arLogger) const;
    const BSScript::Variable * QVariables() const;
    BSScript::Variable * QVariables();
    const BSScript::Variable & GetVariableViaIndex(unsigned int auiIndex) const;
    BSScript::Variable & GetVariableViaIndex(unsigned int auiIndex);
    void SetHandle(unsigned __int64 ahNewHandle);
    static BSScript::IObjectHandlePolicy * pHandlePolicy;
    static const unsigned int uiLockFlagC;
    unsigned int bConstructed : 1;  // 0x0
    unsigned int bInitialized : 1;  // 0x0
    unsigned int bValid : 1;  // 0x0
    unsigned int uiRemainingPropsToInit : 29;  // 0x0
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;  // 0x8
    BSFixedString sCurrentState;  // 0x10
    void * pLockStructure;  // 0x18
    unsigned __int64 hHandle;  // 0x20
    unsigned int uiRefCountAndHandleLock;  // 0x28
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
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
    virtual void * GetObjectForHandle(unsigned int, unsigned __int64) const = 0;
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

}  // namespace BSScript

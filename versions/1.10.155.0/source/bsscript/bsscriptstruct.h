#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsspinlock.h"
#include "bsscript/bsscriptstructtypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#ifdef BS_ALT_BSSCRIPTSTRUCT   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSScript/BSScriptStruct.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsscript\\BSScriptStruct.h"
#endif

class BSFixedString;
class BSStorage;
template <class T> class BSTScrapSet;
template <class T> class BSTThreadScrapFunction;

namespace BSScript {
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class Struct;
class StructTypeInfo;
class Variable;
}

namespace BSScript {

class Struct : public BSIntrusiveRefCounted {
public:
    ~Struct();
private:
    static void operator delete(void *, unsigned int);
public:
    static void operator delete(void *apMem) {
        if (apMem)
            ourFree(apMem);
    }

    bool QConstructed() const { return bConstructed; }
    bool QValid() const { return bValid; }
    void QStructType(BSTSmartPointer<StructTypeInfo> &arType) const { arType = pType; }
    void CastToString(char *asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
    void PreSave(IVMSaveLoadInterface &arSaveLoadInterface) const;
    bool SaveStruct(BSStorage &arStorage, const IVMSaveLoadInterface &aSaveLoadInterface, const IVirtualMachine &aVM) const;
    static bool SaveEmptyStruct(BSStorage &arStorage, const IVMSaveLoadInterface &aSaveLoadInterface);
    static bool LoadStruct(Struct *apStructToLoad, const BSStorage &aStorage, const IVMSaveLoadInterface &aSaveLoadInterface,
                           IVirtualMachine &arVM, bool &arbDataValid);
    bool GetInUse() const;
    void Lock() const { StructLock.Lock(); }
    void Unlock() const { StructLock.Unlock(); }

    Variable &GetVariableViaIndex(unsigned int auiIndex) {
        BSASSERT(85, auiIndex < pType->QVariableCount(), "Script member variable index out of range");
        return QVariables()[auiIndex];
    }

    const Variable &GetVariableViaIndex(unsigned int auiIndex) const {
        BSASSERT(94, auiIndex < pType->QVariableCount(), "Script member variable index out of range");
        return QVariables()[auiIndex];
    }

private:
    Struct(const Struct &apType);
    Struct(const BSTSmartPointer<StructTypeInfo> &apType);
    Struct &operator=(const Struct &);

    static void *operator new(unsigned __int64 auiStructSize, unsigned int auiVarCount) {
        return ourMalloc(auiStructSize + auiVarCount * sizeof(Variable));
    }

    void Construct();
    void Reset();
    void SetInvalid();
    void DestructVariables();
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> &arCountedRefs, unsigned int auiRecursionLeft) const;
    void ClearCircularRefsToSelf();
    void ClearRefVariables();
    void DumpToLogIfObjIs(ErrorLogger &arLogger, const BSTThreadScrapFunction<bool __cdecl(Object const &)> &aPredicate,
                          const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aNameGenerator) const;
    const Variable *QVariables() const { return reinterpret_cast<const Variable *>(this + 1); }
    Variable *QVariables() { return reinterpret_cast<Variable *>(this + 1); }
    mutable BSSpinLock StructLock;
    BSTSmartPointer<StructTypeInfo> pType;
    bool bConstructed;
    bool bValid;
};

}  // namespace BSScript

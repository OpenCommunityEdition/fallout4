#pragma once
#include "bscore/bsspinlock.h"
#include "bssystem/bstsmartpointer.h"

class BSStorage;
template <class T> class BSTScrapSet;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Struct; class StructTypeInfo; class Variable; }

namespace BSScript {

class Struct : public BSIntrusiveRefCounted {
public:
    ~Struct();
private:
    static void operator delete(void *, unsigned int);
public:
    static void operator delete(void * apMem);
    bool QConstructed() const;
    bool QValid() const;
    void QStructType(BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & arType) const;
    void CastToString(char * asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
    void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    bool SaveStruct(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IVirtualMachine & aVM) const;
    static bool SaveEmptyStruct(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface);
    static bool LoadStruct(BSScript::Struct * apStructToLoad, const BSStorage & aStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSScript::IVirtualMachine & arVM, bool & arbDataValid);
    bool GetInUse() const;
    void Lock() const;
    void Unlock() const;
    const BSScript::Variable & GetVariableViaIndex(unsigned int auiIndex) const;
    BSScript::Variable & GetVariableViaIndex(unsigned int auiIndex);
private:
    Struct(const BSScript::Struct & apType);
    Struct(const BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & apType);
    BSScript::Struct & operator=(const BSScript::Struct &);
    static void * operator new(unsigned __int64 auiStructSize, unsigned int auiVarCount);
    void Construct();
    void Reset();
    void SetInvalid();
    void DestructVariables();
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> & arCountedRefs, unsigned int auiRecursionLeft) const;
    void ClearCircularRefsToSelf();
    void ClearRefVariables();
    void DumpToLogIfObjIs(BSScript::ErrorLogger & arLogger, const BSTThreadScrapFunction<bool __cdecl(BSScript::Object const &)> & aPredicate, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> & aNameGenerator) const;
    const BSScript::Variable * QVariables() const;
    BSScript::Variable * QVariables();
    BSSpinLock StructLock;  // 0x4
    BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;  // 0x10
    bool bConstructed;  // 0x18
    bool bValid;  // 0x19
};

}  // namespace BSScript

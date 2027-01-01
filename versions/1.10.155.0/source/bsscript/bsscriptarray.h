#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bssystem/bstsmartpointer.h"

class BSStorage;
class BSTArrayHeapAllocator;
template <class T> class BSTScrapSet;
template <class T> class BSTThreadScrapFunction;
namespace BSScript { class Array; class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Variable; }

namespace BSScript {

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();
    const BSScript::TypeInfo & QType() const;
    void Lock() const;
    void Unlock() const;
    unsigned int QElementCount() const;
    const BSScript::Variable & GetElementViaIndex(unsigned int auiIndex) const;
    BSScript::Variable & GetElementViaIndex(unsigned int auiIndex);
    void AddElement(const BSScript::Variable & arNewValue);
    void AddElement(BSScript::Variable && arNewValue);
    void AddElements(const BSScript::Variable & aNewValue, unsigned int auiCount);
    void InsertElement(unsigned int auiPos, const BSScript::Variable & arNewValue);
    void InsertElement(unsigned int auiPos, BSScript::Variable && arNewValue);
    void RemoveElements(unsigned int auiPos, unsigned int auiCount);
    void RemoveLastElement();
    void ClearElements();
    void CastToString(char * asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
    void PreSave(BSScript::IVMSaveLoadInterface & arSaveLoadInterface) const;
    bool SaveArray(BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IVirtualMachine & aVM) const;
    static bool SaveEmptyArray(BSStorage &, const BSScript::IVMSaveLoadInterface &);
    static bool LoadArray(BSScript::Array * apArrayToLoad, unsigned int auiElementCount, const BSStorage & arStorage, const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSScript::IVirtualMachine & arVM, bool & arbDataValid);
private:
    Array(const BSScript::Array &);
    Array(const BSScript::TypeInfo & aType, unsigned int auiElementCount);
    BSScript::Array & operator=(const BSScript::Array &);
    void ClearRefVariables();
    void ClearCircularRefsToSelf();
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> & arCountedObjects, unsigned int auiRecursionLeft) const;
    void DumpToLogIfObjIs(BSScript::ErrorLogger & arLogger, const BSTThreadScrapFunction<bool __cdecl(BSScript::Object const &)> & aPredicate, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> & aNameGenerator) const;
public:
    static const unsigned int uiMaxArraySizeC;
private:
    BSScript::TypeInfo ElementType;  // 0x8
    BSSpinLock ElementsLock;  // 0x10
    BSTArray<BSScript::Variable, BSTArrayHeapAllocator> ElementsA;  // 0x18
};

}  // namespace BSScript

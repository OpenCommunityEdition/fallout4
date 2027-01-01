#pragma once
#include <utility>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
template <class T> class BSTScrapSet;
template <class T> class BSTThreadScrapFunction;

namespace BSScript {
class Array;
class ErrorLogger;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class Variable;
}

namespace BSScript {

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();
    const TypeInfo &QType() const { return ElementType; }
    void Lock() const { ElementsLock.Lock(); }
    void Unlock() const { ElementsLock.Unlock(); }
    unsigned int QElementCount() const { return ElementsA.QSize(); }
    const Variable &GetElementViaIndex(unsigned int auiIndex) const { return ElementsA[auiIndex]; }
    Variable &GetElementViaIndex(unsigned int auiIndex) { return ElementsA[auiIndex]; }
    void AddElement(const Variable &arNewValue) { ElementsA.Add(arNewValue); }
    void AddElement(Variable &&arNewValue) { ElementsA.Add(std::move(arNewValue)); }
    void AddElements(const Variable &aNewValue, unsigned int auiCount) { ElementsA.AddN(aNewValue, auiCount); }
    void InsertElement(unsigned int auiPos, const Variable &arNewValue) { ElementsA.Insert(auiPos, arNewValue); }
    void InsertElement(unsigned int auiPos, Variable &&arNewValue) { ElementsA.Insert(auiPos, std::move(arNewValue)); }
    void RemoveElements(unsigned int auiPos, unsigned int auiCount) { ElementsA.Remove(auiPos, auiCount); }
    void RemoveLastElement() { ElementsA.RemoveLast(); }
    void ClearElements() { ElementsA.Clear(true); }
    void CastToString(char *asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;
    void PreSave(IVMSaveLoadInterface &arSaveLoadInterface) const;
    bool SaveArray(BSStorage &arStorage, const IVMSaveLoadInterface &aSaveLoadInterface, const IVirtualMachine &aVM) const;
    static bool SaveEmptyArray(BSStorage &, const IVMSaveLoadInterface &);
    static bool LoadArray(Array *apArrayToLoad, unsigned int auiElementCount, const BSStorage &arStorage,
                          const IVMSaveLoadInterface &aSaveLoadInterface, IVirtualMachine &arVM, bool &arbDataValid);
private:
    Array(const Array &);
    Array(const TypeInfo &aType, unsigned int auiElementCount);
    Array &operator=(const Array &);
    void ClearRefVariables();
    void ClearCircularRefsToSelf();
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64> &arCountedObjects,
                                unsigned int auiRecursionLeft) const;
    void DumpToLogIfObjIs(ErrorLogger &arLogger, const BSTThreadScrapFunction<bool __cdecl(Object const &)> &aPredicate,
                          const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aNameGenerator) const;
public:
    static const unsigned int uiMaxArraySizeC = 128;
private:
    TypeInfo ElementType;
    mutable BSSpinLock ElementsLock;
    BSTArray<Variable> ElementsA;
};

}  // namespace BSScript

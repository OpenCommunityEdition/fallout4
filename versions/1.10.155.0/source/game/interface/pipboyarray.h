#pragma once
#include <limits.h>
#include "bscore/bsassert.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstset.h"
#include "game/interface/pipboyprimitivevalue.h"

#undef BS_FILE
#ifdef BS_ALT_PIPBOYARRAY   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\menus\\../PipboyArray.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\PipboyArray.h"
#endif

class BSBinarySerializer;
class BSTArrayHeapAllocator;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace Json { class Value; }

class PipboyArray : public PipboyValue {
public:
    PipboyArray(PipboyValue *apParent);
    virtual ~PipboyArray();
    unsigned int GetSize() const;

    template <class T> T *GetElement(unsigned int auiIndex);
    template <class T> const T *GetElement(unsigned int auiIndex) const;
    template <class T> T &CreateElement();
    template <class T> T &CreateElementAt(unsigned int auiIndex, bool abReplace);
    template <class T> PipboyPrimitiveValue<T> &CreateElement(T aValue);
    template <class T> PipboyPrimitiveValue<T> &CreateElementAt(unsigned int auiIndex, T aValue, bool abReplace);
    template <class T> unsigned int FindElement(const T &arElement) const;
    template <class T> void CopyPrimitivesTo(BSTArray<T> &arDestination) const;

    void RemoveElement(unsigned int aiIndex);
    void Clear();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value &arJson) const;
    virtual void SerializeChanges(BSBinarySerializer &arSerializer, bool abFullSerialize);
protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const { return SDT_ARRAY; }
private:
    void AddElement(PipboyValue *apElement);
    void InsertElement(PipboyValue *apElement, int aiIndex);
    void SetElement(unsigned int aiIndex, PipboyValue *apElement);
    void RecordRemovedElement(unsigned int auiRemovedElementId);
    BSTArray<PipboyValue *> Elements;
    BSTSet<unsigned int> AddedElementsIds;
    BSTArray<unsigned int> RemovedElementIds;
    bool bNewlyCreated;
};

template <class T>
T *PipboyArray::GetElement(unsigned int auiIndex) {
    BSASSERT(103, auiIndex < Elements.QSize(), "Invalid index");
    return BSBetaDyncast<T *>(Elements[auiIndex]);
}

template <class T>
const T *PipboyArray::GetElement(unsigned int auiIndex) const {
    BSASSERT(115, auiIndex < Elements.QSize(), "Invalid index");
    return BSBetaDyncast<const T *>(Elements[auiIndex]);
}

template <class T>
T &PipboyArray::CreateElement() {
    T *pElement = new T(this);
    AddElement(pElement);
    return *pElement;
}

template <class T>
T &PipboyArray::CreateElementAt(unsigned int auiIndex, bool abReplace) {
    T *pElement = new T(this);
    if (abReplace)
        SetElement(auiIndex, pElement);
    else
        InsertElement(pElement, auiIndex);
    return *pElement;
}

template <class T>
PipboyPrimitiveValue<T> &PipboyArray::CreateElement(T aValue) {
    PipboyPrimitiveValue<T> *pElement = new PipboyPrimitiveValue<T>(aValue, this);
    AddElement(pElement);
    return *pElement;
}

template <class T>
PipboyPrimitiveValue<T> &PipboyArray::CreateElementAt(unsigned int auiIndex, T aValue, bool abReplace) {
    PipboyPrimitiveValue<T> *pElement = new PipboyPrimitiveValue<T>(aValue, this);
    if (abReplace)
        SetElement(auiIndex, pElement);
    else
        InsertElement(pElement, auiIndex);
    return *pElement;
}

template <class T>
unsigned int PipboyArray::FindElement(const T &arElement) const {
    for (unsigned int i = 0; i < Elements.QSize(); ++i) {
        if (Elements[i]->GetId() == arElement.GetId())
            return i;
    }

    return UINT_MAX;
}

template <class T>
void PipboyArray::CopyPrimitivesTo(BSTArray<T> &arDestination) const {
    arDestination.Clear(true);
    arDestination.SetSize(GetSize());

    for (unsigned int i = 0; i < GetSize(); ++i) {
        const PipboyPrimitiveValue<T> *pElement = GetElement<PipboyPrimitiveValue<T> >(i);
        if (pElement)
            arDestination[i] = *pElement;
    }
}

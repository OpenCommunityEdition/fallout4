#pragma once
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

template <class T> class bhkTTNode;

template <class T>
class bhkTTNode {
    // TODO ~bhkTTNode: DEPENDENT ~bhkTTNode()
    // TODO bhkTTNode: DEPENDENT bhkTTNode(T, hknpBodyId)
public:
    const bhkTTNode<T> * QNext() const;
    bhkTTNode<T> * QNext();
    // TODO SetNext: DEPENDENT SetNext(bhkTTNode<T> *)
    // TODO SetFlags: DEPENDENT SetFlags(DEPENDENT, DEPENDENT)
    // TODO GetFlags: DEPENDENT GetFlags(DEPENDENT)
    bhkTTNode<T> * RemoveFromList(bhkTTNode<T> * apHead);
    const T QReference() const;
    T QReference();
    hknpBodyId QBodyId() const;
    const bhkTTNode<T> * GetEntry(hknpBodyId aBodyId) const;
    bhkTTNode<T> * GetEntry(hknpBodyId aBodyId);
    const bhkTTNode<T> * GetEntry(const T aBodyId) const;
    bhkTTNode<T> * GetEntry(const T aBodyId);
    // TODO uiFlags: its type differs between instantiations, such as unsigned int
protected:
    bhkTTNode<T> * pNext;
    hknpBodyId BodyId;
    T hRef;
};

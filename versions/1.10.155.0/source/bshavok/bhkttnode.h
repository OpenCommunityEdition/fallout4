#pragma once
#include "bsmain/bspointerhandle.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

template <class T> class bhkTTNode;

template <class T>
class bhkTTNode {
public:
    virtual ~bhkTTNode() {}
    bhkTTNode(T ahRef, hknpBodyId aBodyId);
    const bhkTTNode<T> *QNext() const;
    bhkTTNode<T> *QNext();
    void SetNext(bhkTTNode<T> *apNode);
    void SetFlags(unsigned int auiFlags, bool abTF);
    unsigned int GetFlags(unsigned int auiFlags) const;
    bhkTTNode<T> *RemoveFromList(bhkTTNode<T> *apHead);
    const T QReference() const;
    T QReference();
    hknpBodyId QBodyId() const;
    const bhkTTNode<T> *GetEntry(hknpBodyId aBodyId) const;
    bhkTTNode<T> *GetEntry(hknpBodyId aBodyId);
    const bhkTTNode<T> *GetEntry(const T aBodyId) const;
    bhkTTNode<T> *GetEntry(const T aBodyId);
protected:
    unsigned int uiFlags;
    bhkTTNode<T> *pNext;
    hknpBodyId BodyId;
    T hRef;
};

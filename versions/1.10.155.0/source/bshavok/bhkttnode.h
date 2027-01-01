#pragma once
#include "bsmain/bspointerhandle.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

template <class T> class bhkTTNode;

template <class T>
class bhkTTNode {
public:
    virtual ~bhkTTNode() {}
    bhkTTNode(T ahRef, hknpBodyId aBodyId) : uiFlags(0), pNext(0), BodyId(aBodyId), hRef(ahRef) {}
    const bhkTTNode<T> *QNext() const { return pNext; }
    bhkTTNode<T> *QNext() { return pNext; }
    void SetNext(bhkTTNode<T> *apNode) { pNext = apNode; }
    void SetFlags(unsigned int auiFlags, bool abTF) {
        if (abTF)
            uiFlags |= auiFlags;
        else
            uiFlags &= ~auiFlags;
    }
    unsigned int GetFlags(unsigned int auiFlags) const { return uiFlags & auiFlags; }
    // The new head of the list.
    bhkTTNode<T> *RemoveFromList(bhkTTNode<T> *apHead) {
        if (this == apHead)
            return pNext;
        bhkTTNode<T> *pNode = apHead;
        while (pNode) {
            if (this == pNode->pNext) {
                pNode->pNext = pNode->pNext->pNext;
                break;
            }
            pNode = pNode->pNext;
        }
        return apHead;
    }
    const T QReference() const { return hRef; }
    T QReference() { return hRef; }
    hknpBodyId QBodyId() const { return BodyId; }
    const bhkTTNode<T> *GetEntry(hknpBodyId aBodyId) const;
    bhkTTNode<T> *GetEntry(hknpBodyId aBodyId) {
        bhkTTNode<T> *pNode = this;
        while (pNode && pNode->BodyId != aBodyId)
            pNode = pNode->pNext;
        return pNode;
    }
    const bhkTTNode<T> *GetEntry(const T aBodyId) const;
    bhkTTNode<T> *GetEntry(const T ahRef) {
        bhkTTNode<T> *pNode = this;
        while (pNode && pNode->hRef != ahRef)
            pNode = pNode->pNext;
        return pNode;
    }
protected:
    unsigned int uiFlags;
    bhkTTNode<T> *pNext;
    hknpBodyId BodyId;
    T hRef;
};

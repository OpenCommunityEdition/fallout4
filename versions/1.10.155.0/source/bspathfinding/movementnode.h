#pragma once
#include "bscore/bstsmallarray.h"
#include "bssystem/bstsmartpointer.h"

class MovementNode;
class MovementNodeQueue;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementNode : public BSIntrusiveRefCounted {
public:
    virtual ~MovementNode();
    virtual unsigned int QNodeType() const = 0;
private:
    MovementNode(const MovementNode &);
public:
    MovementNode();
private:
    const MovementNode & operator=(const MovementNode &);
public:
    float fWeight;  // 0xc
};

class MovementNodeQueue {
public:
    MovementNodeQueue(const MovementNodeQueue & arNodeQueue);
    MovementNodeQueue();
    ~MovementNodeQueue();
    void Adopt(MovementNodeQueue &);
    void AddNode(const BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> & aspNewNode);
    void RemoveNode(const BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> & aspNode);
    unsigned int QSize() const;
    void Clear();
    const BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> & GetAt(unsigned int aiIndex) const;
    BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> & GetAt(unsigned int aiIndex);
private:
    const MovementNodeQueue & operator=(const MovementNodeQueue &);
    BSTSmallArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, 1> spNodesA;  // 0x0
};

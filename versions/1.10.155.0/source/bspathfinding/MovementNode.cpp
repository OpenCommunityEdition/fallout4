#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/movementnode.h"
#include "bssystem/bstsmartpointer.h"

MovementNode::~MovementNode() {}

MovementNodeQueue::MovementNodeQueue() {}

MovementNodeQueue::~MovementNodeQueue() {}

void MovementNodeQueue::AddNode(const BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> &aspNewNode) {
    spNodesA.Add(aspNewNode);
}

unsigned int MovementNodeQueue::QSize() const {
    return spNodesA.QSize();
}

void MovementNodeQueue::Clear() {
    spNodesA.Clear(false);
}

BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> &MovementNodeQueue::GetAt(unsigned int aiIndex) {
    return spNodesA[aiIndex];
}

const BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> &MovementNodeQueue::GetAt(unsigned int aiIndex) const {
    return spNodesA[aiIndex];
}

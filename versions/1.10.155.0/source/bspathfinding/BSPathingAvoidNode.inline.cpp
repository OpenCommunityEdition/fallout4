// The inline functions and templates of headers that the original's compiler wrote out for BSPathingAvoidNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bstarrayptr.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingstream.h"

template void BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>::CopyTo<BSPathingAvoidNode, BSTArrayHeapAllocator>(BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> &) const;
template bool BSPathingStreamRead::ReadEnum<BSPathingAvoidNode::AVOID_NODE_TYPE>(BSPathingAvoidNode::AVOID_NODE_TYPE &);
template bool BSPathingStreamWrite::WriteEnum<BSPathingAvoidNode::AVOID_NODE_TYPE>(BSPathingAvoidNode::AVOID_NODE_TYPE);
template BSPathingAvoidNode const & BSTArrayConstIterator<BSPathingAvoidNode>::operator*() const;
template BSTArrayConstIterator<BSPathingAvoidNode> & BSTArrayConstIterator<BSPathingAvoidNode>::operator++();
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::QAllocSize() const;
template BSTArrayConstIterator<BSPathingAvoidNode> BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingAvoidNode> BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::CopyTo<BSPathingAvoidNode, BSTArrayHeapAllocator>(BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> &) const;
#endif

// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerQueueLayoutHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/source/common/base/container/queue/hkqueue.h"

template int hkQueue<unsigned char>::_getHead() const;
template int hkQueue<unsigned char>::getCapacity() const;
template unsigned char const * hkQueue<unsigned char>::getData() const;
template int hkQueue<unsigned char>::getSize() const;

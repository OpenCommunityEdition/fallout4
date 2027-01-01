// The inline functions and templates of headers that the original's compiler wrote out for hkMultiThreadCheck.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkCriticalSection;

#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/stacktracer/hkstacktracer.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

template hkArrayBase<hkStackTracer::CallTree::Node>::hkArrayBase<hkStackTracer::CallTree::Node>();
template hkArrayBase<hkStackTracer::CallTree::Node>::~hkArrayBase<hkStackTracer::CallTree::Node>();

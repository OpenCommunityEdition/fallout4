// The inline functions and templates of headers that the original's compiler wrote out for hkbAabbViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAabbViewer;

#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

template hkLocalArray<hkDisplayGeometry *>::hkLocalArray(int);
template hkLocalArray<hkDisplayGeometry *>::~hkLocalArray();
template hkBool hkLocalArray<hkDisplayGeometry *>::wasReallocated() const;

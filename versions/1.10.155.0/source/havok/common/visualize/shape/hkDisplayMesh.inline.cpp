// The inline functions and templates of headers that the original's compiler wrote out for hkDisplayMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkMeshBody>::hkRefPtr(hkMeshBody *);
template hkRefPtr<hkMeshBody>::~hkRefPtr<hkMeshBody>();
template hkMeshBody * hkRefPtr<hkMeshBody>::val() const;

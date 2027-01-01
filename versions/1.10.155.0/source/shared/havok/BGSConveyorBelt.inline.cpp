// The inline functions and templates of headers that the original's compiler wrote out for BGSConveyorBelt.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFlattenedBoneRef;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) MemoryManager;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSUtilities;
class __declspec(dllexport) hkReferencedObject;

#include "bscore/memorymanager.h"
#include "bsmain/bsutilities.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocity.h"

template hkFlags<void, int>::hkFlags<void, int>();
template void hkEnum<hknpSurfaceVelocity::Space, unsigned char>::operator=(hknpSurfaceVelocity::Space);
template hkFreeListArrayElement<hknpMaterial> const & hkArrayBase<hkFreeListArrayElement<hknpMaterial>>::operator[](int) const;
template NiPointer<NiCollisionObject>::operator NiCollisionObject *() const;
template hknpMaterialLibrary * hkRefPtr<hknpMaterialLibrary>::val() const;
template unsigned short hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>::value() const;

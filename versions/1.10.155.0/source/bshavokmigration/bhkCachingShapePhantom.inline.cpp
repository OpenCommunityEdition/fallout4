// The inline functions and templates of headers that the original's compiler wrote out for bhkCachingShapePhantom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpCachingShapePhantom;
class __declspec(dllexport) bhkCachingShapePhantom;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#endif

#ifdef BETAVERSION
// template hkpCachingShapePhantom::CollisionDetail & hkArrayBase<hkpCachingShapePhantom::CollisionDetail>::operator[](int);
#ifndef BETAVERSION
template int hkArrayBase<hkpCachingShapePhantom::CollisionDetail>::getSize() const;
#endif
#endif

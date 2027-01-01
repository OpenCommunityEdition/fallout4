// The inline functions and templates of headers that the original's compiler wrote out for bhkSimpleShapePhantom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkShapePhantom;
class __declspec(dllexport) bhkSimpleShapePhantom;
class __declspec(dllexport) hkShapePhantomCinfo;
class __declspec(dllexport) hkSimpleShapePhantomCinfo;
class __declspec(dllexport) hkpSimpleShapePhantom;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template void NiBinaryStreamLoad<bhkTransform>(NiBinaryStream &, bhkTransform *, unsigned int);
template void NiStreamLoadBinary<bhkTransform>(NiStream &, bhkTransform &);
#ifndef BETAVERSION
template hkpSimpleShapePhantom::CollisionDetail & hkArrayBase<hkpSimpleShapePhantom::CollisionDetail>::operator[](int);
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkPadSpu<hkpCollisionDispatcher *>, hkpCollisionDispatcher *>;
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkpSimpleShapePhantom::CollisionDetail>::getSize() const;
#endif
#endif

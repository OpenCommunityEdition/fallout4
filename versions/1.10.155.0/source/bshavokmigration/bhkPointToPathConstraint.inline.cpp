// The inline functions and templates of headers that the original's compiler wrote out for bhkPointToPathConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkPointToPathConstraint;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h"
#endif

#ifdef BETAVERSION
template void NiBinaryStreamLoad<hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>>(NiBinaryStream &, hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char> *, unsigned int);
template void NiBinaryStreamSave<hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>>(NiBinaryStream &, hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char> const *, unsigned int);
template void NiStreamLoadBinary<hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>>(NiStream &, hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char> &);
template void NiStreamSaveBinary<hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>>(NiStream &, hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char> const &);
template void hkEnum<hkpPointToPathConstraintData::OrientationConstraintType, signed char>::operator=(hkpPointToPathConstraintData::OrientationConstraintType);
#endif

// The inline functions and templates of headers that the original's compiler wrote out for bhkMoppBvTreeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkBvTreeShape;
class __declspec(dllexport) bhkMoppBvTreeShape;
class __declspec(dllexport) hkBvTreeShapeCinfo;
class __declspec(dllexport) hkMoppBvTreeShapeCinfo;
class __declspec(dllexport) hkpMoppCode;
class __declspec(dllexport) hkpMoppBvTreeShape;
class __declspec(dllexport) bhkCompressedMeshShape;
class __declspec(dllexport) bhkShapeCollection;
class __declspec(dllexport) hkScaledMoppBvTreeShape;
class __declspec(dllexport) bhkCompressedMeshShapeData;
#endif

#ifdef BETAVERSION
#include "havok/common/base/types/hkbasetypes.h"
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
// template hkEnum<hkpMoppCode::BuildType, signed char>::hkEnum();
#ifndef BETAVERSION
template void hkEnum<hkpMoppCode::BuildType, signed char>::operator=(hkpMoppCode::BuildType);
#endif
#ifndef BETAVERSION
template hkBool hkEnum<hkpWeldingUtility::WeldingType, unsigned char>::operator==(hkpWeldingUtility::WeldingType) const;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpMoppCode::BuildType, signed char>, hkpMoppCode::BuildType>;
#endif
#endif

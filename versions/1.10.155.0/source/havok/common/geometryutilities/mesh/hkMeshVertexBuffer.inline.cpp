// The inline functions and templates of headers that the original's compiler wrote out for hkMeshVertexBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkAlgorithm::quickSort<hkVertexFormat::Element, bool (*)(hkVertexFormat::Element const &, hkVertexFormat::Element const &)>(hkVertexFormat::Element *, int, bool (*)(hkVertexFormat::Element const &, hkVertexFormat::Element const &));
template void hkAlgorithm::quickSortRecursive<hkVertexFormat::Element, bool (*)(hkVertexFormat::Element const &, hkVertexFormat::Element const &)>(hkVertexFormat::Element *, int, int, bool (*)(hkVertexFormat::Element const &, hkVertexFormat::Element const &));
template hkFlags<hkVertexFormat::HintFlags, unsigned char>::hkFlags(unsigned char);
template void hkEnum<hkVertexFormat::ComponentType, unsigned char>::operator=(hkVertexFormat::ComponentType);
template void hkEnum<hkVertexFormat::ComponentUsage, unsigned char>::operator=(hkVertexFormat::ComponentUsage);
template hkBool hkEnum<hkVertexFormat::ComponentType, unsigned char>::operator==(hkVertexFormat::ComponentType) const;
template hkBool hkEnum<hkVertexFormat::ComponentUsage, unsigned char>::operator==(hkVertexFormat::ComponentUsage) const;
template bool hkFlags<hkVertexFormat::HintFlags, unsigned char>::operator==(hkFlags<hkVertexFormat::HintFlags, unsigned char> const &) const;
template struct Emit<bool (hkVertexFormat::Element::*)(const hkVertexFormat::Element &) const, &hkVertexFormat::Element::operator==>;
template struct Emit<bool (hkVertexFormat::Element::*)(const hkVertexFormat::Element &) const, &hkVertexFormat::Element::operator!=>;
template struct EmitConversion<hkEnum<hkVertexFormat::ComponentType, unsigned char>, hkVertexFormat::ComponentType>;
template struct EmitConversion<hkEnum<hkVertexFormat::ComponentUsage, unsigned char>, hkVertexFormat::ComponentUsage>;
template unsigned int hkFlags<hkVertexFormat::HintFlags, unsigned char>::anyIsSet(unsigned char) const;

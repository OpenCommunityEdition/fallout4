// The inline functions and templates of headers that the original's compiler wrote out for hkbDockingGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbDockingGenerator;

#include <xmmintrin.h>
#include "havok/behavior/behavior/generator/docking/hkbdockinggenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hkEnum<hkbDockingGenerator::BlendType, signed char>::hkEnum(hkbDockingGenerator::BlendType);
template hkEnum<hkbDockingGenerator::BlendType, signed char>::hkEnum();
template hkFlags<hkbDockingGenerator::DockingFlagBits, unsigned short>::hkFlags(unsigned short);
template hkFlags<hkbDockingGenerator::DockingFlagBits, unsigned short>::hkFlags();
template hkBool hkEnum<hkbDockingGenerator::BlendType, signed char>::operator==(hkbDockingGenerator::BlendType) const;
template hkbClipTrigger const & hkArrayBase<hkbClipTrigger>::operator[](int) const;
template unsigned int hkFlags<hkbDockingGenerator::DockingFlagBits, unsigned short>::anyIsSet(unsigned short) const;

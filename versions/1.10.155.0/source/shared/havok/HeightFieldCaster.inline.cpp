// The inline functions and templates of headers that the original's compiler wrote out for HeightFieldCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "shared/tesforms/world/tesobjectcell.h"

template unsigned int BSCRC32::CRC<int>(int const &, unsigned int);
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int, BSIntToType<4>);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int, BSIntToType<8>);
template unsigned int hkVector4fComparison::allAreSet<7>() const;

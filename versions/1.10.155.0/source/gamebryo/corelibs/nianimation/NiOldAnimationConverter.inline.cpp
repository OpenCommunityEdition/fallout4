// The inline functions and templates of headers that the original's compiler wrote out for NiOldAnimationConverter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nianimation/nilookatcontroller.h"
#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"

template bool NiTFlags<unsigned short, NiLookAtController>::GetBit(unsigned short) const;
template bool NiTFlags<unsigned short, NiPathController>::GetBit(unsigned short) const;
template unsigned short NiTFlags<unsigned short, NiLookAtController>::GetField(unsigned short, unsigned short) const;
template void NiTFlags<unsigned short, NiLookAtInterpolator>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiLookAtInterpolator>::SetField(unsigned short, unsigned short, unsigned short);

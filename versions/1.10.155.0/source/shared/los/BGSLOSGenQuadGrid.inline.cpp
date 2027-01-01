// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenQuadGrid.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSBoxConstructor;
#endif

#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsshapeconstructor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

#ifdef BETAVERSION
template unsigned char & BSTArray<unsigned char, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template unsigned short const & BSTArray<unsigned short, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<unsigned char, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NiColorA, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::SetSize(unsigned int);
#endif

// The inline functions and templates of headers that the original's compiler wrote out for BSCoreMemory.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstscattertable.h"
#endif

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int);
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int, BSIntToType<8>);
template BSTScatterTableDefaultHashPolicy<void const *>::BSTScatterTableDefaultHashPolicy<void const *>();
template BSTScatterTableDefaultHashPolicy<void const *>::~BSTScatterTableDefaultHashPolicy<void const *>();
template unsigned int BSTScatterTableDefaultHashPolicy<void const *>::Hash(void const *const &) const;
#endif

// The inline functions and templates of headers that the original's compiler wrote out for BGSTerrainVisibilityData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSBitFieldHeapAllocator;
class __declspec(dllexport) BGSTerrainNode;

#include "bscore/bsbitfield.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/distantterrain/bgsterrainnode.h"

template BSBitField<BSBitFieldHeapAllocator>::BSBitField(BSBitField<BSBitFieldHeapAllocator> const &);
template BSBitField<BSBitFieldHeapAllocator>::BSBitField(unsigned int);
template BSBitField<BSBitFieldHeapAllocator>::~BSBitField();
template void BSBitField<BSBitFieldHeapAllocator>::CopyArray(BSBitField<BSBitFieldHeapAllocator> const &);
template void BSBitField<BSBitFieldHeapAllocator>::DestroyArray();
template void BSBitField<BSBitFieldHeapAllocator>::InitArray(unsigned int);
template void BSBitField<BSBitFieldHeapAllocator>::Set(unsigned int, bool);

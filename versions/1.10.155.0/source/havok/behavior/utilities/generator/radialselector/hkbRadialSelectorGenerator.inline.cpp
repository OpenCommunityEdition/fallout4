// The inline functions and templates of headers that the original's compiler wrote out for hkbRadialSelectorGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkFixedArray<hkbGeneratorSyncInfo *>::hkFixedArray<hkbGeneratorSyncInfo *>();
template hkLocalBuffer<hkbGeneratorSyncInfo *>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkbGeneratorSyncInfo **>::hkPadSpu<hkbGeneratorSyncInfo **>();
template hkLocalBuffer<hkbGeneratorSyncInfo *>::~hkLocalBuffer<hkbGeneratorSyncInfo *>();
template void hkPadSpu<hkbGeneratorSyncInfo **>::operator=(hkbGeneratorSyncInfo **);
template hkbGeneratorSyncInfo *& hkFixedArray<hkbGeneratorSyncInfo *>::operator[](int);
template hkPadSpu<hkbGeneratorSyncInfo **>::operator hkbGeneratorSyncInfo **() const;
template hkbGeneratorSyncInfo ** hkFixedArray<hkbGeneratorSyncInfo *>::begin();
template hkbGeneratorSyncInfo ** hkPadSpu<hkbGeneratorSyncInfo **>::val() const;

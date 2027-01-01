// The inline functions and templates of headers that the original's compiler wrote out for NiSkinInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiSkinInstance;
class __declspec(dllexport) NiSkinData;
class __declspec(dllexport) NiBound;

#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskininstance.local.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiSkinData>::NiPointer(NiSkinData *);
template NiPointer<NiSkinPartition>::NiPointer();
template NiPointer<NiSkinData>::~NiPointer();
template NiPointer<NiSkinPartition>::~NiPointer();
template NiPointer<NiSkinData> & NiPointer<NiSkinData>::operator=(NiPointer<NiSkinData> const &);
template NiPointer<NiSkinData> & NiPointer<NiSkinData>::operator=(NiSkinData *);
template NiPointer<NiSkinPartition> & NiPointer<NiSkinPartition>::operator=(NiPointer<NiSkinPartition> const &);
template NiPointer<NiSkinPartition> & NiPointer<NiSkinPartition>::operator=(NiSkinPartition *);
template struct EmitConversion<NiPointer<NiSkinData>, NiSkinData *>;
template struct EmitConversion<NiPointer<NiSkinPartition>, NiSkinPartition *>;
template NiSkinData * NiPointer<NiSkinData>::operator->() const;
template NiSkinPartition * NiPointer<NiSkinPartition>::operator->() const;
template NiSkinData * NiPointer<NiSkinData>::Acquire(NiSkinData *);
template NiSkinPartition * NiPointer<NiSkinPartition>::Acquire(NiSkinPartition *);
template void NiPointer<NiSkinData>::Release(NiSkinData *);
template void NiPointer<NiSkinPartition>::Release(NiSkinPartition *);

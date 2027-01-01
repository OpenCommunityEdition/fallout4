// The inline functions and templates of headers that the original's compiler wrote out for BGSOpenCloseForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiControllerManager;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) NiTimeController;
class __declspec(dllexport) Main;
class __declspec(dllexport) TESObjectDOOR;

#include "game/misc/main.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "shared/tesforms/objects/tesobjectdoor.h"

template NiPointer<NiTimeController> & NiPointer<NiTimeController>::operator=(NiTimeController *);
template NiPointer<NiControllerSequence>::operator NiControllerSequence *() const;
template NiPointer<NiTimeController>::operator NiTimeController *() const;
template NiTimeController * NiPointer<NiTimeController>::Acquire(NiTimeController *);
template NiPointer<NiControllerSequence> const & NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiPointer<NiControllerSequence>, NiTNewInterface<NiPointer<NiControllerSequence>>>::GetSize() const;
template void NiPointer<NiTimeController>::Release(NiTimeController *);

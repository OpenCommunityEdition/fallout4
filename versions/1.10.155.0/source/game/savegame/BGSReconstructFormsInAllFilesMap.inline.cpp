// The inline functions and templates of headers that the original's compiler wrote out for BGSReconstructFormsInAllFilesMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) ConstructFormData;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/misc/bgsconstructformsinallfilesmap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (BGSSaveLoadGame::*)(bool), &BGSSaveLoadGame::SetReconstructingForms>;

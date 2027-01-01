// The inline functions and templates of headers that the original's compiler wrote out for UISaveLoadManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSaveLoadManager;
class __declspec(dllexport) BGSSaveLoadFileEntry;

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"

template BGSSaveLoadFileEntry *const & BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;

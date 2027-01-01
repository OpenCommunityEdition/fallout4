// The inline functions and templates of headers that the original's compiler wrote out for BookMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) RemapTable; }
class __declspec(dllexport) TESObjectBOOK;
namespace Interface3D { class __declspec(dllexport) Renderer; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/bookmenu.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/tesobjectbook.h"

template BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::BSTArray();
template TMenuFactory<BookMenu, g_pBookMenuNameA>::TMenuFactory(void (*)());
template BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonImplicit<BSResource::RemapTable>::~BSTSingletonImplicit();
template BSScaleformExternalTexture & BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IMenu * TMenuFactory<BookMenu, g_pBookMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSResource::RemapTable & BSTSingletonImplicit<BSResource::RemapTable>::QInstance();

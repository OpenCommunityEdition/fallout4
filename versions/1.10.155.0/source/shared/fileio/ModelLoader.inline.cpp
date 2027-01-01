// The inline functions and templates of headers that the original's compiler wrote out for ModelLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) TESRaceForm;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) IOManager;
class __declspec(dllexport) NiRefObject;
class __declspec(dllexport) IOTask;
class __declspec(dllexport) TESTexture;
class __declspec(dllexport) Main;
class __declspec(dllexport) BSThread;
class __declspec(dllexport) NiObject;
class __declspec(dllexport) BGSBendableSpline;
class __declspec(dllexport) DoorTeleportData;
class __declspec(dllexport) BSValueNode;
class __declspec(dllexport) BSQueuedResourceCollectionBase;
namespace Scaleform { class __declspec(dllexport) SysAllocBase; }

#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsvaluenode.h"
#include "bsmain/iomanager.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/main.h"
#include "game/misc/memorylevelmanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/render/render_matrix2x4.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/formcomponents/testexture.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsbendablespline.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Add<char const *>(char const *);
template BS_TASK_STATE BSAtomicCompareExchange<BS_TASK_STATE>(BS_TASK_STATE volatile *, BS_TASK_STATE, BS_TASK_STATE);
template BS_TASK_STATE BSAtomicCompareExchange<BS_TASK_STATE>(BS_TASK_STATE volatile *, BS_TASK_STATE, BS_TASK_STATE, BSIntToType<4>);
template TESNPC * BGSDefaultObject::QFormT<TESNPC>() const;
template int strcat_s<260>(char (&)[260], char const *);
template int vsprintf_s<260>(char (&)[260], char const *, char *);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>();
template Scaleform::Render::Matrix2x4<float>::Matrix2x4<float>();
template NiPointer<IOTask>::NiPointer<IOTask>();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator::Iterator(BSFixedString *, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Page *);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator::Iterator(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator const &);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Page::Page(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Page **&);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::~BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>();
template BSTSingletonImplicit<MemoryLevelManager>::~BSTSingletonImplicit<MemoryLevelManager>();
template BSStaticStringT<260> & BSStaticStringT<260>::operator=(BSStaticStringT<260> const &);
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator::operator==(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator const &) const;
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator::operator!=(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator const &) const;
template BSStaticStringT<260> & BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::operator[](unsigned int);
template IOTask * NiPointer<IOTask>::operator->() const;
template BSFixedString & BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator::operator*();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator & BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator::operator++();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Begin() const;
template void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Clear(bool);
template void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::ClearFront(bool);
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::End() const;
template char const * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::PageEnd(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Page const *);
template BSFixedString const * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::PageEndT(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Page const *);
template void const * BSTSmallArrayHeapAllocator<48>::QBuffer() const;
template bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::QEmpty() const;
template BGSDynamicPersistenceManager & BSTSingletonExplicit<BGSDynamicPersistenceManager>::QInstance();
template MemoryLevelManager & BSTSingletonImplicit<MemoryLevelManager>::QInstance();
template BSTreeManager & BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template UI & BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTreeManager & BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::QInstance();
template UI & BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::QInstance();
template BSTreeManager *& BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::QInstancePtr();
template UI *& BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::QInstancePtr();
template unsigned int BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::QSize() const;
template BGSDynamicPersistenceManager *& BSTSingletonExplicit<BGSDynamicPersistenceManager>::QinstancePtr();
template void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Reserve();
template void Scaleform::Render::Matrix2x4<float>::SetIdentity();
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::begin() const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::Iterator BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6>::end() const;

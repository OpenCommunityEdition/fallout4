// The inline functions and templates of headers that the original's compiler wrote out for BSGameHTMLServer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <iosfwd>
#include <sstream>
#include <xmemory0>
#include <xstring>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/processlists.h"
#include "game/misc/bsgamehtmlserver.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#endif

#ifdef BETAVERSION
template void BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::ConstructItems<BSFaceGenNiNode *const &>(unsigned int, unsigned int, BSFaceGenNiNode *const &);
template void ProcessLists::ForHighProcessArray<HighActorPrinters>(HighActorPrinters &) const;
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<CollectFaceGenNodes>(NiAVObject *, CollectFaceGenNodes &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<GeometryAndTextureCounter>(NiAVObject *, GeometryAndTextureCounter &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<OutputFaceGenNodes>(NiAVObject *, OutputFaceGenNodes &);
template BSScrapArray<BSFaceGenNiNode *>::BSScrapArray();
template BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::BSTArray();
template std::basic_istringstream<char, std::char_traits<char>, std::allocator<char>>::basic_istringstream(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, int);
template std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char>>::basic_stringbuf(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, int);
template BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::~BSTArray();
template std::basic_istringstream<char, std::char_traits<char>, std::allocator<char>>::~basic_istringstream();
template BSFaceGenNiNode *& BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::Add(BSFaceGenNiNode *const &);
template unsigned int BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFaceGenNiNode *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
#endif

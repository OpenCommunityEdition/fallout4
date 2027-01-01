// The inline functions and templates of headers that the original's compiler wrote out for BShkbSaveLoadUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbPoseMatchingGeneratorInternalState;
class __declspec(dllexport) hkBool;

#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggeneratorinternalstate.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template unsigned int BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Add<BSFixedString const &, short>(BSFixedString const &, short);
template BSTTuple<BSFixedString, short>::BSTTuple(BSFixedString const &, short const &);
template BSTTuple<BSFixedString, float>::BSTTuple(BSTTuple<BSFixedString, float> const &);
template BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template unsigned char const & hkArrayBase<unsigned char>::operator[](int) const;
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, float> const &);
template unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSFixedString, bool> const &);
template void * BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template hkbNodeInfo ** hkArrayBase<hkbNodeInfo *>::begin();
template hkbNodeInfo ** hkArrayBase<hkbNodeInfo *>::end();

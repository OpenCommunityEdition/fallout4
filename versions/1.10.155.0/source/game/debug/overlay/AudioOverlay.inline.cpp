// The inline functions and templates of headers that the original's compiler wrote out for AudioOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSImpactManager;
class __declspec(dllexport) BGSAcousticSpace;
class __declspec(dllexport) BGSSoundCategorySnapshot;
class __declspec(dllexport) BSIMusicType;
#endif

#ifdef BETAVERSION
#include "bsaudio/bsaudiodebugdata.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bsmusic/bsimusictype.h"
#include "game/misc/bgsimpactmanager.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#endif

#ifdef BETAVERSION
template BSTArrayConstIterator<BSAudioDebugDataEntry>::BSTArrayConstIterator(BSAudioDebugDataEntry const *);
template BSTArrayConstIterator<BSAudioDebugDataEntry>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<BSAudioDebugDataEntry>::operator!=(BSTArrayConstIterator<BSAudioDebugDataEntry> const &) const;
template BSAudioDebugDataEntry const & BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSAudioDebugDataEntry const & BSTArrayConstIterator<BSAudioDebugDataEntry>::operator*() const;
template BSTArrayConstIterator<BSAudioDebugDataEntry> & BSTArrayConstIterator<BSAudioDebugDataEntry>::operator++();
template BSTArrayConstIterator<BSAudioDebugDataEntry> BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSAudioDebugDataEntry> BSTArray<BSAudioDebugDataEntry, BSTArrayHeapAllocator>::end() const;
#endif

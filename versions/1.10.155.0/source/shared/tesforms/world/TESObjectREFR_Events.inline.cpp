// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_Events.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSStorage;
namespace BSStorageDefs { class __declspec(dllexport) StreamBuffer; }
class __declspec(dllexport) BGSMaterialType;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsstorage.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template BSStorageDefs::ErrorCode BSStorage::Read<unsigned short>(unsigned short &) const;
template BSStorageDefs::ErrorCode BSStorage::Read<unsigned int>(unsigned int &) const;
template BSStorageDefs::ErrorCode BSStorage::Write<unsigned short>(unsigned short);
template void BSStorageDefs::StreamBuffer::Write<unsigned short>(unsigned short);
template BSStorageDefs::ErrorCode BSStorage::Write<unsigned int>(unsigned int);
template void BSStorageDefs::StreamBuffer::Write<unsigned int>(unsigned int);
template BSStorageDefs::StreamBuffer * std::addressof<BSStorageDefs::StreamBuffer>(BSStorageDefs::StreamBuffer &);
template BSStorageDefs::StreamBuffer * std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::operator->() const;
template BSStorageDefs::StreamBuffer & std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::operator*() const;
template BSStorageDefs::StreamBuffer * std::pointer_traits<BSStorageDefs::StreamBuffer *>::pointer_to(BSStorageDefs::StreamBuffer &);

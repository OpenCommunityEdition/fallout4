// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_Events.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSStorageDefs { class __declspec(dllexport) StreamBuffer; }
class __declspec(dllexport) BGSMaterialType;

#include <memory>
#include <xmemory0>
#include "bssystem/bsstorage.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template BSStorageDefs::StreamBuffer * std::addressof<BSStorageDefs::StreamBuffer>(BSStorageDefs::StreamBuffer &);
template BSStorageDefs::StreamBuffer * std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::operator->() const;
template BSStorageDefs::StreamBuffer & std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::operator*() const;
template BSStorageDefs::StreamBuffer * std::pointer_traits<BSStorageDefs::StreamBuffer *>::pointer_to(BSStorageDefs::StreamBuffer &);

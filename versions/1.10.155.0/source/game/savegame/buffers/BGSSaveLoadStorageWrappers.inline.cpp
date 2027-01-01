// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadStorageWrappers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSStorageDefs { class __declspec(dllexport) StreamBuffer; }
class __declspec(dllexport) BSStorage;

#include <memory>
#include "bssystem/bsstorage.h"

template std::default_delete<BSStorageDefs::StreamBuffer> && std::forward<std::default_delete<BSStorageDefs::StreamBuffer>>(std::default_delete<BSStorageDefs::StreamBuffer> &);
template std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>> && std::move<std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>> &>(std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>> &);
template std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::unique_ptr(BSStorageDefs::StreamBuffer *);
template std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>> & std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::operator=(std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>> &&);
template BSStorageDefs::StreamBuffer * std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::release();
template void std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer>>::reset(BSStorageDefs::StreamBuffer *);

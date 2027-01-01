// The inline functions and templates of headers that the original's compiler wrote out for BGSAttachParentArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsattachparentarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><unsigned int>(unsigned int &) const;
template unsigned int BSCRC32::CRC<BGSAttachParentArray const *>(BGSAttachParentArray const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSAttachParentArray const *>(BGSAttachParentArray const *const &, unsigned int, BSIntToType<8>);
template bool TESFile::GetChunkDataArray<unsigned int>(unsigned int *, unsigned int);
template BSTScatterTableDefaultHashPolicy<BGSAttachParentArray const *>::BSTScatterTableDefaultHashPolicy<BGSAttachParentArray const *>();
template BSTScatterTableDefaultHashPolicy<BGSAttachParentArray const *>::~BSTScatterTableDefaultHashPolicy<BGSAttachParentArray const *>();
template unsigned int BSTScatterTableDefaultHashPolicy<BGSAttachParentArray const *>::Hash(BGSAttachParentArray const *const &) const;
template bool BSStreamer::BaseT<BSStreamer::ScrapAllocator>::IsVersionGE(unsigned short) const;
template struct Emit<void * (MemoryManager::AutoScrapBuffer::*)() const, &MemoryManager::AutoScrapBuffer::QPtr>;
template void BSStreamer::BaseT<BSStreamer::ScrapAllocator>::Read(unsigned char *, unsigned int) const;

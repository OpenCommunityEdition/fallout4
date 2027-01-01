// The inline functions and templates of headers that the original's compiler wrote out for NiSwitchNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiSwitchNode;

#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiSwitchNode>>(NiBinaryStream &, NiTFlags<unsigned short, NiSwitchNode> *, unsigned int);
template void NiBinaryStreamSave<int>(NiBinaryStream &, int const *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiSwitchNode>>(NiBinaryStream &, NiTFlags<unsigned short, NiSwitchNode> const *, unsigned int);
template void NiStreamLoadBinary<int>(NiStream &, int &);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiSwitchNode>>(NiStream &, NiTFlags<unsigned short, NiSwitchNode> &);
template void NiStreamSaveBinary<int>(NiStream &, int const &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiSwitchNode>>(NiStream &, NiTFlags<unsigned short, NiSwitchNode> const &);
template NiTFlags<unsigned short, NiSwitchNode>::NiTFlags(unsigned short const &);
template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::Add(unsigned int const &);
template bool NiTFlags<unsigned short, NiSwitchNode>::GetBit(unsigned short) const;
template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::GetSize() const;
template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::RemoveAt(unsigned int);
template void NiTFlags<unsigned short, NiSwitchNode>::SetBit(bool, unsigned short);

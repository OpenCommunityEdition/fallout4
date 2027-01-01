// The inline functions and templates of headers that the original's compiler wrote out for BSValueNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSValueNode;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsvaluenode.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned char, BSValueNode>>(NiBinaryStream &, NiTFlags<unsigned char, BSValueNode> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned char, BSValueNode>>(NiBinaryStream &, NiTFlags<unsigned char, BSValueNode> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned char, BSValueNode>>(NiStream &, NiTFlags<unsigned char, BSValueNode> &);
template void NiStreamSaveBinary<NiTFlags<unsigned char, BSValueNode>>(NiStream &, NiTFlags<unsigned char, BSValueNode> const &);
template NiTFlags<unsigned char, BSValueNode>::NiTFlags();
template NiTFlags<unsigned char, BSValueNode> & NiTFlags<unsigned char, BSValueNode>::operator=(unsigned char const &);
template NiTFlags<unsigned char, BSValueNode>::operator unsigned char() const;
template bool NiTFlags<unsigned char, BSValueNode>::GetBit(unsigned char) const;

// The inline functions and templates of headers that the original's compiler wrote out for NiBillboardNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBillboardNode;
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) NiCullingProcess;

#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiBillboardNode>>(NiBinaryStream &, NiTFlags<unsigned short, NiBillboardNode> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiBillboardNode>>(NiBinaryStream &, NiTFlags<unsigned short, NiBillboardNode> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiBillboardNode>>(NiStream &, NiTFlags<unsigned short, NiBillboardNode> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiBillboardNode>>(NiStream &, NiTFlags<unsigned short, NiBillboardNode> const &);
template unsigned short NiTFlags<unsigned short, NiBillboardNode>::GetField(unsigned short, unsigned short) const;

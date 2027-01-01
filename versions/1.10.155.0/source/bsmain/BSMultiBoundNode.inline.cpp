// The inline functions and templates of headers that the original's compiler wrote out for BSMultiBoundNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSMultiBoundNode;

#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundnode.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoadEnum<BSCullingProcess::BSCPCullingType>(NiBinaryStream &, BSCullingProcess::BSCPCullingType *);
template void NiBinaryStreamSaveEnum<BSCullingProcess::BSCPCullingType>(NiBinaryStream &, BSCullingProcess::BSCPCullingType const &);
template void NiStreamLoadEnum<BSCullingProcess::BSCPCullingType>(NiStream &, BSCullingProcess::BSCPCullingType &);
template void NiStreamSaveEnum<BSCullingProcess::BSCPCullingType>(NiStream &, BSCullingProcess::BSCPCullingType const &);
template bool NiPointer<BSMultiBound>::operator==(NiPointer<BSMultiBound> const &) const;

// The inline functions and templates of headers that the original's compiler wrote out for BSDistantObjectInstanceDataBlock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSDistantObjectInstanceDataBlock;

#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<BSDistantObjectInstanceDataBlock::Instance>(NiBinaryStream &, BSDistantObjectInstanceDataBlock::Instance *, unsigned int);
template void NiBinaryStreamSave<BSDistantObjectInstanceDataBlock::Instance>(NiBinaryStream &, BSDistantObjectInstanceDataBlock::Instance const *, unsigned int);
template void NiStreamLoadBinary<BSDistantObjectInstanceDataBlock::Instance>(NiStream &, BSDistantObjectInstanceDataBlock::Instance *, unsigned int);
template void NiStreamSaveBinary<BSDistantObjectInstanceDataBlock::Instance>(NiStream &, BSDistantObjectInstanceDataBlock::Instance const *, unsigned int);

// The inline functions and templates of headers that the original's compiler wrote out for NiCollisionData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiCollisionData;
class __declspec(dllexport) NiOBBRoot;

#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nicollision/niobbroot.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoadEnum<NiCollisionData::CollisionMode>(NiBinaryStream &, NiCollisionData::CollisionMode *);
template void NiBinaryStreamLoadEnum<NiCollisionData::PropagationMode>(NiBinaryStream &, NiCollisionData::PropagationMode *);
template void NiBinaryStreamSaveEnum<NiCollisionData::CollisionMode>(NiBinaryStream &, NiCollisionData::CollisionMode const &);
template void NiBinaryStreamSaveEnum<NiCollisionData::PropagationMode>(NiBinaryStream &, NiCollisionData::PropagationMode const &);
template void NiStreamLoadEnum<NiCollisionData::CollisionMode>(NiStream &, NiCollisionData::CollisionMode &);
template void NiStreamLoadEnum<NiCollisionData::PropagationMode>(NiStream &, NiCollisionData::PropagationMode &);
template void NiStreamSaveEnum<NiCollisionData::CollisionMode>(NiStream &, NiCollisionData::CollisionMode const &);
template void NiStreamSaveEnum<NiCollisionData::PropagationMode>(NiStream &, NiCollisionData::PropagationMode const &);

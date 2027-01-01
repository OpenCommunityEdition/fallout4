// The inline functions and templates of headers that the original's compiler wrote out for BGSDistantObjectBlock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BGSTerrainManager;
class __declspec(dllexport) NiStream;
class __declspec(dllexport) BSShaderProperty;

#include "bsmain/bsdistantobjectinstancedatablock.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/distantterrain/bgsterrainmanager.h"

template NiPointer<BSDistantObjectInstanceDataBlock>::NiPointer(BSDistantObjectInstanceDataBlock *);
template NiPointer<BSDistantObjectInstanceDataBlock>::~NiPointer<BSDistantObjectInstanceDataBlock>();
template BSDistantObjectInstanceDataBlock * NiPointer<BSDistantObjectInstanceDataBlock>::Acquire(BSDistantObjectInstanceDataBlock *);
template unsigned int NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::GetSize() const;
template void NiPointer<BSDistantObjectInstanceDataBlock>::Release(BSDistantObjectInstanceDataBlock *);

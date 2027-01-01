#include "bsmain/bscombinedtrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bslodtrishape.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niambientlight.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nibinaryextradata.h"
#include "gamebryo/corelibs/nimain/nibooleanextradata.h"
#include "gamebryo/corelibs/nimain/nibspnode.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolorextradata.h"
#include "gamebryo/corelibs/nimain/nidefaultavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nifloatextradata.h"
#include "gamebryo/corelibs/nimain/nifloatsextradata.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/nimainsdm.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niparticlemeshes.h"
#include "gamebryo/corelibs/nimain/niparticlemeshesdata.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nispotlight.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"
#include "gamebryo/corelibs/nimain/nistringsextradata.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "gamebryo/corelibs/nimain/niswitchstringextradata.h"
#include "gamebryo/corelibs/nimain/nitabstractpoolallocator.h"
#include "gamebryo/corelibs/nimain/nitabstractpoolallocatorsinglethread.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerallocatorsinglethread.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"
#include "gamebryo/corelibs/nimain/nitristrips.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "gamebryo/corelibs/nimain/nivectorextradata.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;
namespace BSSkin { void UnregisterLoaders(); }

NiMainSDM::NiMainSDM() {
    if (!siCounter++)
        NiStaticDataManager::SetRootLibrary(Init, Shutdown);
}

void NiMainSDM::Shutdown() {
    if (!ms_bInitialized)
        return;
    ms_bInitialized = false;
    NiStream::UnregisterLoader("BSPackedAdditionalGeometryData");
    NiStream::UnregisterLoader("NiAdditionalGeometryData");
    NiStream::UnregisterLoader("NiAlphaAccumulator");
    NiStream::UnregisterLoader("NiAlphaProperty");
    NiStream::UnregisterLoader("NiAmbientLight");
    NiStream::UnregisterLoader("NiAutoNormalParticles");
    NiStream::UnregisterLoader("NiAutoNormalParticlesData");
    NiStream::UnregisterLoader("NiBillboardNode");
    NiStream::UnregisterLoader("NiBinaryExtraData");
    NiStream::UnregisterLoader("NiBooleanExtraData");
    NiStream::UnregisterLoader("NiBSPNode");
    NiStream::UnregisterLoader("NiCamera");
    NiStream::UnregisterLoader("NiClusterAccumulator");
    NiStream::UnregisterLoader("NiCollisionSwitch");
    NiStream::UnregisterLoader("NiColorExtraData");
    NiStream::UnregisterLoader("NiDefaultAVObjectPalette");
    NiStream::UnregisterLoader("NiDirectionalLight");
    NiStream::UnregisterLoader("NiExtraData");
    NiStream::UnregisterLoader("NiFloatExtraData");
    NiStream::UnregisterLoader("NiFloatsExtraData");
    NiStream::UnregisterLoader("NiFogProperty");
    NiStream::UnregisterLoader("NiIntegerExtraData");
    NiStream::UnregisterLoader("NiIntegersExtraData");
    NiStream::UnregisterLoader("NiLines");
    NiStream::UnregisterLoader("NiLinesData");
    NiStream::UnregisterLoader("NiNode");
    NiStream::UnregisterLoader("NiPalette");
    NiStream::UnregisterLoader("NiParticleMeshes");
    NiStream::UnregisterLoader("NiParticleMeshesData");
    NiStream::UnregisterLoader("NiParticles");
    NiStream::UnregisterLoader("NiParticlesData");
    NiStream::UnregisterLoader("NiPersistentSrcTextureRendererData");
    NiStream::UnregisterLoader("NiPixelData");
    NiStream::UnregisterLoader("NiPointLight");
    NiStream::UnregisterLoader("NiRotatingParticles");
    NiStream::UnregisterLoader("NiRotatingParticlesData");
    NiStream::UnregisterLoader("NiShadeProperty");
    NiStream::UnregisterLoader("NiSkinData");
    NiStream::UnregisterLoader("NiSkinInstance");
    NiStream::UnregisterLoader("NiSkinPartition");
    NiStream::UnregisterLoader("NiScreenElements");
    NiStream::UnregisterLoader("NiScreenElementsData");
    NiStream::UnregisterLoader("NiTexture");
    NiStream::UnregisterLoader("NiSpotLight");
    NiStream::UnregisterLoader("NiStringExtraData");
    NiStream::UnregisterLoader("NiStringsExtraData");
    NiStream::UnregisterLoader("NiSwitchNode");
    NiStream::UnregisterLoader("NiSwitchStringExtraData");
    NiStream::UnregisterLoader("NiTriShape");
    NiStream::UnregisterLoader("NiTriShapeData");
    NiStream::UnregisterLoader("NiTriShapeDynamicData");
    NiStream::UnregisterLoader("NiTriStrips");
    NiStream::UnregisterLoader("NiTriStripsData");
    NiStream::UnregisterLoader("NiTriStripsDynamicData");
    NiStream::UnregisterLoader("NiVectorExtraData");
    NiStream::UnregisterLoader("BSLODTriShape");
    NiStream::UnregisterLoader("BSTriShape");
    NiStream::UnregisterLoader("BSCombinedTriShape");
    NiStream::UnregisterLoader("BSGeometrySegmentData");
    BSSkin::UnregisterLoaders();
    NiStream::UnregisterLoader("NiScreenGeometry");
    NiStream::UnregisterLoader("NiScreenGeometryData");
    NiStream::UnregisterLoader("NiScreenPolygon");
    NiStream::UnregisterLoader("NiScreenSpaceCamera");
    NiAlphaProperty::_SDMShutdown();
    NiFogProperty::_SDMShutdown();
    NiShadeProperty::_SDMShutdown();
    NiStream::_SDMShutdown();
    NiPoint3::_SDMShutdown();
    NiTAbstractPoolAllocator<unsigned __int64>::_SDMShutdown();
    NiTAbstractPoolAllocatorSingleThread<unsigned __int64>::_SDMShutdown();
    BSPointerAllocator::_SDMShutdown();
    BSPointerAllocatorSingleThread::_SDMShutdown();
}

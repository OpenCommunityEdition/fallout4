#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/utilities/serialize/hkpphysicsdata.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"
#include "havok/source/physics2012/utilities/serialize/hkphavoksnapshot.h"

extern hkClass hkpPhysicsDataClass;

hkBool hkpHavokSnapshot::save(const hkpPhysicsData *apPhysicsData, hkStreamWriter *apStreamWriter, hkpHavokSnapshot::Options aOptions,
                              const hkStructureLayout::LayoutRules *apLayoutRules) {
    return saveUnderRootLevel(apPhysicsData, hkpPhysicsDataClass, apStreamWriter, aOptions, apLayoutRules);
}

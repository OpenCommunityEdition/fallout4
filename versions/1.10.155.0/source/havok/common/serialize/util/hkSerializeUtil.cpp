#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.h"
#include "havok/common/serialize/util/hkserializeutil.local.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"

namespace {

ForwardingPackfileListerer::ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener *apAddObjectListener, hkDataWorldNative &arDataWorldNative, hkClassNameRegistry *apClassNameRegistry) : m_listener(apAddObjectListener), m_nativeWorld(arDataWorldNative), m_classReg(apClassNameRegistry) {}

}  // namespace

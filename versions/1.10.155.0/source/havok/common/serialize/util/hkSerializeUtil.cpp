#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/istream/hkistream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.h"
#include "havok/common/serialize/util/hkserializeutil.local.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"

namespace hkSerializeUtil { hkResult saveTagfile(const void *, const hkClass &, hkStreamWriter *, hkPackfileWriter::AddObjectListener *, SaveOptions); }
namespace hkSerializeUtil { void detectFormat(hkStreamReader *, FormatDetails &, ErrorDetails *); }

namespace {

ForwardingPackfileListerer::ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener *apAddObjectListener,
                                                       hkDataWorldNative &arDataWorldNative, hkClassNameRegistry *apClassNameRegistry) :
                                                       m_listener(apAddObjectListener), m_nativeWorld(arDataWorldNative),
                                                       m_classReg(apClassNameRegistry) {}

}  // namespace

namespace hkSerializeUtil {

const hkClassNameRegistry *LoadOptions::getClassNameRegistry() const {
    if (!m_classNameReg)
        return hkSingleton<hkBuiltinTypeRegistry>::s_instance->getClassNameRegistry();
    return m_classNameReg;
}

const hkTypeInfoRegistry *LoadOptions::getTypeInfoRegistry() const {
    if (!m_typeInfoReg)
        return hkSingleton<hkBuiltinTypeRegistry>::s_instance->getTypeInfoRegistry();
    return m_typeInfoReg;
}

hkResult save(const void *apBuffer, const hkClass &arClass, hkStreamWriter *apStreamWriter, SaveOptions aSaveOptions) {
    return saveTagfile(apBuffer, arClass, apStreamWriter, 0, aSaveOptions);
}

}  // namespace hkSerializeUtil

namespace {

int PeekStreamReader::read(void *apBuffer, int aiValue) {
    int iPeek = peek(apBuffer, aiValue);
    m_curPos += iPeek;
    return iPeek;
}

hkSeekableStreamReader *PeekStreamReader::isSeekTellSupported() {
    return 0;
}

void PeekStreamReader::resetPos() {
    m_curPos = 0;
}

}  // namespace

namespace hkSerializeUtil {

void detectFormat(const char *apString, FormatDetails &arFormatDetails, ErrorDetails *apErrorDetails) {
    detectFormat(hkIstream(apString).getStreamReader(), arFormatDetails, apErrorDetails);
}

}  // namespace hkSerializeUtil

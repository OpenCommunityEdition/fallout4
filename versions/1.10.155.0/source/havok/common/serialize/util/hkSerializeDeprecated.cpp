#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/util/hkserializedeprecated.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/source/common/serialize/resource/hkobjectresource.h"
#include "havok/source/common/serialize/resource/hkresource.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"

extern const char missingFeatureError[632];

hkResult hkSerializeDeprecated::saveXmlPackfile(const void *apBuffer, const hkClass &arClass, hkStreamWriter *apStreamWriter,
                                                const hkPackfileWriter::Options &arOptions,
                                                hkPackfileWriter::AddObjectListener *apAddObjectListener,
                                                hkSerializeUtil::ErrorDetails *apErrorDetails) {
    if (apErrorDetails && apErrorDetails->id == hkSerializeUtil::ErrorDetails::ERRORID_NONE) {
        apErrorDetails->id = hkSerializeUtil::ErrorDetails::ERRORID_DEPRECATED_NOT_INITIALIZED;
        apErrorDetails->defaultMessage =
            "XML packfile support is not linked. Perhaps you have HK_EXCLUDE_FEATURE_SerializeDeprecatedPre700 in hkProductFeatures";
    }
    return hkResult(HK_FAILURE);
}

unsigned int hkSerializeDeprecated::isLoadable(const hkSerializeUtil::FormatDetails &arFormatDetails) {
    return 0;
}

hkResource *hkSerializeDeprecated::loadOldPackfile(hkStreamReader &arStreamReader, const hkSerializeUtil::FormatDetails &arFormatDetails,
                                                   hkSerializeUtil::ErrorDetails *apErrorDetails) {
    if (apErrorDetails && apErrorDetails->id == hkSerializeUtil::ErrorDetails::ERRORID_NONE) {
        apErrorDetails->id = hkSerializeUtil::ErrorDetails::ERRORID_DEPRECATED_NOT_INITIALIZED;
        apErrorDetails->defaultMessage = missingFeatureError;
    }
    return 0;
}

hkObjectResource *hkSerializeDeprecated::loadOldPackfileOnHeap(hkStreamReader &arStreamReader,
                                                               const hkSerializeUtil::FormatDetails &arFormatDetails,
                                                               hkSerializeUtil::ErrorDetails *apErrorDetails) {
    if (apErrorDetails && apErrorDetails->id == hkSerializeUtil::ErrorDetails::ERRORID_NONE) {
        apErrorDetails->id = hkSerializeUtil::ErrorDetails::ERRORID_DEPRECATED_NOT_INITIALIZED;
        apErrorDetails->defaultMessage = missingFeatureError;
    }
    return 0;
}

bool hkSerializeDeprecated::isEnabled() const {
    return false;
}

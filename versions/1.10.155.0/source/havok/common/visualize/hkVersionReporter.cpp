#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkversionreporter.h"
#include "havok/common/visualize/serialize/hkdisplayserializeistream.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

hkResult hkVersionReporter::sendStructureLayout(hkStreamWriter *apStreamWriter) {
    hkDisplaySerializeOStream kDisplaySerializeOStream(apStreamWriter);
    kDisplaySerializeOStream.write32u(5);
    kDisplaySerializeOStream.write8u(145);
    kDisplaySerializeOStream.write8u(hkStructureLayout::HostLayoutRules.m_bytesInPointer);
    kDisplaySerializeOStream.write8u(hkStructureLayout::HostLayoutRules.m_littleEndian);
    kDisplaySerializeOStream.write8u(hkStructureLayout::HostLayoutRules.m_reusePaddingOptimization);
    kDisplaySerializeOStream.write8u(hkStructureLayout::HostLayoutRules.m_emptyBaseClassOptimization);
    return hkResult(HK_SUCCESS);
}

hkResult hkVersionReporter::receiveVersionInformation(hkStreamReader *apStreamReader, int &arValue, int &arValue2,
                                                      hkStringPtr &arStringPtr, hkStringPtr &arStringPtr2) {
    hkDisplaySerializeIStream kDisplaySerializeIStream(apStreamReader);
    return receiveVersionInformation(kDisplaySerializeIStream, arValue, arValue2, arStringPtr, arStringPtr2);
}

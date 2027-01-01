#include <windows.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdisplaygeometrybuilder.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkserverdebugdisplayhandler.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

extern unsigned char _serverDebugDisplayHandler_cmds[3];

hkServerDebugDisplayHandler::~hkServerDebugDisplayHandler() {
    delete m_outstreamLock;
    int i = 0;
    for (int n = m_geometriesAwaitingRequests.getSize(); i < n; ++i) {
        m_geometriesAwaitingRequests[i].m_builder->removeReference();
        const_cast<hkReferencedObject *>(m_geometriesAwaitingRequests[i].m_source)->removeReference();
    }
    int j = 0;
    for (int iValue = m_geometriesAwaitingDeparture.getSize(); j < iValue; ++j) {
        m_geometriesAwaitingDeparture[j].m_builder->removeReference();
        const_cast<hkReferencedObject *>(m_geometriesAwaitingDeparture[j].m_source)->removeReference();
    }
    if (m_continueData)
        m_continueData->removeReference();
}

void hkServerDebugDisplayHandler::sendGeometryData(const hkArrayBase<hkDisplayGeometry *> &arArrayBase) {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_outstreamLock));
    m_outStream->write32(arArrayBase.getSize());
    for (int i = 0; i < arArrayBase.getSize(); ++i)
        m_outStream->writeDisplayGeometry(arArrayBase[i]);
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_outstreamLock));
}

hkResult hkServerDebugDisplayHandler::displayPoint2d(const hkVector4f &arVector4f, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult hkServerDebugDisplayHandler::displayLine2d(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, unsigned int auiValue,
                                                    int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult hkServerDebugDisplayHandler::displayTriangle2d(const hkVector4f &arVector4f, const hkVector4f &arVector4f2,
                                                        const hkVector4f &arVector4f3, unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

hkResult hkServerDebugDisplayHandler::displayText2d(const char *apString, const hkVector4f &arVector4f, float afValue,
                                                    unsigned int auiValue, int aiValue, int aiValue2) {
    return hkResult(HK_SUCCESS);
}

void hkServerDebugDisplayHandler::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_serverDebugDisplayHandler_cmds[0];
    arValue2 = 3;
}

void hkServerDebugDisplayHandler::processGeometryWithHashRequested(const unsigned __int64 &hash) {
    int index = findIndexForGeometryAwaitingRequest(hash);
    m_geometriesAwaitingDeparture.expandOne() = m_geometriesAwaitingRequests[index];
    m_geometriesAwaitingRequests.removeAt(index);
}

int hkServerDebugDisplayHandler::findIndexForGeometryAwaitingRequest(const unsigned __int64 &key) const {
    __int64 count = m_geometriesAwaitingRequests.getSize();
    int index = 0;
    __int64 i = 0;
    if (count > 0) {
        unsigned __int64 target = key;
        const UnbuiltGeometryInfo *entry = m_geometriesAwaitingRequests.begin();
        do {
            if (target == entry->m_hash)
                return index;
            ++i;
            ++index;
            ++entry;
        } while (i < count);
    }
    return -1;
}

void hkServerDebugDisplayHandler::step(float afValue) {
    buildAndSendGeometries();
}

hkBool hkServerDebugDisplayHandler::doesSupportHashes() const {
    return m_sendHashes;
}

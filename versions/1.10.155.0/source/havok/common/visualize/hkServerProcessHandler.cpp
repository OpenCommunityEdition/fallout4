#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkserverprocesshandler.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/source/common/base/container/array/hkarray.h"

extern unsigned char _cmds[2];
namespace hkString { int strLen(const char *); }

void hkServerProcessHandler::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_cmds[0];
    arValue2 = 2;
}

hkProcess *hkServerProcessHandler::getProcessByName(const char *apString) {
    int iProcessId = getProcessId(apString);
    if (iProcessId != -1) {
        int iFindProcessByTag = findProcessByTag(iProcessId);
        if (iFindProcessByTag != -1)
            return m_processList[iFindProcessByTag];
        return 0;
    }
    return 0;
}

hkResult hkServerProcessHandler::registerProcess(const char *apString, int aiValue) {
    int iStrLen = hkString::strLen(apString);
    int iValue = iStrLen > 0xFFFF ? 0xFFFF : iStrLen;
    m_outStream->write32(iValue + 7);
    m_outStream->write8u(192);
    m_outStream->write32(aiValue);
    m_outStream->write16u(static_cast<unsigned short>(iValue));
    m_outStream->writeRaw(apString, iValue);
    return hkResult(HK_SUCCESS);
}

hkResult hkServerProcessHandler::selectProcess(int aiValue) {
    m_outStream->write32(5);
    m_outStream->write8u(193);
    m_outStream->write32(aiValue);
    return hkResult(HK_SUCCESS);
}

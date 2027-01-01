#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/hkserverprocesshandler.h"
#include "havok/common/visualize/serialize/hkdisplayserializeistream.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

extern unsigned char _cmds[2];
namespace hkString { int strLen(const char *); }

hkServerProcessHandler::~hkServerProcessHandler() {
    for (int i = m_processList.getSize() - 1; i >= 0; --i) {
        hkProcess *pProcess = m_processList[i];
        m_processList.removeAt(i);
        delete pProcess;
    }
    delete m_inStream;
    delete m_outStream;
    delete m_displayHandler;
}

void hkServerProcessHandler::getConsumableCommands(unsigned char *&arValue, int &arValue2) {
    arValue = &_cmds[0];
    arValue2 = 2;
}

hkResult hkServerProcessHandler::createProcess(int aiValue) {
    if (findProcessByTag(aiValue) >= 0)
        return hkResult(HK_SUCCESS);
    hkProcess *pCreateProcess = hkSingleton<hkProcessFactory>::s_instance->createProcess(aiValue, m_contexts);
    if (pCreateProcess) {
        pCreateProcess->m_inStream = m_inStream;
        pCreateProcess->m_outStream = m_outStream;
        pCreateProcess->m_processHandler = this;
        pCreateProcess->m_displayHandler = m_displayHandler;
        m_processList.pushBack(pCreateProcess);
        m_commandRouter.registerProcess(pCreateProcess);
        pCreateProcess->init();
        selectProcess(aiValue);
        return hkResult(HK_SUCCESS);
    }
    return hkResult(HK_FAILURE);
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

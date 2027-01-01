#pragma once
#include "bscore/bscoremessage.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/system/error/hkerror.h"

class hkBool;
class hkReferencedObject;
struct hkContainerHeapAllocator;

#ifdef BETAVERSION
namespace BSCoreMessage {
void Error(const char *pFormat, ...);
void Warning(WARNING_TYPES aeType, const char *apFormat, ...);
void ProgramFlow(const char *pFormat, ...);
void DebugString(const char *pFormat, ...);
}
#endif

class HavokError : public hkError {
public:
    struct hkFileLine {
        const char *m_file;
        int m_line;
    };
    virtual void disableReport(const char *apFile, int aiLine);
    virtual void enableReport(const char *apFile, int aiLine);
    virtual void assertMessage(const char *apWhat, int aiID, const char *apDescription, const char *apFile, int aiLine);
#ifdef BETAVERSION
    virtual void errorMessage(const char *apWhat, int aiID, const char *apDescription, const char *apFile, int aiLine) {
        BSCoreMessage::Error("%s:%d: %s : %s'", apFile, aiLine, apWhat, apDescription);
    }
    virtual void warningMessage(const char *apWhat, int aiID, const char *apDescription, const char *apFile, int aiLine) {
        BSCoreMessage::Warning(WARN_HAVOK, "%s:%d: %s : %s'", apFile, aiLine, apWhat, apDescription);
    }
    virtual void programFlowMessage(const char *apWhat, int aiID, const char *apDescription, const char *apFile, int aiLine) {
        BSCoreMessage::ProgramFlow("%s:%d: %s : %s'", apFile, aiLine, apWhat, apDescription);
    }
protected:
    virtual void showString(const char *apStr) { BSCoreMessage::DebugString(apStr); }
#else
    virtual void errorMessage(const char *, int, const char *, const char *, int) {}
    virtual void warningMessage(const char *, int, const char *, const char *, int) {}
    virtual void programFlowMessage(const char *, int, const char *, const char *, int) {}
protected:
    virtual void showString(const char *apStr) {}
#endif
    virtual const char *hkGetFileBaseName(const char *apPath);
public:
    HavokError();
    virtual ~HavokError() {}
    virtual void setEnabled(int id, hkBool enabled);
    virtual hkBool isEnabled(int id);
    virtual void enableAll();
    virtual int message(hkError::Message aMessage, int aiId, const char *apDescription, const char *apFile, int aiLine);
    static hkReferencedObject *create();
protected:
    bool isReportEnabled(const char *apFile, int aiLine);
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator> &arArray);
    hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;
    hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;
};

#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/system/error/hkerror.h"

class hkBool;
class hkReferencedObject;
struct hkContainerHeapAllocator;

class HavokError : public hkError {
public:
    struct hkFileLine {
        const char *m_file;
        int m_line;
    };
    virtual void disableReport(const char *apFile, int aiLine);
    virtual void enableReport(const char *apFile, int aiLine);
    virtual void assertMessage(const char *apWhat, int aiID, const char *apDescription, const char *apFile, int aiLine);
    virtual void errorMessage(const char *, int, const char *, const char *, int) {}
    virtual void warningMessage(const char *, int, const char *, const char *, int) {}
    virtual void programFlowMessage(const char *, int, const char *, const char *, int) {}
protected:
    virtual void showString(const char *apStr) {}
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

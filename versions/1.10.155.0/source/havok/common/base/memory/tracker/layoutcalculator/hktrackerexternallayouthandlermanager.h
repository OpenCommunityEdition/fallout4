#pragma once
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkTrackerExternalLayoutHandlerManager;
class hkTrackerLayoutCalculator;
class hkTrackerLayoutHandler;
struct hkContainerHeapAllocator;

class hkTrackerExternalLayoutHandlerManager : public hkReferencedObject, public hkSingleton<hkTrackerExternalLayoutHandlerManager> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void addHandler(const char *, hkTrackerLayoutHandler *);
    hkTrackerLayoutHandler * getHandler(const char *) const;
    void removeHandler(const char *);
    void addHandlersToLayoutCalculator(hkTrackerLayoutCalculator *);
    void clear();
    virtual ~hkTrackerExternalLayoutHandlerManager();
protected:
    hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator> m_handlers;  // 0x10
};

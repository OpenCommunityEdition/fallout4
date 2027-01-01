#pragma once
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkTrackerExternalLayoutHandlerManager;
class hkTrackerLayoutCalculator;
class hkTrackerLayoutHandler;
struct hkContainerHeapAllocator;

class hkTrackerExternalLayoutHandlerManager : public hkReferencedObject, public hkSingleton<hkTrackerExternalLayoutHandlerManager> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerExternalLayoutHandlerManager);
    void addHandler(const char *, hkTrackerLayoutHandler *);
    hkTrackerLayoutHandler *getHandler(const char *) const;
    void removeHandler(const char *);
    void addHandlersToLayoutCalculator(hkTrackerLayoutCalculator *);
    void clear();
    virtual ~hkTrackerExternalLayoutHandlerManager();
protected:
    hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator> m_handlers;
};

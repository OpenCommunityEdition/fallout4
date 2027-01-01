#pragma once
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"

class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;
struct hkContainerTempAllocator;
struct hkTrackerLayoutBlock;
template <class T, class U> class hkArray;

class hkTrackerJobQueueLayoutHandler : public hkTrackerLayoutHandler {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void getReferences(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &);
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *);
};

class hkTrackerJobQueueDynamicDataLayoutHandler : public hkTrackerLayoutHandler {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void getReferences(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &);
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *);
};

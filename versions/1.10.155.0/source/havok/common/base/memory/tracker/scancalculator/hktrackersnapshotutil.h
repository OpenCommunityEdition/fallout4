#pragma once

class hkMemoryAllocator;
class hkTrackerLayoutCalculator;
class hkTrackerScanSnapshot;
class hkTrackerSnapshot;

class hkTrackerSnapshotUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static hkTrackerScanSnapshot * createSnapshot(const hkTrackerSnapshot &, hkTrackerLayoutCalculator *);
    static hkTrackerScanSnapshot * createSnapshot(hkMemoryAllocator *);
    static hkTrackerScanSnapshot * createSnapshot();
};

#pragma once

class hkTrackerLayoutCalculator;
class hkTrackerScanSnapshot;
class hkTrackerSnapshot;

class hkTrackerScanCalculator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTrackerScanSnapshot * createSnapshot(const hkTrackerSnapshot *, hkTrackerLayoutCalculator *);
protected:
    hkTrackerScanSnapshot * _createSnapshot(const hkTrackerSnapshot *, hkTrackerLayoutCalculator *);
    hkTrackerScanSnapshot * m_scanSnapshot;  // 0x0
};

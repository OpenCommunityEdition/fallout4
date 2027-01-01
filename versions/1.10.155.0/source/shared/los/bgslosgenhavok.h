#pragma once

class BGSLOSGenHavok;
class NiPoint3;
class TESObjectCELL;
class bhkWorld;
class hknpAllHitsCollector;

class BGSLOSGenHavok {
public:
    BGSLOSGenHavok();
    ~BGSLOSGenHavok();
    void Init();
    void Clear();
protected:
    void RemoveDynamicObjects(TESObjectCELL *apCell) const;
public:
    void RemoveDynamicObjects() const;
protected:
    void RestoreDynamicObjects(TESObjectCELL *apCell) const;
public:
    void RestoreDynamicObjects() const;
    bool PickFirst(const NiPoint3 &arStart, const NiPoint3 &arEnd, NiPoint3 &arHitPoint) const;
    bool PickFirst(const NiPoint3 &arStart, const NiPoint3 &arEnd) const;
    bool PickClosest(const NiPoint3 &arStart, const NiPoint3 &arEnd, NiPoint3 &arHitPoint) const;
    unsigned int PickAll(const NiPoint3 &arStart, const NiPoint3 &arEnd, hknpAllHitsCollector &arCollector) const;
    bhkWorld *QWorld() const { return pWorld; }
protected:
    bhkWorld *pWorld;
};

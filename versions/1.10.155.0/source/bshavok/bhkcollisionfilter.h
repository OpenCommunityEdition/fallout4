#pragma once
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"

class CFilter;
class NiColor;
class bhkCollisionFilter;
class hknpBody;
class hknpWorld;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpCollisionQuery;
struct hknpQueryFilterData;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CFilter {
public:
    CFilter(COL_LAYER aeLayer, unsigned int aiGroup, BIPED_PART aePart) { Init(aeLayer, aiGroup, aePart); }
    CFilter(unsigned int iV) : uiFilter(iV) {}
    bool QLinkedGroup() const { return (uiFilter >> 15) & 1; }
    void SetLinkedGroup(bool abTF) {
        if (abTF) {
            uiFilter |= 0x8000;
        } else {
            uiFilter &= ~0x8000;
        }
    }
    bool QNoCollision() const { return (uiFilter >> 14) & 1; }
    void SetNoCollision(bool abTF) {
        if (abTF) {
            uiFilter |= 0x4000;
        } else {
            uiFilter &= ~0x4000;
        }
    }
    bool QMoppScaled() const { return (uiFilter >> 13) & 1; }
    void SetMoppScaled(bool);
    bool QBipLayer() const { return GetLayer() == L_BIPED || GetLayer() == L_DEADBIP || GetLayer() == L_BIPED_NO_CC; }
    bool QCCBumper() const { return GetLayer() == L_CHARCONTROLLER && GetPart() == 0x1F; }
    void SetCCTriggerOnly(bool abTriggerOnlyCollision) {
        if (GetLayer() == L_CHARCONTROLLER) {
            SetLinkedGroup(abTriggerOnlyCollision);
        }
    }
    bool GetCCTriggerOnly() const { return GetLayer() == L_CHARCONTROLLER ? QLinkedGroup() : false; }
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7F); }
    void SetLayer(COL_LAYER aeLayer) {
        uiFilter &= ~0x7F;
        uiFilter |= aeLayer & 0x7F;
    }
    BIPED_PART GetBipedPart() const { return static_cast<BIPED_PART>((uiFilter >> 8) & 0x1F); }
    unsigned int GetPart() const { return (uiFilter >> 8) & 0x1F; }
    void SetPart(unsigned int);
    unsigned int GetGroup() const { return uiFilter >> 16; }
    void SetGroup(unsigned int aiGroup) {
        uiFilter &= 0xFFFF;
        uiFilter |= aiGroup << 16;
    }
    void Init(COL_LAYER aeLayer, unsigned int aiGroup, BIPED_PART aePart) { uiFilter = aeLayer | (aiGroup << 16) | (aePart << 8); }
    CFilter &operator=(unsigned int aiFilter) {
        uiFilter = aiFilter;
        return *this;
    }

    operator unsigned int() { return uiFilter; }
    operator COL_LAYER() { return GetLayer(); }
    bool operator==(COL_LAYER aeRef) const { return GetLayer() == aeRef; }
    bool operator==(BIPED_PART aeRef) const;
    bool operator==(unsigned int aeRef) const;
    void MakeSubShapeFilter();
    unsigned int uiFilter;
};

class bhkCollisionFilter : public hknpCollisionFilter, public BSTSingletonSDM<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer> {
public:
    bhkCollisionFilter();
    unsigned int GetCurSystemGroup() const;
    unsigned int GetLayerGroup(COL_LAYER aeLayer) const { return uiLayerGroupA[aeLayer]; }
    bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const;
    void GetDebugColor(CFilter aiFilter, NiColor &arColor) const;
    unsigned __int64 GetCollisionFlags(COL_LAYER aeLayer) const { return iLayerFlagA[aeLayer]; }
    bool QIsTriggerVolume(COL_LAYER aeLayer) const { return (ulTriggerVolume & (1ULL << aeLayer)) != 0; }
    bool QIsSensor(COL_LAYER) const;
    const char *GetLayerName(COL_LAYER aeLayer) const { return LayerNameA[aeLayer].QString(); }
    const char *GetPartName(BIPED_PART aePart) const { return BipPartNameA[aePart].QString(); }
    bool FindLayerByName(const BSFixedString &arName, COL_LAYER &areLayerValue) const;
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryFilterData, unsigned char body) const;
    void SetLayerData(unsigned int auiLayerIdx, unsigned __int64 aulValue, unsigned int auiColor, const BSFixedString &arName);
    void SetTriggerField(unsigned __int64 aulTriggerBitField) { ulTriggerVolume = aulTriggerBitField; }
    void SetSensorField(unsigned __int64 aulTriggerBitField) { ulSensor = aulTriggerBitField; }
    unsigned int GetNewSystemGroup();
protected:
    void InitFlags();
    void SetPartCollision(BIPED_PART aeA, BIPED_PART aeB, bool abSet);
    void SetLayerCollision(COL_LAYER aeA, COL_LAYER aeB, bool abSet);
    void SetMultiLayerCollision(COL_LAYER aeA, unsigned __int64 auiLayerBits);
    void SetLayerGroup(COL_LAYER aeLayer, unsigned int aiGroup) { uiLayerGroupA[aeLayer] = aiGroup; }
    static const unsigned int uiMaxNumLayersS;
    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
    BSFixedString LayerNameA[64];
    unsigned int uiLayerDebugColorA[64];
    BSFixedString BipPartNameA[32];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSCustomCollisionFilter);
    hknpBSCustomCollisionFilter(const unsigned __int64 aCollideAgainstLayers) : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(aCollideAgainstLayers), CustomFilter(0), IgnoreNoCollisionFlag(false) {}
    hknpBSCustomCollisionFilter();
    void SetIgnoreNoCollisionFlag(bool);
    void SetupQueryForCustomFilter(hknpCollisionQuery &arCollisionQuery) {
        CustomFilter = arCollisionQuery.m_filterData.m_collisionFilterInfo;
        arCollisionQuery.m_filterData.m_collisionFilterInfo = QueryFilterValueSC;
        arCollisionQuery.m_filter = this;
    }
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryFilterData, unsigned char body) const;
private:
    bool IsCollisionEnabled(const CFilter aInfoA, const CFilter aInfoB) const;
    static const unsigned int QueryFilterValueSC;
    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

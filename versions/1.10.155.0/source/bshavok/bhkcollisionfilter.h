#pragma once
#include "bscore/bstsingleton.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bssystem/bsfixedstring.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"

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
    CFilter(COL_LAYER aeLayer, unsigned int aiGroup, BIPED_PART aePart);
    CFilter(unsigned int iV);
    bool QLinkedGroup() const;
    void SetLinkedGroup(bool abTF);
    bool QNoCollision() const;
    void SetNoCollision(bool abTF);
    bool QMoppScaled() const;
    void SetMoppScaled(bool);
    bool QBipLayer() const;
    bool QCCBumper() const;
    void SetCCTriggerOnly(bool abTriggerOnlyCollision);
    bool GetCCTriggerOnly() const;
    COL_LAYER GetLayer() const;
    void SetLayer(COL_LAYER aeLayer);
    BIPED_PART GetBipedPart() const;
    unsigned int GetPart() const;
    void SetPart(unsigned int);
    unsigned int GetGroup() const;
    void SetGroup(unsigned int aiGroup);
    void Init(COL_LAYER aeLayer, unsigned int aiGroup, BIPED_PART aePart);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    bool operator==(COL_LAYER aeRef) const;
    bool operator==(BIPED_PART aeRef) const;
    bool operator==(unsigned int aeRef) const;
    void MakeSubShapeFilter();
    unsigned int uiFilter;  // 0x0
};

class bhkCollisionFilter : public hknpCollisionFilter, public BSTSingletonSDM<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer> {
public:
    bhkCollisionFilter();
    unsigned int GetCurSystemGroup() const;
    unsigned int GetLayerGroup(COL_LAYER aeLayer) const;
    bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const;
    void GetDebugColor(CFilter aiFilter, NiColor & arColor) const;
    unsigned __int64 GetCollisionFlags(COL_LAYER aeLayer) const;
    bool QIsTriggerVolume(COL_LAYER aeLayer) const;
    bool QIsSensor(COL_LAYER) const;
    const char * GetLayerName(COL_LAYER aeLayer) const;
    const char * GetPartName(BIPED_PART aePart) const;
    bool FindLayerByName(const BSFixedString & arName, COL_LAYER & areLayerValue) const;
    virtual int filterBodyPairs(const hknpWorld & world, hknpBodyIdPair * pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryFilterData, unsigned char body) const;
    void SetLayerData(unsigned int auiLayerIdx, unsigned __int64 aulValue, unsigned int auiColor, const BSFixedString & arName);
    void SetTriggerField(unsigned __int64 aulTriggerBitField);
    void SetSensorField(unsigned __int64 aulTriggerBitField);
    unsigned int GetNewSystemGroup();
protected:
    void InitFlags();
    void SetPartCollision(BIPED_PART aeA, BIPED_PART aeB, bool abSet);
    void SetLayerCollision(COL_LAYER aeA, COL_LAYER aeB, bool abSet);
    void SetMultiLayerCollision(COL_LAYER aeA, unsigned __int64 auiLayerBits);
    void SetLayerGroup(COL_LAYER aeLayer, unsigned int aiGroup);
    static const unsigned int uiMaxNumLayersS;
    unsigned int uiNextGroup;  // 0x1c
    unsigned int uiPartFlagA[32];  // 0x20
    unsigned int uiLayerGroupA[64];  // 0xa0
    unsigned __int64 iLayerFlagA[64];  // 0x1a0
    unsigned __int64 ulTriggerVolume;  // 0x3a0
    unsigned __int64 ulSensor;  // 0x3a8
    BSFixedString LayerNameA[64];  // 0x3b0
    unsigned int uiLayerDebugColorA[64];  // 0x5b0
    BSFixedString BipPartNameA[32];  // 0x6b0
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBSCustomCollisionFilter(const unsigned __int64 aCollideAgainstLayers);
    hknpBSCustomCollisionFilter();
    void SetIgnoreNoCollisionFlag(bool);
    void SetupQueryForCustomFilter(hknpCollisionQuery & arCollisionQuery);
    virtual int filterBodyPairs(const hknpWorld & world, hknpBodyIdPair * pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryFilterData, unsigned char body) const;
private:
    bool IsCollisionEnabled(const CFilter aInfoA, const CFilter aInfoB) const;
    static const unsigned int QueryFilterValueSC;
    unsigned __int64 CollideAgainstLayers;  // 0x18
    CFilter CustomFilter;  // 0x20
    bool IgnoreNoCollisionFlag;  // 0x24
};

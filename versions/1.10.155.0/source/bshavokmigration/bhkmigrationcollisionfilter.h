#pragma once
#include "bscore/bstsingleton.h"
#include "bshavokmigration/bhkmigrationcollisionfilterdefs.h"
#include "bssystem/bsfixedstring.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"

class NiColor;
class hkBool;
class hkpCdBody;
class hkpCollidable;
class hkpShapeContainer;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;
template <class T> class NiTPrimitiveArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CMigrationFilter {
public:
    CMigrationFilter(COL_LAYER_MIGRATION, unsigned int, BIPED_PART_MIGRATION);
    CMigrationFilter(unsigned int iV) : uiFilter(iV) {}
    bool QLinkedGroup() const { return ((uiFilter >> 15) & 1) != 0; }
    void SetLinkedGroup(bool);
    bool QNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    void SetNoCollision(bool abTF) {
        if (abTF)
            uiFilter |= 0x4000;
        else
            uiFilter &= ~0x4000;
    }
    bool QMoppScaled() const { return ((uiFilter >> 13) & 1) != 0; }
    void SetMoppScaled(bool abTF) {
        if (abTF)
            uiFilter |= 0x2000;
        else
            uiFilter &= ~0x2000;
    }
    bool QBipLayer() const { return (uiFilter & 0x7F) == 8 || ((uiFilter & 0x7F) >= 32 && (uiFilter & 0x7F) <= 33); }
    bool QCCBumper() const;
    void SetCCTriggerOnly(bool);
    bool GetCCTriggerOnly() const {
        if ((uiFilter & 0x7F) == 30)
            return (uiFilter & 0x8000) ? true : false;
        return false;
    }
    COL_LAYER_MIGRATION GetLayer() const { return static_cast<COL_LAYER_MIGRATION>(uiFilter & 0x7F); }
    void SetLayer(COL_LAYER_MIGRATION);
    void SetQueryLayer(unsigned int);
    BIPED_PART_MIGRATION GetBipedPart() const { return static_cast<BIPED_PART_MIGRATION>((uiFilter >> 8) & 0x1F); }
    unsigned int GetPart() const { return (uiFilter >> 8) & 0x1F; }
    void SetPart(unsigned int aiPart) {
        uiFilter &= ~0x1F00;
        uiFilter |= aiPart << 8;
    }
    unsigned int GetGroup() const;
    void SetGroup(unsigned int aiGroup);
    void Init(COL_LAYER_MIGRATION, unsigned int, BIPED_PART_MIGRATION);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    bool operator==(COL_LAYER_MIGRATION) const;
    bool operator==(BIPED_PART_MIGRATION) const;
    bool operator==(unsigned int) const;
    void MakeSubShapeFilter();
    void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) const;
    unsigned int uiFilter;
};

class bhkMigrationCollisionFilter : public hkpCollisionFilter, public BSTSingletonSDM<bhkMigrationCollisionFilter, BSTSingletonSDMOpStaticBuffer> {
public:
    bhkMigrationCollisionFilter();
    unsigned int GetNewSystemGroup();
    unsigned int GetCurSystemGroup() const;
    unsigned int GetLayerGroup(COL_LAYER_MIGRATION) const;
    void SetLayerGroup(COL_LAYER_MIGRATION aeLayer, SYSTEMGROUPSMIGRATION aeGroup) { uiLayerGroupA[aeLayer] = aeGroup; }
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &arColA, const hkpCollidable &arColB) const;
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &arInput, const hkpShapeContainer &arCollection, unsigned int aKey) const;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const;
    virtual hkBool isCollisionEnabled(const hkpCollidable &arColA, const hkpCollidable &arColB) const;
    bool IsCollisionEnabled(CMigrationFilter aInfoA, CMigrationFilter aInfoB) const;
    void GetDebugColor(CMigrationFilter aiFilter, NiColor &arColor) const;
    void SetPartCollision(BIPED_PART_MIGRATION aeA, BIPED_PART_MIGRATION aeB, bool abSet);
    void SetLayerCollision(COL_LAYER_MIGRATION aeA, COL_LAYER_MIGRATION aeB, bool abSet);
    void SetMultiLayerCollision(COL_LAYER_MIGRATION aeA, unsigned __int64 auiLayerBits);
    void SetCollisionFlags(COL_LAYER_MIGRATION, unsigned __int64);
    unsigned __int64 GetCollisionFlags(COL_LAYER_MIGRATION) const;
    const char *GetLayerName(COL_LAYER_MIGRATION aeLayer) const { return LayerNameA[aeLayer].QString(); }
    const char *GetPartName(BIPED_PART_MIGRATION aePart) const { return BipPartNameA[aePart].QString(); }
    unsigned int RequestCustomQuery(unsigned __int64);
    void SetLayerData(unsigned int, unsigned __int64, unsigned int, const BSFixedString &);
    void SetTriggerField(unsigned __int64);
    void SetSensorField(unsigned __int64);
    bool QIsTriggerVolume(COL_LAYER_MIGRATION aeLayer) const;
    bool QIsSensor(COL_LAYER_MIGRATION) const;
    bool FindLayerByName(const BSFixedString &arName, COL_LAYER_MIGRATION &areLayerValue) const;
protected:
    void InitFlags();
    static const unsigned int uiMaxNumLayersS;
    unsigned int uiNextGroup;
    unsigned int uiNextQuery;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ullQueryFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
    BSFixedString LayerNameA[64];
    unsigned int uiLayerDebugColorA[64];
    BSFixedString BipPartNameA[32];
};

#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"

class BGSCollisionLayer;
class BSTArrayHeapAllocator;
class TESFile;

class BGSCollisionLayer : public TESForm, public TESDescription {
public:
    enum FLAG {
        TRIGGER_VOLUME = 1,
        SENSOR,
        NAVMESH_OBSTACLE = 4,
    };
    BGSCollisionLayer();
    virtual ~BGSCollisionLayer();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void SetDelete(bool abDeleted);
    unsigned __int64 GenerateBitField() const;
    unsigned int QCollisionIdx() const;
    const BSFixedString & QName() const;
    unsigned int QDebugColor() const;
    bool QIsTriggerVolume() const;
    bool QIsSensor() const;
    bool QIsNavmeshObstacle() const;
    static const BGSCollisionLayer * GetCollisionLayerFromIndex(unsigned int auiIndex);
private:
    unsigned int uiCollisionIdx;  // 0x38
    unsigned int uiDebugColor;  // 0x3c
    unsigned int uiFlags;  // 0x40
    BSFixedString Name;  // 0x48
    BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator> CollidesWithA;  // 0x50
};

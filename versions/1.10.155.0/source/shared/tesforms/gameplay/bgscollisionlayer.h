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
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void SetDelete(bool abDeleted);
    unsigned __int64 GenerateBitField() const;
    unsigned int QCollisionIdx() const { return uiCollisionIdx; }
    const BSFixedString &QName() const { return Name; }
    unsigned int QDebugColor() const { return uiDebugColor; }
    bool QIsTriggerVolume() const { return uiFlags & 1; }
    bool QIsSensor() const { return (uiFlags >> 1) & 1; }
    bool QIsNavmeshObstacle() const { return (uiFlags >> 2) & 1; }
    static const BGSCollisionLayer *GetCollisionLayerFromIndex(unsigned int auiIndex);
private:
    unsigned int uiCollisionIdx;
    unsigned int uiDebugColor;
    unsigned int uiFlags;
    BSFixedString Name;
    BSTArray<BGSCollisionLayer *, BSTArrayHeapAllocator> CollidesWithA;
};

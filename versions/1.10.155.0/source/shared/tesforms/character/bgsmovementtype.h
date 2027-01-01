#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bspathfinding/movementdefines.h"
#include "shared/formcomponents/tesform.h"

class BGSMovementType;
class BSFixedString;
class TESFile;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
namespace Movement { struct MaxSpeeds; }

class BGSMovementType : public TESForm {
public:
    enum BaseMoveType {
        DEFAULT,
        SWIM,
        FLY,
        SNEAK,
        BMT_COUNT,
    };
    BGSMovementType();
    virtual ~BGSMovementType();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    static void LoadMaxSpeeds(TESFile *apFile, Movement::MaxSpeeds &arSpeeds);
    const Movement::TypeData &QMovementTypeData() const;
    const BSFixedString &QTypeName() const { return MovementTypeData.TypeName; }
    const Movement::MaxSpeeds &QDefaultMaxSpeeds() const { return MovementTypeData.DefaultData; }
    float QFloatHeight() const { return MovementTypeData.fFloatHeight; }
    float QFlightAngleGain() const { return MovementTypeData.fFlightAngleGain; }
    static BGSMovementType *GetMovementTypeFromID(const BSFixedString &aTypeName);
    static BGSMovementType *GetDefaultMovementType(BGSMovementType::BaseMoveType aeType);
    static const char *pBaseMoveTypeNames[4];
protected:
    static BSTHashMap<BSFixedString, BGSMovementType *, BSTDefaultScatterTable> MovementTypeMap;
    Movement::TypeData MovementTypeData;
};

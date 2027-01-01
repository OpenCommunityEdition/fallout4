#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSKeyword;
class BSFixedString;
class BSFurnitureMarker;
class BSFurnitureMarkerNode;
class BSTArrayHeapAllocator;
class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

enum FurnitureAnimationFilterTypes : unsigned int {
    ANIMATION_FILTER_NONE,
    ANIMATION_FILTER_FRONT,
    ANIMATION_FILTER_REAR,
    ANIMATION_FILTER_RIGHT = 4,
    ANIMATION_FILTER_LEFT = 8,
    ANIMATION_FILTER_OTHER = 16,
    ANIMATION_FILTER_ALL = 0xffffffff,
};

class BSFurnitureMarker {
public:
    BSFurnitureMarker(const BSFurnitureMarker & aCopy);
    BSFurnitureMarker(const NiPoint3 &, float);
    BSFurnitureMarker();
    ~BSFurnitureMarker();
    const BSFurnitureMarker & operator=(const BSFurnitureMarker & aRhs);
    const NiPoint3 & QPosition() const { return Position; }
    void SetPosition(const NiPoint3 & aPosition) {
        Position.x = aPosition.x;
        Position.y = aPosition.y;
        Position.z = aPosition.z;
    }
    float QHeading() const { return Heading; }
    void SetHeading(float afHeading) { Heading = afHeading; }
    BGSKeyword * QActorMustHaveKeyword() const { return pActorMustHaveKeyword; }
    void SetActorMustHaveKeyword(BGSKeyword * apKeyword) { pActorMustHaveKeyword = apKeyword; }
    unsigned int QAllowedAnimations() const { return AllowedAnimations; }
    void SetAllowedAnimations(unsigned int aAllowedAnimations) { AllowedAnimations = aAllowedAnimations; }
    void LoadBinary(NiStream & aStream);
    void SaveBinary(NiStream & aStream);
private:
    NiPoint3 Position;  // 0x0
    BGSKeyword * pActorMustHaveKeyword;  // 0x10
    float Heading;  // 0x18
    unsigned int AllowedAnimations;  // 0x1c
};

struct BSFurnitureMarkerSaveStruct {
    void Endian();
    NiPoint3 Position;  // 0x0
    float Heading;  // 0xc
    unsigned int ActorMustHaveKeywordID;  // 0x10
    unsigned int AllowedAnimations;  // 0x14
};

class BSFurnitureMarkerNode : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSFurnitureMarkerNode * pDest, NiCloningProcess & aCloneData);
    virtual void LoadBinary(NiStream & aStream);
    virtual void LinkObject(NiStream & aStream);
    virtual bool RegisterStreamables(NiStream & aStream);
    virtual void SaveBinary(NiStream & aStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSFurnitureMarkerNode();
    virtual ~BSFurnitureMarkerNode();
    unsigned int QNumMarkers() const;
    const BSFurnitureMarker & GetMarker(unsigned int auiMarker) const;
    void AddMarker(const BSFurnitureMarker & aMarker);
    static BSFurnitureMarkerNode * FindBSFurnitureMarkerNode(NiObjectNET * apObject);
    static const BSFixedString & GetTag() { return TagS; }
    virtual bool KeepForExport() const { return true; }
    static const NiRTTI ms_RTTI;
private:
    static const BSFixedString TagS;
    BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator> MarkersA;  // 0x18
};

#pragma once
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class BSFixedString;
class BSGeometrySegmentData;
class BSGeometrySegmentFlagData;
class BSGeometrySegmentSharedData;
class NiCloningProcess;
class NiColorA;
class NiRTTI;
class NiStream;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T> struct BSTObjectArenaScrapAlignAlloc;
namespace Json { class Value; }

class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData(const BSGeometrySegmentFlagData &arOther);
    BSGeometrySegmentFlagData();
    void SetAllSegmentBoneNames(const BSFixedString &arBoneName);
    void DisableAll();
    void EnableAll();
    void SetSegmentBoneName(const unsigned int aSegmentID, const BSFixedString &arBoneName);
    const char *GetSegmentBoneName(const unsigned int aSegmentID) const;
    bool GetAllSegmentsAreEnabled() const;
    bool GetDataIsDefault() const;
    void DisableSegment(const unsigned int aSegmentID);
    bool GetEnabled(const unsigned int aSegmentID) const;
    bool GetAllSegmentsAreDisabled() const;
    void SetBaseBoneName(const BSFixedString &arBoneName);
    void ApplyTo(BSGeometrySegmentData &arData) const;
    BSGeometrySegmentFlagData &operator=(const BSGeometrySegmentFlagData &arOther);
    void ReadFromJson(const Json::Value &arData);
    static const BSFixedString SegmentBoneDefaultC;
    static const BSFixedString SegmentBoneDisabledC;
private:
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> SegmentDeltas;
    BSFixedString BaseBoneName;
};

class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
    struct PerSegmentSharedData {
        unsigned int uiUserIndex;
        unsigned int uiBoneID;
        float fValidCutOffsets[8];
    };
private:
    BSGeometrySegmentSharedData(const BSGeometrySegmentSharedData &);
public:
    BSGeometrySegmentSharedData(const unsigned int auiNumSegments, const unsigned int auiTotalNumSegments);
    ~BSGeometrySegmentSharedData() {}
    void Clear();
    void ClearValidCutOffsets();
    void SaveBinary(NiStream &kStream);
    void LoadBinary(NiStream &kStream);
    bool IsValid() const;
    BSGeometrySegmentFlagData &QSegmentsEnabledData() { return SegmentsEnabledData; }
    void LoadSSF(const BSFixedString &arSSFValueName, const char *apFileName);
private:
    BSGeometrySegmentSharedData &operator=(const BSGeometrySegmentSharedData &);
    BSFixedString SSFFileName;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int *pSegmentStarts;
    PerSegmentSharedData *pPerSegmentSharedData;
    BSGeometrySegmentFlagData SegmentsEnabledData;
    bool bProcessedCutOffsets;
};

class BSGeometrySegmentData : public NiObject {
public:
    class Segment {
    public:
        Segment();
        void SetDisabledCount(const unsigned char aucDisabledCount);
        bool QEnabled() const;
        bool Enable();
        bool Disable();
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
    private:
        unsigned char ucDisabledCount;
    };
    struct DrawData {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSGeometrySegmentData *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
private:
    BSGeometrySegmentData(const BSGeometrySegmentData &);
public:
    BSGeometrySegmentData(const unsigned int auiNumSegments, const unsigned int auiTotalPrimitives);
    BSGeometrySegmentData(const unsigned int auiNumSegments, const unsigned int auiTotalPrimitives, BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> aspSharedData);
    BSGeometrySegmentData();
    virtual ~BSGeometrySegmentData();
    void CopyFrom(const BSGeometrySegmentData &arOther);
    void AdjustSegmentData(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiNumPrimitives, const bool abDisableAllOtherSegments);
    bool IsValid() const;
    void EnableAllSegments();
    void DisableAllSegments();
    void EnableRenderAll() { bIgnoreSegments = true; }
    void DisableRenderAll() { bIgnoreSegments = false; }
    void GetSubSegmentIndicesForBone(unsigned int auiSegmentIndex, const BSFixedString &arBoneName, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32> &arOutSubSegmentIndices) const;
    void GetSubSegmentIndicesForBoneName(unsigned int aSegmentIndex, const BSFixedString &arBoneName, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32> &arOutSubSegmentIndices, bool aAllowDefaultBipedPart) const;
    unsigned int GetNumSegments() const;
    void SetSegmentData(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiStartIndex, const unsigned int auiNumPrimitives);
    void SetSegmentEmpty(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex);
    void SetAllSegmentsEmpty(const unsigned int auiSegmentIndex);
    void SetSegmentDisableCount(const unsigned int aSegmentIndex, const unsigned int aSubSegmentIndex, const unsigned char aCount);
    void EnableSegment(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, bool abChildrenToo);
    void DisableSegment(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, bool abChildrenToo);
    bool GetSegmentEnabled(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;
    bool GetSegmentEmpty(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;
    unsigned int GetStartIndex(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;
    unsigned int GetNumPrimitives(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;
    unsigned int GetSubSegmentCount(const unsigned int auiSegmentIndex) const;
    unsigned int GetUserIndex(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;
    unsigned int GetSubSegmentIndex(const unsigned int auiSegmentIndex, const unsigned int auiUserIndex) const;
    void SetEnableData(const BSGeometrySegmentFlagData &);
    bool IsSubSegmentCuttable(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;
    unsigned int GetSegmentIDFromTriIndex(unsigned int aTriIndex);
    unsigned int QTotalNumSegments() const;
    unsigned int QTotalNumPrimitives() const { return uiTotalNumPrimitives; }
    bool ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives);
    void CalculateTotalNumPrimitives();
    void SetProcessedCutOffsets(bool abProcessed);
    bool QProcessedCutOffsets() const;
    void SetValidCutOffset(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiEntry, const float afCutOffset) const;
    float GetValidCutOffset(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiEntry) const;
    float FindClosestValidCutOffset(const unsigned int auiSegmentIndex, const BSFixedString &arBoneName, const float afCutOffset) const;
    unsigned int FindFirstEmptyCutOffsetEntry(const unsigned int auiSegmentIndex, const unsigned int auiSubsegmentIndex);
    void ClearAllValidCutOffsets() const;
    void UpdateDrawData();
    void ClearDrawData();
    void AddSegmentToDrawDataIfEnabled(const unsigned int auiArrayIndex);
    void AddRangeToDrawData(const unsigned int auiStartIndex, const unsigned int auiNumPrimitives);
    void MergeOverlappingDraws();
    unsigned int QNumDraws() const;
    void GetDrawData(const unsigned int auiDrawCallIndex, unsigned int &arStartIndex, unsigned int &arNumPrimitives) const;
    void GetDebugColor(NiColorA &arOutDebugColor) const;
    void SetSegToZeroMap(unsigned int auiValue) { uiSegToZeroMap = auiValue; }
    unsigned int QSetToZeroMap() const;
    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> &QSharedData() { return spSharedData; }
    void StoreSegmentState(BSGeometrySegmentFlagData &arFlagData);
    bool IsGoodIndex(unsigned int aIndex);
private:
    BSGeometrySegmentData &operator=(const BSGeometrySegmentData &);
    void Init(const unsigned int auiNumSegments, unsigned int auiTotalPrimitives);
    unsigned int RemapIndex(unsigned int auiIndex) const;
    unsigned int ReverseRemapIndex(unsigned int auiIndex) const;
    unsigned int GetArrayIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    void RemoveEmptySubSegments();
public:
    static const NiRTTI ms_RTTI;
private:
    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> spSharedData;
    Segment *pSegments;
    DrawData *pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

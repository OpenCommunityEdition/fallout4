#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include <float.h>
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#endif

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\BSGeometrySegmentData.h"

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
    BSGeometrySegmentFlagData(const BSGeometrySegmentFlagData &arOther) { *this = arOther; }
    BSGeometrySegmentFlagData() : BaseBoneName(SegmentBoneDisabledC) {}

    void SetAllSegmentBoneNames(const BSFixedString &arBoneName) {
        SetBaseBoneName(arBoneName);
        SegmentDeltas.Clear(false);
    }
    void DisableAll() { SetAllSegmentBoneNames(SegmentBoneDisabledC); }
    void EnableAll();
    void SetSegmentBoneName(const unsigned int aSegmentID, const BSFixedString &arBoneName);
    const char *GetSegmentBoneName(const unsigned int aSegmentID) const;
    bool GetAllSegmentsAreEnabled() const;
    bool GetDataIsDefault() const { return BaseBoneName == SegmentBoneDefaultC && SegmentDeltas.QSize() == 0; }
    void DisableSegment(const unsigned int aSegmentID) { SetSegmentBoneName(aSegmentID, SegmentBoneDisabledC); }
    bool GetEnabled(const unsigned int aSegmentID) const { return SegmentBoneDisabledC != GetSegmentBoneName(aSegmentID); }
    bool GetAllSegmentsAreDisabled() const;
    void SetBaseBoneName(const BSFixedString &arBoneName) { BaseBoneName = arBoneName; }
    void ApplyTo(BSGeometrySegmentData &arData) const;
    BSGeometrySegmentFlagData &operator=(const BSGeometrySegmentFlagData &arOther);
    void ReadFromJson(const Json::Value &arData);
    static const BSFixedString SegmentBoneDefaultC;
    static const BSFixedString SegmentBoneDisabledC;
private:
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> SegmentDeltas;
    BSFixedString BaseBoneName;
#ifdef BETAVERSION
public:
    bool ConvertFromBipedPartsToBoneNames(const char *apSSFName, const BSTHashMap<BSFixedString, unsigned char> &CollisionFilterMap);
    void GetUsedBoneNames(BSScrapArray<BSFixedString> &arBones);
    void WriteToJson(Json::Value &arData) const;
#endif
};

class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
    friend class BSGeometrySegmentData;

public:
    struct PerSegmentSharedData {
        unsigned int uiUserIndex;
        unsigned int uiBoneID;
        float fValidCutOffsets[8];
    };
private:
    BSGeometrySegmentSharedData(const BSGeometrySegmentSharedData &);
public:
    BSGeometrySegmentSharedData(const unsigned int auiNumSegments, const unsigned int auiTotalNumSegments)
        : uiNumSegments(auiNumSegments), uiTotalNumSegments(auiTotalNumSegments), bProcessedCutOffsets(false) {
        pSegmentStarts = new unsigned int[auiNumSegments];
        pPerSegmentSharedData = new PerSegmentSharedData[auiTotalNumSegments];
        for (unsigned int i = 0; i < uiTotalNumSegments; ++i) {
            for (unsigned int j = 0; j < 8; ++j)
                pPerSegmentSharedData[i].fValidCutOffsets[j] = FLT_MAX;
        }
    }
    ~BSGeometrySegmentSharedData() {
        delete[] pSegmentStarts;
        delete[] pPerSegmentSharedData;
    }

    void Clear();
    void ClearValidCutOffsets() {
        for (unsigned int i = 0; i < uiTotalNumSegments; ++i) {
            for (unsigned int j = 0; j < 8; ++j)
                pPerSegmentSharedData[i].fValidCutOffsets[j] = FLT_MAX;
        }
    }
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
        Segment() : uiStartIndex(0), uiNumPrimitives(0), uiParentArrayIndex(~0u), uiChildCount(0), ucDisabledCount(0) {}

        void SetDisabledCount(const unsigned char aucDisabledCount) { ucDisabledCount = aucDisabledCount; }
        bool QEnabled() const { return ucDisabledCount == 0; }

        // Whether the segment was disabled.
        bool Enable() {
            if (ucDisabledCount > 0) {
                ucDisabledCount = 0;
                return true;
            }
            return false;
        }
        bool Disable() {
            BSASSERT(356, ucDisabledCount < 255, "ERROR: Segment disable count overflow");
            return ++ucDisabledCount != 0;
        }

        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiChildCount;
    private:
        unsigned char ucDisabledCount;
#ifdef BETAVERSION
    public:
        void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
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
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void CopyFrom(const BSGeometrySegmentData &arOther);
    void AdjustSegmentData(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiNumPrimitives, const bool abDisableAllOtherSegments);
    bool IsValid() const;
    void EnableAllSegments();
    void DisableAllSegments();
    void EnableRenderAll() { bIgnoreSegments = true; }
    void DisableRenderAll() { bIgnoreSegments = false; }
    void GetSubSegmentIndicesForBone(unsigned int auiSegmentIndex, const BSFixedString &arBoneName, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32> &arOutSubSegmentIndices) const;
    void GetSubSegmentIndicesForBoneName(unsigned int aSegmentIndex, const BSFixedString &arBoneName, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32> &arOutSubSegmentIndices, bool aAllowDefaultBipedPart) const;
    unsigned int GetNumSegments() const { return bIgnoreSegments ? 1 : uiNumSegments; }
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
    bool ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives) {
        bool bClamped = false;
        if (uiTotalNumPrimitives > auiTriShapePrimitives) {
            bClamped = true;
            uiTotalNumPrimitives = BSMIN(uiTotalNumPrimitives, auiTriShapePrimitives);
        }
        for (unsigned int i = 0; i < uiTotalNumSegments; ++i) {
            Segment &rSegment = pSegments[i];
            unsigned int uiEnd = rSegment.uiStartIndex + rSegment.uiNumPrimitives * 3;
            if (uiEnd > auiTriShapePrimitives * 3) {
                bClamped = true;
                rSegment.uiNumPrimitives -= (uiEnd - auiTriShapePrimitives * 3) / 3;
            }
        }
        return bClamped;
    }
    void CalculateTotalNumPrimitives();
    void SetProcessedCutOffsets(bool abProcessed) {
        if (spSharedData)
            spSharedData->bProcessedCutOffsets = abProcessed;
    }
    bool QProcessedCutOffsets() const { return spSharedData ? spSharedData->bProcessedCutOffsets : false; }
    void SetValidCutOffset(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiEntry, const float afCutOffset) const;
    float GetValidCutOffset(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex, const unsigned int auiEntry) const;
    float FindClosestValidCutOffset(const unsigned int auiSegmentIndex, const BSFixedString &arBoneName, const float afCutOffset) const;
    unsigned int FindFirstEmptyCutOffsetEntry(const unsigned int auiSegmentIndex, const unsigned int auiSubsegmentIndex);
    void ClearAllValidCutOffsets() const {
        if (spSharedData)
            spSharedData->ClearValidCutOffsets();
    }
    void UpdateDrawData();
    void ClearDrawData();
    void AddSegmentToDrawDataIfEnabled(const unsigned int auiArrayIndex);
    void AddRangeToDrawData(const unsigned int auiStartIndex, const unsigned int auiNumPrimitives);
    void MergeOverlappingDraws();
    unsigned int QNumDraws() const { return bIgnoreSegments && uiTotalNumPrimitives > 0 ? 1 : uiNumDraws; }
    void GetDrawData(const unsigned int auiDrawCallIndex, unsigned int &arStartIndex, unsigned int &arNumPrimitives) const {
        if (bIgnoreSegments) {
            arStartIndex = 0;
            arNumPrimitives = uiTotalNumPrimitives;
        } else {
            const DrawData &rDraw = pSegmentDrawData[auiDrawCallIndex];
            arStartIndex = rDraw.uiStartIndex;
            arNumPrimitives = rDraw.uiNumPrimitives;
        }
    }
    void GetDebugColor(NiColorA &arOutDebugColor) const;
    void SetSegToZeroMap(unsigned int auiValue) { uiSegToZeroMap = auiValue; }
    unsigned int QSetToZeroMap() const;
    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> &QSharedData() { return spSharedData; }
    void StoreSegmentState(BSGeometrySegmentFlagData &arFlagData);
    bool IsGoodIndex(unsigned int aIndex) { return RemapIndex(aIndex) < GetNumSegments(); }
private:
    BSGeometrySegmentData &operator=(const BSGeometrySegmentData &);
    void Init(const unsigned int auiNumSegments, unsigned int auiTotalPrimitives);
    unsigned int RemapIndex(unsigned int auiIndex) const { return auiIndex == uiSegToZeroMap ? 0 : auiIndex; }
    unsigned int ReverseRemapIndex(unsigned int auiIndex) const { return auiIndex == 0 ? uiSegToZeroMap : auiIndex; }

    // The place in pSegments. A sub segment of 255 stands for the segment itself.
    unsigned int GetArrayIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const {
        auiSegmentIndex = RemapIndex(auiSegmentIndex);
        unsigned int uiTargetArrayIndex = ~0u;
        if (auiSegmentIndex < uiNumSegments) {
            if (spSharedData) {
                unsigned int uiStart = spSharedData->pSegmentStarts[auiSegmentIndex];
                if (auiSubSegmentIndex == 255)
                    uiTargetArrayIndex = uiStart;
                else if (pSegments[uiStart].uiChildCount > auiSubSegmentIndex)
                    uiTargetArrayIndex = uiStart + auiSubSegmentIndex + 1;
            } else if (auiSubSegmentIndex == 255) {
                uiTargetArrayIndex = auiSegmentIndex;
            }
        }
        BSASSERT(421, uiTargetArrayIndex == ~0u || uiTargetArrayIndex < uiTotalNumSegments, "ERROR: invalid index returned from GetArrayIndex.");
        return uiTargetArrayIndex;
    }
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

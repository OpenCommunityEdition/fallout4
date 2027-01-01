#pragma once
#include "shared/los/bgslosgenparalleltaskmanager.h"

class BGSLOSGenFile;
class BGSLOSGenLOSArray;
class BGSLOSGenQuad;
class BGSLOSGenQuadGroup;
class NiPoint3;

class BGSLOSGenLOSArray : public BGSLOSGenParallelTaskDispatcher<BGSLOSGenLOSArray> {
public:
    enum SIMPLE_LOS_RESULT {
        SIMPLE_LOS_RESULT_UNKNOWN = -1,
        SIMPLE_LOS_RESULT_OCCLUDED,
        SIMPLE_LOS_RESULT_FOUND,
    };
    enum LOS_RESULT {
        LOS_RESULT_UNINITIALIZED,
        LOS_RESULT_BLOCKED,
        LOS_RESULT_DISTANT,
        LOS_RESULT_OCCLUDED,
        LOS_RESULT_SIMPLE,
        LOS_RESULT_SIMPLE_OTHER,
        LOS_RESULT_FOUND,
        LOS_RESULT_COUNT,
        LOS_RESULT_VALID_LOS = 4,
    };
    BGSLOSGenLOSArray();
    ~BGSLOSGenLOSArray();
    void Clear();
    void FindLOS();
    bool QInitialized() const { return pLOSArray ? true : false; }
    BGSLOSGenLOSArray::LOS_RESULT GetLOS(const BGSLOSGenQuadGroup *auiLOSIndex1, const BGSLOSGenQuadGroup *auiLOSIndex2) const;
    BGSLOSGenLOSArray::LOS_RESULT GetLOS(const BGSLOSGenQuad *auiLOSIndex1, const BGSLOSGenQuad *auiLOSIndex2) const;
    BGSLOSGenLOSArray::LOS_RESULT GetLOS(unsigned int auiLOSIndex1, unsigned int auiLOSIndex2) const;
    bool Debug(const char *apInput);
    bool QDrawLOSDebugGeometry() const { return bDrawLOSDebugGeometry; }
    void Save(BGSLOSGenFile *apFile) const;
    bool Load(BGSLOSGenFile *apFile);
protected:
    void CreateLOSArray();
    void AllocateLOSArray();
    void FillLOSArrayParallel();
    BGSLOSGenLOSArray::LOS_RESULT CheckLOS(const BGSLOSGenQuad *apQuad, const BGSLOSGenQuad *apTargetQuad, bool abDebug);
    BGSLOSGenLOSArray::LOS_RESULT CheckLOS(const BGSLOSGenQuadGroup *apQuadGroup, const BGSLOSGenQuadGroup *apTargetQuadGroup);
    BGSLOSGenLOSArray::SIMPLE_LOS_RESULT CheckSimpleLOS(const BGSLOSGenQuad *apQuad, const BGSLOSGenQuad *apTargetQuad, const NiPoint3 &arStart, const NiPoint3 &arEnd, unsigned int auiHeight, unsigned int &aruiLOSResults, bool abCheckOcclusionOnly);
    void SetLOS(const BGSLOSGenQuadGroup *apQuad1, const BGSLOSGenQuadGroup *apQuad2, BGSLOSGenLOSArray::LOS_RESULT aeResult);
    void SetLOS(const BGSLOSGenQuad *apQuad1, const BGSLOSGenQuad *apQuad2, BGSLOSGenLOSArray::LOS_RESULT aeResult);
    unsigned int Test(unsigned int auiIterations, bool abDebug);
    void ClearDebugCounters();
    unsigned int uiLOSIndexCount;
    unsigned char **pLOSArray;
    unsigned int uiPickCount;
    unsigned int uiSimpleLOSCount;
    unsigned int uiOcclusionCheckCount;
    bool bDrawLOSDebugGeometry;
};

#pragma once
#include "sdk/umbra/interface/runtime/umbraquery.hpp"

namespace BSPrecomputedVisibility { struct BackgroundQuery; }
namespace Umbra { class IndexList; class OcclusionBuffer; class ShadowCullerExt; }

namespace BSPrecomputedVisibility {

struct BackgroundShadowQuery {
    BackgroundShadowQuery();
    ~BackgroundShadowQuery();
    void SetJobIndex(const int aJobIndex);
    void Query();
    Umbra::QueryExt QueryObject;  // 0x0
    Umbra::ShadowCullerExt * pShadowCuller;  // 0x19000
    Umbra::IndexList StaticCasters;  // 0x19008
    int * pStaticCasterBuffer;  // 0x19028
    int ObjectCount;  // 0x19030
    int JobIndex;  // 0x19034
};

struct BackgroundQuery {
    BackgroundQuery();
    void SetJobIndex(const int aJobIndex);
    ~BackgroundQuery();
    void Query();
    void CombineResult(const BSPrecomputedVisibility::BackgroundQuery & arOtherQuery);
    void PopulateObjects(Umbra::IndexList & arObjects);
    Umbra::OcclusionBuffer * SwapOcclusionBuffer(Umbra::OcclusionBuffer * apNewBuffer);
    Umbra::Query::ErrorCode GetLastError();
private:
    Umbra::QueryExt QueryObject;  // 0x0
    Umbra::CameraTransform CameraTransform;  // 0x19000
    void * pBitMask;  // 0x19200
    Umbra::OcclusionBuffer * pOcclusionBuffer;  // 0x19208
    Umbra::Query::ErrorCode LastError;  // 0x19210
    int JobIndex;  // 0x19214
    int ObjectCount;  // 0x19218
};

}  // namespace BSPrecomputedVisibility

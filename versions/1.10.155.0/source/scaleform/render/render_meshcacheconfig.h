#pragma once

namespace Scaleform { namespace Render { struct MeshCacheParams; }}

namespace Scaleform {

namespace Render {

struct MeshCacheParams {
    enum ConsoleDefaultsType {
        Console_Defaults,
    };
    enum PCDefaultsType {
        PC_Defaults,
    };
    MeshCacheParams(const Scaleform::Render::MeshCacheParams &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    MeshCacheParams(const Scaleform::Render::MeshCacheParams &);
    MeshCacheParams(Scaleform::Render::MeshCacheParams::ConsoleDefaultsType);
    MeshCacheParams(Scaleform::Render::MeshCacheParams::PCDefaultsType);
    unsigned __int64 MemReserve;  // 0x0
    unsigned __int64 MemLimit;  // 0x8
    unsigned __int64 MemGranularity;  // 0x10
    unsigned __int64 LRUTailSize;  // 0x18
    unsigned __int64 StagingBufferSize;  // 0x20
    unsigned __int64 VBLockEvictSizeLimit;  // 0x28
    unsigned int MaxBatchInstances;  // 0x30
    unsigned int InstancingThreshold;  // 0x34
    unsigned int NoBatchVerticesSizeThreshold;  // 0x38
    unsigned int MaxVerticesSizeInBatch;  // 0x3c
    unsigned int MaxIndicesInBatch;  // 0x40
};

class MeshCacheConfig {
public:
    virtual ~MeshCacheConfig();
    virtual bool SetParams(const Scaleform::Render::MeshCacheParams &) = 0;
    virtual const Scaleform::Render::MeshCacheParams & GetParams() const = 0;
    virtual void ClearCache() = 0;
};

}  // namespace Render

}  // namespace Scaleform

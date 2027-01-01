#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"

class BSFadeNode;
class BSLight;
class BSTArrayHeapAllocator;
class NiAVObject;
struct BSTObjectArenaHeapAlloc;
namespace BSDynamicObjectQueryManager { class AddFadeNodeToLightTask; class JobData; class RemoveFencedLightsTask; }
namespace BSPreCulledObjects { struct ObjectRecord; }
namespace Umbra { class Vector3; }

namespace BSDynamicObjectQueryManager {

class AddFadeNodeToLightTask {
public:
    AddFadeNodeToLightTask(BSLight * apLight, BSFadeNode * apFadeNode);
    void Execute();
private:
    BSLight * pLight;  // 0x0
    BSFadeNode * pFadeNode;  // 0x8
};

class RemoveFencedLightsTask {
public:
    RemoveFencedLightsTask(BSFadeNode * apFadeNode);
    void Execute();
private:
    BSFadeNode * pFadeNode;  // 0x0
};

class DeferredTasks {
public:
    void Kill();
    void Reset();
    BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;  // 0x0
    BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;  // 0x38
};

class JobData {
public:
    JobData();
    void Init();
    void Kill();
    void Reset();
    BSDynamicObjectQueryManager::DeferredTasks Deferred;  // 0x0
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA;  // 0x70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;  // 0x88
};

struct QueryData {
    QueryData(NiAVObject * ap3d);
    NiAVObject * p3d;  // 0x0
    bool AnyVisible;  // 0x8
    const BSDynamicObjectQueryManager::JobData * pOwner;  // 0x10
    unsigned int DynamicObjectIndex;  // 0x18
    unsigned int DynamicObjectCount;  // 0x1c
    unsigned int DynamicBoundsIndex;  // 0x20
    unsigned int DynamicBoundsCount;  // 0x24
};

}  // namespace BSDynamicObjectQueryManager

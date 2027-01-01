#pragma once
#include "bscore/bstsingleton.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class NiAVObject;
class RagdollFurnitureModifier;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpManifold;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class RagdollFurnitureModifier : public hknpModifier, public BSTSingletonSDM<RagdollFurnitureModifier, BSTSingletonSDMOpStaticBuffer> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RagdollFurnitureModifier);
    virtual int getEnabledFunctions() { return 2; }
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    void SetRagdollInFurnitureForScene(NiAVObject &arObject, bool abInFurniture);
};

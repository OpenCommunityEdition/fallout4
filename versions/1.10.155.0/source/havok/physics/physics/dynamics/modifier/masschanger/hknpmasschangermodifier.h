#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpManifold;

class hknpMassChangerModifier : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMassChangerModifier);
    virtual int getEnabledFunctions() { return 2; }
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
};

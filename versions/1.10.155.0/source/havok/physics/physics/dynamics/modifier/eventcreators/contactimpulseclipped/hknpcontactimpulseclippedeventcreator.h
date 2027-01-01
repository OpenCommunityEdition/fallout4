#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;

class hknpContactImpulseClippedEventCreator : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpContactImpulseClippedEventCreator);
    virtual int getEnabledFunctions() { return 33; }
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpModifier::ManifoldCreatedCallbackInput *);
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext &, const hknpModifier::ContactSolverCallbackInput &, const float &, const float &);
};

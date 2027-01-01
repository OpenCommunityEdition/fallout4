#pragma once
#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchycontroller.h"

class hknpRagdoll;
class hknpWorld;

namespace `anonymous-namespace' {

class RagdollKeyFrameHierarchyController : public hknpRagdollKeyFrameHierarchyController {
public:
    RagdollKeyFrameHierarchyController(hknpRagdoll *, hknpWorld *);
};

}  // namespace `anonymous-namespace'

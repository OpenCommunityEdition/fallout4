#pragma once

class hclTransformSetSetupObject;

class hclUserSetupRuntimeSkeletonData {
public:
    virtual ~hclUserSetupRuntimeSkeletonData() {}
    virtual hclTransformSetSetupObject *getTransformSetForObject(const char *) const = 0;
};

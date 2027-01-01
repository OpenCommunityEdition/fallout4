#pragma once

class hclSetupMesh;
struct hclBufferLayout;

class hclUserSetupRuntimeDisplayData {
public:
    virtual ~hclUserSetupRuntimeDisplayData() {}
    virtual void getDisplayBufferLayout(const char *, unsigned int, hclBufferLayout &) const = 0;
    virtual void getStaticDisplayBufferLayout(const char *, unsigned int, hclBufferLayout &) const = 0;
    virtual const hclSetupMesh *getMeshDataForObject(const char *) const = 0;
};

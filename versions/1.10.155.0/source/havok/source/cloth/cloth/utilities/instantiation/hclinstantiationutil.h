#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclBuffer;
class hclBufferDefinition;
class hclClothInstance;
struct hclInstantiationInput;
struct hclInstantiationOutput;

struct hclInstantiationInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclInstantiationInput);
    hclInstantiationInput() : m_clothInstance(0) {}
    hclClothInstance * m_clothInstance;  // 0x0
};

struct hclInstantiationOutput {
    hclInstantiationOutput() {}
    hkResult m_result;  // 0x0
};

class hclInstantiationUtil : public hkReferencedObject {
public:
    virtual hclBuffer * getUserDisplayBuffer(const hclBufferDefinition *) = 0;
    virtual hclBuffer * getUserStaticBuffer(const hclBufferDefinition *) = 0;
    virtual void addDisplayBuffer(unsigned int, hclBuffer *);
    virtual void addStaticBuffer(unsigned int, hclBuffer *);
    virtual void preInstantiate() {}
    virtual void postInstantiate() {}
    virtual void handleBufferVerificationError(unsigned int);
    virtual void handleBufferInstantiationError(unsigned int);
    HK_DECLARE_CLASS_ALLOCATOR(hclInstantiationUtil);
    hclInstantiationUtil(hclInstantiationInput &input, hclInstantiationOutput &output) : m_input(&input), m_output(&output) {}
    void instantiateBuffers();
    hclInstantiationOutput * getOutput() const;
protected:
    void addScratchBuffer(unsigned int, hclBuffer *);
    void addCurrentPositionsBuffer(unsigned int, hclBuffer *);
    void addPreviousPositionsBuffer(unsigned int, hclBuffer *);
    void addShadowBuffer(unsigned int, hclBuffer *);
    void addStaticShadowBuffer(unsigned int, hclBuffer *);
    hclInstantiationInput * m_input;  // 0x10
    hclInstantiationOutput * m_output;  // 0x18
};

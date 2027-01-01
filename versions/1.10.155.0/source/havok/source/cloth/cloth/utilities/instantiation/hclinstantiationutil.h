#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclBuffer;
class hclBufferDefinition;
class hclClothInstance;
struct hclInstantiationInput;
struct hclInstantiationOutput;

struct hclInstantiationInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclInstantiationInput();
    hclClothInstance * m_clothInstance;  // 0x0
};

struct hclInstantiationOutput {
    hclInstantiationOutput();
    hkResult m_result;  // 0x0
};

class hclInstantiationUtil : public hkReferencedObject {
public:
    virtual hclBuffer * getUserDisplayBuffer(const hclBufferDefinition *) = 0;
    virtual hclBuffer * getUserStaticBuffer(const hclBufferDefinition *) = 0;
    virtual void addDisplayBuffer(unsigned int, hclBuffer *);
    virtual void addStaticBuffer(unsigned int, hclBuffer *);
    virtual void preInstantiate();
    virtual void postInstantiate();
    virtual void handleBufferVerificationError(unsigned int);
    virtual void handleBufferInstantiationError(unsigned int);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclInstantiationUtil(hclInstantiationInput & input, hclInstantiationOutput & output);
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

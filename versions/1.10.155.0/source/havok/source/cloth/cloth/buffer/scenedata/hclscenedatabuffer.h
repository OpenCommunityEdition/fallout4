#pragma once
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hclBufferDefinition;
class hkxNode;
class hkxScene;
struct hclBufferLayout;

class hclSceneDataBuffer : public hclBuffer {
public:
    enum ComponentMask {
        COMPONENT_NONE,
        COMPONENT_P,
        COMPONENT_N,
        COMPONENT_T = 4,
        COMPONENT_B = 8,
        COMPONENT_PN = 3,
        COMPONENT_PNT = 7,
        COMPONENT_PNTB = 15,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSceneDataBuffer(const hkxScene *, const hkxNode *, unsigned int);
    virtual ~hclSceneDataBuffer();
    static hclBufferDefinition * createBufferDefinition(const hkxNode *, unsigned int);
    static void getSceneDataBufferLayout(const hkxNode *, unsigned int, hclBufferLayout &);
    static void getDeinterleavedBufferLayout(const hkxNode *, unsigned int, hclSceneDataBuffer::ComponentMask, hclBufferLayout &);
    static void getInterleavedBufferLayout(const hkxNode *, unsigned int, hclSceneDataBuffer::ComponentMask, hclBufferLayout &);
};

#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometry;
class BSInstanceGroupPass;
class BSLight;
class BSRenderPass;
class BSShader;
class BSShaderProperty;
class NiAlphaProperty;
namespace NVFlex { class DebrisInstanceGroupPass; }

class BSRenderPass {
public:
    BSRenderPass(BSShader * apShader, BSShaderProperty * apShaderProperty, BSGeometry * apGeometry, unsigned int auiPassEnum, unsigned char ausNumLights, BSLight ** appSceneLights);
    BSRenderPass();
    ~BSRenderPass();
    void Set(BSShader * apShader, BSShaderProperty * apShaderProperty, BSGeometry * apGeometry, unsigned int auiPassEnum, unsigned char ausNumLights, BSLight ** appSceneLights);
    void SetLights(unsigned char aucNumLights, BSLight ** appSceneLights);
    BSShaderProperty * GetShaderProperty() const { return pShaderProperty; }
    NiAlphaProperty * GetAlphaProperty() const;
    BSRenderPass * GetNext() const { return pNext; }
    void SetNext(BSRenderPass * apPass);
    BSRenderPass * GetPassGroupNext() const { return pPassGroupNext; }
    BSRenderPass ** GetPassGroupNextPtr() { return &pPassGroupNext; }
    void SetPassGroupNext(BSRenderPass * apNext) { pPassGroupNext = apNext; }
    BSLight ** QLights() const { return ppSceneLights; }
    unsigned char QNumLights() const { return ucNumLights; }
    static void * operator new(unsigned __int64 size);
    static void operator delete(void *, unsigned __int64);
    static void InitSDM();
    static void KillSDM();
    static void EnableBatchAllocMode(bool abEnable);
    char * pCommandBuffer;  // 0x0
    BSShader * pShader;  // 0x8
    BSShaderProperty * pShaderProperty;  // 0x10
    BSGeometry * pGeometry;  // 0x18
    BSInstanceGroupPass * pInstanceGroupPass;  // 0x20
    NiPointer<NVFlex::DebrisInstanceGroupPass> pDebrisInstanceGroupPass;  // 0x28
private:
    BSLight ** ppSceneLights;  // 0x30
    BSRenderPass * pNext;  // 0x38
    BSRenderPass * pPassGroupNext;  // 0x40
#ifdef BETAVERSION
public:
    void *pLastBatchRenderer;
private:
#endif
public:
    unsigned int uiPassEnum;  // 0x48
    unsigned char eAccumulationHint;  // 0x4c
    unsigned char ucExtraParam;  // 0x4d
    unsigned char ucLODMode;  // 0x4e
    bool bFirstPerson;  // 0x4f
#ifdef BETAVERSION
    bool bWaitingToRender;
#endif
private:
    unsigned char ucNumLights;  // 0x50
};

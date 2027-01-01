#pragma once
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadertechniqueidmap.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSIStream;
namespace BSGraphics { class ComputeShader; struct ShaderMacro; }

class BSComputeShader : public NiRefObject, public BSReloadShaderI {
public:
    typedef BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *> ComputeShaderMapType;
    virtual void Run(unsigned int auiTechniqueID, unsigned int auiThreadsX, unsigned int auiThreadsY, unsigned int auiThreadsZ);
private:
    BSComputeShader();
public:
    BSComputeShader(const char * apFXPFilename);
    virtual ~BSComputeShader();
    void CreateComputeShader(unsigned int, const char *, const char *, unsigned int, const BSGraphics::ShaderMacro *, unsigned int, const char * (*)(unsigned int));
    unsigned int LoadTechniquesFromStream(BSIStream * apStream);
    virtual void ReloadShaders(BSIStream * apStream);
    void FreeComputeShaders();
    unsigned int QTechniqueCount() { return ComputeShaderMap.QSize(); }
protected:
    const char * pFXPFilename;  // 0x18
private:
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *> ComputeShaderMap;  // 0x20
};

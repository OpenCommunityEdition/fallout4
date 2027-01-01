#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8fa0
// BSImagespaceShader::Initialize   bsimagespaceshader.cpp:91
namespace f4m_1428c8fb0 {
extern void* BSImagespaceShader_pLoadStream;
void BSShader_Load(void*, void*);

void BSImagespaceShader_Initialize(void* apArg1)
{
    BSShader_Load(apArg1, BSImagespaceShader_pLoadStream);
}
}   // namespace f4m_1428c8fb0

// @f4 0x1428c8fc0
// BSImagespaceShader::Shutdown   bsimagespaceshader.cpp:99
namespace f4m_1428c8fd0 {
class BSShader {
public:
    virtual ~BSShader();
    char pad[0x110];
protected:
    void DeleteShaders();
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
protected:
    virtual void Shutdown();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
protected:
    virtual void Shutdown();
};

// src: PC_PDB_2019 0x1428c8fd0
void BSImagespaceShader::Shutdown() {
    DeleteShaders();
}
}   // namespace f4m_1428c8fd0

// @f4 0x1428c8fe0
// BSImagespaceShader::GetImagespaceFXMacros   bsimagespaceshader.cpp:386
namespace f4m_1428c8ff0 {
struct Obj {
    char m_pad[1];
};
void* BSImagespaceShader_GetImagespaceFXMacros(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace f4m_1428c8ff0

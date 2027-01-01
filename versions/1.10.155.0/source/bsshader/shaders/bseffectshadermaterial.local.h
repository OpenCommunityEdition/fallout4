#pragma once

class NiTexture;
template <class T> class NiPointer;

namespace `anonymous-namespace' {

struct MaterialTextureLoadParams {
    NiPointer<NiTexture> * pspTexture;  // 0x0
    const char * pName;  // 0x8
    bool bCubeMap;  // 0x10
    bool bSRGB;  // 0x11
};

}  // namespace `anonymous-namespace'

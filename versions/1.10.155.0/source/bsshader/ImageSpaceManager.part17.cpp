#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1427f2b90
// BSImagespaceShaderHUDGlassMarkers::BSImagespaceShaderHUDGlassMarkers   bsimagespaceshaderhudglass.h:134
namespace f4m_1427f2ba0 {
// src: RTTI
class BSReloadShaderI {
public:
    const void* reloadInterface;
};

// src: RTTI
class BSShader {
protected:
    const void* shaderInterface;
    uint64_t referenceCount;
    BSReloadShaderI reloadShader;
    std::aligned_storage<0x100, 8>::type shaderState;
};

// src: reasoned name, the effect allocates two entries during initialization.
class ImageSpacePassList {
private:
    std::aligned_storage<0x20, 8>::type passListState;
};

// src: RTTI
class ImageSpaceEffect {
protected:
    const void* effectInterface;
    std::aligned_storage<0x38, 8>::type effectState;
    ImageSpacePassList passes;
    std::aligned_storage<0x50, 8>::type renderState;
};

// src: reasoned name, these arrays store shader binding names.
struct ShaderBindingNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Reserve(uint32_t count);
    void Add(const char* name);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

inline void ShaderBindingNames::Reserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> resize(&allocator);
    BSTArrayBase_SetAllocSize(&entries, resize, allocator.capacity, count, sizeof(const char*));
}

inline void ShaderBindingNames::Add(const char* name)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> resize(&allocator);
    const uint32_t index = entries.AddUninitialized(resize, allocator.capacity, sizeof(const char*));
    if (index != UINT32_MAX) {
        const char** entry = static_cast<const char**>(allocator.data) + index;
        if (entry) {
            *entry = name;
        }
    }
}

// src: RTTI
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
protected:
    const char* shaderName;
    const char* shaderFile;
    uint32_t techniqueIndex;
    std::aligned_storage<0x18, 8>::type techniqueState;
    ShaderBindingNames constantNames;
    ShaderBindingNames textureNames;
    ShaderBindingNames samplerNames;
};

void BSImagespaceShader_ctor(BSImagespaceShader*, const char*);
void NiTArray_SetSize(ImageSpacePassList*, uint32_t);
void BSImagespaceShader_Initialize(BSImagespaceShader*);

// src: RTTI and the shader's name string.
class BSImagespaceShaderHUDGlassMarkers : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassMarkers* Initialize();

private:
    struct Geometry {
        void* object;
        void* data;

        void Reset()
        {
            object = nullptr;
            data = nullptr;
        }
    };
    Geometry markers;
    Geometry glass;
};

extern const struct ShaderVirtualTable DAT_143090f98;
extern const struct ShaderVirtualTable DAT_143091030;
extern const struct ShaderVirtualTable DAT_143091048;

BSImagespaceShaderHUDGlassMarkers* BSImagespaceShaderHUDGlassMarkers::Initialize()
{
    BSImagespaceShader_ctor(this, "ISHUDGlassMarkers");
    shaderInterface = &DAT_143090f98;
    markers.Reset();
    reloadShader.reloadInterface = &DAT_143091030;
    effectInterface = &DAT_143091048;
    glass.Reset();

    NiTArray_SetSize(&passes, 2);
    shaderName = "BSImagespaceShaderHUDGlassMarkers";
    shaderFile = "ISHUDGlass";
    constantNames.Reserve(constantNames.entries.size + 1);
    constantNames.Add("Color");
    textureNames.Add("Image");
    techniqueIndex = 0;
    BSImagespaceShader_Initialize(this);
    return this;
}
}   // namespace f4m_1427f2ba0

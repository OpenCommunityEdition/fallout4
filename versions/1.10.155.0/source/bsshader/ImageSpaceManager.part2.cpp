#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427e5490
// BSImagespaceShaderBlurX3_480CS::BSImagespaceShaderBlurX3_480CS   bsimagespaceshaderblurcs.h:366
namespace f4m_1427e54a0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e54a0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e54a0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e54a0 vertexConstants; // 0x20
    ShaderNameArray_1427e54a0 pixelConstants;  // 0x38
    ShaderNameArray_1427e54a0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur3_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX3_480CS@@6B@)
struct BSImagespaceShaderBlurX3_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e54a0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e54a0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089c48[];
extern void* DAT_143089ce0[];
extern void* DAT_143089cf8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur3_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX3_480CS* BSImagespaceShaderBlurX3_480CS_ctor(BSImagespaceShaderBlurX3_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3_X_480_CS");
    shader->primaryVtable = DAT_143089c48;
    shader->shaderVtable = DAT_143089ce0;
    shader->EffectVtable() = DAT_143089cf8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e54a0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray_1427e54a0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e54a0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e54a0

// @f4 0x1427e5700
// BSImagespaceShaderBlurX5_480CS::BSImagespaceShaderBlurX5_480CS   bsimagespaceshaderblurcs.h:331
namespace f4m_1427e5710 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e5710 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e5710
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e5710 vertexConstants; // 0x20
    ShaderNameArray_1427e5710 pixelConstants;  // 0x38
    ShaderNameArray_1427e5710 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX5_480CS@@6B@)
struct BSImagespaceShaderBlurX5_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e5710& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e5710*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089ae8[];
extern void* DAT_143089b80[];
extern void* DAT_143089b98[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX5_480CS* BSImagespaceShaderBlurX5_480CS_ctor(BSImagespaceShaderBlurX5_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5_X_480_CS");
    shader->primaryVtable = DAT_143089ae8;
    shader->shaderVtable = DAT_143089b80;
    shader->EffectVtable() = DAT_143089b98;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e5710& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427e5710& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e5710& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e5710

// @f4 0x1427e59e0
// BSImagespaceShaderBlurX7_480CS::BSImagespaceShaderBlurX7_480CS   bsimagespaceshaderblurcs.h:294
namespace f4m_1427e59f0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e59f0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e59f0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e59f0 vertexConstants; // 0x20
    ShaderNameArray_1427e59f0 pixelConstants;  // 0x38
    ShaderNameArray_1427e59f0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX7_480CS@@6B@)
struct BSImagespaceShaderBlurX7_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e59f0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e59f0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089988[];
extern void* DAT_143089a20[];
extern void* DAT_143089a38[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX7_480CS* BSImagespaceShaderBlurX7_480CS_ctor(BSImagespaceShaderBlurX7_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7_X_480_CS");
    shader->primaryVtable = DAT_143089988;
    shader->shaderVtable = DAT_143089a20;
    shader->EffectVtable() = DAT_143089a38;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e59f0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray_1427e59f0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427e59f0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e59f0

// @f4 0x1427e5d40
// BSImagespaceShaderBlurX9_480CS::BSImagespaceShaderBlurX9_480CS   bsimagespaceshaderblurcs.h:255
namespace f4m_1427e5d50 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e5d50 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e5d50
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e5d50 vertexConstants; // 0x20
    ShaderNameArray_1427e5d50 pixelConstants;  // 0x38
    ShaderNameArray_1427e5d50 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9_X_480_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurX9_480CS@@6B@)
struct BSImagespaceShaderBlurX9_480CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e5d50& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e5d50*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089828[];
extern void* DAT_1430898c0[];
extern void* DAT_1430898d8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9_X_480_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurX9_480CS* BSImagespaceShaderBlurX9_480CS_ctor(BSImagespaceShaderBlurX9_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9_X_480_CS");
    shader->primaryVtable = DAT_143089828;
    shader->shaderVtable = DAT_1430898c0;
    shader->EffectVtable() = DAT_1430898d8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e5d50& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray_1427e5d50& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9_X_480_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray_1427e5d50& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e5d50

// @f4 0x1427e71d0
// BSImagespaceShaderBlurY5_270CS::BSImagespaceShaderBlurY5_270CS   bsimagespaceshaderblurcs.h:604
namespace f4m_1427e71e0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e71e0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e71e0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e71e0 vertexConstants; // 0x20
    ShaderNameArray_1427e71e0 pixelConstants;  // 0x38
    ShaderNameArray_1427e71e0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY5_270CS@@6B@)
struct BSImagespaceShaderBlurY5_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e71e0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e71e0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a498[];
extern void* DAT_14308a530[];
extern void* DAT_14308a548[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY5_270CS* BSImagespaceShaderBlurY5_270CS_ctor(BSImagespaceShaderBlurY5_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5_Y_270_CS");
    shader->primaryVtable = DAT_14308a498;
    shader->shaderVtable = DAT_14308a530;
    shader->EffectVtable() = DAT_14308a548;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e71e0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427e71e0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5_Y_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e71e0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e71e0

// @f4 0x1427e74b0
// BSImagespaceShaderBlurY7_270CS::BSImagespaceShaderBlurY7_270CS   bsimagespaceshaderblurcs.h:567
namespace f4m_1427e74c0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e74c0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e74c0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e74c0 vertexConstants; // 0x20
    ShaderNameArray_1427e74c0 pixelConstants;  // 0x38
    ShaderNameArray_1427e74c0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY7_270CS@@6B@)
struct BSImagespaceShaderBlurY7_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e74c0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e74c0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a338[];
extern void* DAT_14308a3d0[];
extern void* DAT_14308a3e8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY7_270CS* BSImagespaceShaderBlurY7_270CS_ctor(BSImagespaceShaderBlurY7_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7_Y_270_CS");
    shader->primaryVtable = DAT_14308a338;
    shader->shaderVtable = DAT_14308a3d0;
    shader->EffectVtable() = DAT_14308a3e8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e74c0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray_1427e74c0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427e74c0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e74c0

// @f4 0x1427e7810
// BSImagespaceShaderBlurY9_270CS::BSImagespaceShaderBlurY9_270CS   bsimagespaceshaderblurcs.h:528
namespace f4m_1427e7820 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e7820 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e7820
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e7820 vertexConstants; // 0x20
    ShaderNameArray_1427e7820 pixelConstants;  // 0x38
    ShaderNameArray_1427e7820 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY9_270CS@@6B@)
struct BSImagespaceShaderBlurY9_270CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e7820& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e7820*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a1d8[];
extern void* DAT_14308a270[];
extern void* DAT_14308a288[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY9_270CS* BSImagespaceShaderBlurY9_270CS_ctor(BSImagespaceShaderBlurY9_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9_Y_270_CS");
    shader->primaryVtable = DAT_14308a1d8;
    shader->shaderVtable = DAT_14308a270;
    shader->EffectVtable() = DAT_14308a288;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e7820& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray_1427e7820& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray_1427e7820& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e7820

// @f4 0x1427e7f00
// BSImagespaceShaderBokehDepthOfFieldPass2::BSImagespaceShaderBokehDepthOfFieldPass2   bsimagespaceshaderbokehdepthoffield.h:85
namespace f4m_1427e7f10 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e7f10 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427e7f10
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e7f10 vertexConstants; // 0x20
    ShaderNameArray_1427e7f10 pixelConstants;  // 0x38
    ShaderNameArray_1427e7f10 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The second bokeh depth of field pass (horizontal blur).  src: RTTI (??_7BSImagespaceShaderBokehDepthOfFieldPass2@@6B@)
struct BSImagespaceShaderBokehDepthOfFieldPass2
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427e7f10& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e7f10*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143094698[];
extern void* DAT_143094730[];
extern void* DAT_143094748[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the horizontal bokeh blur pass: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBokehDepthOfFieldPass2* BSImagespaceShaderBokehDepthOfFieldPass2_ctor(BSImagespaceShaderBokehDepthOfFieldPass2* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBokehBlurHoriz");
    shader->primaryVtable = DAT_143094698;
    shader->shaderVtable = DAT_143094730;
    shader->EffectVtable() = DAT_143094748;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e7f10& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427e7f10& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBokehDepthOfFieldPass2";
    bindings.entryName = "ISBokehBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("params4");

    ShaderNameArray_1427e7f10& textures = bindings.textures;
    textures.Append("colorMap");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e7f10

// @f4 0x1427ed050
// BSImagespaceShaderCopyWaterMask::BSImagespaceShaderCopyWaterMask   bsimagespaceshadercopy.h:351
namespace f4m_1427ed060 {

extern char DAT_14308bf48;
extern char DAT_14308bfe0;
extern char DAT_14308bff8;
extern const char DAT_14308c058[];
extern const char DAT_14308c068[];
extern const char DAT_14308b698[];
extern const char DAT_143086e44[];
extern const char DAT_14308bf28[];

struct NameList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Shader {
    void* vtable;
    uint8_t unk_08[8];
    void* vtable_10;
    uint8_t unk_18[0x100];
    void* vtable_118;
    uint8_t unk_120[0x38];
    uint8_t member_158[0x70];
    const char* name_1c8;
    const char* name_1d0;
    uint32_t count_1d8;
    uint8_t unk_1dc[0x34];
    NameList names;
};

void BSImagespaceShader_ctor(Shader* shader, const char* name);
void NiTArray_SetSize(void* member, int value);
void BSImagespaceShader_Initialize(Shader* shader);

Shader* BSImagespaceShaderCopyWaterMask_ctor(Shader* shader) {
    BSImagespaceShader_ctor(shader, DAT_14308c058);
    shader->vtable = &DAT_14308bf48;
    shader->vtable_10 = &DAT_14308bfe0;
    shader->vtable_118 = &DAT_14308bff8;
    NiTArray_SetSize(shader->member_158, 2);
    NameList* names = &shader->names;
    shader->name_1c8 = DAT_14308c068;
    shader->name_1d0 = DAT_14308b698;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_143086e44;
        }
    }
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&names->allocator);
        uint32_t index = names->base.AddUninitialized(functor, names->allocator.capacity, 8);
        if (index != 0xffffffff) {
            const char** slot = &static_cast<const char**>(names->allocator.data)[index];
            if (slot)
                *slot = DAT_14308bf28;
        }
    }
    shader->count_1d8 = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ed060

// @f4 0x1427ed420
// BSImagespaceShaderDepthOfFieldFogged::BSImagespaceShaderDepthOfFieldFogged   bsimagespaceshaderdepthoffield.h:73
namespace f4m_1427ed430 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ed430 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427ed430
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ed430 vertexConstants; // 0x20
    ShaderNameArray_1427ed430 pixelConstants;  // 0x38
    ShaderNameArray_1427ed430 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDepthOfFieldFogged image space shader.  src: RTTI (??_7BSImagespaceShaderDepthOfFieldFogged@@6B@)
struct BSImagespaceShaderDepthOfFieldFogged
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427ed430& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ed430*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c3a8[];
extern void* DAT_14308c440[];
extern void* DAT_14308c458[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDepthOfFieldFogged shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDepthOfFieldFogged* BSImagespaceShaderDepthOfFieldFogged_ctor(BSImagespaceShaderDepthOfFieldFogged* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDepthOfFieldFogged");
    shader->primaryVtable = DAT_14308c3a8;
    shader->shaderVtable = DAT_14308c440;
    shader->EffectVtable() = DAT_14308c458;
    NiTArray_SetSize(&shader->Passes(), 4);

    ShaderBindings_1427ed430& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427ed430& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDepthOfFieldFogged";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray_1427ed430& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ed430

// @f4 0x1427ed740
// BSImagespaceShaderDepthOfFieldSplitScreen::BSImagespaceShaderDepthOfFieldSplitScreen   bsimagespaceshaderdepthoffield.h:111
namespace f4m_1427ed750 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ed750 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427ed750
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ed750 vertexConstants; // 0x20
    ShaderNameArray_1427ed750 pixelConstants;  // 0x38
    ShaderNameArray_1427ed750 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDepthOfFieldSplitScreen image space shader.  src: RTTI (??_7BSImagespaceShaderDepthOfFieldSplitScreen@@6B@)
struct BSImagespaceShaderDepthOfFieldSplitScreen
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427ed750& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ed750*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c518[];
extern void* DAT_14308c5b0[];
extern void* DAT_14308c5c8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDepthOfFieldSplitScreen shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDepthOfFieldSplitScreen* BSImagespaceShaderDepthOfFieldSplitScreen_ctor(BSImagespaceShaderDepthOfFieldSplitScreen* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDepthOfFieldSplitScreen");
    shader->primaryVtable = DAT_14308c518;
    shader->shaderVtable = DAT_14308c5b0;
    shader->EffectVtable() = DAT_14308c5c8;
    NiTArray_SetSize(&shader->Passes(), 4);

    ShaderBindings_1427ed750& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427ed750& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDepthOfFieldSplitScreen";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray_1427ed750& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ed750

// @f4 0x1427eda60
// BSImagespaceShaderDistantBlur::BSImagespaceShaderDistantBlur   bsimagespaceshaderdepthoffield.h:149
namespace f4m_1427eda70 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eda70 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427eda70
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eda70 vertexConstants; // 0x20
    ShaderNameArray_1427eda70 pixelConstants;  // 0x38
    ShaderNameArray_1427eda70 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDistantBlur image space shader.  src: RTTI (??_7BSImagespaceShaderDistantBlur@@6B@)
struct BSImagespaceShaderDistantBlur
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427eda70& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eda70*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c688[];
extern void* DAT_14308c720[];
extern void* DAT_14308c738[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDistantBlur shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDistantBlur* BSImagespaceShaderDistantBlur_ctor(BSImagespaceShaderDistantBlur* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDistantBlur");
    shader->primaryVtable = DAT_14308c688;
    shader->shaderVtable = DAT_14308c720;
    shader->EffectVtable() = DAT_14308c738;
    NiTArray_SetSize(&shader->Passes(), 4);

    ShaderBindings_1427eda70& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427eda70& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDistantBlur";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");

    ShaderNameArray_1427eda70& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eda70

// @f4 0x1427edd00
// BSImagespaceShaderDistantBlurFogged::BSImagespaceShaderDistantBlurFogged   bsimagespaceshaderdepthoffield.h:185
namespace f4m_1427edd10 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427edd10 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427edd10
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427edd10 vertexConstants; // 0x20
    ShaderNameArray_1427edd10 pixelConstants;  // 0x38
    ShaderNameArray_1427edd10 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISDistantBlurFogged image space shader.  src: RTTI (??_7BSImagespaceShaderDistantBlurFogged@@6B@)
struct BSImagespaceShaderDistantBlurFogged
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427edd10& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427edd10*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308c7d8[];
extern void* DAT_14308c870[];
extern void* DAT_14308c888[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISDistantBlurFogged shader: its vtables, its four passes, and the
// constant and texture names it binds.
BSImagespaceShaderDistantBlurFogged* BSImagespaceShaderDistantBlurFogged_ctor(BSImagespaceShaderDistantBlurFogged* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISDistantBlurFogged");
    shader->primaryVtable = DAT_14308c7d8;
    shader->shaderVtable = DAT_14308c870;
    shader->EffectVtable() = DAT_14308c888;
    NiTArray_SetSize(&shader->Passes(), 4);

    ShaderBindings_1427edd10& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427edd10& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderDistantBlurFogged";
    bindings.entryName = "ISDepthOfField";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("dynamicResolutionParams");
    constants.Append("params4");
    constants.Append("params5");

    ShaderNameArray_1427edd10& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Blurred");
    textures.Append("Depth");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427edd10

// @f4 0x1427ee200
// BSImagespaceShaderDownsampleDepth::BSImagespaceShaderDownsampleDepth   bsimagespaceshadercopy.h:210
namespace f4m_1427ee210 {
// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderDownsampleDepth() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

// src: PC_PDB_2019 0x1427ee210
BSImagespaceShaderDownsampleDepth::BSImagespaceShaderDownsampleDepth() throw()
    : BSImagespaceShader_FUN_1428c8150("ISCopyDownsampleDepth")
{
    NiTArray_SetSize(&vertexParameters, 1);
    vertexProgram = "BSImagespaceShaderDownsampleDepth";
    pixelProgram = "ISCopy";
    pixelSamplers.Add("Depth");
    shaderVariant = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ee210

// @f4 0x1427ee2e0
// BSImagespaceShaderFXAA::BSImagespaceShaderFXAA   bsimagespaceshaderfxaa.h:34
namespace f4m_1427ee2f0 {
extern void* DAT_14308cc28;
extern void* DAT_14308ccc0;
extern void* DAT_14308ccd8;
extern void* DAT_142c4a948;
extern const char DAT_14308cd38;
extern const char DAT_14308cd40;
extern const char DAT_14308cd58;
extern const char DAT_14308cd68;
extern const char DAT_14308cd78;
extern const char DAT_14308cd88;

struct PointerArray_1427ee2f0
{
    BSTArrayHeapAllocator allocator;    
    BSTArrayBase base;                  
    uint8_t unk14[4];                   
};

struct ShaderFXAA_1427ee2f0
{
    void* unk00;                        
    uint8_t unk08[8];                   
    void* unk10;                        
    uint8_t unk18[0x100];               
    void* unk118;                       
    uint8_t enabled;                    
    uint8_t unk121[0x37];               
    uint8_t textureStorage[0x70];       
    const char* className;              
    const char* shaderName;             
    uint8_t unk1d8[0x20];               
    PointerArray_1427ee2f0 offsetArray; 
    PointerArray_1427ee2f0 sourceArray; 
    uint8_t unk228[0x18];               
    uint8_t paramStorage[1];            
};

struct AllocatorFunctor_1427ee2f0
{
    void* unk00;                        
    BSTArrayHeapAllocator* allocator;   
};

void BSImagespaceShader_ctor(void* shader, const char* name);
void ImageSpaceShaderParam_ctor(void* param);
void NiTArray_SetSize(void* textures, uint32_t count);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t currentCapacity, uint32_t desiredCapacity, uint32_t itemSize);
void ImageSpaceShaderParam_ResizeConstantGroup(void* param, int group, int count);
void BSImagespaceShader_Initialize(void* shader);

static inline void ReserveStringArray_1427ee2f0(PointerArray_1427ee2f0* array,
                                                uint32_t capacityForCompare,
                                                uint32_t countBefore)
{
    uint32_t needed = countBefore + 1;
    uint32_t desired = needed;
    if (capacityForCompare > desired)
        desired = capacityForCompare;

    AllocatorFunctor_1427ee2f0 functor;
    functor.unk00 = &DAT_142c4a948;
    functor.allocator = &array->allocator;

    uint32_t capacityForCall = array->allocator.capacity;
    BSTArrayBase_SetAllocSize(&array->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacityForCall, desired, sizeof(void*));
}

static inline void AddStringSlot_1427ee2f0(PointerArray_1427ee2f0* array, const char* value)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayBase* base = &array->base;
    uint32_t itemSize = sizeof(void*);

    AllocatorFunctor_1427ee2f0 functor;
    functor.unk00 = &DAT_142c4a948;
    functor.allocator = &array->allocator;

    uint32_t index = base->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, itemSize);
    if (index == 0xffffffffu)
        return;

    const char** slots = reinterpret_cast<const char**>(array->allocator.data);
    const char** slot = slots + index;
    if (!slot)
        return;
    *slot = value;
}

ShaderFXAA_1427ee2f0* BSImagespaceShaderFXAA_ctor(ShaderFXAA_1427ee2f0* shader)
{
    const char* shaderName = &DAT_14308cd38;

    BSImagespaceShader_ctor(shader, shaderName);

    shader->unk00 = &DAT_14308cc28;
    shader->unk10 = &DAT_14308ccc0;
    shader->unk118 = &DAT_14308ccd8;

    ImageSpaceShaderParam_ctor(&shader->paramStorage[0]);
    NiTArray_SetSize(shader->textureStorage, 4);

    uint32_t countBefore = shader->offsetArray.base.size;
    shader->className = &DAT_14308cd40;
    uint32_t capacityForCompare = shader->offsetArray.allocator.capacity;
    shader->shaderName = shaderName;

    PointerArray_1427ee2f0* array = &shader->offsetArray;
    ReserveStringArray_1427ee2f0(array, capacityForCompare, countBefore);

    AddStringSlot_1427ee2f0(array, &DAT_14308cd58);
    AddStringSlot_1427ee2f0(array, &DAT_14308cd68);
    AddStringSlot_1427ee2f0(array, &DAT_14308cd78);
    AddStringSlot_1427ee2f0(array, &DAT_14308cd88);

    int group = 0;
    ImageSpaceShaderParam_ResizeConstantGroup(&shader->paramStorage[0], group, group + 4);

    PointerArray_1427ee2f0* sourceArray = &shader->sourceArray;
    AddStringSlot_1427ee2f0(sourceArray, "Src0");
    AddStringSlot_1427ee2f0(sourceArray, "Src1");
    AddStringSlot_1427ee2f0(sourceArray, "Src2");

    shader->enabled = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ee2f0

// @f4 0x1427eee00
// BSImagespaceShaderHDRBlurX15_1024CS::BSImagespaceShaderHDRBlurX15_1024CS   bsimagespaceshaderblurcs.h:96
namespace f4m_1427eee10 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eee10 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427eee10
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eee10 vertexConstants; // 0x20
    ShaderNameArray_1427eee10 pixelConstants;  // 0x38
    ShaderNameArray_1427eee10 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_1024CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_1024CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_1024CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427eee10& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eee10*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430892b8[];
extern void* DAT_143089350[];
extern void* DAT_143089368[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_1024CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_1024CS* BSImagespaceShaderHDRBlurX15_1024CS_ctor(BSImagespaceShaderHDRBlurX15_1024CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_1024CS");
    shader->primaryVtable = DAT_1430892b8;
    shader->shaderVtable = DAT_143089350;
    shader->EffectVtable() = DAT_143089368;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427eee10& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray_1427eee10& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_1024CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427eee10& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eee10

// @f4 0x1427eefc0
// BSImagespaceShaderHDRBlurX15_320CS::BSImagespaceShaderHDRBlurX15_320CS   bsimagespaceshaderblurcs.h:34
namespace f4m_1427eefd0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eefd0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427eefd0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eefd0 vertexConstants; // 0x20
    ShaderNameArray_1427eefd0 pixelConstants;  // 0x38
    ShaderNameArray_1427eefd0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_320CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_320CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_320CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427eefd0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eefd0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088fe8[];
extern void* DAT_143089080[];
extern void* DAT_143089098[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_320CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_320CS* BSImagespaceShaderHDRBlurX15_320CS_ctor(BSImagespaceShaderHDRBlurX15_320CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_320CS");
    shader->primaryVtable = DAT_143088fe8;
    shader->shaderVtable = DAT_143089080;
    shader->EffectVtable() = DAT_143089098;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427eefd0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray_1427eefd0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_320CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427eefd0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eefd0

// @f4 0x1427f1090
// BSImagespaceShaderHDRDownSample4CS::BSImagespaceShaderHDRDownSample4CS   bsimagespaceshaderhdrcs.h:30
namespace f4m_1427f10a0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f10a0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f10a0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f10a0 vertexConstants; // 0x20
    ShaderNameArray_1427f10a0 pixelConstants;  // 0x38
    ShaderNameArray_1427f10a0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4CS@@6B@)
struct BSImagespaceShaderHDRDownSample4CS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f10a0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f10a0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e718[];
extern void* DAT_14308e7b0[];
extern void* DAT_14308e7c8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4CS* BSImagespaceShaderHDRDownSample4CS_ctor(BSImagespaceShaderHDRDownSample4CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4CS");
    shader->primaryVtable = DAT_14308e718;
    shader->shaderVtable = DAT_14308e7b0;
    shader->EffectVtable() = DAT_14308e7c8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f10a0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f10a0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4CS";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f10a0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    bindings.passFlags = 47;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f10a0

// @f4 0x1427f1290
// BSImagespaceShaderHDRDownSample4LightAdapt::BSImagespaceShaderHDRDownSample4LightAdapt   bsimagespaceshaderhdr.h:318
namespace f4m_1427f12a0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f12a0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f12a0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f12a0 vertexConstants; // 0x20
    ShaderNameArray_1427f12a0 pixelConstants;  // 0x38
    ShaderNameArray_1427f12a0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LightAdapt image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LightAdapt@@6B@)
struct BSImagespaceShaderHDRDownSample4LightAdapt
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f12a0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f12a0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e108[];
extern void* DAT_14308e1a0[];
extern void* DAT_14308e1b8[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LightAdapt shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LightAdapt* BSImagespaceShaderHDRDownSample4LightAdapt_ctor(BSImagespaceShaderHDRDownSample4LightAdapt* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LightAdapt");
    shader->primaryVtable = DAT_14308e108;
    shader->shaderVtable = DAT_14308e1a0;
    shader->EffectVtable() = DAT_14308e1b8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427f12a0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427f12a0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LightAdapt";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f12a0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f12a0

// @f4 0x1427f15b0
// BSImagespaceShaderHDRDownSample4LumCS::BSImagespaceShaderHDRDownSample4LumCS   bsimagespaceshaderhdrcs.h:61
namespace f4m_1427f15c0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f15c0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f15c0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f15c0 vertexConstants; // 0x20
    ShaderNameArray_1427f15c0 pixelConstants;  // 0x38
    ShaderNameArray_1427f15c0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample4LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f15c0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f15c0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e878[];
extern void* DAT_14308e910[];
extern void* DAT_14308e928[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LumCS* BSImagespaceShaderHDRDownSample4LumCS_ctor(BSImagespaceShaderHDRDownSample4LumCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LumCS");
    shader->primaryVtable = DAT_14308e878;
    shader->shaderVtable = DAT_14308e910;
    shader->EffectVtable() = DAT_14308e928;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f15c0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f15c0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f15c0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f15c0

// @f4 0x1427f17a0
// BSImagespaceShaderHDRDownSample4LumClamp::BSImagespaceShaderHDRDownSample4LumClamp   bsimagespaceshaderhdr.h:220
namespace f4m_1427f17b0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f17b0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f17b0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f17b0 vertexConstants; // 0x20
    ShaderNameArray_1427f17b0 pixelConstants;  // 0x38
    ShaderNameArray_1427f17b0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4LumClamp image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4LumClamp@@6B@)
struct BSImagespaceShaderHDRDownSample4LumClamp
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f17b0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f17b0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308de18[];
extern void* DAT_14308deb0[];
extern void* DAT_14308dec8[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4LumClamp shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4LumClamp* BSImagespaceShaderHDRDownSample4LumClamp_ctor(BSImagespaceShaderHDRDownSample4LumClamp* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4LumClamp");
    shader->primaryVtable = DAT_14308de18;
    shader->shaderVtable = DAT_14308deb0;
    shader->EffectVtable() = DAT_14308dec8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f17b0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f17b0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4LumClamp";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Param");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f17b0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f17b0

// @f4 0x1427f1a40
// BSImagespaceShaderHDRDownSample4RGB2Lum::BSImagespaceShaderHDRDownSample4RGB2Lum   bsimagespaceshaderhdr.h:124
namespace f4m_1427f1a50 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f1a50 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f1a50
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f1a50 vertexConstants; // 0x20
    ShaderNameArray_1427f1a50 pixelConstants;  // 0x38
    ShaderNameArray_1427f1a50 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4RGB2Lum image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4RGB2Lum@@6B@)
struct BSImagespaceShaderHDRDownSample4RGB2Lum
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f1a50& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f1a50*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308db58[];
extern void* DAT_14308dbf0[];
extern void* DAT_14308dc08[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4RGB2Lum shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4RGB2Lum* BSImagespaceShaderHDRDownSample4RGB2Lum_ctor(BSImagespaceShaderHDRDownSample4RGB2Lum* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4RGB2Lum");
    shader->primaryVtable = DAT_14308db58;
    shader->shaderVtable = DAT_14308dbf0;
    shader->EffectVtable() = DAT_14308dc08;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f1a50& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f1a50& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4RGB2Lum";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f1a50& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f1a50

// @f4 0x1427f1ce0
// BSImagespaceShaderHDRDownSample64RGB2LumCS::BSImagespaceShaderHDRDownSample64RGB2LumCS   bsimagespaceshaderhdrcs.h:123
namespace f4m_1427f1cf0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f1cf0 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f1cf0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f1cf0 vertexConstants; // 0x20
    ShaderNameArray_1427f1cf0 pixelConstants;  // 0x38
    ShaderNameArray_1427f1cf0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample64RGB2LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample64RGB2LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample64RGB2LumCS
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f1cf0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f1cf0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308eb38[];
extern void* DAT_14308ebd0[];
extern void* DAT_14308ebe8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample64RGB2LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample64RGB2LumCS* BSImagespaceShaderHDRDownSample64RGB2LumCS_ctor(BSImagespaceShaderHDRDownSample64RGB2LumCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample64RGB2LumCS");
    shader->primaryVtable = DAT_14308eb38;
    shader->shaderVtable = DAT_14308ebd0;
    shader->EffectVtable() = DAT_14308ebe8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f1cf0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f1cf0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample64RGB2LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f1cf0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f1cf0

// @f4 0x1427f3f80
// BSImagespaceShaderNonHDRBlur11::BSImagespaceShaderNonHDRBlur11   bsimagespaceshaderblur.h:471
namespace f4m_1427f3f90 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings
{
    bool initialized;                // 0x00
    const char* typeName;            // 0x08
    const char* entryName;           // 0x10
    uint32_t inputCount;             // 0x18
    uint8_t passFlags;               // 0x1c
    ShaderNameArray vertexConstants; // 0x20
    ShaderNameArray pixelConstants;  // 0x38
    ShaderNameArray textures;        // 0x50
};

struct PassArray;

// The non-HDR blur image space shader (eleven taps).
struct BSImagespaceShaderNonHDRBlur11
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings& Bindings()
    {
        return *reinterpret_cast<ShaderBindings*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088238[];
extern void* DAT_1430882d0[];
extern void* DAT_1430882e8[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the non-HDR blur image space shader: its vtables, its two
// passes, and the constant and texture names it binds.
BSImagespaceShaderNonHDRBlur11* BSImagespaceShaderNonHDRBlur11_ctor(BSImagespaceShaderNonHDRBlur11* shader)
{
    BSImagespaceShader_ctor(shader, "ISNonHDRBlur11");
    shader->primaryVtable = DAT_143088238;
    shader->shaderVtable = DAT_1430882d0;
    shader->EffectVtable() = DAT_1430882e8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur11";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427f3f90

// @f4 0x1427f51f0
// BSImagespaceShaderNonHDRBlur7::BSImagespaceShaderNonHDRBlur7   bsimagespaceshaderblur.h:393
namespace f4m_1427f5200 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f5200 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f5200
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f5200 vertexConstants; // 0x20
    ShaderNameArray_1427f5200 pixelConstants;  // 0x38
    ShaderNameArray_1427f5200 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur7@@6B@)
struct BSImagespaceShaderNonHDRBlur7
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f5200& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f5200*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087f98[];
extern void* DAT_143088030[];
extern void* DAT_143088048[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur7 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur7* BSImagespaceShaderNonHDRBlur7_ctor(BSImagespaceShaderNonHDRBlur7* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur7");
    shader->primaryVtable = DAT_143087f98;
    shader->shaderVtable = DAT_143088030;
    shader->EffectVtable() = DAT_143088048;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f5200& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray_1427f5200& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427f5200& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f5200

// @f4 0x1427f5510
// BSImagespaceShaderNonHDRBlur9::BSImagespaceShaderNonHDRBlur9   bsimagespaceshaderblur.h:431
namespace f4m_1427f5520 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f5520 : BSTArrayHeapAllocator
{
    BSTArrayBase items;              // 0x10

    // Makes room for at least desired names.
    void Reserve(uint32_t desired)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        BSTArrayBase_SetAllocSize(items, allocator, capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t slotIndex = items.AddUninitialized(allocator, capacity, sizeof(const char*));
        const char** slot;
        if (slotIndex != static_cast<uint32_t>(-1) && (slot = static_cast<const char**>(data) + slotIndex) != NULL)
            *slot = name;
    }
};

// Name, entry point and the resource arrays a shader pass binds.
struct ShaderBindings_1427f5520
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f5520 vertexConstants; // 0x20
    ShaderNameArray_1427f5520 pixelConstants;  // 0x38
    ShaderNameArray_1427f5520 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur9 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur9@@6B@)
struct BSImagespaceShaderNonHDRBlur9
{
    void** primaryVtable;            // 0x00
    void* renderState;               // 0x08
    void** shaderVtable;             // 0x10

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    PassArray& Passes()
    {
        return *reinterpret_cast<PassArray*>(reinterpret_cast<char*>(this) + 0x158);
    }

    ShaderBindings_1427f5520& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f5520*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430880e8[];
extern void* DAT_143088180[];
extern void* DAT_143088198[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur9 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur9* BSImagespaceShaderNonHDRBlur9_ctor(BSImagespaceShaderNonHDRBlur9* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur9");
    shader->primaryVtable = DAT_1430880e8;
    shader->shaderVtable = DAT_143088180;
    shader->EffectVtable() = DAT_143088198;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f5520& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray_1427f5520& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur9";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");
    constants.Append("BlurOffsets[7]");
    constants.Append("BlurOffsets[8]");

    ShaderNameArray_1427f5520& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f5520

// @f4 0x1427f58a0
// BSImagespaceShaderPipboyScreen::BSImagespaceShaderPipboyScreen   bsimagespaceshaderpipboyscreen.h:33
namespace f4m_1427f58b0 {
// The allocator callback value used by the engine's heap arrays.  src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_1430908d8[];
extern const unsigned char DAT_143090970[];
extern const unsigned char DAT_143090988[];
extern const char DAT_1430849dc[];  // "Color"
extern const char DAT_143086e30[];  // "TexelSize"
extern const char DAT_143086e44[];  // "Image"
extern const char DAT_143086e60[];  // "VScan"
extern const char DAT_1430909e8[];  // "ISPipboyScreen"
extern const char DAT_1430909f8[];  // "BSImagespaceShaderPipboyScreen"
extern const char DAT_143090a18[];  // "Params0"
extern const char DAT_143090a20[];  // "Params1"
extern const char DAT_143090a28[];  // "Scanlines"

// BSImagespaceShader::BSImagespaceShader  // src: PDB 1.10.155
void BSImagespaceShader_ctor(void* shader, const char* programName);
// NiTArray<ImageSpaceTexture*>::SetSize  // src: PDB 1.10.155
void NiTArray_SetSize(void* array, uint32_t count);
// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t allocSize, uint32_t newAllocSize, uint32_t itemSize);
// BSImagespaceShader::Initialize  // src: PDB 1.10.155
void BSImagespaceShader_Initialize(void* shader);

// The engine's dynamic array: allocator (buffer, capacity) then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class GameArray : public Allocator {
public:
    BSTArrayBase base;

    void SetAllocSize(uint32_t count) {
        BSTArrayBase_SetAllocSize(&base, BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, count, sizeof(T));
    }

    void Add(const char* name) {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(const char*));
        if (index != uint32_t(-1)) {
            const char** slot = reinterpret_cast<const char**>(this->data) + index;
            if (slot != nullptr) {
                *slot = name;
            }
        }
    }
};

// The Pip-Boy screen imagespace shader.  src: PDB 1.10.155
class BSImagespaceShaderPipboyScreen {
public:
    BSImagespaceShaderPipboyScreen();  // src: PC_PDB_2019 0x1427f58b0

    const unsigned char* niRefObjectVtable;
    unsigned char niRefObjectTail[8];
    const unsigned char* reloadShaderVtable;
    unsigned char reloadShaderTail[0x100];
    const unsigned char* imageSpaceEffectVtable;
    unsigned char imageSpaceEffectTail[0x38];
    unsigned char textures[0x70];
    const char* techniqueName;
    const char* fxFilename;
    uint32_t version;
    unsigned char minTempRegisters;
    unsigned char versionTail[0x1b];
    GameArray<const char*, BSTArrayHeapAllocator> pixelConstantNames;
    GameArray<const char*, BSTArrayHeapAllocator> textureNames;
    unsigned char tail[0x18];
};

BSImagespaceShaderPipboyScreen::BSImagespaceShaderPipboyScreen() {
    const char* programName = DAT_1430909e8;
    BSImagespaceShader_ctor(this, programName);

    niRefObjectVtable = DAT_1430908d8;
    reloadShaderVtable = DAT_143090970;
    imageSpaceEffectVtable = DAT_143090988;
    NiTArray_SetSize(textures, 4);

    uint32_t size = pixelConstantNames.base.size;
    fxFilename = programName;
    GameArray<const char*, BSTArrayHeapAllocator>* array = &pixelConstantNames;
    techniqueName = DAT_1430909f8;
    uint32_t capacity = pixelConstantNames.capacity;
    uint32_t newCapacity = size + 4;
    if (capacity > newCapacity) {
        newCapacity = capacity;
    }
    array->SetAllocSize(newCapacity);

    array->Add(DAT_143086e30);
    array->Add(DAT_143090a18);
    array->Add(DAT_143090a20);
    array->Add(DAT_1430849dc);

    array = &textureNames;
    array->Add(DAT_143086e44);
    array->Add(DAT_143090a28);
    array->Add(DAT_143086e60);

    minTempRegisters = 13;
    version = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f58b0

// @f4 0x1427f5ce0
// BSImagespaceShaderRadialBlurHigh::BSImagespaceShaderRadialBlurHigh   bsimagespaceshaderradialblur.h:88
namespace f4m_1427f5cf0 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_143086e3c[];
extern unsigned char DAT_143086e44[];
extern unsigned char DAT_14308f698[];
extern unsigned char DAT_14308f6c8[];
extern unsigned char DAT_14308f848[];
extern unsigned char DAT_14308f8e0[];
extern unsigned char DAT_14308f8f8[];
extern unsigned char DAT_14308f958[];
extern unsigned char DAT_14308f970[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void BSTArrayBase_SetAllocSize(__int64, __int64, int, int, int);
void NiTArray_SetSize(__int64, int);
void BSImagespaceShader_ctor(__int64, __int64);
void BSImagespaceShader_Initialize(__int64);

__int64 BSImagespaceShaderRadialBlurHigh_ctor(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr5;
    BSImagespaceShader_ctor(obj, (__int64)DAT_14308f958);
    __int64 value = obj + 344;
    *(__int64*)obj = (__int64)DAT_14308f848;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_14308f8e0;
    *(__int64*)((char*)obj + 0x118) = (__int64)DAT_14308f8f8;
    NiTArray_SetSize(value, 2);
    unsigned int value2 = *(int*)((char*)obj + 0x208);
    __int64 ptr = obj + 504;
    unsigned int value3 = value2 + 2;
    *(__int64*)((char*)obj + 0x1c8) = (__int64)DAT_14308f970;
    *(__int64*)((char*)obj + 0x1d0) = (__int64)DAT_14308f698;
    unsigned int value4 = *(int*)((char*)obj + 0x200);
    unsigned int value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = (__int64)&locals;
    __int64 value7 = ptr + 16;
    unsigned int value8 = value4 > value3 ? value4 : value3;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    BSTArrayBase_SetAllocSize(value7, value6, value5, value8, 8);
    unsigned int value9 = *(int*)((char*)ptr + 8);
    __int64 value10 = (__int64)&locals;
    __int64 value11 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value12 = BSTArrayBase_AddUninitialized(value11, value10, value9, 8);
    if (value12 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value12 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = (__int64)DAT_143086e3c;
        }
    }
    unsigned int value13 = *(int*)((char*)ptr + 8);
    __int64 value14 = (__int64)&locals;
    __int64 value15 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value16 = BSTArrayBase_AddUninitialized(value15, value14, value13, 8);
    if (value16 != -1) {
        ptr3 = *(__int64*)ptr + ((__int64)value16 << 3);
        if (ptr3 != 0) {
            *(__int64*)ptr3 = (__int64)DAT_14308f6c8;
        }
    }
    __int64 ptr4 = obj + 528;
    __int64 value17 = (__int64)&locals;
    unsigned int value18 = *(int*)((char*)ptr4 + 8);
    __int64 value19 = ptr4 + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr4;
    unsigned int value20 = BSTArrayBase_AddUninitialized(value19, value17, value18, 8);
    if (value20 != -1) {
        ptr5 = *(__int64*)ptr4 + ((__int64)value20 << 3);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = (__int64)DAT_143086e44;
        }
    }
    BSImagespaceShader_Initialize(obj);
    return obj;
}
}   // namespace f4m_1427f5cf0

// @f4 0x1427f5e90
// BSImagespaceShaderRadialBlurMedium::BSImagespaceShaderRadialBlurMedium   bsimagespaceshaderradialblur.h:61
namespace f4m_1427f5ea0 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_143086e3c[];
extern unsigned char DAT_143086e44[];
extern unsigned char DAT_14308f698[];
extern unsigned char DAT_14308f6c8[];
extern unsigned char DAT_14308f6e8[];
extern unsigned char DAT_14308f780[];
extern unsigned char DAT_14308f798[];
extern unsigned char DAT_14308f7f8[];
extern unsigned char DAT_14308f810[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void BSTArrayBase_SetAllocSize(__int64, __int64, int, int, int);
void NiTArray_SetSize(__int64, int);
void BSImagespaceShader_ctor(__int64, __int64);
void BSImagespaceShader_Initialize(__int64);

__int64 BSImagespaceShaderRadialBlurMedium_ctor(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr5;
    BSImagespaceShader_ctor(obj, (__int64)DAT_14308f7f8);
    __int64 value = obj + 344;
    *(__int64*)obj = (__int64)DAT_14308f6e8;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_14308f780;
    *(__int64*)((char*)obj + 0x118) = (__int64)DAT_14308f798;
    NiTArray_SetSize(value, 2);
    unsigned int value2 = *(int*)((char*)obj + 0x208);
    __int64 ptr = obj + 504;
    unsigned int value3 = value2 + 2;
    *(__int64*)((char*)obj + 0x1c8) = (__int64)DAT_14308f810;
    *(__int64*)((char*)obj + 0x1d0) = (__int64)DAT_14308f698;
    unsigned int value4 = *(int*)((char*)obj + 0x200);
    unsigned int value5 = *(int*)((char*)ptr + 8);
    __int64 value6 = (__int64)&locals;
    __int64 value7 = ptr + 16;
    unsigned int value8 = value4 > value3 ? value4 : value3;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    BSTArrayBase_SetAllocSize(value7, value6, value5, value8, 8);
    unsigned int value9 = *(int*)((char*)ptr + 8);
    __int64 value10 = (__int64)&locals;
    __int64 value11 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value12 = BSTArrayBase_AddUninitialized(value11, value10, value9, 8);
    if (value12 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value12 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = (__int64)DAT_143086e3c;
        }
    }
    unsigned int value13 = *(int*)((char*)ptr + 8);
    __int64 value14 = (__int64)&locals;
    __int64 value15 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value16 = BSTArrayBase_AddUninitialized(value15, value14, value13, 8);
    if (value16 != -1) {
        ptr3 = *(__int64*)ptr + ((__int64)value16 << 3);
        if (ptr3 != 0) {
            *(__int64*)ptr3 = (__int64)DAT_14308f6c8;
        }
    }
    __int64 ptr4 = obj + 528;
    __int64 value17 = (__int64)&locals;
    unsigned int value18 = *(int*)((char*)ptr4 + 8);
    __int64 value19 = ptr4 + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr4;
    unsigned int value20 = BSTArrayBase_AddUninitialized(value19, value17, value18, 8);
    if (value20 != -1) {
        ptr5 = *(__int64*)ptr4 + ((__int64)value20 << 3);
        if (ptr5 != 0) {
            *(__int64*)ptr5 = (__int64)DAT_143086e44;
        }
    }
    BSImagespaceShader_Initialize(obj);
    return obj;
}
}   // namespace f4m_1427f5ea0

// @f4 0x1427f6350
// BSImagespaceShaderRainSplashDraw::BSImagespaceShaderRainSplashDraw   bsimagespaceshaderrainsplash.h:118
namespace f4m_1427f6360 {
extern const char DAT_143095048[], DAT_143095058[], DAT_143095080[], DAT_143095090[], DAT_14309509c[], DAT_1430950a8[], DAT_143086e44[];

// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char shaderMetadata[4];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};



class BSImagespaceShaderRainSplashDraw : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderRainSplashDraw() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderRainSplashDraw::BSImagespaceShaderRainSplashDraw() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_143095048)
{
    NiTArray_SetSize(&vertexParameters, 2);
    NiTArray_SetSize(&pixelParameters, 2);
    pixelProgram = DAT_143095048;
    vertexProgram = DAT_143095058;
    ShaderParameterNames& pixelNames = pixelConstants;
    {
        uint32_t requested = pixelConstants.entries.size;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&pixelNames.allocator);
        const uint32_t capacity = pixelConstants.allocator.capacity;
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&pixelNames.entries, reserve, pixelNames.allocator.capacity, requested, sizeof(const char*));
    }
    ShaderParameterNames& vertexNames = vertexConstants;
    {
        uint32_t requested = vertexConstants.entries.size;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&vertexNames.allocator);
        const uint32_t capacity = vertexConstants.allocator.capacity;
        requested += 2;
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&vertexNames.entries, reserve, vertexNames.allocator.capacity, requested, sizeof(const char*));
    }
    vertexNames.Add(DAT_143095080);
    vertexNames.Add(DAT_143095090);
    vertexSamplers.Add(DAT_14309509c);
    vertexSamplers.Add(DAT_1430950a8);
    pixelSamplers.Add(DAT_143086e44);
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f6360

// @f4 0x1427f68f0
// BSImagespaceShaderSAOBlurH::BSImagespaceShaderSAOBlurH   bsimagespaceshadersaoblur.h:31
namespace f4m_1427f6900 {
struct StringArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct SubObject {
    uint64_t field_00;
};

struct ShaderObject {
    void* vtable;
    uint64_t field_08;
    void* vtable_10;
    uint8_t field_18[0x100];
    void* vtable_118;
    uint8_t field_120[0x38];
    SubObject field_158;
    uint8_t field_160[0x68];
    const char* name;
    const char* typeName;
    uint32_t mode;
    uint8_t kind;
    uint8_t field_1dd[0x1b];
    StringArray first;
    StringArray second;
};

extern char DAT_143092e78;
extern char DAT_143092f10;
extern char DAT_143092f28;

void BSImagespaceShader_ctor(ShaderObject* object, const char* name);
void NiTArray_SetSize(SubObject* object, int value);
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity, uint32_t minimum, uint32_t itemSize);
void BSImagespaceShader_Initialize(ShaderObject* object);

static inline void AppendString(StringArray* array, const char* text)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        const char** slot = static_cast<const char**>(array->allocator.data) + index;
        if (slot)
            *slot = text;
    }
}

static inline void Reserve(StringArray* array, uint32_t minimum)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    BSTArrayBase_SetAllocSize(&array->base, &functor, array->allocator.capacity, minimum, 8);
}

// Constructs an effect object: base constructor, vtables, names and two string arrays.
ShaderObject* BSImagespaceShaderSAOBlurH_ctor(ShaderObject* object)
{
    BSImagespaceShader_ctor(object, "ISSAOBlurH");
    object->vtable = &DAT_143092e78;
    object->vtable_10 = &DAT_143092f10;
    object->vtable_118 = &DAT_143092f28;
    NiTArray_SetSize(&object->field_158, 2);
    object->name = "BSImagespaceShaderSAOBlurH";
    object->typeName = "ISSAOBlur";
    uint32_t minimum = object->first.base.size + 1;
    if (object->first.allocator.capacity > minimum)
        minimum = object->first.allocator.capacity;
    Reserve(&object->first, minimum);

    AppendString(&object->first, "g_ScreenInfos");
    AppendString(&object->second, "source");
    object->kind = 4;
    object->mode = 1;
    BSImagespaceShader_Initialize(object);
    return object;
}
}   // namespace f4m_1427f6900

// @f4 0x1427f7cb0
// BSImagespaceShaderSAORawAOEditor::BSImagespaceShaderSAORawAOEditor   bsimagespaceshadersaorawaoeditor.h:33
namespace f4m_1427f7cc0 {
// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};

// src: RTTI vtables for BSImagespaceShaderSAORawAOEditor.
class BSImagespaceShaderSAORawAOEditor : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderSAORawAOEditor() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

extern const char DAT_143093b98[];
extern const char DAT_143093bb0[];
extern const char DAT_143092dd8[];
extern const char DAT_143092e08[];
extern const char DAT_143092e18[];
extern const char DAT_143092b38[];
extern const char DAT_143092e28[];
extern const char DAT_143092e40[];
extern const char DAT_143086e58[];

BSImagespaceShaderSAORawAOEditor::BSImagespaceShaderSAORawAOEditor() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_143093b98)
{
    NiTArray_SetSize(&parameters, 3);
    uint32_t requested = constants.entries.size;
    vertexProgram = DAT_143093bb0;
    ShaderParameterNames& names = constants;
    pixelProgram = DAT_143092dd8;
    const uint32_t capacity = constants.allocator.capacity;
    requested += 4;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(DAT_143092e08);
    names.Add(DAT_143092e18);
    names.Add(DAT_143092b38);
    names.Add(DAT_143092e28);
    samplers.Add(DAT_143092e40);
    samplers.Add(DAT_143086e58);
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f7cc0

// @f4 0x1427f8200
// BSImagespaceShaderSSLRPrepass::BSImagespaceShaderSSLRPrepass   bsimagespaceshadersslrprepass.h:64
namespace f4m_1427f8210 {
// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderSSLRPrepass : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderSSLRPrepass() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderSSLRPrepass::BSImagespaceShaderSSLRPrepass() throw()
    : BSImagespaceShader_FUN_1428c8150("ISSSLRPrepass")
{
    NiTArray_SetSize(&vertexParameters, 3);
    pixelProgram = "ISSSLRPrepass";
    vertexProgram = "BSImagespaceShaderSSLRPrepass";
    pixelSamplers.Add("DepthSampler");
    pixelSamplers.Add("NormalSampler");
    pixelSamplers.Add("SSRMaskR_CubeMapG_EnvMapScaleBSampler");
    ShaderParameterNames& names = pixelConstants;
    uint32_t requested = pixelConstants.entries.size;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("ViewportSize");
    names.Add("SSLRParams0");
    names.Add("SSLRParams1");
    shaderVariant = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f8210

// @f4 0x1427f8470
// BSImagespaceShaderSSLRRaytracing::BSImagespaceShaderSSLRRaytracing   bsimagespaceshadersslrraytracing.h:61
namespace f4m_1427f8480 {
// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderSSLRRaytracing : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderSSLRRaytracing() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

extern const char DAT_143093fc8[], DAT_143093fe0[];
extern const char DAT_143094008[], DAT_143094018[], DAT_143094028[], DAT_143094038[];
extern const char DAT_143093d50[], DAT_143094048[], DAT_143094058[];

BSImagespaceShaderSSLRRaytracing::BSImagespaceShaderSSLRRaytracing() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_143093fc8)
{
    NiTArray_SetSize(&vertexParameters, 4);
    pixelProgram = DAT_143093fc8;
    vertexProgram = DAT_143093fe0;
    pixelSamplers.Add(DAT_143094008);
    pixelSamplers.Add(DAT_143094018);
    pixelSamplers.Add(DAT_143094028);
    pixelSamplers.Add(DAT_143094038);
    ShaderParameterNames& names = pixelConstants;
    uint32_t requested = pixelConstants.entries.size;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(DAT_143093d50);
    names.Add(DAT_143094048);
    names.Add(DAT_143094058);
    shaderVariant = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f8480

// @f4 0x1427f8710
// BSImagespaceShaderSunbeams::BSImagespaceShaderSunbeams   bsimagespaceshadersunbeams.h:30
namespace f4m_1427f8720 {
// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x18];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters vertexParameters;
    ImageSpaceParameters pixelParameters;
    unsigned char parameterState[0x40];
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[3];
    ShaderParameterNames vertexConstants;
    ShaderParameterNames pixelConstants;
    ShaderParameterNames pixelSamplers;
    ShaderParameterNames vertexSamplers;
};




class BSImagespaceShaderSunbeams : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderSunbeams() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderSunbeams::BSImagespaceShaderSunbeams() throw()
    : BSImagespaceShader_FUN_1428c8150("ISSunbeams")
{
    NiTArray_SetSize(&vertexParameters, 3);
    uint32_t requested = pixelConstants.entries.size;
    pixelProgram = "ISSunbeams";
    ShaderParameterNames& names = pixelConstants;
    vertexProgram = "BSImagespaceShaderSunbeams";
    const uint32_t capacity = pixelConstants.allocator.capacity;
    requested += 1;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("SunParams");
    names.Add("GlareColor");
    pixelSamplers.Add("Image");
    pixelSamplers.Add("Normal");
    effectVariant = 5;
    shaderVariant = 0;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f8720

// @f4 0x1427f8980
// BSImagespaceShaderTemporalAA::BSImagespaceShaderTemporalAA   bsimagespaceshadertemporalaa.h:38
namespace f4m_1427f8990 {
// The shader class and secondary interfaces are named by RTTI.
class __declspec(novtable) NiRefObject {
public:
    virtual void ApplyShader();

private:
    void* identity;
};

class __declspec(novtable) BSReloadShaderI {
public:
    virtual void Reload();

private:
    unsigned char storage[0x100];
};

class __declspec(novtable) ImageSpaceEffect {
public:
    virtual void ApplyEffect();

private:
    unsigned char storage[0x38];
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t,
                   uint32_t, uint32_t) throw();

struct ShaderParameterNames {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Reserve(uint32_t capacity, uint32_t requested) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        uint32_t desiredCapacity = requested;
        if (capacity > requested)
            desiredCapacity = capacity;
        BSTArrayBase_SetAllocSize(&entries, allocate, capacity, desiredCapacity, sizeof(const char*));
    }

    void Add(const char* name) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(const char*));
        if (index == uint32_t(-1)) {
            return;
        }
        const char** slot = static_cast<const char**>(allocator.data) + index;
        if (slot) {
            *slot = name;
        }
    }
};

struct ImageSpaceParameters {
    unsigned char storage[0x70];
};

class __declspec(novtable) BSShader : public NiRefObject, public BSReloadShaderI {};

class __declspec(novtable) BSImagespaceShader_FUN_1428c8150 : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader_FUN_1428c8150(const char* name) throw();

protected:
    ImageSpaceParameters parameters;
    const char* vertexProgram;
    const char* pixelProgram;
    uint32_t shaderVariant;
    unsigned char effectVariant;
    unsigned char shaderMetadata[0x1b];
    ShaderParameterNames constants;
    ShaderParameterNames samplers;
};


// src: RTTI and the ISTemporalAA program name.
class BSImagespaceShaderTemporalAA : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderTemporalAA() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderTemporalAA::BSImagespaceShaderTemporalAA() throw()
    : BSImagespaceShader_FUN_1428c8150("ISTemporalAA")
{
    NiTArray_SetSize(&parameters, 7);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISTemporalAA";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderTemporalAA";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 7;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("InverseSize_MaxUV");
    names.Add("UVOffset_SampleWeight8_Zero");
    names.Add("SampleWeights0123");
    names.Add("SampleWeights4567");
    names.Add("LowFrequency_HighFrequency_Sharpen_Overlay");
    names.Add("PreviousInverseSize_PreviousMaxUV");
    samplers.Add("source");
    samplers.Add("accumulationBuffer");
    samplers.Add("motionBuffer");
    samplers.Add("depthBuffer");
    samplers.Add("effectMask");
    effectVariant = 4;
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f8990

// @f4 0x142805090
// BSImagespaceShaderVLSSliceScatterInterp::Render   bsimagespaceshadervls.h:717
namespace f4m_1428050a0 {
// src: PC_PDB_2019 0x1428050a0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint8_t BSGraphics_gRenderer[];
bool BSBatchRenderer_RenderPassImmediately(uint8_t*, uint32_t, bool);
void BSGraphics_Renderer_SetClearColor(uint8_t*, float, float, float, float);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(uint8_t*, int32_t, int32_t, int32_t, bool);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(uint8_t*);
void BSRenderPass_ctor(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint32_t, uint8_t, uint8_t*);
void BSRenderPass_dtor(uint8_t*);

void BSImagespaceShaderVLSSliceScatterInterp_Render(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t l68[12];
    uint64_t v0;
    uint64_t v1;
    uint32_t t0;
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics_gRenderTargetManager, 0, (int32_t)3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics_gRenderTargetManager);
    if ((BSGraphics_pCurContext != (uint64_t)0)) {
        v0 = (BSGraphics_pCurContext + (uint64_t)0x1b70);
    } else {
        v0 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0xa8) = 0;
    }
    if ((BSGraphics_pCurContext != (uint64_t)0)) {
        v1 = (BSGraphics_pCurContext + (uint64_t)0x1b70);
    } else {
        v1 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) == 0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) != 0xff)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
            *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4) = 0xff;
        }
    } else {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 4);
        t0 = *(uint32_t*)((uint8_t*)(uint8_t*)v1);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xac) = 0;
        ((uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xb4))[0] = 0xff;
    }
    BSRenderPass_ctor(((uint8_t*)l68), (self - 0x118), 0, a1, 0, (uint8_t)0x0, 0);
    BSBatchRenderer_RenderPassImmediately(((uint8_t*)l68), 0, false);
    BSRenderPass_dtor(((uint8_t*)l68));
}
}   // namespace f4m_1428050a0

// @f4 0x1428051d0
// BSImagespaceShaderVLSSliceScatterRay::Render   bsimagespaceshadervls.h:625
namespace f4m_1428051e0 {
// The per-thread render context type the unit already declares.
struct RenderContext_142808cd0;

// The renderer's cached pipeline state: which parts are dirty and which
// resources the last pass left bound.
struct ShadowState_1428051e0
{
    uint32_t dirtyFlags;        // 0x000
    uint32_t unk004[4];         // 0x004
    uint32_t unk014;            // 0x014
    uint32_t unk018[4];         // 0x018
    uint8_t unk028;             // 0x028
    uint8_t unk029[0x7f];       // 0x029
    uint32_t unk0a8;            // 0x0a8
    uint32_t unk0ac;            // 0x0ac
    uint32_t unk0b0;            // 0x0b0
    uint32_t unk0b4;            // 0x0b4
    uint32_t unk0b8[0xcc];      // 0x0b8
    void* unk3e8;               // 0x3e8
    void* unk3f0;               // 0x3f0
};

// Per-context renderer data; the shadow state sits 0x1b70 bytes in.
struct Context_1428051e0
{
    uint8_t unk0000[0x1b70];
    ShadowState_1428051e0 shadowState;   // 0x1b70
};

// A scoped render pass set up on the stack.
struct RenderPass_1428051e0
{
    uint64_t unk00;             // 0x00
    uint64_t unk08;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint32_t unk48;             // 0x48
    uint32_t unk4c;             // 0x4c
    uint8_t unk50;              // 0x50
    uint8_t unk51[0x0f];        // 0x51
};

extern uint8_t BSGraphics_gRenderer;
extern uint8_t BSGraphics_gRenderTargetManager;
extern RenderContext_142808cd0* BSGraphics_pDefaultContext;
extern __declspec(thread) RenderContext_142808cd0* BSGraphics_pCurContext;

void BSGraphics_Renderer_SetClearColor(void* lock, float first, float second, float third, float fourth);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* bindings, int index, int slot, int flags, bool apply);
void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void* bindings);
uint32_t BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(void* bindings);
void BSGraphics_RenderTargetManager_SetTextureDepth(void* bindings, int index, uint32_t value);
void BSRenderPass_ctor(RenderPass_1428051e0* pass, void* shader, void* geometry, void* depth,
                   int flags, bool lights, void* alphaProperty);
void BSBatchRenderer_RenderPassImmediately(RenderPass_1428051e0* pass, uint32_t target, uint32_t flags);
void BSRenderPass_dtor(RenderPass_1428051e0* pass);

static inline ShadowState_1428051e0* GetShadowState()
{
    Context_1428051e0* context = reinterpret_cast<Context_1428051e0*>(BSGraphics_pCurContext);
    return context != NULL ? &context->shadowState
                           : &reinterpret_cast<Context_1428051e0*>(BSGraphics_pDefaultContext)->shadowState;
}

static inline void SetShadowStateA8(uint32_t value)
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk0a8 != value)
    {
        state->dirtyFlags |= 4;
        state->unk0a8 = value;
    }
}

// Sets the two rasterizer values the pass needs together.
static inline void SetShadowStateACB4()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk0ac != 12 || state->unk0b4 != 255)
    {
        state->dirtyFlags |= 4;
        state->unk0ac = 12;
        state->unk0b4 = 255;
    }
}

// Releases the first resource the previous pass left bound.
static inline void ClearShadowState3E8()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk3e8 != NULL)
    {
        state->unk014 |= 2;
        state->dirtyFlags |= 1;
        state->unk3e8 = NULL;
        state->unk028 = 0;
    }
}

// Releases the second resource the previous pass left bound.
static inline void ClearShadowState3F0()
{
    ShadowState_1428051e0* state = GetShadowState();
    if (state->unk3f0 != NULL)
    {
        state->unk014 |= 4;
        state->dirtyFlags |= 1;
        state->unk3f0 = NULL;
        state->unk028 = 0;
    }
}

// Sets up and runs the slice-scatter ray imagespace pass (RTTI: slot 1 of
// BSImagespaceShaderVLSSliceScatterRay): the shader state, the two bound
// resources and the pass's own targets.
void BSImagespaceShaderVLSSliceScatterRay_Render(uint8_t* owner, void* geometry)
{
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 9, 3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

    SetShadowStateA8(0);
    SetShadowStateACB4();

    const uint32_t value = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    BSGraphics_RenderTargetManager_SetTextureDepth(&BSGraphics_gRenderTargetManager, 1, value);
    BSGraphics_RenderTargetManager_SetTextureDepth(&BSGraphics_gRenderTargetManager, 2, 1);

    RenderPass_1428051e0 pass;
    BSRenderPass_ctor(&pass, owner - 0x118, 0, geometry, 0, false, 0);
    BSBatchRenderer_RenderPassImmediately(&pass, 0, 0);

    ClearShadowState3E8();
    ClearShadowState3F0();

    BSRenderPass_dtor(&pass);
}
}   // namespace f4m_1428051e0

// @f4 0x1428053e0
// BSImagespaceShaderVLSSliceStencil::Render   bsimagespaceshadervls.h:303
namespace f4m_1428053f0 {
class BSBatchRenderer;
class BSImagespaceShaderVLSSliceStencil;
class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics {
class RenderTargetManager;
class Renderer;
enum SetRenderTargetMode {};
}
namespace BSGraphics {
class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int, int, BSGraphics::SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, BSGraphics::SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
};
class Renderer {
public:
    void SetClearColor(float, float, float, float);
    void SetClearStencil(unsigned int);
};
}
class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
};
class BSImagespaceShaderVLSSliceStencil {
public:
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal);
};

extern uint8_t BSGraphics_gRenderTargetManager;
extern int64_t BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderer;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

uint8_t BSRenderPass_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);
void BSRenderPass_dtor(uint8_t *);

// src: PC_PDB_2019 0x1428053f0
void BSImagespaceShaderVLSSliceStencil::Render(BSTriShape * apGeometry, ImageSpaceEffectParam * __formal)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeometry;
    uint8_t * a2 = (uint8_t *)__formal;
    int64_t v2;
    uint8_t s68[96];

    ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetClearStencil(0);
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentRenderTarget(0, -1, (BSGraphics::SetRenderTargetMode)(3));
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentDepthStencilTarget(9, (BSGraphics::SetRenderTargetMode)(2), 0, false);
        v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    if (*(int *)(v2 + 0xa8) != 0) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xa8) = 0;
    }
    v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    if ((*(int *)(v2 + 0xac) != 1) || (*(int *)(v2 + 0xb4) != 0xff)) {
        *(uint32_t *)(v2) = *(uint32_t *)(v2) | 4;
        *(uint32_t *)(v2 + 0xac) = 1;
        *(uint32_t *)(v2 + 0xb4) = 0xff;
    }
    ((BSGraphics::RenderTargetManager *)((uint8_t *)&BSGraphics_gRenderTargetManager))->SetCurrentViewportDefault();
    v2 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    *(uint32_t *)(v2) = *(uint32_t *)(v2) | 2;
    *(uint64_t *)(v2 + 0x90) = 0;
    *(uint32_t *)(v2 + 0x98) = 0x43000000;
    *(uint64_t *)(v2 + 0x9c) = 0x44000000;
    *(uint32_t *)(v2 + 0xa4) = 0x3f800000;
    BSRenderPass_ctor(s68,(uint8_t *)(self + -0x118),(uint8_t *)0x0,(uint8_t *)a1,0, '\0',(uint8_t **)0x0);
    BSBatchRenderer::RenderPassImmediately((BSRenderPass *)(s68), 0, false);
    BSRenderPass_dtor(s68);
    return;
}
}   // namespace f4m_1428053f0

// @f4 0x1428055a0
// BSImagespaceShaderCopyShadowMapToArray::RestoreGeometry   bsimagespaceshadercopy.h:461
namespace f4m_1428055b0 {
class BSImagespaceShaderCopyShadowMapToArray;

void BSImagespaceShaderCopyShadowMapToArray_RestoreGeometry(BSImagespaceShaderCopyShadowMapToArray*)
{
}
}   // namespace f4m_1428055b0

// @f4 0x1428055b0
// BSImagespaceShaderCopyStencil::RestoreGeometry   bsimagespaceshadercopy.h:303
namespace f4m_1428055c0 {
class BSImagespaceShaderCopyStencil;

void BSImagespaceShaderCopyStencil_RestoreGeometry(BSImagespaceShaderCopyStencil*)
{
}
}   // namespace f4m_1428055c0

// @f4 0x1428055c0
// BSImagespaceShaderCopyWaterMask::RestoreGeometry   bsimagespaceshadercopy.h:381
namespace f4m_1428055d0 {
class BSImagespaceShaderCopyWaterMask;

void BSImagespaceShaderCopyWaterMask_RestoreGeometry(BSImagespaceShaderCopyWaterMask*)
{
}
}   // namespace f4m_1428055d0

// @f4 0x1428055d0
// BSImagespaceShaderDownsampleDepth::RestoreGeometry   bsimagespaceshadercopy.h:241
namespace f4m_1428055e0 {
class BSImagespaceShaderDownsampleDepth;

void BSImagespaceShaderDownsampleDepth_RestoreGeometry(BSImagespaceShaderDownsampleDepth*)
{
}
}   // namespace f4m_1428055e0

// @f4 0x1428055e0
// BSImagespaceShaderSSLRBlurH::RestoreGeometry   bsimagespaceshadersslrblur.h:118
namespace f4m_1428055f0 {
class BSImagespaceShaderSSLRBlurH;

void BSImagespaceShaderSSLRBlurH_RestoreGeometry(BSImagespaceShaderSSLRBlurH*)
{
}
}   // namespace f4m_1428055f0

// @f4 0x1428055f0
// BSImagespaceShaderSSLRBlurV::RestoreGeometry   bsimagespaceshadersslrblur.h:197
namespace f4m_142805600 {
class BSImagespaceShaderSSLRBlurV;

void BSImagespaceShaderSSLRBlurV_RestoreGeometry(BSImagespaceShaderSSLRBlurV*)
{
}
}   // namespace f4m_142805600

// @f4 0x142805600
// BSImagespaceShaderSSLRPrepass::RestoreGeometry   bsimagespaceshadersslrprepass.h:172
namespace f4m_142805610 {
class BSImagespaceShaderSSLRPrepass;

void BSImagespaceShaderSSLRPrepass_RestoreGeometry(BSImagespaceShaderSSLRPrepass*)
{
}
}   // namespace f4m_142805610

// @f4 0x142805610
// BSImagespaceShaderSSLRRaytracing::RestoreGeometry   bsimagespaceshadersslrraytracing.h:168
namespace f4m_142805620 {
class BSImagespaceShaderSSLRRaytracing;

void BSImagespaceShaderSSLRRaytracing_RestoreGeometry(BSImagespaceShaderSSLRRaytracing*)
{
}
}   // namespace f4m_142805620

// @f4 0x142805620
// BSImagespaceShaderVLSScatterAccum::RestoreGeometry   bsimagespaceshadervls.h:1118
namespace f4m_142805630 {
class BSImagespaceShaderVLSScatterAccum;

void BSImagespaceShaderVLSScatterAccum_RestoreGeometry(BSImagespaceShaderVLSScatterAccum*)
{
}
}   // namespace f4m_142805630

// @f4 0x142805630
// BSImagespaceShaderVLSSliceCoord::RestoreGeometry   bsimagespaceshadervls.h:127
namespace f4m_142805640 {
class BSImagespaceShaderVLSSliceCoord;

void BSImagespaceShaderVLSSliceCoord_RestoreGeometry(BSImagespaceShaderVLSSliceCoord*)
{
}
}   // namespace f4m_142805640

// @f4 0x142805640
// BSImagespaceShaderVLSSliceInterp::RestoreGeometry   bsimagespaceshadervls.h:230
namespace f4m_142805650 {
class BSImagespaceShaderVLSSliceInterp;

void BSImagespaceShaderVLSSliceInterp_RestoreGeometry(BSImagespaceShaderVLSSliceInterp*)
{
}
}   // namespace f4m_142805650

// @f4 0x142805650
// BSImagespaceShaderVLSSliceScatterInterp::RestoreGeometry   bsimagespaceshadervls.h:714
namespace f4m_142805660 {
class BSImagespaceShaderVLSSliceScatterInterp;

void BSImagespaceShaderVLSSliceScatterInterp_RestoreGeometry(BSImagespaceShaderVLSSliceScatterInterp*)
{
}
}   // namespace f4m_142805660

// @f4 0x142805660
// BSImagespaceShaderVLSSliceScatterRay::RestoreGeometry   bsimagespaceshadervls.h:622
namespace f4m_142805670 {
class BSImagespaceShaderVLSSliceScatterRay;

void BSImagespaceShaderVLSSliceScatterRay_RestoreGeometry(BSImagespaceShaderVLSSliceScatterRay*)
{
}
}   // namespace f4m_142805670

// @f4 0x142805670
// BSImagespaceShaderVLSSliceStencil::RestoreGeometry   bsimagespaceshadervls.h:300
namespace f4m_142805680 {
class BSImagespaceShaderVLSSliceStencil;

void BSImagespaceShaderVLSSliceStencil_RestoreGeometry(BSImagespaceShaderVLSSliceStencil*)
{
}
}   // namespace f4m_142805680

// @f4 0x142805680
// ImageSpaceEffect::RestoreRenderStates   imagespaceeffect.h:187
namespace f4m_142805690 {
class BSImagespaceShaderVatsTargetDebug;

bool ImageSpaceEffect_RestoreRenderStates(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace f4m_142805690

// @f4 0x142805690
// BSImagespaceShaderCopyShadowMapToArray::RestoreTechnique   bsimagespaceshadercopy.h:450
namespace f4m_1428056a0 {
struct ShadowMapShaderState_1428056a0 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext_1428056a0 {
    char unknown[0x1b70];
    ShadowMapShaderState_1428056a0 state;
};

extern __declspec(thread) ShadowMapShaderContext_1428056a0* BSGraphics_pCurContext;
extern ShadowMapShaderContext_1428056a0* BSGraphics_pDefaultContext;

struct BSImagespaceShaderCopyShadowMapToArray {
    void BSImagespaceShaderCopyShadowMapToArray_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderCopyShadowMapToArray* shader);

void BSImagespaceShaderCopyShadowMapToArray::BSImagespaceShaderCopyShadowMapToArray_RestoreTechnique()
{
    ShadowMapShaderContext_1428056a0* context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0xff);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_1428056a0

// @f4 0x142805730
// BSImagespaceShaderCopyStencil::RestoreTechnique   bsimagespaceshadercopy.h:292
namespace f4m_142805740 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ShadowMapShaderState_1428056a0 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;

    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            dirtyFlags |= 4;
            arrayMode = mode;
            arraySlice = slice;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct ShadowMapShaderContext_1428056a0 {
    char unknown[0x1b70];
    ShadowMapShaderState_1428056a0 state;
};

extern __declspec(thread) ShadowMapShaderContext_1428056a0* BSGraphics_pCurContext;
extern ShadowMapShaderContext_1428056a0* BSGraphics_pDefaultContext;

struct BSImagespaceShaderCopyShadowMapToArray {
    void BSImagespaceShaderCopyStencil_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderCopyShadowMapToArray* shader);

// BSImagespaceShaderCopyStencil::RestoreTechnique in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void BSImagespaceShaderCopyShadowMapToArray::BSImagespaceShaderCopyStencil_RestoreTechnique()
{
    ShadowMapShaderContext_1428056a0* context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShadowMapShaderState_1428056a0& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0xff);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142805740

// @f4 0x1428057d0
// BSImagespaceShaderCopyWaterMask::RestoreTechnique   bsimagespaceshadercopy.h:370
namespace f4m_1428057e0 {
extern "C" __declspec(thread) void* BSGraphics_pCurContext;   // the thread's render context (TLS + 0xb20)
extern "C" char* BSGraphics_pDefaultContext;                       // the main-thread fallback

// The render-context flags the technique touches.  src: reasoned
struct RenderFlags
{
    uint32_t m_u0000;   // 0x000
    char m_pad004[0xa4];
    uint32_t m_u00a8;   // 0x0a8
    uint32_t m_u00ac;   // 0x0ac
    uint32_t m_u00b0;   // 0x0b0
    uint32_t m_u00b4;   // 0x0b4
};

inline RenderFlags* GetRenderFlags()
{
    void* pContext = BSGraphics_pCurContext;
    if (pContext != NULL)
        return (RenderFlags*)((char*)pContext + 0x1b70);
    return (RenderFlags*)(BSGraphics_pDefaultContext + 0x1b70);
}

class BSShader
{
public:
    virtual ~BSShader() {}

protected:
    void EndTechnique() const;
};

class BSImagespaceShaderCopyWaterMask : public BSShader
{
public:
    virtual void RestoreTechnique(unsigned int auiFormal);
};

// src: PC_PDB_2019 0x1428057e0
void BSImagespaceShaderCopyWaterMask::RestoreTechnique(unsigned int)
{
    RenderFlags* pFlags = GetRenderFlags();
    if (pFlags->m_u00a8 != 3)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00a8 = 3;
    }

    pFlags = GetRenderFlags();
    if (pFlags->m_u00ac != 0 || pFlags->m_u00b4 != 0xff)
    {
        pFlags->m_u0000 |= 4;
        pFlags->m_u00ac = 0;
        pFlags->m_u00b4 = 0xff;
    }

    BSShader::EndTechnique();
}
}   // namespace f4m_1428057e0

// @f4 0x142805870
// BSImagespaceShaderDownsampleDepth::RestoreTechnique   bsimagespaceshadercopy.h:230
namespace f4m_142805880 {
struct ShaderState {
    unsigned int dirtyFlags;
    char reserved04[0xA4];
    unsigned int blendMode;
    char reservedAC[0x24];
    unsigned int samplerMode;
};

struct ShaderContext {
    char reserved[0x1B70];
    ShaderState state;
};

struct BSImagespaceShaderDownsampleDepth;
extern __declspec(thread) ShaderContext* BSGraphics_pCurContext;
extern ShaderContext* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(BSImagespaceShaderDownsampleDepth* shader);

inline ShaderState& GetShaderState() {
    ShaderContext* context = BSGraphics_pCurContext;
    if (context) {
        return context->state;
    }
    return BSGraphics_pDefaultContext->state;
}

void BSImagespaceShaderDownsampleDepth_RestoreTechnique(BSImagespaceShaderDownsampleDepth* shader) {
    ShaderState& samplerState = GetShaderState();
    if (samplerState.samplerMode != 1) {
        samplerState.dirtyFlags |= 0x10;
        samplerState.samplerMode = 1;
    }

    ShaderState& blendState = GetShaderState();
    if (blendState.blendMode != 3) {
        blendState.dirtyFlags |= 4;
        blendState.blendMode = 3;
    }
    BSShader_EndTechnique(shader);
}
}   // namespace f4m_142805880

// @f4 0x142805900
// BSImagespaceShaderSSLRBlurH::RestoreTechnique   bsimagespaceshadersslrblur.h:106
namespace f4m_142805910 {
struct ShaderRenderState_142805910 {
    uint32_t dirtyFlags;
    char pad04[0xa4];
    int blendMode;          // 0xa8
    char pad_ac[0x24];
    int depthMode;          // 0xd0
};

struct RendererData_142805910 {
    char pad[0x1b70];
    ShaderRenderState_142805910 state;
};

extern __declspec(thread) RendererData_142805910* BSGraphics_pCurContext;
extern RendererData_142805910* BSGraphics_pDefaultContext;

class BSShader {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void RestoreTechnique(uint32_t);
protected:
    void EndTechnique() const throw();
};

class BSImagespaceShaderSSLRBlurH : public BSShader {
public:
    virtual void RestoreTechnique(uint32_t);
};

static inline ShaderRenderState_142805910& GetState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142805910
void BSImagespaceShaderSSLRBlurH::RestoreTechnique(uint32_t)
{
    EndTechnique();
    ShaderRenderState_142805910& a = GetState();
    if (a.depthMode != 1) {
        a.dirtyFlags |= 0x10;
        a.depthMode = 1;
    }
    ShaderRenderState_142805910& b = GetState();
    if (b.blendMode != 3) {
        b.dirtyFlags |= 4;
        b.blendMode = 3;
    }
}
}   // namespace f4m_142805910

// @f4 0x1428059a0
// BSImagespaceShaderSSLRBlurV::RestoreTechnique   bsimagespaceshadersslrblur.h:185
namespace f4m_1428059b0 {
struct RenderState_1428059b0 {
    uint32_t dirty;             // 0x00
    char pad04[0xa8 - 4];
    uint32_t value_a8;          // 0xa8
    char pada[0xd0 - 0xac];
    uint32_t value_d0;          // 0xd0
};

struct Context_1428059b0 {
    char pad[0x1b70];
    RenderState_1428059b0 state;
};

extern __declspec(thread) Context_1428059b0* BSGraphics_pCurContext;
extern Context_1428059b0* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(void* self);

void BSImagespaceShaderSSLRBlurV_RestoreTechnique(void* self)
{
    BSShader_EndTechnique(self);
    RenderState_1428059b0& a = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (a.value_d0 != 1) {
        a.dirty |= 0x10;
        a.value_d0 = 1;
    }
    RenderState_1428059b0& b = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (b.value_a8 != 3) {
        b.dirty |= 4;
        b.value_a8 = 3;
    }
}
}   // namespace f4m_1428059b0

// @f4 0x142805a40
// BSImagespaceShaderSSLRPrepass::RestoreTechnique   bsimagespaceshadersslrprepass.h:160
namespace f4m_142805a50 {
struct ShaderState_142805a50 {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    uint32_t arrayMode;
    char unknown1[4];
    uint32_t arraySlice;
    char unknown2[0x18];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }
    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
    void SetArrayMode(uint32_t mode, uint32_t slice)
    {
        if (arrayMode != mode || arraySlice != slice) {
            arrayMode = mode;
            arraySlice = slice;
            dirtyFlags |= 4;
        }
    }
};

struct ShaderContext_142805a50 {
    char unknown[0x1b70];
    ShaderState_142805a50 state;
};

extern __declspec(thread) ShaderContext_142805a50* BSGraphics_pCurContext;
extern ShaderContext_142805a50* BSGraphics_pDefaultContext;

struct BSImagespaceShaderSSLRPrepass {
    void BSImagespaceShaderSSLRPrepass_RestoreTechnique();
};

void BSShader_EndTechnique(BSImagespaceShaderSSLRPrepass* shader);

void BSImagespaceShaderSSLRPrepass::BSImagespaceShaderSSLRPrepass_RestoreTechnique()
{
    ShaderContext_142805a50* context = BSGraphics_pCurContext;
    ShaderState_142805a50& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(1);

    context = BSGraphics_pCurContext;
    ShaderState_142805a50& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    context = BSGraphics_pCurContext;
    ShaderState_142805a50& arrayState = context ? context->state : BSGraphics_pDefaultContext->state;
    arrayState.SetArrayMode(0, 0);
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142805a50

// @f4 0x142805b10
// BSImagespaceShaderSSLRRaytracing::RestoreTechnique   bsimagespaceshadersslrraytracing.h:156
namespace f4m_142805b20 {
extern __declspec(thread) char* BSGraphics_pCurContext;

struct State_142805b20
{
    uint32_t dirty;         // 0x00
    char pad04[0x10];
    uint32_t dirty2;        // 0x14
    char pad18[0x10];
    uint8_t enabled;        // 0x28
    char pad29[0x7f];
    uint32_t mode;          // 0xa8
    char pad_ac[0x24];
    uint32_t sampler;       // 0xd0
    char pad_d4[0x30c];
    void* target;           // 0x3e0
};

extern char* BSGraphics_pDefaultContext;

void BSShader_EndTechnique(void* self);

struct Owner_142805b20
{
    void BSImagespaceShaderSSLRRaytracing_RestoreTechnique();
};

void Owner_142805b20::BSImagespaceShaderSSLRRaytracing_RestoreTechnique()
{
    char* ctx = BSGraphics_pCurContext;
    State_142805b20* s = (State_142805b20*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->target) {
        s->dirty2 |= 1;
        s->dirty |= 1;
        s->target = 0;
        s->enabled = 0;
    }
    ctx = BSGraphics_pCurContext;
    s = (State_142805b20*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->sampler != 1) {
        s->dirty |= 0x10;
        s->sampler = 1;
    }
    ctx = BSGraphics_pCurContext;
    s = (State_142805b20*)(ctx ? ctx + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70);
    if (s->mode != 3) {
        s->dirty |= 4;
        s->mode = 3;
    }
    BSShader_EndTechnique(this);
}
}   // namespace f4m_142805b20

// @f4 0x142805be0
// ImageSpaceEffect::ReturnTextures   imagespaceeffect.h:60
namespace f4m_142805bf0 {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_ReturnTextures(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142805bf0

// @f4 0x142805bf0
// BSGraphics::ShaderMacro::Set   bsgraphicstypes.h:665
namespace f4m_142805c00 {
struct Object_142805c00
{
    void BSGraphics_ShaderMacro_Set(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_142805c00::BSGraphics_ShaderMacro_Set(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_142805c00

// @f4 0x142805c00
// BSTArray<char const *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142805c10 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142805c10

// @f4 0x142805ce0
// ImageSpaceEffect::SetRenderStates   imagespaceeffect.h:186
namespace f4m_142805cf0 {
class BSImagespaceShaderVatsTargetDebug;

bool ImageSpaceEffect_SetRenderStates(const BSImagespaceShaderVatsTargetDebug*)
{
    return false;
}
}   // namespace f4m_142805cf0

// @f4 0x142805cf0
// NiTArray<ImageSpaceTexture *,NiTMallocInterface<ImageSpaceTexture *> >::SetSize   nitarray.inl:77
namespace f4m_142805d00 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree(oldData);
}
}   // namespace f4m_142805d00

// @f4 0x142805de0
// BSGraphics::Renderer::SetTexture   bsgraphicsrenderer.inl:1001
namespace f4m_142805df0 {
struct RenderState {
    uint32_t dirty;
    unsigned char gap04[0x10];
    uint32_t dirtyResources;
    uint32_t dirtySamplers;
    unsigned char gap1c[0x344];
    uint32_t samplerFilter[2];

    void SetSamplerFilter(unsigned slot, unsigned filter) {
        if (samplerFilter[slot] != filter) {
            samplerFilter[slot] = filter;
            dirtySamplers |= 1u << slot;
        }
    }
};

struct RenderContext {
    unsigned char context[0x1b70];
    RenderState state;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;



void BSGraphics_Renderer_SetTexture(void* self, unsigned slot, unsigned mode);
void BSGraphics_Renderer_SetTexture_2(void* self, unsigned slot, unsigned mode, unsigned filter) {
    BSGraphics_Renderer_SetTexture(self, slot, mode);
    RenderContext* local = BSGraphics_pCurContext;
    RenderState& state = local ? local->state : BSGraphics_pDefaultContext->state;
    state.SetSamplerFilter(slot, filter);
}
}   // namespace f4m_142805df0

// @f4 0x142805e80
// ImageSpaceEffect::Setup   imagespaceeffect.h:57
namespace f4m_142805e90 {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_Setup(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142805e90

// @f4 0x142805e90
// BSImagespaceShaderCopyShadowMapToArray::SetupGeometry   bsimagespaceshadercopy.h:457
namespace f4m_142805ea0 {
class BSImagespaceShaderCopyShadowMapToArray;

void BSImagespaceShaderCopyShadowMapToArray_SetupGeometry(BSImagespaceShaderCopyShadowMapToArray*)
{
}
}   // namespace f4m_142805ea0

// @f4 0x142805ea0
// BSImagespaceShaderCopyStencil::SetupGeometry   bsimagespaceshadercopy.h:299
namespace f4m_142805eb0 {
class BSImagespaceShaderCopyStencil;

void BSImagespaceShaderCopyStencil_SetupGeometry(BSImagespaceShaderCopyStencil*)
{
}
}   // namespace f4m_142805eb0

// @f4 0x142805eb0
// BSImagespaceShaderCopyWaterMask::SetupGeometry   bsimagespaceshadercopy.h:377
namespace f4m_142805ec0 {
class BSImagespaceShaderCopyWaterMask;

void BSImagespaceShaderCopyWaterMask_SetupGeometry(BSImagespaceShaderCopyWaterMask*)
{
}
}   // namespace f4m_142805ec0

// @f4 0x142805ec0
// BSImagespaceShaderDownsampleDepth::SetupGeometry   bsimagespaceshadercopy.h:237
namespace f4m_142805ed0 {
class BSImagespaceShaderDownsampleDepth;

void BSImagespaceShaderDownsampleDepth_SetupGeometry(BSImagespaceShaderDownsampleDepth*)
{
}
}   // namespace f4m_142805ed0

// @f4 0x142805ed0
// BSImagespaceShaderGammaCorrectLUT::SetupGeometry   bsimagespaceshadergammacorrect.h:151
namespace f4m_142805ee0 {
struct ImageResource;
struct TextureView;
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct LutInputs {
    TextureBinding* GetTexture(uint32_t index)
    {
        const size_t textureOffset = 0x50;
        return RenderField<TextureBinding*>(this, textureOffset + index * sizeof(TextureBinding*));
    }

    const Float4& GetBlendWeights()
    {
        const size_t weightOffset = 0x20;
        return RenderField<Float4>(this, weightOffset);
    }
};

struct LutManager {
    LutInputs& GetInputs()
    {
        const size_t activeInputsOffset = 0x1a0;
        const size_t defaultInputsOffset = 0x130;
        LutInputs* active = RenderField<LutInputs*>(this, activeInputsOffset);
        if (!active)
            active = &RenderField<LutInputs>(this, defaultInputsOffset);
        return *active;
    }

    LutInputs* GetTextureInputs()
    {
        LutInputs* active = RenderField<LutInputs*>(this, 0x1a0);
        return active ? active : &RenderField<LutInputs>(this, 0x130);
    }
};

struct TextureStage {
    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = BSGraphics_pCurContext;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(BSGraphics_pDefaultContext, textureStageOffset);
}

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct BSImagespaceShaderGammaCorrectLUT {
    void BSImagespaceShaderGammaCorrectLUT_SetupGeometry(uint32_t technique);
};

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

extern __declspec(thread) GraphicsDevice* BSGraphics_pContext;
extern LutManager* ImageSpaceManager_pInstance;
extern ShaderBufferLayout* BSShader_pCurrentPixelShader;
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;

ShaderBufferSlot* BSGraphics_Context_GetConstantBuffer(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void BSGraphics_CheckCurrentThread();
void ImageSpaceTexture_GetDimensions(ImageResource* image, int32_t& width, int32_t& height);
void ImageSpaceTexture_SetToDevice(ImageResource* image, uint32_t slot);

void BSImagespaceShaderGammaCorrectLUT::BSImagespaceShaderGammaCorrectLUT_SetupGeometry(uint32_t)
{
    const size_t imagesOffset = 0x160;
    ImageResource* source = RenderField<ShaderImages*>(this, imagesOffset)->sourceImage;
    if (source)
        ImageSpaceTexture_SetToDevice(source, 0);

    TextureBinding* first = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(0);
    TextureView* firstView = first ? first->view : 0;
    GetTextureStage().BindTexture(3, first, firstView);
    GetTextureStage().SetAddressMode(3, 0);
    GetTextureStage().SetFilterMode(3, 1);

    TextureBinding* second = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(1);
    TextureView* secondView = second ? second->view : 0;
    GetTextureStage().BindTexture(4, second, secondView);
    GetTextureStage().SetAddressMode(4, 0);
    GetTextureStage().SetFilterMode(4, 1);

    TextureBinding* third = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(2);
    TextureView* thirdView = third ? third->view : 0;
    GetTextureStage().BindTexture(5, third, thirdView);
    GetTextureStage().SetAddressMode(5, 0);
    GetTextureStage().SetFilterMode(5, 1);

    TextureBinding* fourth = ImageSpaceManager_pInstance->GetTextureInputs()->GetTexture(3);
    TextureView* fourthView = fourth ? fourth->view : 0;
    GetTextureStage().BindTexture(6, fourth, fourthView);
    GetTextureStage().SetAddressMode(6, 0);
    GetTextureStage().SetFilterMode(6, 1);

    ShaderBufferLayout* layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    ShaderBufferSlot* slot = BSGraphics_Context_GetConstantBuffer(BSGraphics_pCurContext, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    int32_t width;
    int32_t height;
    ImageSpaceTexture_GetDimensions(RenderField<ShaderImages*>(this, imagesOffset)->dimensionsSource, width, height);
    float* fallback = &DAT_146722240.x;
    float* dimensions = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(0), fallback);
    dimensions[0] = DAT_143850cb8;
    dimensions[1] = DAT_143850cbc;
    dimensions[2] = 2.0f / (static_cast<float>(width) * DAT_143850cb8);
    dimensions[3] = 2.0f / (static_cast<float>(height) * DAT_143850cbc);

    float* weights = slot->GetParameter(BSShader_pCurrentPixelShader->GetParameterIndex(1), fallback);
    const Float4& blend = ImageSpaceManager_pInstance->GetInputs().GetBlendWeights();
    weights[0] = blend.x;
    weights[1] = blend.y;
    weights[2] = blend.z;
    weights[3] = blend.w;

    BSGraphics_CheckCurrentThread();
    if (slot->buffer)
        BSGraphics_pContext->Unmap(slot->buffer);

    BSGraphics_CheckCurrentThread();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        BSGraphics_pContext->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
}
}   // namespace f4m_142805ee0

// @f4 0x142b4b280
// `dynamic initializer for 'ImageSpaceManager::kBaseDataLock''   imagespacemanager.cpp:131
namespace f4m_142b4b290 {
extern char ImageSpaceManager_kBaseDataLock;
void BSReadWriteLock_ctor(void *object);

void init_kBaseDataLock() { BSReadWriteLock_ctor(&ImageSpaceManager_kBaseDataLock); }
}   // namespace f4m_142b4b290

// @f4 0x142b4b290
// `dynamic initializer for 'ImageSpaceManager::kInitBaseData''   imagespacemanager.cpp:130
namespace f4m_142b4b2a0 {
extern unsigned char ImageSpaceManager_kInitBaseData[];
void ImageSpaceBaseData_ctor(void*);

void init_kInitBaseData()
{
    ImageSpaceBaseData_ctor(ImageSpaceManager_kInitBaseData);
}
}   // namespace f4m_142b4b2a0

// @f4 0x142b4b2a0
// `anonymous namespace'::`dynamic initializer for 'PushedData''   imagespacemanager.cpp:1450
namespace f4m_142b4b2b0 {
extern unsigned char DAT_146722150[];
void ImageSpaceBaseData_ctor(void*);

void init_PushedData()
{
    ImageSpaceBaseData_ctor(DAT_146722150);
}
}   // namespace f4m_142b4b2b0

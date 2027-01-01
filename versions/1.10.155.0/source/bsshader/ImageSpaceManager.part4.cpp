#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427e2730
// BSImagespaceShaderAmbientOcclusion::BSImagespaceShaderAmbientOcclusion   bsimagespaceshaderambientocclusion.h:32
namespace f4m_1427e2740 {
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

// src: RTTI and the ISAO program name.
class BSImagespaceShaderAmbientOcclusion : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderAmbientOcclusion() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderAmbientOcclusion::BSImagespaceShaderAmbientOcclusion() throw()
    : BSImagespaceShader_FUN_1428c8150("ISAO")
{
    NiTArray_SetSize(&parameters, 4);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISAO";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderAmbientOcclusion";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 3;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("AOParams");
    samplers.Add("Image");
    samplers.Add("Depth");
    samplers.Add("Normals");
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427e2740

// @f4 0x1427e29a0
// BSImagespaceShaderAmbientOcclusionBlur::BSImagespaceShaderAmbientOcclusionBlur   bsimagespaceshaderambientocclusionblur.h:34
namespace f4m_1427e29b0 {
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


// src: RTTI and the ISAOGauss program name.
class BSImagespaceShaderAmbientOcclusionBlur : public BSImagespaceShader_FUN_1428c8150 {
public:
    BSImagespaceShaderAmbientOcclusionBlur() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();
extern const char DAT_142c5f3dc[];
extern const char DAT_1430927c8[];
extern const char DAT_1430927d8[];

BSImagespaceShaderAmbientOcclusionBlur::BSImagespaceShaderAmbientOcclusionBlur() throw()
    : BSImagespaceShader_FUN_1428c8150("ISAOGauss")
{
    NiTArray_SetSize(&parameters, 4);
    uint32_t requested = constants.entries.size;
    pixelProgram = "ISAOGauss";
    ShaderParameterNames& names = constants;
    vertexProgram = "BSImagespaceShaderAmbientOcclusionBlur";
    const uint32_t capacity = constants.allocator.capacity;
    requested += 8;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add("TexelSize");
    names.Add("CameraParams");
    names.Add("Direction");
    names.Add("Samples");
    names.Add("SampleWeights");
    names.Add("SampleWeights0");
    names.Add("SampleWeights1");
    names.Add("SampleWeights2");
    samplers.Add(DAT_142c5f3dc);
    samplers.Add("Depth");
    samplers.Add("Normals");
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427e29b0

// @f4 0x1427e2d30
// BSImagespaceShaderBlur11::BSImagespaceShaderBlur11   bsimagespaceshaderblur.h:189
namespace f4m_1427e2d40 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlur11
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_1430878a8[];
extern void* DAT_143087940[];
extern void* DAT_143087958[];

void BSImagespaceShader_ctor(BSImagespaceShaderBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlur11* shader);

inline void ConstructShader(BSImagespaceShaderBlur11* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_1430878a8;
    shader->shaderVtable = DAT_143087940;
    shader->EffectVtable() = DAT_143087958;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur11* BSImagespaceShaderBlur11_ctor(BSImagespaceShaderBlur11* shader)
{
    ConstructShader(shader, "ISBlur11", "BSImagespaceShaderBlur11");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e2d40

// @f4 0x1427e3140
// BSImagespaceShaderBlur13::BSImagespaceShaderBlur13   bsimagespaceshaderblur.h:231
namespace f4m_1427e3150 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlur13
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143087a18[];
extern void* DAT_143087ab0[];
extern void* DAT_143087ac8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBlur13* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlur13* shader);

inline void ConstructShader(BSImagespaceShaderBlur13* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143087a18;
    shader->shaderVtable = DAT_143087ab0;
    shader->EffectVtable() = DAT_143087ac8;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur13* BSImagespaceShaderBlur13_ctor(BSImagespaceShaderBlur13* shader)
{
    ConstructShader(shader, "ISBlur13", "BSImagespaceShaderBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e3150

// @f4 0x1427e35c0
// BSImagespaceShaderBlur15::BSImagespaceShaderBlur15   bsimagespaceshaderblur.h:275
namespace f4m_1427e35d0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlur15
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143087b88[];
extern void* DAT_143087c20[];
extern void* DAT_143087c38[];

void BSImagespaceShader_ctor(BSImagespaceShaderBlur15* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlur15* shader);

inline void ConstructShader(BSImagespaceShaderBlur15* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143087b88;
    shader->shaderVtable = DAT_143087c20;
    shader->EffectVtable() = DAT_143087c38;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBlur15* BSImagespaceShaderBlur15_ctor(BSImagespaceShaderBlur15* shader)
{
    ConstructShader(shader, "ISBlur15", "BSImagespaceShaderBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e35d0

// @f4 0x1427e3ac0
// BSImagespaceShaderBlur3::BSImagespaceShaderBlur3   bsimagespaceshaderblur.h:40
namespace f4m_1427e3ad0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e3ad0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e3ad0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e3ad0 vertexConstants; // 0x20
    ShaderNameArray_1427e3ad0 pixelConstants;  // 0x38
    ShaderNameArray_1427e3ad0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderBlur3@@6B@)
struct BSImagespaceShaderBlur3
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

    ShaderBindings_1427e3ad0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e3ad0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430872e8[];
extern void* DAT_143087380[];
extern void* DAT_143087398[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the three-tap blur image space shader: its vtables, its two
// passes, and the constant and texture names it binds.
BSImagespaceShaderBlur3* BSImagespaceShaderBlur3_ctor(BSImagespaceShaderBlur3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3");
    shader->primaryVtable = DAT_1430872e8;
    shader->shaderVtable = DAT_143087380;
    shader->EffectVtable() = DAT_143087398;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e3ad0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427e3ad0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e3ad0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e3ad0

// @f4 0x1427e3cf0
// BSImagespaceShaderBlur5::BSImagespaceShaderBlur5   bsimagespaceshaderblur.h:74
namespace f4m_1427e3d00 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e3d00 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e3d00
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e3d00 vertexConstants; // 0x20
    ShaderNameArray_1427e3d00 pixelConstants;  // 0x38
    ShaderNameArray_1427e3d00 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur5@@6B@)
struct BSImagespaceShaderBlur5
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

    ShaderBindings_1427e3d00& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e3d00*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087478[];
extern void* DAT_143087510[];
extern void* DAT_143087528[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur5 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur5* BSImagespaceShaderBlur5_ctor(BSImagespaceShaderBlur5* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur5");
    shader->primaryVtable = DAT_143087478;
    shader->shaderVtable = DAT_143087510;
    shader->EffectVtable() = DAT_143087528;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e3d00& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427e3d00& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e3d00& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e3d00

// @f4 0x1427e3f90
// BSImagespaceShaderBlur7::BSImagespaceShaderBlur7   bsimagespaceshaderblur.h:110
namespace f4m_1427e3fa0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e3fa0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e3fa0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e3fa0 vertexConstants; // 0x20
    ShaderNameArray_1427e3fa0 pixelConstants;  // 0x38
    ShaderNameArray_1427e3fa0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur7@@6B@)
struct BSImagespaceShaderBlur7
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

    ShaderBindings_1427e3fa0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e3fa0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430875d8[];
extern void* DAT_143087670[];
extern void* DAT_143087688[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur7 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur7* BSImagespaceShaderBlur7_ctor(BSImagespaceShaderBlur7* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur7");
    shader->primaryVtable = DAT_1430875d8;
    shader->shaderVtable = DAT_143087670;
    shader->EffectVtable() = DAT_143087688;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e3fa0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray_1427e3fa0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur7";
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

    ShaderNameArray_1427e3fa0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e3fa0

// @f4 0x1427e42b0
// BSImagespaceShaderBlur9::BSImagespaceShaderBlur9   bsimagespaceshaderblur.h:148
namespace f4m_1427e42c0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e42c0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e42c0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e42c0 vertexConstants; // 0x20
    ShaderNameArray_1427e42c0 pixelConstants;  // 0x38
    ShaderNameArray_1427e42c0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur9 image space shader.  src: RTTI (??_7BSImagespaceShaderBlur9@@6B@)
struct BSImagespaceShaderBlur9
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

    ShaderBindings_1427e42c0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e42c0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087738[];
extern void* DAT_1430877d0[];
extern void* DAT_1430877e8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur9 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlur9* BSImagespaceShaderBlur9_ctor(BSImagespaceShaderBlur9* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur9");
    shader->primaryVtable = DAT_143087738;
    shader->shaderVtable = DAT_1430877d0;
    shader->EffectVtable() = DAT_1430877e8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e42c0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray_1427e42c0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur9";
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

    ShaderNameArray_1427e42c0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e42c0

// @f4 0x1427e4640
// BSImagespaceShaderBlurX11_480CS::BSImagespaceShaderBlurX11_480CS   bsimagespaceshaderblurcs.h:214
namespace f4m_1427e4650 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurX11_480CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_1430896c8[];
extern void* DAT_143089760[];
extern void* DAT_143089778[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurX11_480CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurX11_480CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurX11_480CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_1430896c8;
    shader->shaderVtable = DAT_143089760;
    shader->EffectVtable() = DAT_143089778;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurX11_480CS* BSImagespaceShaderBlurX11_480CS_ctor(BSImagespaceShaderBlurX11_480CS* shader)
{
    ConstructShader(shader, "ISBlur11_X_480_CS", "BSImagespaceShaderBlur11_X_480_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e4650

// @f4 0x1427e4a90
// BSImagespaceShaderBlurX13_480CS::BSImagespaceShaderBlurX13_480CS   bsimagespaceshaderblurcs.h:171
namespace f4m_1427e4aa0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurX13_480CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143089568[];
extern void* DAT_143089600[];
extern void* DAT_143089618[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurX13_480CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurX13_480CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurX13_480CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_143089568;
    shader->shaderVtable = DAT_143089600;
    shader->EffectVtable() = DAT_143089618;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurX13_480CS* BSImagespaceShaderBlurX13_480CS_ctor(BSImagespaceShaderBlurX13_480CS* shader)
{
    ConstructShader(shader, "ISBlur13_X_480_CS", "BSImagespaceShaderBlur13_X_480_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e4aa0

// @f4 0x1427e4f50
// BSImagespaceShaderBlurX15_480CS::BSImagespaceShaderBlurX15_480CS   bsimagespaceshaderblurcs.h:126
namespace f4m_1427e4f60 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurX15_480CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143089408[];
extern void* DAT_1430894a0[];
extern void* DAT_1430894b8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurX15_480CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurX15_480CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurX15_480CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_143089408;
    shader->shaderVtable = DAT_1430894a0;
    shader->EffectVtable() = DAT_1430894b8;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurX15_480CS* BSImagespaceShaderBlurX15_480CS_ctor(BSImagespaceShaderBlurX15_480CS* shader)
{
    ConstructShader(shader, "ISBlur15_X_480_CS", "BSImagespaceShaderBlur15_X_480_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e4f60

// @f4 0x1427e6110
// BSImagespaceShaderBlurY11_270CS::BSImagespaceShaderBlurY11_270CS   bsimagespaceshaderblurcs.h:487
namespace f4m_1427e6120 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurY11_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308a078[];
extern void* DAT_14308a110[];
extern void* DAT_14308a128[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurY11_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurY11_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurY11_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308a078;
    shader->shaderVtable = DAT_14308a110;
    shader->EffectVtable() = DAT_14308a128;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurY11_270CS* BSImagespaceShaderBlurY11_270CS_ctor(BSImagespaceShaderBlurY11_270CS* shader)
{
    ConstructShader(shader, "ISBlur11_Y_270_CS", "BSImagespaceShaderBlur11_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e6120

// @f4 0x1427e6560
// BSImagespaceShaderBlurY13_270CS::BSImagespaceShaderBlurY13_270CS   bsimagespaceshaderblurcs.h:444
namespace f4m_1427e6570 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurY13_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143089f18[];
extern void* DAT_143089fb0[];
extern void* DAT_143089fc8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurY13_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurY13_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurY13_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_143089f18;
    shader->shaderVtable = DAT_143089fb0;
    shader->EffectVtable() = DAT_143089fc8;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurY13_270CS* BSImagespaceShaderBlurY13_270CS_ctor(BSImagespaceShaderBlurY13_270CS* shader)
{
    ConstructShader(shader, "ISBlur13_Y_270_CS", "BSImagespaceShaderBlur13_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e6570

// @f4 0x1427e6a20
// BSImagespaceShaderBlurY15_270CS::BSImagespaceShaderBlurY15_270CS   bsimagespaceshaderblurcs.h:399
namespace f4m_1427e6a30 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBlurY15_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143089da8[];
extern void* DAT_143089e40[];
extern void* DAT_143089e58[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBlurY15_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBlurY15_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBlurY15_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_143089da8;
    shader->shaderVtable = DAT_143089e40;
    shader->EffectVtable() = DAT_143089e58;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBlurY15_270CS* BSImagespaceShaderBlurY15_270CS_ctor(BSImagespaceShaderBlurY15_270CS* shader)
{
    ConstructShader(shader, "ISBlur15_Y_270_CS", "BSImagespaceShaderBlur15_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[9]");
    constants.Append("BlurOffsets[10]");
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e6a30

// @f4 0x1427e6f60
// BSImagespaceShaderBlurY3_270CS::BSImagespaceShaderBlurY3_270CS   bsimagespaceshaderblurcs.h:639
namespace f4m_1427e6f70 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e6f70 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e6f70
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e6f70 vertexConstants; // 0x20
    ShaderNameArray_1427e6f70 pixelConstants;  // 0x38
    ShaderNameArray_1427e6f70 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur3_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBlurY3_270CS@@6B@)
struct BSImagespaceShaderBlurY3_270CS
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

    ShaderBindings_1427e6f70& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e6f70*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a5e8[];
extern void* DAT_14308a680[];
extern void* DAT_14308a698[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur3_Y_270_CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderBlurY3_270CS* BSImagespaceShaderBlurY3_270CS_ctor(BSImagespaceShaderBlurY3_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur3_Y_270_CS");
    shader->primaryVtable = DAT_14308a5e8;
    shader->shaderVtable = DAT_14308a680;
    shader->EffectVtable() = DAT_14308a698;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e6f70& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray_1427e6f70& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur3_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e6f70& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e6f70

// @f4 0x1427e8130
// BSImagespaceShaderBokehDepthOfFieldPass3::BSImagespaceShaderBokehDepthOfFieldPass3   bsimagespaceshaderbokehdepthoffield.h:118
namespace f4m_1427e8140 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e8140 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e8140
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e8140 vertexConstants; // 0x20
    ShaderNameArray_1427e8140 pixelConstants;  // 0x38
    ShaderNameArray_1427e8140 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The third bokeh depth of field pass (vertical blur).  src: RTTI (??_7BSImagespaceShaderBokehDepthOfFieldPass3@@6B@)
struct BSImagespaceShaderBokehDepthOfFieldPass3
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

    ShaderBindings_1427e8140& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e8140*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143094808[];
extern void* DAT_1430948a0[];
extern void* DAT_1430948b8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the vertical bokeh blur pass: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBokehDepthOfFieldPass3* BSImagespaceShaderBokehDepthOfFieldPass3_ctor(BSImagespaceShaderBokehDepthOfFieldPass3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBokehBlurVert");
    shader->primaryVtable = DAT_143094808;
    shader->shaderVtable = DAT_1430948a0;
    shader->EffectVtable() = DAT_1430948b8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427e8140& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427e8140& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBokehDepthOfFieldPass3";
    bindings.entryName = "ISBokehBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("params");
    constants.Append("params2");
    constants.Append("params3");
    constants.Append("params4");

    ShaderNameArray_1427e8140& textures = bindings.textures;
    textures.Append("colorMap");

    bindings.inputCount = 1;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e8140

// @f4 0x1427e8a10
// BSImagespaceShaderBrightPassBlur11::BSImagespaceShaderBrightPassBlur11   bsimagespaceshaderblur.h:770
namespace f4m_1427e8a20 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlur11
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143088bc8[];
extern void* DAT_143088c60[];
extern void* DAT_143088c78[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur11* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur11* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143088bc8;
    shader->shaderVtable = DAT_143088c60;
    shader->EffectVtable() = DAT_143088c78;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur11* BSImagespaceShaderBrightPassBlur11_ctor(BSImagespaceShaderBrightPassBlur11* shader)
{
    ConstructShader(shader, "ISBrightPassBlur11", "BSImagespaceShaderBrightPassBlur11");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 13;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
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
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e8a20

// @f4 0x1427e8e90
// BSImagespaceShaderBrightPassBlur13::BSImagespaceShaderBrightPassBlur13   bsimagespaceshaderblur.h:815
namespace f4m_1427e8ea0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlur13
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143088d28[];
extern void* DAT_143088dc0[];
extern void* DAT_143088dd8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur13* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur13* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur13* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143088d28;
    shader->shaderVtable = DAT_143088dc0;
    shader->EffectVtable() = DAT_143088dd8;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur13* BSImagespaceShaderBrightPassBlur13_ctor(BSImagespaceShaderBrightPassBlur13* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13", "BSImagespaceShaderBrightPassBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 15;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e8ea0

// @f4 0x1427e9390
// BSImagespaceShaderBrightPassBlur15::BSImagespaceShaderBrightPassBlur15   bsimagespaceshaderblur.h:862
namespace f4m_1427e93a0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlur15
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143088e88[];
extern void* DAT_143088f20[];
extern void* DAT_143088f38[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur15* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur15* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlur15* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143088e88;
    shader->shaderVtable = DAT_143088f20;
    shader->EffectVtable() = DAT_143088f38;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderBrightPassBlur15* BSImagespaceShaderBrightPassBlur15_ctor(BSImagespaceShaderBrightPassBlur15* shader)
{
    ConstructShader(shader, "ISBrightPassBlur15", "BSImagespaceShaderBrightPassBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 17;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427e93a0

// @f4 0x1427e9900
// BSImagespaceShaderBrightPassBlur3::BSImagespaceShaderBrightPassBlur3   bsimagespaceshaderblur.h:610
namespace f4m_1427e9910 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e9910 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e9910
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e9910 vertexConstants; // 0x20
    ShaderNameArray_1427e9910 pixelConstants;  // 0x38
    ShaderNameArray_1427e9910 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur3@@6B@)
struct BSImagespaceShaderBrightPassBlur3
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

    ShaderBindings_1427e9910& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e9910*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088628[];
extern void* DAT_1430886c0[];
extern void* DAT_1430886d8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass three-tap blur shader: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassBlur3* BSImagespaceShaderBrightPassBlur3_ctor(BSImagespaceShaderBrightPassBlur3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur3");
    shader->primaryVtable = DAT_143088628;
    shader->shaderVtable = DAT_1430886c0;
    shader->EffectVtable() = DAT_1430886d8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427e9910& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 5;
    ShaderNameArray_1427e9910& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427e9910& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e9910

// @f4 0x1427e9ba0
// BSImagespaceShaderBrightPassBlur5::BSImagespaceShaderBrightPassBlur5   bsimagespaceshaderblur.h:647
namespace f4m_1427e9bb0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e9bb0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e9bb0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e9bb0 vertexConstants; // 0x20
    ShaderNameArray_1427e9bb0 pixelConstants;  // 0x38
    ShaderNameArray_1427e9bb0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur5@@6B@)
struct BSImagespaceShaderBrightPassBlur5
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

    ShaderBindings_1427e9bb0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e9bb0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_1430887a8[];
extern void* DAT_143088840[];
extern void* DAT_143088858[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur5 shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlur5* BSImagespaceShaderBrightPassBlur5_ctor(BSImagespaceShaderBrightPassBlur5* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur5");
    shader->primaryVtable = DAT_1430887a8;
    shader->shaderVtable = DAT_143088840;
    shader->EffectVtable() = DAT_143088858;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427e9bb0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 7;
    ShaderNameArray_1427e9bb0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427e9bb0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e9bb0

// @f4 0x1427e9ec0
// BSImagespaceShaderBrightPassBlur7::BSImagespaceShaderBrightPassBlur7   bsimagespaceshaderblur.h:686
namespace f4m_1427e9ed0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427e9ed0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427e9ed0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427e9ed0 vertexConstants; // 0x20
    ShaderNameArray_1427e9ed0 pixelConstants;  // 0x38
    ShaderNameArray_1427e9ed0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur7 image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlur7@@6B@)
struct BSImagespaceShaderBrightPassBlur7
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

    ShaderBindings_1427e9ed0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427e9ed0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143088908[];
extern void* DAT_1430889a0[];
extern void* DAT_1430889b8[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur7 shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlur7* BSImagespaceShaderBrightPassBlur7_ctor(BSImagespaceShaderBrightPassBlur7* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur7");
    shader->primaryVtable = DAT_143088908;
    shader->shaderVtable = DAT_1430889a0;
    shader->EffectVtable() = DAT_1430889b8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427e9ed0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 9;
    ShaderNameArray_1427e9ed0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur7";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427e9ed0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427e9ed0

// @f4 0x1427ea250
// BSImagespaceShaderBrightPassBlur9::BSImagespaceShaderBrightPassBlur9   bsimagespaceshaderblur.h:727
namespace f4m_1427ea260 {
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

// The bright-pass blur image space shader (nine taps).
struct BSImagespaceShaderBrightPassBlur9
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

extern void* DAT_143088a68[];
extern void* DAT_143088b00[];
extern void* DAT_143088b18[];

void BSImagespaceShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass blur image space shader: its vtables, its three
// passes, and the constant and texture names it binds.
BSImagespaceShaderBrightPassBlur9* BSImagespaceShaderBrightPassBlur9_ctor(BSImagespaceShaderBrightPassBlur9* shader)
{
    BSImagespaceShader_ctor(shader, "ISBrightPassBlur9");
    shader->primaryVtable = DAT_143088a68;
    shader->shaderVtable = DAT_143088b00;
    shader->EffectVtable() = DAT_143088b18;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 11;
    ShaderNameArray& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur9";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurBrightPass");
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

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ea260

// @f4 0x1427ea660
// BSImagespaceShaderBrightPassBlurY11_270CS::BSImagespaceShaderBrightPassBlurY11_270CS   bsimagespaceshaderblurcs.h:873
namespace f4m_1427ea670 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY11_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308ae58[];
extern void* DAT_14308aef0[];
extern void* DAT_14308af08[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY11_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY11_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY11_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308ae58;
    shader->shaderVtable = DAT_14308aef0;
    shader->EffectVtable() = DAT_14308af08;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY11_270CS* BSImagespaceShaderBrightPassBlurY11_270CS_ctor(BSImagespaceShaderBrightPassBlurY11_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur11_Y_270_CS", "BSImagespaceShaderBrightPassBlur11_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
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
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ea670

// @f4 0x1427eab20
// BSImagespaceShaderBrightPassBlurY13_270CS::BSImagespaceShaderBrightPassBlurY13_270CS   bsimagespaceshaderblurcs.h:827
namespace f4m_1427eab30 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY13_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308ad08[];
extern void* DAT_14308ada0[];
extern void* DAT_14308adb8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY13_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY13_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY13_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308ad08;
    shader->shaderVtable = DAT_14308ada0;
    shader->EffectVtable() = DAT_14308adb8;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY13_270CS* BSImagespaceShaderBrightPassBlurY13_270CS_ctor(BSImagespaceShaderBrightPassBlurY13_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13_Y_270_CS", "BSImagespaceShaderBrightPassBlur13_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427eab30

// @f4 0x1427eb060
// BSImagespaceShaderBrightPassBlurY15_270CS::BSImagespaceShaderBrightPassBlurY15_270CS   bsimagespaceshaderblurcs.h:779
namespace f4m_1427eb070 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY15_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308ab98[];
extern void* DAT_14308ac30[];
extern void* DAT_14308ac48[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY15_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY15_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY15_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308ab98;
    shader->shaderVtable = DAT_14308ac30;
    shader->EffectVtable() = DAT_14308ac48;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY15_270CS* BSImagespaceShaderBrightPassBlurY15_270CS_ctor(BSImagespaceShaderBrightPassBlurY15_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur13_Y_270_CS", "BSImagespaceShaderBrightPassBlur15_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427eb070

// @f4 0x1427eb610
// BSImagespaceShaderBrightPassBlurY3_270CS::BSImagespaceShaderBrightPassBlurY3_270CS   bsimagespaceshaderblurcs.h:1037
namespace f4m_1427eb620 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eb620 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427eb620
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eb620 vertexConstants; // 0x20
    ShaderNameArray_1427eb620 pixelConstants;  // 0x38
    ShaderNameArray_1427eb620 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur3_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY3_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY3_270CS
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

    ShaderBindings_1427eb620& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eb620*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308b418[];
extern void* DAT_14308b4b0[];
extern void* DAT_14308b4c8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur3_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY3_270CS* BSImagespaceShaderBrightPassBlurY3_270CS_ctor(BSImagespaceShaderBrightPassBlurY3_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur3_Y_270_CS");
    shader->primaryVtable = DAT_14308b418;
    shader->shaderVtable = DAT_14308b4b0;
    shader->EffectVtable() = DAT_14308b4c8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427eb620& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427eb620& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur3_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427eb620& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eb620

// @f4 0x1427eb8f0
// BSImagespaceShaderBrightPassBlurY5_270CS::BSImagespaceShaderBrightPassBlurY5_270CS   bsimagespaceshaderblurcs.h:999
namespace f4m_1427eb900 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427eb900 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427eb900
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427eb900 vertexConstants; // 0x20
    ShaderNameArray_1427eb900 pixelConstants;  // 0x38
    ShaderNameArray_1427eb900 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur5_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY5_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY5_270CS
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

    ShaderBindings_1427eb900& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427eb900*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308b2a8[];
extern void* DAT_14308b340[];
extern void* DAT_14308b358[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur5_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY5_270CS* BSImagespaceShaderBrightPassBlurY5_270CS_ctor(BSImagespaceShaderBrightPassBlurY5_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur5_Y_270_CS");
    shader->primaryVtable = DAT_14308b2a8;
    shader->shaderVtable = DAT_14308b340;
    shader->EffectVtable() = DAT_14308b358;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427eb900& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 8;
    ShaderNameArray_1427eb900& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur5_Y_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427eb900& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427eb900

// @f4 0x1427ebc50
// BSImagespaceShaderBrightPassBlurY7_270CS::BSImagespaceShaderBrightPassBlurY7_270CS   bsimagespaceshaderblurcs.h:959
namespace f4m_1427ebc60 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ebc60 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ebc60
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ebc60 vertexConstants; // 0x20
    ShaderNameArray_1427ebc60 pixelConstants;  // 0x38
    ShaderNameArray_1427ebc60 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBrightPassBlur7_Y_270_CS image space shader.  src: RTTI (??_7BSImagespaceShaderBrightPassBlurY7_270CS@@6B@)
struct BSImagespaceShaderBrightPassBlurY7_270CS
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

    ShaderBindings_1427ebc60& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ebc60*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308b138[];
extern void* DAT_14308b1d0[];
extern void* DAT_14308b1e8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBrightPassBlur7_Y_270_CS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderBrightPassBlurY7_270CS* BSImagespaceShaderBrightPassBlurY7_270CS_ctor(BSImagespaceShaderBrightPassBlurY7_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlur7_Y_270_CS");
    shader->primaryVtable = DAT_14308b138;
    shader->shaderVtable = DAT_14308b1d0;
    shader->EffectVtable() = DAT_14308b1e8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427ebc60& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 10;
    ShaderNameArray_1427ebc60& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlur7_Y_270_CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");
    constants.Append("BlurOffsets[5]");
    constants.Append("BlurOffsets[6]");

    ShaderNameArray_1427ebc60& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ebc60

// @f4 0x1427ec020
// BSImagespaceShaderBrightPassBlurY9_270CS::BSImagespaceShaderBrightPassBlurY9_270CS   bsimagespaceshaderblurcs.h:917
namespace f4m_1427ec030 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderBrightPassBlurY9_270CS
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308afc8[];
extern void* DAT_14308b060[];
extern void* DAT_14308b078[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlurY9_270CS* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlurY9_270CS* shader);

inline void ConstructShader(BSImagespaceShaderBrightPassBlurY9_270CS* shader, const char* name, const char* typeName)
{
    BSImagespaceComputeShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308afc8;
    shader->shaderVtable = DAT_14308b060;
    shader->EffectVtable() = DAT_14308b078;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlurCS";
}

BSImagespaceShaderBrightPassBlurY9_270CS* BSImagespaceShaderBrightPassBlurY9_270CS_ctor(BSImagespaceShaderBrightPassBlurY9_270CS* shader)
{
    ConstructShader(shader, "ISBrightPassBlur9_Y_270_CS", "BSImagespaceShaderBrightPassBlur9_Y_270_CS");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 12;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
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

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    shader->Bindings().inputCount = 5;
    shader->Bindings().passFlags = 9;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ec030

// @f4 0x1427ec470
// BSImagespaceShaderBrightPassHDRBlurY15_1024CS::BSImagespaceShaderBrightPassHDRBlurY15_1024CS   bsimagespaceshaderblurcs.h:746
namespace f4m_1427ec480 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ec480 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ec480
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ec480 vertexConstants; // 0x20
    ShaderNameArray_1427ec480 pixelConstants;  // 0x38
    ShaderNameArray_1427ec480 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_1024CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_1024CS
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

    ShaderBindings_1427ec480& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ec480*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308aa28[];
extern void* DAT_14308aac0[];
extern void* DAT_14308aad8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_1024CS* BSImagespaceShaderBrightPassHDRBlurY15_1024CS_ctor(BSImagespaceShaderBrightPassHDRBlurY15_1024CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_1024CS");
    shader->primaryVtable = DAT_14308aa28;
    shader->shaderVtable = DAT_14308aac0;
    shader->EffectVtable() = DAT_14308aad8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427ec480& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427ec480& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_1024CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray_1427ec480& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ec480

// @f4 0x1427ec6a0
// BSImagespaceShaderBrightPassHDRBlurY15_180CS::BSImagespaceShaderBrightPassHDRBlurY15_180CS   bsimagespaceshaderblurcs.h:680
namespace f4m_1427ec6b0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ec6b0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ec6b0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ec6b0 vertexConstants; // 0x20
    ShaderNameArray_1427ec6b0 pixelConstants;  // 0x38
    ShaderNameArray_1427ec6b0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_180CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_180CS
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

    ShaderBindings_1427ec6b0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ec6b0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a748[];
extern void* DAT_14308a7e0[];
extern void* DAT_14308a7f8[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_180CS* BSImagespaceShaderBrightPassHDRBlurY15_180CS_ctor(BSImagespaceShaderBrightPassHDRBlurY15_180CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_180CS");
    shader->primaryVtable = DAT_14308a748;
    shader->shaderVtable = DAT_14308a7e0;
    shader->EffectVtable() = DAT_14308a7f8;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427ec6b0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427ec6b0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_180CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray_1427ec6b0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ec6b0

// @f4 0x1427ec8d0
// BSImagespaceShaderBrightPassHDRBlurY15_270CS::BSImagespaceShaderBrightPassHDRBlurY15_270CS   bsimagespaceshaderblurcs.h:713
namespace f4m_1427ec8e0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ec8e0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ec8e0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ec8e0 vertexConstants; // 0x20
    ShaderNameArray_1427ec8e0 pixelConstants;  // 0x38
    ShaderNameArray_1427ec8e0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The bright-pass vertical fifteen-tap compute blur.  src: RTTI (??_7BSImagespaceShaderBrightPassHDRBlurY15_270CS@@6B@)
struct BSImagespaceShaderBrightPassHDRBlurY15_270CS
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

    ShaderBindings_1427ec8e0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ec8e0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308a8b8[];
extern void* DAT_14308a950[];
extern void* DAT_14308a968[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the bright-pass vertical compute blur: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderBrightPassHDRBlurY15_270CS* BSImagespaceShaderBrightPassHDRBlurY15_270CS_ctor(BSImagespaceShaderBrightPassHDRBlurY15_270CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBrightPassBlurY15_270CS");
    shader->primaryVtable = DAT_14308a8b8;
    shader->shaderVtable = DAT_14308a950;
    shader->EffectVtable() = DAT_14308a968;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427ec8e0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427ec8e0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBrightPassBlurY15_270CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurBrightPass");
    constants.Append("BlurScale");

    ShaderNameArray_1427ec8e0& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("AvgLum");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ec8e0

// @f4 0x1427ecb00
// BSImagespaceShaderCopy::BSImagespaceShaderCopy   bsimagespaceshadercopy.h:55
namespace f4m_1427ecb10 {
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




class BSImagespaceShaderCopy : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderCopy() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

// src: PC_PDB_2019 0x1427ecb10
BSImagespaceShaderCopy::BSImagespaceShaderCopy() throw()
    : BSImagespaceShader_FUN_1428c8150("ISCopy")
{
    NiTArray_SetSize(&vertexParameters, 2);
    pixelProgram = "ISCopy";
    vertexProgram = "BSImagespaceShaderCopy";
    pixelSamplers.Add("Image");
    shaderVariant = 2;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427ecb10

// @f4 0x1427ecd10
// BSImagespaceShaderCopyShadowMapToArray::BSImagespaceShaderCopyShadowMapToArray   bsimagespaceshadercopy.h:431
namespace f4m_1427ecd20 {
extern char DAT_14308c0b8;
extern char DAT_14308c150;
extern char DAT_14308c168;
extern const char DAT_14308c1c8[];
extern const char DAT_14308c1e0[];
extern const char DAT_14308b698[];
extern const char DAT_143086e44[];
extern const char DAT_143084c60[];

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

Shader* BSImagespaceShaderCopyShadowMapToArray_ctor(Shader* shader) {
    BSImagespaceShader_ctor(shader, DAT_14308c1c8);
    shader->vtable = &DAT_14308c0b8;
    shader->vtable_10 = &DAT_14308c150;
    shader->vtable_118 = &DAT_14308c168;
    NiTArray_SetSize(shader->member_158, 2);
    NameList* names = &shader->names;
    shader->name_1c8 = DAT_14308c1e0;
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
                *slot = DAT_143084c60;
        }
    }
    shader->count_1d8 = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ecd20

// @f4 0x1427ece40
// BSImagespaceShaderCopyStencil::BSImagespaceShaderCopyStencil   bsimagespaceshadercopy.h:273
namespace f4m_1427ece50 {
extern char DAT_14308bde8;
extern char DAT_14308be80;
extern char DAT_14308be98;
extern const char DAT_14308bef8[];
extern const char DAT_14308bf08[];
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

Shader* BSImagespaceShaderCopyStencil_ctor(Shader* shader) {
    BSImagespaceShader_ctor(shader, DAT_14308bef8);
    shader->vtable = &DAT_14308bde8;
    shader->vtable_10 = &DAT_14308be80;
    shader->vtable_118 = &DAT_14308be98;
    NiTArray_SetSize(shader->member_158, 2);
    NameList* names = &shader->names;
    shader->name_1c8 = DAT_14308bf08;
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
}   // namespace f4m_1427ece50

// @f4 0x1427ef180
// BSImagespaceShaderHDRBlurX15_480CS::BSImagespaceShaderHDRBlurX15_480CS   bsimagespaceshaderblurcs.h:65
namespace f4m_1427ef190 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427ef190 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427ef190
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427ef190 vertexConstants; // 0x20
    ShaderNameArray_1427ef190 pixelConstants;  // 0x38
    ShaderNameArray_1427ef190 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the bright-pass blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderBrightPassBlur9;

// The ISBlur15_480CS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRBlurX15_480CS@@6B@)
struct BSImagespaceShaderHDRBlurX15_480CS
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

    ShaderBindings_1427ef190& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427ef190*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143089168[];
extern void* DAT_143089200[];
extern void* DAT_143089218[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderBrightPassBlur9* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderBrightPassBlur9* shader);

// Sets up the ISBlur15_480CS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRBlurX15_480CS* BSImagespaceShaderHDRBlurX15_480CS_ctor(BSImagespaceShaderHDRBlurX15_480CS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader), "ISBlur15_480CS");
    shader->primaryVtable = DAT_143089168;
    shader->shaderVtable = DAT_143089200;
    shader->EffectVtable() = DAT_143089218;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427ef190& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 2;
    ShaderNameArray_1427ef190& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderBlur15_480CS";
    bindings.entryName = "ISBlurCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427ef190& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 9;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderBrightPassBlur9*>(shader));
    return shader;
}
}   // namespace f4m_1427ef190

// @f4 0x1427ef340
// BSImagespaceShaderHDRDownSample16::BSImagespaceShaderHDRDownSample16   bsimagespaceshaderhdr.h:163
namespace f4m_1427ef350 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308dcb8[];
extern void* DAT_14308dd50[];
extern void* DAT_14308dd68[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308dcb8;
    shader->shaderVtable = DAT_14308dd50;
    shader->EffectVtable() = DAT_14308dd68;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16* BSImagespaceShaderHDRDownSample16_ctor(BSImagespaceShaderHDRDownSample16* shader)
{
    ConstructShader(shader, "ISHDRDownSample16", "BSImagespaceShaderHDRDownSample16");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ef350

// @f4 0x1427ef8b0
// BSImagespaceShaderHDRDownSample16LightAdapt::BSImagespaceShaderHDRDownSample16LightAdapt   bsimagespaceshaderhdr.h:358
namespace f4m_1427ef8c0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16LightAdapt
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308e298[];
extern void* DAT_14308e330[];
extern void* DAT_14308e348[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16LightAdapt* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16LightAdapt* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16LightAdapt* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308e298;
    shader->shaderVtable = DAT_14308e330;
    shader->EffectVtable() = DAT_14308e348;
    NiTArray_SetSize(&shader->Passes(), 3);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16LightAdapt* BSImagespaceShaderHDRDownSample16LightAdapt_ctor(BSImagespaceShaderHDRDownSample16LightAdapt* shader)
{
    ConstructShader(shader, "ISHDRDownSample16LightAdapt", "BSImagespaceShaderHDRDownSample16LightAdapt");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 19;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    shader->Bindings().inputCount = 3;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427ef8c0

// @f4 0x1427efea0
// BSImagespaceShaderHDRDownSample16Lum::BSImagespaceShaderHDRDownSample16Lum   bsimagespaceshaderhdr.h:74
namespace f4m_1427efeb0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16Lum
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308d9e8[];
extern void* DAT_14308da80[];
extern void* DAT_14308da98[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16Lum* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16Lum* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16Lum* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308d9e8;
    shader->shaderVtable = DAT_14308da80;
    shader->EffectVtable() = DAT_14308da98;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16Lum* BSImagespaceShaderHDRDownSample16Lum_ctor(BSImagespaceShaderHDRDownSample16Lum* shader)
{
    ConstructShader(shader, "ISHDRDownSample16Lum", "BSImagespaceShaderHDRDownSample16Lum");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427efeb0

// @f4 0x1427f0410
// BSImagespaceShaderHDRDownSample16LumCS::BSImagespaceShaderHDRDownSample16LumCS   bsimagespaceshaderhdrcs.h:92
namespace f4m_1427f0420 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f0420 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f0420
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f0420 vertexConstants; // 0x20
    ShaderNameArray_1427f0420 pixelConstants;  // 0x38
    ShaderNameArray_1427f0420 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample16LumCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample16LumCS@@6B@)
struct BSImagespaceShaderHDRDownSample16LumCS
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

    ShaderBindings_1427f0420& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f0420*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308e9d8[];
extern void* DAT_14308ea70[];
extern void* DAT_14308ea88[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample16LumCS shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample16LumCS* BSImagespaceShaderHDRDownSample16LumCS_ctor(BSImagespaceShaderHDRDownSample16LumCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample16LumCS");
    shader->primaryVtable = DAT_14308e9d8;
    shader->shaderVtable = DAT_14308ea70;
    shader->EffectVtable() = DAT_14308ea88;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f0420& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 3;
    ShaderNameArray_1427f0420& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample16LumCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("ScreenInfos");
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");

    ShaderNameArray_1427f0420& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f0420

// @f4 0x1427f0600
// BSImagespaceShaderHDRDownSample16LumClamp::BSImagespaceShaderHDRDownSample16LumClamp   bsimagespaceshaderhdr.h:258
namespace f4m_1427f0610 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderHDRDownSample16LumClamp
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_14308df98[];
extern void* DAT_14308e030[];
extern void* DAT_14308e048[];

void BSImagespaceShader_ctor(BSImagespaceShaderHDRDownSample16LumClamp* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderHDRDownSample16LumClamp* shader);

inline void ConstructShader(BSImagespaceShaderHDRDownSample16LumClamp* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_14308df98;
    shader->shaderVtable = DAT_14308e030;
    shader->EffectVtable() = DAT_14308e048;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISHDR";
}

BSImagespaceShaderHDRDownSample16LumClamp* BSImagespaceShaderHDRDownSample16LumClamp_ctor(BSImagespaceShaderHDRDownSample16LumClamp* shader)
{
    ConstructShader(shader, "ISHDRDownSample16LumClamp", "BSImagespaceShaderHDRDownSample16LumClamp");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 18;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("Param");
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");
    constants.Append("BlurOffsets[15]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 2;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427f0610

// @f4 0x1427f0b70
// BSImagespaceShaderHDRDownSample2LightAdaptCS::BSImagespaceShaderHDRDownSample2LightAdaptCS   bsimagespaceshaderhdrcs.h:163
namespace f4m_1427f0b80 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f0b80 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f0b80
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f0b80 vertexConstants; // 0x20
    ShaderNameArray_1427f0b80 pixelConstants;  // 0x38
    ShaderNameArray_1427f0b80 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample2LightAdaptCS image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample2LightAdaptCS@@6B@)
struct BSImagespaceShaderHDRDownSample2LightAdaptCS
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

    ShaderBindings_1427f0b80& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f0b80*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308eca8[];
extern void* DAT_14308ed40[];
extern void* DAT_14308ed58[];

void BSImagespaceComputeShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample2LightAdaptCS shader: its vtables, its three passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample2LightAdaptCS* BSImagespaceShaderHDRDownSample2LightAdaptCS_ctor(BSImagespaceShaderHDRDownSample2LightAdaptCS* shader)
{
    BSImagespaceComputeShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample2LightAdaptCS");
    shader->primaryVtable = DAT_14308eca8;
    shader->shaderVtable = DAT_14308ed40;
    shader->EffectVtable() = DAT_14308ed58;
    NiTArray_SetSize(&shader->Passes(), 3);

    ShaderBindings_1427f0b80& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427f0b80& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample2LightAdaptCS";
    bindings.entryName = "ISHDRCS";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("TimingData");
    constants.Append("Param");
    constants.Append("ScreenInfos");
    constants.Append("BlurScale");

    ShaderNameArray_1427f0b80& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("Adapt");

    bindings.inputCount = 3;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f0b80

// @f4 0x1427f0de0
// BSImagespaceShaderHDRDownSample4::BSImagespaceShaderHDRDownSample4   bsimagespaceshaderhdr.h:36
namespace f4m_1427f0df0 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f0df0 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f0df0
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f0df0 vertexConstants; // 0x20
    ShaderNameArray_1427f0df0 pixelConstants;  // 0x38
    ShaderNameArray_1427f0df0 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISHDRDownSample4 image space shader.  src: RTTI (??_7BSImagespaceShaderHDRDownSample4@@6B@)
struct BSImagespaceShaderHDRDownSample4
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

    ShaderBindings_1427f0df0& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f0df0*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_14308d858[];
extern void* DAT_14308d8f0[];
extern void* DAT_14308d908[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISHDRDownSample4 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderHDRDownSample4* BSImagespaceShaderHDRDownSample4_ctor(BSImagespaceShaderHDRDownSample4* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISHDRDownSample4");
    shader->primaryVtable = DAT_14308d858;
    shader->shaderVtable = DAT_14308d8f0;
    shader->EffectVtable() = DAT_14308d908;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f0df0& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f0df0& constants = bindings.pixelConstants;
    bindings.typeName = "BSImagespaceShaderHDRDownSample4";
    bindings.entryName = "ISHDR";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("DynamicResolutionParam");
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");

    ShaderNameArray_1427f0df0& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 2;
    bindings.passFlags = 47;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f0df0

// @f4 0x1427f4390
// BSImagespaceShaderNonHDRBlur13::BSImagespaceShaderNonHDRBlur13   bsimagespaceshaderblur.h:513
namespace f4m_1427f43a0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderNonHDRBlur13
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143088388[];
extern void* DAT_143088420[];
extern void* DAT_143088438[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur13* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur13* shader);

inline void ConstructShader(BSImagespaceShaderNonHDRBlur13* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143088388;
    shader->shaderVtable = DAT_143088420;
    shader->EffectVtable() = DAT_143088438;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderNonHDRBlur13* BSImagespaceShaderNonHDRBlur13_ctor(BSImagespaceShaderNonHDRBlur13* shader)
{
    ConstructShader(shader, "ISNonHDRBlur13", "BSImageSpaceShaderNonHDRBlur13");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 14;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427f43a0

// @f4 0x1427f4810
// BSImagespaceShaderNonHDRBlur15::BSImagespaceShaderNonHDRBlur15   bsimagespaceshaderblur.h:557
namespace f4m_1427f4820 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

// Appends uninitialized items, growing the array; returns the first new index or 0xFFFFFFFF.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                       uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = BSTArrayBase_AddUninitialized(&base, &allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderNonHDRBlur15
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_1430884d8[];
extern void* DAT_143088570[];
extern void* DAT_143088588[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur15* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur15* shader);

inline void ConstructShader(BSImagespaceShaderNonHDRBlur15* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_1430884d8;
    shader->shaderVtable = DAT_143088570;
    shader->EffectVtable() = DAT_143088588;
    NiTArray_SetSize(&shader->Passes(), 2);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISBlur";
}

BSImagespaceShaderNonHDRBlur15* BSImagespaceShaderNonHDRBlur15_ctor(BSImagespaceShaderNonHDRBlur15* shader)
{
    ConstructShader(shader, "ISNonHDRBlur15", "BSImageSpaceShaderNonHDRBlur15");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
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
    constants.Append("BlurOffsets[11]");
    constants.Append("BlurOffsets[12]");
    constants.Append("BlurOffsets[13]");
    constants.Append("BlurOffsets[14]");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");

    shader->Bindings().inputCount = 5;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427f4820

// @f4 0x1427f4d10
// BSImagespaceShaderNonHDRBlur3::BSImagespaceShaderNonHDRBlur3   bsimagespaceshaderblur.h:322
namespace f4m_1427f4d20 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f4d20 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f4d20
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f4d20 vertexConstants; // 0x20
    ShaderNameArray_1427f4d20 pixelConstants;  // 0x38
    ShaderNameArray_1427f4d20 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The non-HDR three-tap blur image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur3@@6B@)
struct BSImagespaceShaderNonHDRBlur3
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

    ShaderBindings_1427f4d20& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f4d20*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087cf8[];
extern void* DAT_143087d90[];
extern void* DAT_143087da8[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the non-HDR three-tap blur shader: its vtables, its passes, and the constant and
// texture names it binds.
BSImagespaceShaderNonHDRBlur3* BSImagespaceShaderNonHDRBlur3_ctor(BSImagespaceShaderNonHDRBlur3* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur3");
    shader->primaryVtable = DAT_143087cf8;
    shader->shaderVtable = DAT_143087d90;
    shader->EffectVtable() = DAT_143087da8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f4d20& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 4;
    ShaderNameArray_1427f4d20& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur3";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");

    ShaderNameArray_1427f4d20& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f4d20

// @f4 0x1427f4f40
// BSImagespaceShaderNonHDRBlur5::BSImagespaceShaderNonHDRBlur5   bsimagespaceshaderblur.h:356
namespace f4m_1427f4f50 {
// Grows the array's block to hold at least desired names.
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t desired, uint32_t itemSize);

// An array of shader constant and texture names.
struct ShaderNameArray_1427f4f50 : BSTArrayHeapAllocator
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
struct ShaderBindings_1427f4f50
{
    bool initialized;                          // 0x00
    const char* typeName;                      // 0x08
    const char* entryName;                     // 0x10
    uint32_t inputCount;                       // 0x18
    uint8_t passFlags;                         // 0x1c
    ShaderNameArray_1427f4f50 vertexConstants; // 0x20
    ShaderNameArray_1427f4f50 pixelConstants;  // 0x38
    ShaderNameArray_1427f4f50 textures;        // 0x50
};

struct PassArray;

// The shared shader helpers below take the non-HDR blur shader type, as the rest of this unit declares them.
struct BSImagespaceShaderNonHDRBlur11;

// The ISNonHDRBlur5 image space shader.  src: RTTI (??_7BSImagespaceShaderNonHDRBlur5@@6B@)
struct BSImagespaceShaderNonHDRBlur5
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

    ShaderBindings_1427f4f50& Bindings()
    {
        return *reinterpret_cast<ShaderBindings_1427f4f50*>(reinterpret_cast<char*>(this) + 0x1c0);
    }
};

extern void* DAT_143087e48[];
extern void* DAT_143087ee0[];
extern void* DAT_143087ef8[];

void BSImagespaceShader_ctor(BSImagespaceShaderNonHDRBlur11* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderNonHDRBlur11* shader);

// Sets up the ISNonHDRBlur5 shader: its vtables, its two passes, and the
// constant and texture names it binds.
BSImagespaceShaderNonHDRBlur5* BSImagespaceShaderNonHDRBlur5_ctor(BSImagespaceShaderNonHDRBlur5* shader)
{
    BSImagespaceShader_ctor(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader), "ISNonHDRBlur5");
    shader->primaryVtable = DAT_143087e48;
    shader->shaderVtable = DAT_143087ee0;
    shader->EffectVtable() = DAT_143087ef8;
    NiTArray_SetSize(&shader->Passes(), 2);

    ShaderBindings_1427f4f50& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.items.size + 6;
    ShaderNameArray_1427f4f50& constants = bindings.pixelConstants;
    bindings.typeName = "BSImageSpaceShaderNonHDRBlur5";
    bindings.entryName = "ISBlur";
    const uint32_t capacity = shader->Bindings().pixelConstants.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("BlurScale");
    constants.Append("BlurOffsets");
    constants.Append("BlurOffsets[1]");
    constants.Append("BlurOffsets[2]");
    constants.Append("BlurOffsets[3]");
    constants.Append("BlurOffsets[4]");

    ShaderNameArray_1427f4f50& textures = bindings.textures;
    textures.Append("Image");

    bindings.inputCount = 5;
    bindings.passFlags = 7;
    BSImagespaceShader_Initialize(reinterpret_cast<BSImagespaceShaderNonHDRBlur11*>(shader));
    return shader;
}
}   // namespace f4m_1427f4f50

// @f4 0x1427f90b0
// BSImagespaceShaderTemporalAAPowerArmorPipboy::BSImagespaceShaderTemporalAAPowerArmorPipboy   bsimagespaceshadertemporalaapipboy.h:65
namespace f4m_1427f90c0 {
// src: Reasoned from the heap allocator, size, and string entries.
class ShaderNameArray {
public:
    BSTArrayHeapAllocator heap;
    BSTArrayBase entries;

    void Reserve(uint32_t count);
    void PushBack(const char* const& name);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);

inline void ShaderNameArray::Reserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&heap);
    BSTArrayBase_SetAllocSize(entries, allocator, heap.capacity, count, sizeof(const char*));
}

inline void ShaderNameArray::PushBack(const char* const& name)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&heap);
    uint32_t index = entries.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
    if (index != UINT32_MAX) {
        new (static_cast<const char**>(heap.data) + index) const char*(name);
    }
}

// src: RTTI
class BSImagespaceShaderTemporalAAPowerArmorPipboy {
public:
    BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor();

    const void* shaderVtable;
    uint32_t unknown008;
    uint32_t unknown00C;
    const void* reloadShaderVtable;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    const void* effectVtable;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t effectInputs;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;

    // src: Reasoned from the shader identifiers and the constant and texture names.
    const char* className;
    const char* techniqueName;
    uint32_t passCount;
    uint8_t shaderVariant;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    ShaderNameArray constantNames;
    ShaderNameArray textureNames;
};

extern const void* const DAT_14308d158[];
extern const void* const DAT_14308d1f0[];
extern const void* const DAT_14308d208[];

void BSImagespaceShader_ctor(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader, const char* name);
void NiTArray_SetSize(uint64_t* effectInputs, uint32_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderTemporalAAPowerArmorPipboy* shader);

// src: RTTI and the shader identifiers initialized by the constructor.
BSImagespaceShaderTemporalAAPowerArmorPipboy* BSImagespaceShaderTemporalAAPowerArmorPipboy::BSImagespaceShaderTemporalAAPowerArmorPipboy_ctor()
{
    BSImagespaceShader_ctor(this, "ISTemporalAAPowerArmorPipboy");
    shaderVtable = DAT_14308d158;
    reloadShaderVtable = DAT_14308d1f0;
    effectVtable = DAT_14308d208;
    NiTArray_SetSize(&effectInputs, 7);

    className = "BSImagespaceShaderTemporalAAPowerArmorPipboy";
    techniqueName = "ISTemporalAA";
    uint32_t constantCount = constantNames.entries.size + 7;
    uint32_t constantCapacity = constantNames.heap.capacity;
    constantNames.Reserve(constantCapacity > constantCount ? constantCapacity : constantCount);
    constantNames.PushBack("InverseSize_MaxUV");
    constantNames.PushBack("UVOffset_SampleWeight8_Zero");
    constantNames.PushBack("SampleWeights0123");
    constantNames.PushBack("SampleWeights4567");
    constantNames.PushBack("LowFrequency_HighFrequency_Sharpen_Overlay");
    constantNames.PushBack("PreviousInverseSize_PreviousMaxUV");

    textureNames.PushBack("source");
    textureNames.PushBack("accumulationBuffer");
    textureNames.PushBack("motionBuffer");
    textureNames.PushBack("depthBuffer");
    textureNames.PushBack("effectMask");

    shaderVariant = 4;
    passCount = 1;
    BSImagespaceShader_Initialize(this);
    return this;
}
}   // namespace f4m_1427f90c0

// @f4 0x1427f9740
// BSImagespaceShaderVLSApplication::BSImagespaceShaderVLSApplication   bsimagespaceshadervls.h:1396
namespace f4m_1427f9750 {
extern const char DAT_1430920b8[], DAT_1430920d0[], DAT_143091664[], DAT_143091990[], DAT_1430920f8[], DAT_143092108[], DAT_143086e44[], DAT_143092118[], DAT_143084c60[];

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



class BSImagespaceShaderVLSApplication : public BSImagespaceShader_FUN_1428c8150 { // src: named vtables
public:
    BSImagespaceShaderVLSApplication() throw();
    virtual void ApplyShader();
    virtual void Reload();
    virtual void ApplyEffect();
};

void NiTArray_SetSize(ImageSpaceParameters*, uint32_t) throw();
void BSImagespaceShader_Initialize(BSImagespaceShader_FUN_1428c8150*) throw();

BSImagespaceShaderVLSApplication::BSImagespaceShaderVLSApplication() throw()
    : BSImagespaceShader_FUN_1428c8150(DAT_1430920b8)
{
    NiTArray_SetSize(&vertexParameters, 4);
    uint32_t requested = pixelConstants.entries.size + 3;
    ShaderParameterNames& names = pixelConstants;
    vertexProgram = DAT_1430920d0;
    pixelProgram = DAT_143091664;
    const uint32_t capacity = pixelConstants.allocator.capacity;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&names.allocator);
        if (capacity > requested)
            requested = capacity;
        BSTArrayBase_SetAllocSize(&names.entries, reserve, names.allocator.capacity, requested, sizeof(const char*));
    }
    names.Add(DAT_143091990);
    names.Add(DAT_1430920f8);
    names.Add(DAT_143092108);
    pixelSamplers.Add(DAT_143086e44);
    pixelSamplers.Add(DAT_143092118);
    pixelSamplers.Add(DAT_143084c60);
    shaderVariant = 1;
    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427f9750

// @f4 0x1427f9b60
// BSImagespaceShaderVLSScatterAccum::BSImagespaceShaderVLSScatterAccum   bsimagespaceshadervls.h:791
namespace f4m_1427f9b70 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSScatterAccum
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    void*& SliceState()
    {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x240);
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

extern void* DAT_143091ca8[];
extern void* DAT_143091d40[];
extern void* DAT_143091d58[];

void BSImagespaceShader_ctor(BSImagespaceShaderVLSScatterAccum* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderVLSScatterAccum* shader);

inline void ConstructShader(BSImagespaceShaderVLSScatterAccum* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143091ca8;
    shader->shaderVtable = DAT_143091d40;
    shader->EffectVtable() = DAT_143091d58;
    shader->SliceState() = 0;
    NiTArray_SetSize(&shader->Passes(), 6);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS_ScatterAccum";
}

BSImagespaceShaderVLSScatterAccum* BSImagespaceShaderVLSScatterAccum_ctor(BSImagespaceShaderVLSScatterAccum* shader)
{
    ConstructShader(shader, "ISVLSScatterAccum", "BSImagespaceShaderVLSScatterAccum");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");
    textures.Append("scatter");
    textures.Append("scatter_z");

    shader->Bindings().inputCount = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427f9b70

// @f4 0x1427fa150
// BSImagespaceShaderVLSSliceCoord::BSImagespaceShaderVLSSliceCoord   bsimagespaceshadervls.h:54
namespace f4m_1427fa160 {
// Element-count part with the capacity change that keeps at least the current size.
struct NameArrayBase : BSTArrayBase {
    bool BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
};

// Array of constant or texture names.
struct NameArray : BSTArrayHeapAllocator, NameArrayBase {
    void SetCapacity(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        BSTArrayBase_SetAllocSize(functor, capacity, newCapacity, sizeof(const char*));
    }
    void PushBack(const char* name)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
            new (static_cast<const char**>(data) + index) const char*(name);
    }
};

// Fixed table of shader resource slots with a 16-bit count.
struct ShaderSlotTable {
    void* unk00;
    void** slots;
    uint16_t count;
    uint16_t capacity;
    uint16_t used;
    uint16_t unk16;
    void NiTArray_SetSize(uint16_t newCount);
};

extern const void* DAT_143091378[];
extern const void* DAT_143091410[];
extern const void* DAT_143091428[];

class BSImagespaceShaderVLSSliceCoord {
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* reloadShaderVtable;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    const void* const* imageSpaceEffectVtable;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    ShaderSlotTable slots;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    const char* shaderName;
    const char* techniqueName;
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    NameArray constants;
    NameArray textures;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    void* unk240;

    void BSImagespaceShader_Initialize();
    BSImagespaceShaderVLSSliceCoord* BSImagespaceShaderVLSSliceCoord_ctor();
};
void BSImagespaceShader_ctor(BSImagespaceShaderVLSSliceCoord* shader, const char* name);

BSImagespaceShaderVLSSliceCoord* BSImagespaceShaderVLSSliceCoord::BSImagespaceShaderVLSSliceCoord_ctor()
{
    BSImagespaceShader_ctor(this, "ISVLSCoord");
    vtable = DAT_143091378;
    reloadShaderVtable = DAT_143091410;
    unk240 = 0;
    imageSpaceEffectVtable = DAT_143091428;
    slots.NiTArray_SetSize(3);
    shaderName = "BSImagespaceShaderVLSSliceCoord";
    techniqueName = "ISVLS_Coord";
    uint32_t count = constants.size + 2;
    constants.SetCapacity(constants.capacity > count ? constants.capacity : count);
    constants.PushBack("islightonscreen_znear_zfar");
    constants.PushBack("lightscreenpos_numslice_numsampperslice");
    textures.PushBack("Image");
    textures.PushBack("Depth");
    unk1D8 = 1;
    BSImagespaceShader_Initialize();
    return this;
}
}   // namespace f4m_1427fa160

// @f4 0x1427fa6c0
// BSImagespaceShaderVLSSliceScatterRay::BSImagespaceShaderVLSSliceScatterRay   bsimagespaceshadervls.h:353
namespace f4m_1427fa6d0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSSliceScatterRay
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

    void**& EffectVtable()
    {
        return *reinterpret_cast<void***>(reinterpret_cast<char*>(this) + 0x118);
    }

    void*& SliceState()
    {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x240);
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

extern void* DAT_143091828[];
extern void* DAT_1430918c0[];
extern void* DAT_1430918d8[];

void BSImagespaceShader_ctor(BSImagespaceShaderVLSSliceScatterRay* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderVLSSliceScatterRay* shader);

inline void ConstructShader(BSImagespaceShaderVLSSliceScatterRay* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143091828;
    shader->shaderVtable = DAT_1430918c0;
    shader->EffectVtable() = DAT_1430918d8;
    shader->SliceState() = 0;
    NiTArray_SetSize(&shader->Passes(), 6);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS_SliceScatterRay";
}

BSImagespaceShaderVLSSliceScatterRay* BSImagespaceShaderVLSSliceScatterRay_ctor(BSImagespaceShaderVLSSliceScatterRay* shader)
{
    ConstructShader(shader, "ISVLSSliceScatterRay", "BSImagespaceShaderVLSSliceScatterRay");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");
    textures.Append("slice_coord");
    textures.Append("slice_camz");

    shader->Bindings().inputCount = 1;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427fa6d0

// @f4 0x1427fae70
// BSImagespaceShaderVLSSpotLight::BSImagespaceShaderVLSSpotLight   bsimagespaceshadervls.h:1286
namespace f4m_1427fae80 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ShaderNameAllocator;

// Grows the array to at least the requested capacity.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, uint32_t capacity,
                   uint32_t desired, uint32_t itemSize);

struct ShaderNameArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Reserve(uint32_t desired)
    {
        ShaderNameAllocator allocator(&heap);
        BSTArrayBase_SetAllocSize(&base, &allocator, heap.capacity, desired, sizeof(const char*));
    }

    void Append(const char* name)
    {
        ShaderNameAllocator allocator(&heap);
        const uint32_t index = base.AddUninitialized(allocator, heap.capacity, sizeof(const char*));
        if (index != 0xFFFFFFFF)
        {
            typedef const char* ShaderName;
            new (static_cast<const char**>(heap.data) + index) ShaderName(name);
        }
    }
};

struct ShaderBindings
{
    bool initialized;                 // 0x1c0
    const char* typeName;             // 0x1c8
    const char* entryName;            // 0x1d0
    uint32_t inputCount;              // 0x1d8
    uint8_t passFlags;                // 0x1dc
    ShaderNameArray vertexConstants;  // 0x1e0
    ShaderNameArray pixelConstants;   // 0x1f8
    ShaderNameArray textures;         // 0x210
};

struct PassArray;

struct BSImagespaceShaderVLSSpotLight
{
    void** primaryVtable;   // 0x000
    void* renderState;      // 0x008
    void** shaderVtable;    // 0x010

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

extern void* DAT_143091e48[];
extern void* DAT_143091ee0[];
extern void* DAT_143091ef8[];

void BSImagespaceShader_ctor(BSImagespaceShaderVLSSpotLight* shader, const char* program);
void NiTArray_SetSize(PassArray* passes, uint16_t count);
void BSImagespaceShader_Initialize(BSImagespaceShaderVLSSpotLight* shader);

inline void ConstructShader(BSImagespaceShaderVLSSpotLight* shader, const char* name, const char* typeName)
{
    BSImagespaceShader_ctor(shader, name);
    shader->primaryVtable = DAT_143091e48;
    shader->shaderVtable = DAT_143091ee0;
    shader->EffectVtable() = DAT_143091ef8;
    NiTArray_SetSize(&shader->Passes(), 4);
    shader->Bindings().typeName = typeName;
    shader->Bindings().entryName = "ISVLS";
}

BSImagespaceShaderVLSSpotLight* BSImagespaceShaderVLSSpotLight_ctor(BSImagespaceShaderVLSSpotLight* shader)
{
    ConstructShader(shader, "ISVLSSpotLight", "BSImagespaceShaderVLSSpotLight");

    ShaderBindings& bindings = shader->Bindings();
    const uint32_t required = shader->Bindings().pixelConstants.base.size + 16;
    ShaderNameArray& constants = bindings.pixelConstants;
    const uint32_t capacity = shader->Bindings().pixelConstants.heap.capacity;
    constants.Reserve(capacity > required ? capacity : required);
    constants.Append("lightcenter");
    constants.Append("lightposition");
    constants.Append("globalvieworigin");
    constants.Append("lightrightdir");
    constants.Append("lightspecularscale");
    constants.Append("lightspotdir");
    constants.Append("vls_numsamples_zfar_znear_zscale");
    constants.Append("localtolights");
    constants.Append("localtolightt");
    constants.Append("localtolightr");
    constants.Append("localtolightq");
    constants.Append("vlsattenuationscaleunknown");
    constants.Append("worldtolights");
    constants.Append("worldtolightt");
    constants.Append("worldtolightr");
    constants.Append("worldtolightq");

    ShaderNameArray& textures = bindings.textures;
    textures.Append("Image");
    textures.Append("ShadowMap");
    textures.Append("Depth");

    shader->Bindings().inputCount = 2;
    shader->Bindings().passFlags = 0x2f;
    BSImagespaceShader_Initialize(shader);
    return shader;
}
}   // namespace f4m_1427fae80

// @f4 0x1427fbc40
// BSImagespaceShaderWaterDisplacementClearSimulation::BSImagespaceShaderWaterDisplacementClearSimulation   bsimagespaceshaderwaterdisplacement.h:47
namespace f4m_1427fbc50 {
extern "C" void BSImagespaceShader_ctor(void* self, const char* name);
extern "C" void NiTArray_SetSize(void* self, int value);
extern "C" void BSImagespaceShader_Initialize(void* self);

extern "C" void* DAT_14308faf8;
extern "C" void* DAT_14308fb90;
extern "C" void* DAT_14308fba8;

struct BSImagespaceShaderWaterDisplacementClearSimulation_1427fbc50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x100];
    uint64_t unk118;
    uint8_t unk120[0x38];
    uint64_t unk158;
    uint8_t unk160[0x68];
    const char* unk1c8;
    const char* unk1d0;
};

extern "C" void* BSImagespaceShaderWaterDisplacementClearSimulation_ctor(BSImagespaceShaderWaterDisplacementClearSimulation_1427fbc50* self)
{
    BSImagespaceShader_ctor(self, "ISWaterDisplacementClearSimulation");
    self->unk00 = (uint64_t)&DAT_14308faf8;
    self->unk10 = (uint64_t)&DAT_14308fb90;
    self->unk118 = (uint64_t)&DAT_14308fba8;
    NiTArray_SetSize(&self->unk158, 1);
    self->unk1c8 = "BSISWaterDisplacementClearSimulation";
    self->unk1d0 = "ISWaterDisplacement";
    BSImagespaceShader_Initialize(self);
    return self;
}
}   // namespace f4m_1427fbc50

// @f4 0x1427fbcc0
// BSImagespaceShaderWaterDisplacementNormals::BSImagespaceShaderWaterDisplacementNormals   bsimagespaceshaderwaterdisplacement.h:267
namespace f4m_1427fbcd0 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterDisplacementNormals : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementNormals();
};

static_assert(sizeof(BSImagespaceShaderWaterDisplacementNormals) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fbcd0
BSImagespaceShaderWaterDisplacementNormals::BSImagespaceShaderWaterDisplacementNormals()
    : BSImagespaceShader("ISWaterDisplacementNormals")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterDisplacementNormals";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("DisplaceMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fbcd0

// @f4 0x1427fbf60
// BSImagespaceShaderWaterDisplacementRainRipple::BSImagespaceShaderWaterDisplacementRainRipple   bsimagespaceshaderwaterdisplacement.h:124
namespace f4m_1427fbf70 {
struct Object;

struct Member158_Object
{
	char data[0x70];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0x38];
	Member158_Object k158;
	char* p1c8;
	char* p1d0;
};

extern char DAT_143090148[];
extern char DAT_14308fc58[];
extern char DAT_143090128[];
extern void* DAT_143090018[];
extern void* DAT_1430900b0[];
extern void* DAT_1430900c8[];
void BSImagespaceShader_ctor(Object*, void*);
void NiTArray_SetSize(void*, unsigned int);
void BSImagespaceShader_Initialize(Object*);

Object* BSImagespaceShaderWaterDisplacementRainRipple_ctor(Object* apThis)
{
	BSImagespaceShader_ctor(apThis, DAT_143090128);
	apThis->pVtable = DAT_143090018;
	apThis->pVtable10 = DAT_1430900b0;
	apThis->pVtable118 = DAT_1430900c8;
	NiTArray_SetSize(&apThis->k158, 1);
	apThis->p1c8 = DAT_143090148;
	apThis->p1d0 = DAT_14308fc58;
	BSImagespaceShader_Initialize(apThis);
	return apThis;
}
}   // namespace f4m_1427fbf70

// @f4 0x1427fbfe0
// BSImagespaceShaderWaterDisplacementTexOffset::BSImagespaceShaderWaterDisplacementTexOffset   bsimagespaceshaderwaterdisplacement.h:69
namespace f4m_1427fbff0 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterDisplacementTexOffset : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementTexOffset();
};

static_assert(sizeof(BSImagespaceShaderWaterDisplacementTexOffset) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fbff0
BSImagespaceShaderWaterDisplacementTexOffset::BSImagespaceShaderWaterDisplacementTexOffset()
    : BSImagespaceShader("ISWaterDisplacementTexOffset")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterDisplacementTexOffset";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("DisplaySampler");

    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fbff0

// @f4 0x1427fc3e0
// BSImagespaceShaderWaterRainHeightmap::BSImagespaceShaderWaterRainHeightmap   bsimagespaceshaderwaterdisplacement.h:176
namespace f4m_1427fc3f0 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterRainHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterRainHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterRainHeightmap) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc3f0
BSImagespaceShaderWaterRainHeightmap::BSImagespaceShaderWaterRainHeightmap()
    : BSImagespaceShader("ISWaterRainHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterRainHeightmap";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("HeightMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fc3f0

// @f4 0x1427fc680
// BSImagespaceShaderWaterSmoothHeightmap::BSImagespaceShaderWaterSmoothHeightmap   bsimagespaceshaderwaterdisplacement.h:237
namespace f4m_1427fc690 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterSmoothHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterSmoothHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterSmoothHeightmap) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc690
BSImagespaceShaderWaterSmoothHeightmap::BSImagespaceShaderWaterSmoothHeightmap()
    : BSImagespaceShader("ISWaterSmoothHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterSmoothHeightmap";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("HeightMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fc690

// @f4 0x1427fc920
// BSImagespaceShaderWaterWadingHeightmap::BSImagespaceShaderWaterWadingHeightmap   bsimagespaceshaderwaterdisplacement.h:146
namespace f4m_1427fc930 {
bool BSTArrayBase_SetAllocSize(BSTArrayBase& array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t requestedCapacity, uint32_t itemSize);

// src: PC_PDB_2019 0x1406090a0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator {
public:
    bool SetAllocSize(uint32_t requestedCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(elements, allocator, this->capacity, requestedCapacity, sizeof(T));
    }

    uint32_t GetSize() const
    {
        return elements.size;
    }

    uint32_t GetCapacity() const
    {
        return this->capacity;
    }

    template <class Value>
    uint32_t Add(Value value)
    {
        const uint32_t index = AddUninitialized();
        if (index != UINT32_MAX) {
            ConstructItems(index, 1, value);
        }
        return index;
    }

private:
    uint32_t AddUninitialized()
    {
        const uint32_t capacity = GetCapacity();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return elements.AddUninitialized(allocator, capacity, sizeof(T));
    }

    template <class Value>
    void ConstructItems(uint32_t start, uint32_t count, Value value)
    {
        T* item = static_cast<T*>(this->data) + start;
        for (uint32_t index = 0; index < count; ++index) {
            new (item + index) T(value);
        }
    }

    BSTArrayBase elements;
};

// src: RTTI.
class NiRefObject {
public:
    virtual void DeleteThis();

protected:
    uint32_t refCount;
};

// src: RTTI.
class BSReloadShaderI {
public:
    virtual void ReloadShaders(bool clearCache);
};

namespace BSGraphics {
class VertexShader;
class PixelShader;
class HullShader;
class DomainShader;
class ComputeShader;
}

// src: reasoned layout for the shader technique maps.
template <class Shader>
struct ShaderTechniqueMap {
    struct Entry;
    Entry* entries;
    const Entry* endMarker;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint32_t growBy;
    Shader* defaultShader;
    Entry* freeEntries;
};

// src: RTTI.
class BSShader : public NiRefObject, public BSReloadShaderI {
protected:
    uint32_t shaderType;
    const char* shaderFileName;
    ShaderTechniqueMap<BSGraphics::VertexShader> vertexShaders;
    ShaderTechniqueMap<BSGraphics::PixelShader> pixelShaders;
    ShaderTechniqueMap<BSGraphics::HullShader> hullShaders;
    ShaderTechniqueMap<BSGraphics::DomainShader> domainShaders;
    ShaderTechniqueMap<BSGraphics::ComputeShader> computeShaders;
};

// src: RTTI.
template <class T>
class NiTMallocInterface;

template <class T, class Allocator = NiTMallocInterface<T>>
class NiTArray {
public:
    virtual void Free();
    void SetSize(uint32_t size);

protected:
    T* data;
    uint16_t capacity;
    uint16_t size;
    uint16_t filledSize;
    uint16_t growBy;
};

class ImageSpaceEffectParam;
class ImageSpaceTexture;
class BSTriShape;

// src: RTTI for the class, reasoned names for the layout members.
class ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    class EffectInput;
    bool active;
    NiTArray<ImageSpaceEffect*> effects;
    NiTArray<ImageSpaceEffectParam*> effectParameters;
    NiTArray<ImageSpaceTexture*> textures;
    NiTArray<EffectInput*> effectInputs;
    NiTArray<int*> effectTextureIndices;
    NiTArray<int*> effectTargetIndices;
    ImageSpaceEffectParam* parameters;
    uint32_t inputCount;
    uint32_t targetCount;
};

// src: RTTI for the class, reasoned names for the layout members.
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    BSImagespaceShader(const char* shaderName);
    virtual void Render(BSTriShape* shape, ImageSpaceEffectParam* parameters);

protected:
    const char* techniqueName;
    const char* effectName;
    BSGraphics::ComputeShader* computeShader;
    BSTArray<uint32_t> samplerIndices;
    BSTArray<const char*> constantNames;
    BSTArray<const char*> textureNames;
    BSTArray<const char*> unorderedAccessNames;
};

// src: RTTI.
class BSImagespaceShaderWaterWadingHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterWadingHeightmap();
};

static_assert(sizeof(BSImagespaceShaderWaterWadingHeightmap) == 0x240, "Shader size");

void BSImagespaceShader_Initialize(BSImagespaceShader* shader);

// src: PC_PDB_2019 0x1427fc930
BSImagespaceShaderWaterWadingHeightmap::BSImagespaceShaderWaterWadingHeightmap()
    : BSImagespaceShader("ISWaterWadingHeightmap")
{
    textures.SetSize(2);
    techniqueName = "BSISWaterWadingHeightmap";
    effectName = "ISWaterDisplacement";

    const uint32_t constantCount = constantNames.GetSize() + 6;
    const uint32_t capacity = constantNames.GetCapacity();
    constantNames.SetAllocSize(capacity > constantCount ? capacity : constantCount);
    constantNames.Add("Time");
    constantNames.Add("BlendAmount");
    constantNames.Add("TextureOffset");
    constantNames.Add("fDamp");
    constantNames.Add("RainVars");
    constantNames.Add("WadingVars");
    textureNames.Add("HeightMap");

    BSImagespaceShader_Initialize(this);
}
}   // namespace f4m_1427fc930

// @f4 0x1427fcbc0
// ImageSpaceData::ImageSpaceData
namespace f4m_1427fcbd0 {
void ImageSpaceBaseData_ctor(void* apThis);

void* ImageSpaceData_ctor(void* apThis)
{
	ImageSpaceBaseData_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1427fcbd0

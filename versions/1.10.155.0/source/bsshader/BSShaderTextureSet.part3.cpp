#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1427bce30
// BSTextureSet::AttemptPrefetch   bsshadertextureset.cpp:66
namespace f4m_1427bce40 {
class NiTexture;
template <class T>
class NiPointer;

class BSShaderProperty {
public:
    enum TextureTypeEnum : int;
};

extern __declspec(thread) bool bAllowDegrade;

namespace BSResource {
enum ErrorCode : int;

template <class T, class A>
class Entry;

template <class T>
class EntryDB;

template <class DB, class DBEntry>
struct EntryDBTraits {
    struct CArgs;
};

template <class E, class DB>
class RHandleType {
public:
    E* pEntry;
};
}  // namespace BSResource

namespace BSTextureDB {
struct DBTraits;

class NameContext {
public:
    NameContext(const char* name) throw();
    ~NameContext() throw();

    char m_buffer[260];
    const char* m_resolved;
};

BSResource::ErrorCode RequestStreamerPrefetch(
    const char* name,
    BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
                          BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> >& handle,
    bool useAlternate, unsigned int levelA, unsigned int priority, bool bSRGB, bool flag) throw();
}  // namespace BSTextureDB

class NiTexture {
public:
    static unsigned int QLoadLevel() throw();
};

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

class BSTextureSet {
public:
    struct PrefetchArgs {
        BSShaderProperty::TextureTypeEnum eTextureType;
        bool bSRGB;
    };

    void AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA, unsigned int auiArgCount,
                         unsigned int auiPriority) const;
};

typedef const char* (*TextureNameFn)(const BSTextureSet* self, int textureType);

// src: PC_PDB_2019 0x1427bce40
void BSTextureSet::AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA,
                                   unsigned int auiArgCount, unsigned int auiPriority) const {
    if (auiArgCount == 0) {
        return;
    }

    PrefetchArgs const* args = apArgsA;
    size_t remaining = auiArgCount;
    do {
        const int textureType = args->eTextureType;
        const bool bSRGB = args->bSRGB;
        TextureNameFn* vtbl = *(TextureNameFn* const*)this;
        const char* name = vtbl[41](this, textureType);
        if (name != nullptr) {
            BSTextureDB::NameContext ctx(name);
            const char* resolved = ctx.m_resolved;
            BSTextureDB::RequestStreamerPrefetch(resolved, apOutHandles[textureType], textureType == 4,
                                                 NiTexture::QLoadLevel(), auiPriority, bSRGB, bAllowDegrade);
        }
        ++args;
    } while (--remaining != 0);
}
}   // namespace f4m_1427bce40

// @f4 0x1427bcf60
// BSTextureSet::GetTextureFileID   bsshadertextureset.cpp:118
namespace f4m_1427bcf70 {
extern "C" void BSTextureDB_NameContext_ctor(void* self, void* obj);
extern "C" void* BSResource_ID_ctor(void* self, void* a);
extern "C" void BSTextureDB_NameContext_dtor(void* self);

struct Cls_1427bcf70 {
    uint8_t unk00[0x148];
};

struct Out_1427bcf70 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" bool BSTextureSet_GetTextureFileID(Cls_1427bcf70* self, void* a2, Out_1427bcf70* out)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void* (*Fn_148)(Cls_1427bcf70*, void*);
    void* rax = reinterpret_cast<Fn_148>(vtbl[0x148 / 8])(self, a2);
    bool bl = rax != nullptr;
    if (bl) {
        uint8_t buf[0x120];
        BSTextureDB_NameContext_ctor(buf + 0x10, rax);
        void* rdx = *reinterpret_cast<void**>(buf + 0x118);
        void* rax2 = BSResource_ID_ctor(buf, rdx);
        uint8_t* p = static_cast<uint8_t*>(rax2);
        out->unk08 = *reinterpret_cast<uint32_t*>(p + 8);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(p);
        uint64_t rdx2 = *reinterpret_cast<uint32_t*>(p + 4);
        rdx2 <<= 0x20;
        rdx2 |= ecx;
        *reinterpret_cast<uint32_t*>(out) = static_cast<uint32_t>(rdx2);
        rdx2 >>= 0x20;
        out->unk04 = static_cast<uint32_t>(rdx2);
        BSTextureDB_NameContext_dtor(buf + 0x10);
    }
    return bl;
}
}   // namespace f4m_1427bcf70

// @f4 0x1427bd070
// BSShaderTextureSet::LoadBinary   bsshadertextureset.cpp:150
namespace f4m_1427bd080 {
struct BSFixedString_1427bd080
{
    const char* data;
};

// The binary input of a stream.
struct StreamInput_1427bd080
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

// src: RTTI
class NiStream
{
public:
    void NiStream_LoadCStringAsFixedString(BSFixedString_1427bd080* string); // reads a string

    uint8_t                unk000[0x398];
    StreamInput_1427bd080* input; // 0x398
};

// src: RTTI
class BSShaderTextureSet
{
public:
    void BSShaderTextureSet_LoadBinary(NiStream* stream);

    uint8_t                 unk00[0x10];
    BSFixedString_1427bd080 textures[1]; // 0x10
};

void NiObject_LoadBinary(BSShaderTextureSet* object, NiStream* stream); // base class load

// Loads the texture paths: a count, then one string per texture.
void BSShaderTextureSet::BSShaderTextureSet_LoadBinary(NiStream* stream)
{
    NiObject_LoadBinary(this, stream);
    StreamInput_1427bd080* in = stream->input;
    int32_t count = 0;
    in->position += in->Read(&count, 4);
    for (int32_t i = 0; i < count; ++i)
    {
        stream->NiStream_LoadCStringAsFixedString(&textures[i]);
    }
}
}   // namespace f4m_1427bd080

// @f4 0x1427bd120
// BSShaderTextureSet::SaveBinary   bsshadertextureset.cpp:171
namespace f4m_1427bd130 {
// src: modding community (NiBinaryStream: Write is slot 6, the count so far at +8)
class TextureSetBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05();
    virtual size_t Write(const void* buffer, size_t bytes);   // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its output stream at +0x3A0)
struct TextureSetStream {
    uint8_t unk000[0x3a0];
    TextureSetBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void TextureSetSaveBinary(TextureSetStream& stream, const T& value)
{
    TextureSetBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSShaderTextureSet@@); the fields this function saves
struct BSShaderTextureSetView {
    uint8_t unk00[0x10];
    uint8_t textures[10][8];   // 10 (ten BSFixedString paths)
};

void NiObject_SaveBinary(BSShaderTextureSetView* set, TextureSetStream& stream);   // NiObject::SaveBinary
const char* BSFixedString_QString(const void* path);                                // BSFixedString::c_str
void NiStream_SaveCString(TextureSetStream& stream, const char* text);             // NiStream::SaveCString

// src: RTTI (slot 30 of BSShaderTextureSet's vtable) and Gamebryo (SaveBinary): the base object, the texture count
// (10), then each texture path.
void SaveBinary(BSShaderTextureSetView* set, TextureSetStream& stream)
{
    NiObject_SaveBinary(set, stream);
    uint32_t count = 10;
    TextureSetSaveBinary(stream, count);
    for (uint32_t i = 0; i < 10; ++i) {
        NiStream_SaveCString(stream, BSFixedString_QString(set->textures[i]));
    }
}
}   // namespace f4m_1427bd130

// @f4 0x1427bd2e0
// BSShaderTextureSet::GetTexture   bsshadertextureset.cpp:217
namespace f4m_1427bd2f0 {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
};
class NiGeometry : public NiObject {
};
class BSTriShape : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: RTTI (NiTexture)
class NiTexture : public NiObject {
};

// src: PDB 1.10.155 (BSShaderProperty::TextureTypeEnum)
class BSShaderProperty {
public:
    enum TextureTypeEnum { TEXTYPE_DIFFUSE = 0, TEXTYPE_NORMAL = 1, TEXTYPE_GLOW = 2, TEXTYPE_HEIGHT = 3, TEXTYPE_ENV = 4 };
};

// src: PDB 1.10.155 (BSShaderTextureSet: size 0x60, GetTextureFilename at vtable offset 0x148, GetTexture at 0x158; the texture-name array at +0x10 is left as a gap)
class BSShaderTextureSet : public NiObject {
public:
    virtual ~BSShaderTextureSet();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual void unknown150();
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const;

    unsigned char unknownData010[0x50];
};

// src: PDB 1.10.155 (BSShaderManager::GetTexture, static: const char*, bool, NiPointer<NiTexture>&, bool, bool, bool)
class BSShaderManager {
public:
    static void GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
};

extern __declspec(thread) bool bAllowDegrade;
extern NiPointer<NiTexture> DAT_146541ff8;
extern NiPointer<NiTexture> DAT_146542000;

// src: PC_PDB_2019 0x1427bd2f0
void BSShaderTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const
{
    const char* pcName = GetTextureFilename(aiType);
    if (pcName && *pcName) {
        BSShaderManager::GetTexture(pcName, true, aspTexture, aiType == BSShaderProperty::TEXTYPE_ENV, abSRGB, bAllowDegrade);
        return;
    }
    aspTexture = abSRGB ? DAT_146542000 : DAT_146541ff8;
}
}   // namespace f4m_1427bd2f0

// @f4 0x1427bd3b0
// BSShaderTextureSet::SetTextureFilename   bsshadertextureset.cpp:240
namespace f4m_1427bd3c0 {
struct FixedTexturePath
{
    const char* text;
};

struct ShaderTextureSet
{
    void* dispatch;
    uint64_t referenceState;
    FixedTexturePath paths[8];

    void BSShaderTextureSet_SetTextureFilename(int32_t slot, const char* path);
};

extern FixedTexturePath DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(FixedTexturePath* path, const char* text);
void BSFixedString_op_shift_left(FixedTexturePath* path, const char* text);
void BSFixedString_op_assign(FixedTexturePath* path, const FixedTexturePath* source);
void QEmptyString_2_destroy_empty();
void atexit_f(void (*cleanup)());

void ShaderTextureSet::BSShaderTextureSet_SetTextureFilename(int32_t slot, const char* path)
{
    if (path && *path)
        return BSFixedString_op_shift_left(&paths[slot], path);

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return BSFixedString_op_assign(&paths[slot], &DAT_1458d4170);
}
}   // namespace f4m_1427bd3c0

// @f4 0x1427bd440
// BSShaderTextureSet::CopyTextureFileNames   bsshadertextureset.cpp:253
namespace f4m_1427bd450 {
// Refcounted slot assignment: *dst = *src (src: callee at 0x141b41ed0).
void BSFixedString_op_assign(void** dst, void** src);

struct TargetData {
    uint64_t m_header[2];
    void* m_slots[10];
};

void BSShaderTextureSet_CopyTextureFileNames(TargetData* self, TargetData* other)
{
    for (int i = 0; i < 10; ++i) {
        BSFixedString_op_assign(&self->m_slots[i], &other->m_slots[i]);
    }
}
}   // namespace f4m_1427bd450

// @f4 0x142b49ba0
// `dynamic initializer for 'BSShaderTextureSet::ms_RTTI''   bsshadertextureset.cpp:141
namespace f4m_142b49bb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderTextureSet_ms_RTTI;
extern TypeInfo BSTextureSet_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderTextureSet type by name.  src: STRING "BSShaderTextureSet"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderTextureSet_ms_RTTI, "BSShaderTextureSet", &BSTextureSet_ms_RTTI);
}
}   // namespace f4m_142b49bb0

// @f4 0x142b49bc0
// `dynamic initializer for 'BSTextureSet::ms_RTTI''   bsshadertextureset.cpp:18
namespace f4m_142b49bd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTextureSet_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTextureSet type by name.  src: STRING "BSTextureSet"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&BSTextureSet_ms_RTTI, "BSTextureSet", &NiObject_ms_RTTI);
}
}   // namespace f4m_142b49bd0

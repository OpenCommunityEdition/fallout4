#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1427bcd40
// BSTextureSet::LoadBinary   bsshadertextureset.cpp:32
namespace f4m_1427bcd50 {
void NiObject_LoadBinary();

void BSTextureSet_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace f4m_1427bcd50

// @f4 0x1427bcd50
// BSTextureSet::LinkObject   bsshadertextureset.cpp:37
namespace f4m_1427bcd60 {
void NiObject_LinkObject();

void BSTextureSet_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_1427bcd60

// @f4 0x1427bcd60
// BSTextureSet::RegisterStreamables   bsshadertextureset.cpp:42
namespace f4m_1427bcd70 {
void NiObject_RegisterStreamables();

void BSTextureSet_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_1427bcd70

// @f4 0x1427bcd70
// BSTextureSet::SaveBinary   bsshadertextureset.cpp:47
namespace f4m_1427bcd80 {
void NiObject_SaveBinary();

void BSTextureSet_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace f4m_1427bcd80

// @f4 0x1427bcd80
// BSTextureSet::IsEqual   bsshadertextureset.cpp:52
namespace f4m_1427bcd90 {
void NiObject_IsEqual();

void BSTextureSet_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_1427bcd90

// @f4 0x1427bcd90
// BSTextureSet::GetTexture   bsshadertextureset.cpp:92
namespace f4m_1427bcda0 {
// src: PC_PDB_2019 0x1427bcda0
// Fallout 4's deferred texture lookup: when the prefetched resource handle is
// already resolved this stores its texture; otherwise it falls back to the
// texture set's own accessor for the requested texture type.

// Private stand-ins until include/ has these types (Q5).
// Gamebryo's reference-counted base.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};

// Gamebryo's reference-counting pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    template <class TDB>
    class EntryDB;

    template <class TDB, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PC_PDB_2019 (BSResource::Entry); the resolved value sits at +0x20.
    template <class TValue, class TArgs>
    class Entry
    {
    public:
        uint8_t unknown000[0x20];
        TValue value;
    };

    // src: PC_PDB_2019 (BSResource::RHandleType): a strong reference to a database entry.
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;
    };
}

namespace BSTextureDB
{
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits,
            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    BSResource::ErrorCode WaitFor(const TextureHandle& arHandle, bool abWait);
}

namespace BSShaderProperty
{
    enum TextureTypeEnum
    {
        kTextureTypeNone = 0
    };
}

// src: RTTI (BSTextureSet, virtual function slot 42).
class BSTextureSet : public NiObject
{
public:
    // The interface's remaining virtual slots are the other texture accessors;
    // they are declared in order so that the two below land on slots 42 and 43.
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();

    virtual void GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
        BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;

    // The texture set's own lookup, used when the prefetched handle has no
    // texture ready yet.
    virtual void ApplyTexture(BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;
};

void BSTextureSet::GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
    BSShaderProperty::TextureTypeEnum aiType,
    NiPointer<NiTexture>& aspTexture,
    bool abSRGB) const
{
    if (arPrefetchedHandle.pEntry != 0
        && BSTextureDB::WaitFor(arPrefetchedHandle, true) == BSResource::kErrorNone)
        aspTexture = arPrefetchedHandle.pEntry->value;
    else
        ApplyTexture(aiType, aspTexture, abSRGB);
}
}   // namespace f4m_1427bcda0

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

// @f4 0x1427bcff0
// BSTextureSet::CompareTextureNames   bsshadertextureset.cpp:133
namespace f4m_1427bd000 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl_1427bd000 {
    uint8_t unk00[0x148];
    const char* (__fastcall* get)(void* self, uint32_t id);
};

struct Cls_1427bd000 {
    Vtbl_1427bd000* vtable;
};

extern "C" bool BSTextureSet_CompareTextureNames(Cls_1427bd000* self, Cls_1427bd000* other, uint32_t id)
{
    const char* a = self->vtable->get(self, id);
    const char* b = other->vtable->get(other, id);
    if (a != b) {
        if (a == nullptr || b == nullptr) {
            return false;
        }
        if (_stricmp(a, b) != 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1427bd000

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

// @f4 0x1427bd100
// BSShaderTextureSet::LinkObject   bsshadertextureset.cpp:161
namespace f4m_1427bd110 {
void NiObject_LinkObject();

void BSShaderTextureSet_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_1427bd110

// @f4 0x1427bd110
// BSShaderTextureSet::RegisterStreamables   bsshadertextureset.cpp:166
namespace f4m_1427bd120 {
void NiObject_RegisterStreamables();

void BSShaderTextureSet_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_1427bd120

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

// @f4 0x1427bd1b0
// BSShaderTextureSet::IsEqual   bsshadertextureset.cpp:181
namespace f4m_1427bd1c0 {
class BSShaderTextureSet;

bool BSShaderTextureSet_IsEqual(const BSShaderTextureSet*)
{
    return false;
}
}   // namespace f4m_1427bd1c0

// @f4 0x1427bd2a0
// BSShaderTextureSet::GetTextureFilenameFS   bsshadertextureset.cpp:202
namespace f4m_1427bd2b0 {
// Pooled string handle (one pointer).
struct TexturePath {
    const char* data;
};

// Texture set of a shader property: reference-counted object with one path per texture slot.  src: RTTI
class BSShaderTextureSet {
public:
    TexturePath* BSShaderTextureSet_GetTextureFilenameFS(int texture);

    const void* const* vtable;
    uint32_t refCount;
    TexturePath textures[10];
};

// Returns the path stored for a texture slot.
TexturePath* BSShaderTextureSet::BSShaderTextureSet_GetTextureFilenameFS(int texture)
{
    return &textures[texture];
}
}   // namespace f4m_1427bd2b0

// @f4 0x1427bd2c0
// BSShaderTextureSet::GetTextureFilename   bsshadertextureset.cpp:197
namespace f4m_1427bd2d0 {
struct Object_1427bd2d0 {
    char pad00[0x10];
    char entries[1][8];  // 10
};
void BSFixedString_QString(void* entry);

// Calls BSFixedString_QString on 8-byte entry index of the array at +0x10.
void BSShaderTextureSet_GetTextureFilename(Object_1427bd2d0* object, int32_t index)
{
    BSFixedString_QString(object->entries[index]);
}
}   // namespace f4m_1427bd2d0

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

// @f4 0x1427bd490
// BSShaderTextureSet::SetAllowDegradeOverride   bsshadertextureset.cpp:23
namespace f4m_1427bd4a0 {
// The thread-local byte written by the setter.  src: reasoned name
extern "C" __declspec(thread) uint8_t bAllowDegrade;

// Stores the flag in this thread's slot.  src: reasoned name
void ThreadFlag_Set(uint8_t value)
{
    bAllowDegrade = value;
}
}   // namespace f4m_1427bd4a0

// @f4 0x1427bd4c0
// CreateNS_BSShaderTextureSet::Create   bsshadertextureset.cpp:147
namespace f4m_1427bd4d0 {
void BSShaderTextureSet_CreateObject();

void CreateNS_BSShaderTextureSet_Create(void)
{
    BSShaderTextureSet_CreateObject();
    return;
}
}   // namespace f4m_1427bd4d0

// @f4 0x1427bd4d0
// <lambda_5536399b9aaecc2bd5821df6797a8b55>::<lambda_5536399b9aaecc2bd5821df6797a8b55>   bsqueuedresourcecollection.h:216
namespace f4m_1427bd4e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_5536399b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1427bd4e0

// @f4 0x1427bd4e0
// <lambda_5536399b9aaecc2bd5821df6797a8b55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1427bd4f0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5536399b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427bd4f0

// @f4 0x1427bd570
// <lambda_1db17da34b51391c63df4a11272f3cac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1427bd580 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1db17da3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427bd580

// @f4 0x1427bd590
// <lambda_1db17da34b51391c63df4a11272f3cac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1427bd5a0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_1db17da3(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427bd5a0

// @f4 0x1427bd5c0
// NiBinaryStreamSave<enum BSShaderProperty::TextureTypeEnum>   nibinaryloadsave.h:92
namespace f4m_1427bd5d0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI
class BSShaderProperty {
public:
    // src: modding community (Buffout 4 PDB)
    enum TextureTypeEnum {
    };
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<BSShaderProperty::TextureTypeEnum>(NiBinaryStream& stream, BSShaderProperty::TextureTypeEnum* values, uint32_t count)
{
    uint32_t elementSize = sizeof(BSShaderProperty::TextureTypeEnum);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_1427bd5d0

// @f4 0x1427bd5f0
// NiStreamSaveBinary<enum BSShaderProperty::TextureTypeEnum>   nistream.inl:48
namespace f4m_1427bd600 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_f(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_f(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_1427bd600

// @f4 0x142b49b90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b49ba0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b49ba0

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

// @f4 0x142c07fc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c07fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c07fd0

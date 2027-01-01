#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include <typeinfo>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1401690f0
// TESTexture::InitializeDataComponent   testexture.cpp:41
namespace f4m_140169100 {
// AlchemyItem, virtual function slot 2 (src: RTTI).
struct BSFixedString {
    void BSFixedString_ctor_2(const char* text);   // BSFixedString::BSFixedString(char const*)
    void* data;
};

// Stand-in for the subobject at offset 8 of the item.
struct ItemSubobject {
    void BSFixedString_op_assign(const BSFixedString& text);
};

struct AlchemyItem {
    void* vtable;                 // 0x00
    ItemSubobject sub;            // 0x08

    void TESTexture_InitializeDataComponent();
};

extern int DAT_1458d4178;                        // one-time initialization flag
extern BSFixedString DAT_1458d4170;              // lazily constructed static string
extern char DAT_142c4bb83[];                     // string used to build the static
extern char QEmptyString_2_destroy_empty[];                     // argument passed to atexit_f
extern __declspec(thread) int etMemContextS;     // thread-local slot (SECREL 0x9c0)
extern int _tls_index;
void atexit_f(void* arg);

struct TlsSave { int value; };

void AlchemyItem::TESTexture_InitializeDataComponent() {
    TlsSave saved;
    saved.value = etMemContextS;
    etMemContextS = 0x62;
    int flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        DAT_1458d4170.BSFixedString_ctor_2(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    sub.BSFixedString_op_assign(DAT_1458d4170);
    etMemContextS = saved.value;
}
}   // namespace f4m_140169100

// @f4 0x140169190
// TESTexture::CopyComponent   testexture.cpp:110
namespace f4m_1401691a0 {
struct FixedString
{
    const char* text;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESTexture : public BaseFormComponent
{
public:
    FixedString path;
};

extern __declspec(thread) int32_t etMemContextS;
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString& source);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESTexture_CopyComponent(TESTexture* destination, const BaseFormComponent* source)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    if (const TESTexture* texture = dynamic_cast<const TESTexture*>(source))
        BSFixedString_op_assign(&destination->path, texture->path);
    scope.Leave();
}
}   // namespace f4m_1401691a0

// @f4 0x140169220
// TESTexture::CompareComponent   testexture.cpp:124
namespace f4m_140169230 {
extern "C" __declspec(dllimport) int _stricmp(const char*,const char*);
extern char DAT_1436ced48,DAT_1436cdee8;
void* RTDynamicCast(void*,int,const void*,const void*,int);
struct String {unsigned BSFixedString_QLength();const char* BSFixedString_QString();};
struct Component {void* vtable;String name;bool TESTexture_CompareComponent(Component*);};
bool Component::TESTexture_CompareComponent(Component* other){
 Component* compared=(Component*)RTDynamicCast(other,0,&DAT_1436cdee8,&DAT_1436ced48,0);
 if(!compared)return true;
 if(name.BSFixedString_QLength()||compared->name.BSFixedString_QLength()){
  unsigned length=name.BSFixedString_QLength();
  if(length!=compared->name.BSFixedString_QLength())return true;
  if(_stricmp(name.BSFixedString_QString(),compared->name.BSFixedString_QString()))return true;
 }
 return false;
}
}   // namespace f4m_140169230

// @f4 0x140169320
// TESTexture::GetAsNormalFile   testexture.cpp:156
namespace f4m_140169330 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringHolder_140169330 {
    char* data;
};

extern const char DAT_142c4bb83;

void BSStringT_Set(StringHolder_140169330* holder, const char* text, int flags);

const char* TESTexture_GetAsNormalFile(StringHolder_140169330* holder, const char* path)
{
    if (!path)
        return 0;

    char buffer[0x104];
    strcpy_s(buffer, 0x104, path);

    char* dot = strrchr(buffer, '.');
    if (!dot)
        return 0;

    *dot = 0;

    char formatted[0x104];
    FormatTextBuffer(formatted, 0x104, "%s_n.dds", buffer);

    BSStringT_Set(holder, formatted, 0);

    char* result = holder->data;
    const char* fallback = &DAT_142c4bb83;
    return result ? result : fallback;
}
}   // namespace f4m_140169330

// @f4 0x1401693c0
// TESTexture::GetAsNormalFile   testexture.cpp:179
namespace f4m_1401693d0 {
// src: replaces the final extension with the texture suffix "_n.dds".
void BuildNormalMapPath(const char* sourcePath, char* texturePath)
{
    const size_t pathCapacity = 260;
    strcpy_s(texturePath, pathCapacity, sourcePath);
    char* extension = strrchr(texturePath, '.');
    if (extension)
        strcpy_s(extension, pathCapacity - (extension - texturePath), "_n.dds");
}
}   // namespace f4m_1401693d0

// @f4 0x140169420
// TESTexture::NormalFileToRegularFile   testexture.cpp:259
namespace f4m_140169430 {
struct BSString_140169430 {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

extern "C" int BSStringT_SPrintF(BSString_140169430* out, const char* format, ...);
extern "C" char DAT_142c4bb83[];

// addr: 0x140169430
// src: public PC_PDB_2019 0x140169430
const char* TESTexture_NormalFileToRegularFile(BSString_140169430& aOutFilename, const char* apTextureName)
{
    if (!apTextureName)
        return 0;

    char porigFilename[0x104];
    strcpy_s(porigFilename, 0x104, apTextureName);

    char* dot = strrchr(porigFilename, '.');
    if (!dot)
        return 0;

    *dot = 0;

    size_t length = strlen(porigFilename);
    if (length >= 2) {
        char* end = porigFilename + length;
        if (end[-2] == '_' && isalpha((unsigned char)end[-1]))
            end[-2] = 0;
    }

    BSStringT_SPrintF(&aOutFilename, "%s.dds", porigFilename);
    return aOutFilename.pString ? aOutFilename.pString : DAT_142c4bb83;
}
}   // namespace f4m_140169430

// @f4 0x1401694f0
// TESTexture::GetAsSkinFile   testexture.cpp:243
namespace f4m_140169500 {
// src: replaces the final extension with the texture suffix "_sk.dds".
void BuildSkTexturePath(const char* sourcePath, char* texturePath)
{
    const size_t pathCapacity = 260;
    strcpy_s(texturePath, pathCapacity, sourcePath);
    char* extension = strrchr(texturePath, '.');
    if (extension)
        strcpy_s(extension, pathCapacity - (extension - texturePath), "_sk.dds");
}
}   // namespace f4m_140169500

// @f4 0x140169560
// TESTexture::LoadTextureChunk   testexture.cpp:90
namespace f4m_140169570 {
void MemoryManager_AutoScrapBuffer_ctor(void*, size_t, size_t) throw();
void MemoryManager_AutoScrapBuffer_dtor(void*) throw();

struct AutoScrapBuffer
{
    char* ptr;
    AutoScrapBuffer(size_t size, size_t align) { MemoryManager_AutoScrapBuffer_ctor(this, size, align); }
    ~AutoScrapBuffer() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

struct TESFile
{
    uint8_t pad0[0x2b8];
    uint32_t m2b8;
};

struct TESTexture
{
    uint8_t pad0[0x8];
    void* TextureName;
};

extern __declspec(thread) int etMemContextS;
void TESTexture_SetTextureName(void*, char*) throw();
bool TESFile_GetChunkData(void*, char*) throw();
void* BSFixedString_op_shift_left(void*, const char*) throw();

struct ContextGuard
{
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void TESTexture_LoadTextureChunk(TESTexture* apTexture, TESFile* apFile)
{
    if (apFile != 0)
    {
        if (apTexture != 0)
        {
            uint32_t size = apFile->m2b8;
            if (size != 0)
            {
                AutoScrapBuffer buff(size, 8);
                char* ptr = buff.ptr;
                TESFile_GetChunkData(apFile, ptr);
                TESTexture_SetTextureName(apTexture, ptr);
                return;
            }
            ContextGuard guard(0x62);
            BSFixedString_op_shift_left(&apTexture->TextureName, 0);
        }
    }
}
}   // namespace f4m_140169570

// @f4 0x140169620
// TESTexture::GetTextureNameLength   testexture.cpp:589
namespace f4m_140169630 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BSFixedString_QLength(uint64_t);

extern unsigned char DAT_1436ced48[];
extern unsigned char DAT_1436cb140[];

uint64_t TESTexture_GetTextureNameLength(uint64_t arg1)
{
    const uint64_t callResult1 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ced48), 0);
    if (!(callResult1 == 0)) {
        return BSFixedString_QLength(callResult1 + 0x8);
    }
    return callResult1;
}
}   // namespace f4m_140169630

// @f4 0x140169660
// TESTexture::GetTextureName   testexture.cpp:601
namespace f4m_140169670 {
// Pooled engine string.
struct BSFixedString {
    const char* BSFixedString_QString() const;

    void* data;
};

// Form component holding a texture path.  src: RTTI (class name)
class TESTexture {
public:
    virtual ~TESTexture();

    BSFixedString textureName;
};

const char* TESBipedModelForm_GetIcon(TESForm* form, void* owner);

// Returns the form's texture path when it has a texture component, otherwise its model path or an empty string.
const char* TESTexture_GetTextureName(TESForm* form, void* owner)
{
    TESTexture* texture = dynamic_cast<TESTexture*>(form);
    if (!texture) {
        const char* path = TESBipedModelForm_GetIcon(form, owner);
        return path ? path : "";
    }
    return texture->textureName.BSFixedString_QString();
}
}   // namespace f4m_140169670

// @f4 0x1401696e0
// TESTexture::GetMessageIconName   testexture.cpp:619
namespace f4m_1401696f0 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BSFixedString_QString(uint64_t);
uint64_t TESBipedModelForm_GetMessageIcon(uint64_t, uint64_t);

extern unsigned char DAT_1436ced70[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_142c4bb83[];

uint64_t TESTexture_GetMessageIconName(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ced70), 0);
    if (!(callResult1 != 0)) {
        const uint64_t callResult2 = TESBipedModelForm_GetMessageIcon(arg1, arg2);
        return (callResult2 != 0) ? callResult2 : reinterpret_cast<uintptr_t>(DAT_142c4bb83);
    }
    return BSFixedString_QString(callResult1 + 0x10);
}
}   // namespace f4m_1401696f0

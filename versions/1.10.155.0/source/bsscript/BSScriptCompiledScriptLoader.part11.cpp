#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdio.h>
#include <atomic>
#include <new>
#include <stddef.h>
#include "BSScrapArray.h"

// @f4 0x14271d980
// BSScript::CompiledScriptLoader::CompiledScriptLoader   bsscriptcompiledscriptloader.cpp:34
namespace f4m_14271d990 {
// src: PC_PDB_2019 0x14271d990

namespace BSScript {
    class ErrorLogger;
    class IStore;

    struct ILoader {
        virtual ~ILoader();
    };

    template <class T, class RefCount = void>
    class BSTSmartPointer {
    public:
        T* m_ptr;
        BSTSmartPointer() : m_ptr(0) {}
    };

    namespace Internal {
        class ReadableStringTable {
        public:
            char pad[24];
            ReadableStringTable() throw();
        };
    }

    class CompiledScriptLoader : public ILoader {
    public:
        ErrorLogger& rErrorHandler;
        BSTSmartPointer<IStore> pScriptStore;
        Internal::ReadableStringTable StringTable;
        unsigned char ucFileMajorVersion;
        unsigned char ucFileMinorVersion;
        unsigned char ucLoadFlags;

        CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings);
    };

    CompiledScriptLoader::CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings)
        : rErrorHandler(arErrorHandler),
          pScriptStore(),
          StringTable(),
          ucFileMajorVersion(0),
          ucFileMinorVersion(0),
          ucLoadFlags(0)
    {
        if (abLoadDebugInfo) {
            ucLoadFlags |= 1;
        }
        if (abLoadDocStrings) {
            ucLoadFlags |= 2;
        }
    }
}
}   // namespace f4m_14271d990

// @f4 0x14271db20
// BSScript::CompiledScriptLoader::SetScriptStore   bsscriptcompiledscriptloader.cpp:52
namespace f4m_14271db30 {
struct RefCounted_14271db30
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_14271db30* object;         
};

void BSScript_CompiledScriptLoader_SetScriptStore(Holder* holder, RefCounted_14271db30** source)
{
    RefCounted_14271db30* incoming = *source;
    RefCounted_14271db30* previous = holder->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_14271db30

// @f4 0x14271dd30
// BSScript::CompiledScriptLoader::ReadDocString   bsscriptcompiledscriptloader.cpp:119
namespace f4m_14271dd40 {
// ReadableStringTable subobject of the loader (src: PDB 1.10.155)
struct ReadableStringTable {
    char pad[0x1a];
};

// BSScript::CompiledScriptLoader layout (src: PDB 1.10.155)
struct BSScript_CompiledScriptLoader {
    char pad0[0x10];                        // +0x00
    void* pScriptStore;                     // +0x10
    ReadableStringTable StringTable;        // +0x18
    unsigned char ucLoadFlags;              // +0x32
};

// Data declarations from DECLS.txt
extern const unsigned char DAT_142c4bb83[]; // empty string literal (src: STRING "")
extern unsigned char DAT_1458d4170[];       // static BSFixedString empty (src: PDB 1.10.155)
extern unsigned int DAT_1458d4178;          // static guard (src: PDB 1.10.155)

// BSScript::Internal::ReadableStringTable::ReadString  // src: PDB 1.10.155
extern char __fastcall Internal_ReadableStringTable_ReadString(void* a_this, void* a_pScriptStore, BSFixedString* a_arsString);
// BSScript::Internal::ReadableStringTable::SkipString  // src: PDB 1.10.155
extern char __fastcall Internal_ReadableStringTable_SkipString(void* a_this, void* a_pScriptStore);

// Function declarations (using a_this instead of 'this' to avoid reserved keyword)
extern BSFixedString& __fastcall BSFixedString_ctor(BSFixedString* a_this, const char* src);       // BSFixedString::BSFixedString
extern BSFixedString& __fastcall BSFixedString_op_assign(BSFixedString* a_this, BSFixedString* a_rhs); // BSFixedString::operator=
extern void __fastcall atexit_f(void (__cdecl *)(void));                              // atexit
extern void __cdecl QEmptyString_2_destroy_empty(void);                                                     // atexit destructor thunk

// BSScript::CompiledScriptLoader::ReadDocString  // src: PDB 1.10.155
char __fastcall BSScript_CompiledScriptLoader_ReadDocString(char* a_this, BSFixedString* a_arString)
{
    unsigned char ucLoadFlags = ((BSScript_CompiledScriptLoader*)a_this)->ucLoadFlags;
    if ((ucLoadFlags & 1) != 0 && (ucLoadFlags & 2) != 0)
    {
        // ReadString(&this->StringTable, this->pScriptStore, arsString)
        return Internal_ReadableStringTable_ReadString(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore, a_arString);
    }

    unsigned char v5 = Internal_ReadableStringTable_SkipString(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore);

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor((BSFixedString*)DAT_1458d4170, (const char*)DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign(a_arString, (BSFixedString*)DAT_1458d4170);
    return v5;
}
}   // namespace f4m_14271dd40

// @f4 0x14271e3e0
// BSScript::CompiledScriptLoader::ReadStringTable   bsscriptcompiledscriptloader.cpp:277
namespace f4m_14271e3f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    Object2* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_14307c360[];
void* BSFixedString_ctor_2(void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);
void* BSScript_ErrorLogger_PostCachedError(void*, void*, void*, int);
unsigned char Internal_ReadableStringTable_Init(void*, void*, int);

int BSScript_CompiledScriptLoader_ReadStringTable(Object* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    unsigned char result = Internal_ReadableStringTable_Init(&apArg1->m18, apArg1->m10, 0);
    void* value10 = apArg1;
    if (result == 0)
    {
        void* result2 = apArg1->m10->vf8();
        void* result3 = BSFixedString_QString(result2);
        void* value4 = apArg1->m8;
        BSScript_ICachedErrorMessage_ctor(&tmp);
        tmp.m0 = DAT_142d8dce0;
        tmp.m8 = DAT_14307c360;
        BSFixedString_ctor_2(tmp2);
        BSScript_ErrorLogger_PostCachedError(value4, &tmp, result3, 2);
        BSFixedString_dtor(tmp2);
        BSScript_ICachedErrorMessage_dtor(&tmp);
        value10 = value4;
    }
    return result;
}
}   // namespace f4m_14271e3f0

// @f4 0x142724630
// <lambda_de202769c8cb78fbd5d5b701638899ab>::operator()   bsscriptcompiledscriptloader.cpp:74
namespace f4m_142724640 {
extern char DAT_14307c1b0[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_de202769_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307c1b0, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_142724640

// @f4 0x142724690
// <lambda_2f1b5f214f0a62905ff748180067474c>::operator()   bsscriptcompiledscriptloader.cpp:86
namespace f4m_1427246a0 {
extern char DAT_14307c1d8[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(void*, const char*);

void lambda_2f1b5f21_op_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307c1d8, v2);
    BSFixedString_op_shift_left(apArg2, buffer);
}
}   // namespace f4m_1427246a0

// @f4 0x1427246f0
// <lambda_0ea3f8189c538f92a2fb24da35641954>::operator()   bsscriptcompiledscriptloader.cpp:181
namespace f4m_142724700 {
extern char DAT_14307c2a0[];
struct Reader_142724700 {
    const uint8_t* position;
};
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x14307c2a0) for the two bytes at +0x30 of the reader's position.
void lambda_0ea3f818_op_call(Reader_142724700* reader, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_14307c2a0, 3, 9, reader->position[0x30], reader->position[0x31]);
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_142724700

// @f4 0x142724770
// <lambda_8e0f4ac913fe95ab0895d1bc17cabb82>::operator()   bsscriptcompiledscriptloader.cpp:196
namespace f4m_142724780 {
// A one-pointer string value.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text) throw();

    void* data;
};

// A version record: a 0x30-byte header followed by the major and minor bytes.
// src: reasoned name
struct VersionRecord {
    char pad00[0x30];  // +0x00
    uint8_t major;     // +0x30
    uint8_t minor;     // +0x31
};

// The "version too old" format string.  src: a string in the executable
extern "C" char DAT_14307c2e0[];

// Formats text into a caller buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Builds the "version number is too old" message for the record behind the
// handle.  src: a string in the executable
void BuildVersionMessage(void** handle, BSFixedString* message)
{
    VersionRecord* record = (VersionRecord*)*handle;
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, DAT_14307c2e0, record->major, record->minor);
    *message = buffer;
}
}   // namespace f4m_142724780

// @f4 0x1427247d0
// <lambda_c5582e3d579d368083e3ddddf8321e64>::operator()   bsscriptcompiledscriptloader.cpp:217
namespace f4m_1427247e0 {
extern char DAT_14307c320[];
struct Reader_1427247e0 {
    const uint16_t* position;
};
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x14307c320) for the 16-bit value at the reader's position.
void lambda_c5582e3d_op_call(Reader_1427247e0* reader, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_14307c320, 2, *reader->position);
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_1427247e0

// @f4 0x142724840
// <lambda_ad73c806e9b712d198cfb9e11b13a9dc>::operator()   bsscriptcompiledscriptloader.cpp:489
namespace f4m_142724850 {
extern uint8_t DAT_14307c810[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_ad73c806_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[1]));
  value2 = BSFixedString_QString((uint64_t)(argument1[1] + 8));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_14307c810),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_142724850

// @f4 0x1427248e0
// <lambda_f393b1d39ec21987fc943edc572c1d9b>::operator()   bsscriptcompiledscriptloader.cpp:513
namespace f4m_1427248f0 {
extern "C" const char* BSFixedString_QString(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_14307c890[];

struct FUN_1427248f0_Struct {
    void* unk00;
};

extern "C" void* lambda_f393b1d3_op_call(FUN_1427248f0_Struct* self, void* out)
{
    const char* a = BSFixedString_QString(self->unk00);
    const char* b = BSFixedString_QString(reinterpret_cast<uint8_t*>(self->unk00) + 8);
    char buffer[0x400];
    BSsprintf(buffer, 0x400, DAT_14307c890, b, a);
    return BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_1427248f0

// @f4 0x142724980
// <lambda_73eb13eee84cacb82b9f3e1f98e3b7ad>::operator()   bsscriptcompiledscriptloader.cpp:607
namespace f4m_142724990 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* name);

struct Owner_142724990
{
    char pad[8];
    char name[8];       // 0x08
};

struct Info_142724990
{
    void* varName;              // 0x00
    Owner_142724990* owner;     // 0x08

    void lambda_73eb13ee_op_call(BSFixedString* result);
};

void Info_142724990::lambda_73eb13ee_op_call(BSFixedString* result)
{
    char buffer[0x400];
    const char* objectName = BSFixedString_QString(owner);
    const char* structName = BSFixedString_QString(owner->name);
    const char* name = BSFixedString_QString(varName);
    FormatTextBuffer(buffer, sizeof(buffer), "Warning: Var \"%s\" in struct order info \"%s\" for object \"%s\" appears more then once. Ignoring second appearance", name, structName, objectName);
    *result = buffer;
}
}   // namespace f4m_142724990

// @f4 0x142724a20
// <lambda_23f831893d8eb6d1de2c3f97c98ebf21>::operator()   bsscriptcompiledscriptloader.cpp:631
namespace f4m_142724a30 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_14307c960[]; // the "%s %s"-style format

const char* BSFixedString_QString(const void* str); // the text of a fixed string
void        BSFixedString_op_shift_left(void* str, const char* text); // sets a fixed string

// src: reasoned (two names)
struct NamePair_142724a30
{
    uint8_t first[8];  // 0x00
    uint8_t second[8]; // 0x08
};

// src: reasoned
struct Holder_142724a30
{
    void lambda_23f83189_op_call(void* out) const;

    NamePair_142724a30* names; // 0x00
};

// Formats the two names into the output string.
void Holder_142724a30::lambda_23f83189_op_call(void* out) const
{
    const char* first = BSFixedString_QString(names->first);
    const char* second = BSFixedString_QString(names->second);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307c960, second, first);
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142724a30

// @f4 0x142724ab0
// <lambda_7ebb8ff6d1f3641795600d5299d81842>::operator()   bsscriptcompiledscriptloader.cpp:736
namespace f4m_142724ac0 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307cad0[];
const char* BSFixedString_QString(void* name);
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_7ebb8ff6_op_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf(buffer, sizeof(buffer), DAT_14307cad0, BSFixedString_QString(handle->name));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142724ac0

// @f4 0x142724b20
// <lambda_6d057e0372eabecd40e1213b939db226>::operator()   bsscriptcompiledscriptloader.cpp:815
namespace f4m_142724b30 {
struct FixedString
{
    const char* entry;
};

struct ScriptObject
{
    uint8_t objectState[0xc0];
    FixedString name;
};

const char* BSFixedString_QString(const FixedString* string);
void BSsprintf(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_op_shift_left(FixedString* string, const char* text);

struct DuplicateProperty
{
    const FixedString* property;
    const ScriptObject* owner;

    void lambda_6d057e03_op_call(FixedString* result) const;
};

void DuplicateProperty::lambda_6d057e03_op_call(FixedString* result) const
{
    const char* ownerName = BSFixedString_QString(&owner->name);
    const char* propertyName = BSFixedString_QString(property);
    char message[1024];
    BSsprintf(message, sizeof(message), "Duplicate property \"%s\" in object \"%s\"", propertyName, ownerName);
    BSFixedString_op_shift_left(result, message);
}
}   // namespace f4m_142724b30

// @f4 0x142724bc0
// <lambda_4d2c9b90743db4803968eafacce2b71e>::operator()   bsscriptcompiledscriptloader.cpp:851
namespace f4m_142724bd0 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" const char DAT_14307ccc0[];

extern "C" void lambda_4d2c9b90_op_call(void* self, void* out)
{
    char buffer[0x400];
    void* a = BSFixedString_QString(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8)) + 0xC0);
    void* b = BSFixedString_QString(*reinterpret_cast<void**>(self));
    BSsprintf(buffer, 0x400, DAT_14307ccc0, b, a);
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142724bd0

// @f4 0x142724c60
// <lambda_67b458e389b68dc567e66dccde93180f>::operator()   bsscriptcompiledscriptloader.cpp:866
namespace f4m_142724c70 {
// src: the imports' mangled names
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

const char* BSFixedString_QString(const void* name); // the text of a name

extern const char DAT_14307ccf0[]; // "Variable \"%s\" in object \"%s\" cannot have a non-constant initial value"

struct FUN_142724c70_Object
{
    uint8_t unk00[0xc0];
    uint8_t name[8]; // 0xc0
};

// Reasoned: the error for a script variable whose initial value is not constant.
struct FUN_142724c70_Variable
{
    void*                 name;   // 0x00
    FUN_142724c70_Object* object; // 0x08

    void lambda_67b458e3_op_call(BSFixedString& message) const;
};

void FUN_142724c70_Variable::lambda_67b458e3_op_call(BSFixedString& message) const
{
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307ccf0, BSFixedString_QString(name), BSFixedString_QString(object->name));
    message = buffer;
}
}   // namespace f4m_142724c70

// @f4 0x142724d00
// <lambda_71bc88c464db362fd265ad074d8f8f68>::operator()   bsscriptcompiledscriptloader.cpp:904
namespace f4m_142724d10 {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSFixedString_op_shift_left(void* self, const char* text);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_14307cc98[];

struct Cls_142724d10 {
    void* unk00;
    void* unk08;
};

extern "C" void lambda_71bc88c4_op_call(Cls_142724d10* self, void* out)
{
    char buffer[0x400];
    void* a = BSFixedString_QString(static_cast<uint8_t*>(self->unk08) + 0xC0);
    void* b = BSFixedString_QString(self->unk00);
    BSsprintf(buffer, 0x400, DAT_14307cc98, b, a);
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142724d10

// @f4 0x142724d90
// <lambda_b541d1962f76df86bb0685999b0fbab4>::operator()   bsscriptcompiledscriptloader.cpp:940
namespace f4m_142724da0 {
struct Object_142724da0 {
    char pad00[0xc0];
    char name[8];  // C0
};
const char* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the "Duplicate empty state" message for the object's name.
void lambda_b541d196_op_call(Object_142724da0** object, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, "Duplicate empty state in object \"%s\"", BSFixedString_QString((*object)->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_142724da0

// @f4 0x142724e00
// <lambda_53122849be2cf3bfa715ea670b851a44>::operator()   bsscriptcompiledscriptloader.cpp:962
namespace f4m_142724e10 {
extern char DAT_14307cd60[];
struct Owner_14279cc70 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279cc70 {
    void* name;            // 00
    Owner_14279cc70* owner;       // 08
};
const char* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void lambda_53122849_op_call(Context_14279cc70* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_14307cd60, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_142724e10

// @f4 0x142724e90
// <lambda_17f62e19215467b2ae3e574ef40bb035>::operator()   bsscriptcompiledscriptloader.cpp:986
namespace f4m_142724ea0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* object);

struct ScriptObject_142724ea0
{
    char pad00[0xC0];
    char name[8];       // 0xC0
};

void lambda_17f62e19_op_call(ScriptObject_142724ea0** object, BSFixedString* result)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, "Object \"%s\" must have at least the empty state", BSFixedString_QString((*object)->name));
    *result = buffer;
}
}   // namespace f4m_142724ea0

// @f4 0x142724f00
// <lambda_c7ee88db88fb475ee0275185b477b40d>::operator()   bsscriptcompiledscriptloader.cpp:1035
namespace f4m_142724f10 {
extern "C" const char* BSFixedString_QString(const void* self);
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);

struct Struct_142724f10 {
    const void* unk00;
    const void* unk08;
    const void* unk10;
};

extern "C" void* lambda_c7ee88db_op_call(Struct_142724f10* self, void* out)
{
    const char* a = BSFixedString_QString(self->unk10);
    const char* b = BSFixedString_QString(self->unk08);
    const char* c = BSFixedString_QString(self->unk00);
    char buffer[0x400];
    BSsprintf(buffer, 0x400, "Duplicate variable \"%s\" in struct \"%s\" in object \"%s\"", c, b, a);
    return BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142724f10

// @f4 0x142724fb0
// <lambda_eb086da3861952ef5b629e6a82e8ce8f>::operator()   bsscriptcompiledscriptloader.cpp:1050
namespace f4m_142724fc0 {
extern char DAT_14307ce50[];
struct Context_142724fc0 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
const char* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x14307ce50) for the context's three names.
void lambda_eb086da3_op_call(Context_142724fc0* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_14307ce50, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_142724fc0

// @f4 0x142725060
// <lambda_6d40ed7ee267343454ab84bc01d2f95a>::operator()   bsscriptcompiledscriptloader.cpp:1286
namespace f4m_142725070 {
extern char DAT_14307d1b0[];
struct Context_14279c650 {
    void* name;   // 00
    void* other;  // 08
};
const char* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void lambda_6d40ed7e_op_call(Context_14279c650* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_14307d1b0, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_142725070

// @f4 0x1427250f0
// <lambda_495adafd421f29bc0da99c01b7e1121e>::operator()   bsscriptcompiledscriptloader.cpp:1297
namespace f4m_142725100 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307d1d8[];
const char* BSFixedString_QString(void* name);
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_495adafd_op_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf(buffer, sizeof(buffer), DAT_14307d1d8, BSFixedString_QString(handle->name));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142725100

// @f4 0x142725150
// <lambda_2581fa4f947018961d67bc610901ce7f>::operator()   bsscriptcompiledscriptloader.cpp:1350
namespace f4m_142725160 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307d220[];
const char* BSFixedString_QString(void* name);
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_2581fa4f_op_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf(buffer, sizeof(buffer), DAT_14307d220, BSFixedString_QString(handle->name));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_142725160

// @f4 0x1427251b0
// <lambda_48fabceb832c00704fba06b82487f8cc>::operator()   bsscriptcompiledscriptloader.cpp:1360
namespace f4m_1427251c0 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307d248[];
const char* BSFixedString_QString(void* name);
int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_op_shift_left(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_48fabceb_op_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf(buffer, sizeof(buffer), DAT_14307d248, BSFixedString_QString(handle->name));
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_1427251c0

// @f4 0x142725220
// <lambda_eca8036104a77a1532b8fd022f0d0ee3>::operator()   bsscriptcompiledscriptloader.cpp:1435
namespace f4m_142725230 {
const char* BSFixedString_QString(const BSFixedString* str);
void BSFixedString_op_shift_left(BSFixedString* str, const char* text);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern BSFixedString sEmptyStateNameC_f;
extern const char DAT_14307d280[];

// Reports a state-name conflict while loading a compiled script: names both states, or "<empty state>" for the
// empty one, and writes the formatted message into the error string.
struct StateConflictReporter142725230 {
    const BSFixedString* thisState;
    const BSFixedString* otherState;
    const BSFixedString* name;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x142725230
void StateConflictReporter142725230::operator()(BSFixedString& arsError) const
{
    char sthisStateName[0x400];
    char sotherStateName[0x400];
    char serrorString[0x400];
    if (thisState->pData == sEmptyStateNameC_f.pData) {
        strcpy_s(sthisStateName, 0x400, "<empty state>");
    } else {
        BSsprintf(sthisStateName, 0x400, "state \"%s\"", BSFixedString_QString(thisState));
    }
    if (otherState->pData == sEmptyStateNameC_f.pData) {
        strcpy_s(sotherStateName, 0x400, "<empty state>");
    } else {
        BSsprintf(sotherStateName, 0x400, "state \"%s\"", BSFixedString_QString(otherState));
    }
    BSsprintf(serrorString, 0x400, DAT_14307d280, BSFixedString_QString(name), sthisStateName, sotherStateName);
    BSFixedString_op_shift_left(&arsError, serrorString);
}
}   // namespace f4m_142725230

// @f4 0x142725470
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:342
namespace f4m_142725480 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_142725480

// @f4 0x1427254e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:342
namespace f4m_1427254f0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1427254f0

// @f4 0x142725550
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:342
namespace f4m_142725560 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_142725560
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_3(HashTableHeader_142725560* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_142725560

// @f4 0x1427255c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:342
namespace f4m_1427255d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1427255d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_4(HashTableHeader_1427255d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1427255d0

// @f4 0x142725630
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_142725640 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142725640

// @f4 0x1427256d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_1427256e0 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_2(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427256e0

// @f4 0x142725770
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:962
namespace f4m_142725780 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_3(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142725780

// @f4 0x142725810
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_142725820 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,
//     BSTScatterTableDefaultHashPolicy<BSFixedString>,
//     BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage> >,8> >::KillTable
// src: PDB 1.10.155

namespace BSScript { namespace UnlinkedTypes { struct Function; } }

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key;                 // +0
    BSScript::UnlinkedTypes::Function *Value; // +8
    KillTableEntry *pNext;                    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                   // +0
    unsigned int uiSize;          // +4
    unsigned int uiFree;          // +8
    unsigned int uiLastFree;      // +0xC
    KillTableEntry *pTerminator;  // +0x10
    void *pThreadScrapHeap;       // +0x18
    KillTableEntry *pTable;       // +0x20
};

typedef void (__fastcall *KillTableFunctor)(const KillTableFixedString *key,
                                            BSScript::UnlinkedTypes::Function *const *value);

void __fastcall BSFixedString_dtor(KillTableFixedString *str);  // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall ScrapHeap_Deallocate(void *pHeap, void *pMemory);  // ScrapHeap::Deallocate // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_4(KillTableScatterTable *table, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_142725820

// @f4 0x1427258b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:962
namespace f4m_1427258c0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry_1427258c0
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry_1427258c0* next;       // 0x18
};

// src: reasoned name
struct HashMap_1427258c0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1427258c0* buckets;    // 0x20
};

typedef void (*EntryCallback_1427258c0)(MapEntry_1427258c0* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_5(HashMap_1427258c0* map, EntryCallback_1427258c0 callback, bool freeBuckets)
{
    MapEntry_1427258c0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427258c0

// @f4 0x142725970
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:962
namespace f4m_142725980 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_142725980 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem_142725980 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" void BSTScatterTableBase_KillTable_6(Cls_142725980* self, void (*fn)(void*, void*), uint8_t flag)
{
    Elem_142725980* elem = static_cast<Elem_142725980*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk18 != nullptr) {
                    fn(elem, &elem->unk08);
                    elem->unk18 = nullptr;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    uint32_t v = elem->unk08;
                    uint32_t d = v - 1;
                    if (d <= 1 || v == 8) {
                        BSFixedString_dtor(&elem->unk0c);
                    }
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem_142725980*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_142725980

// @f4 0x142725a40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:962
namespace f4m_142725a50 {
extern "C" void UnlinkedTypes_Function_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);
extern "C" void BSFixedString_dtor(void* self);

struct Cls_142725a50 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem_142725a50 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_7(Cls_142725a50* self, void* a2, uint8_t a3)
{
    Elem_142725a50* rbx = static_cast<Elem_142725a50*>(self->unk20);
    uint32_t r14d = 0;
    uint8_t r15b = a3;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    void* rbp = rbx->unk08;
                    if (rbp != nullptr) {
                        UnlinkedTypes_Function_dtor(rbp);
                        ScrapHeap_Deallocate(*reinterpret_cast<void**>(static_cast<uint8_t*>(rbp) - 8), static_cast<uint8_t*>(rbp) - 8);
                    }
                    rbx->unk10 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rbx = reinterpret_cast<Elem_142725a50*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
        if (r15b != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = r14d;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14d;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_142725a50

// @f4 0x142725af0
// BSScript::ErrorLogger::PostError<char const [28]>   bsscripterrorlogger.h:249
namespace f4m_142725b00 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725b00

// @f4 0x142725b80
// BSScript::ErrorLogger::PostError<char const [34]>   bsscripterrorlogger.h:249
namespace f4m_142725b90 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_2(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725b90

// @f4 0x142725c10
// BSScript::ErrorLogger::PostError<char const [35]>   bsscripterrorlogger.h:249
namespace f4m_142725c20 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_3(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725c20

// @f4 0x142725ca0
// BSScript::ErrorLogger::PostError<char const [37]>   bsscripterrorlogger.h:249
namespace f4m_142725cb0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_4(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725cb0

// @f4 0x142725d30
// BSScript::ErrorLogger::PostError<char const [38]>   bsscripterrorlogger.h:249
namespace f4m_142725d40 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_5(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725d40

// @f4 0x142725dc0
// BSScript::ErrorLogger::PostError<char const [39]>   bsscripterrorlogger.h:249
namespace f4m_142725dd0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_6(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725dd0

// @f4 0x142725e50
// BSScript::ErrorLogger::PostError<char const [40]>   bsscripterrorlogger.h:249
namespace f4m_142725e60 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_7(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725e60

// @f4 0x142725ee0
// BSScript::ErrorLogger::PostError<char const [41]>   bsscripterrorlogger.h:249
namespace f4m_142725ef0 {
// BSFixedString-style cached message text.
struct CachedString {
    const char* data;
};

// Stack-built BSScript::Internal::CachedErrorMessageImpl<const char*>: vtable, captured text, cached message.
// src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    const char* capture;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor_2(CachedString* text);
void BSFixedString_dtor(CachedString* text);

extern const void* DAT_142d8dce0[];

struct ErrorLogger {
    void BSScript_ErrorLogger_PostCachedError(CachedErrorMessage* message, const void* context, int severity);
    void BSScript_ErrorLogger_PostError_8(const char* text, const void* context, int severity);
};

// Wraps a plain C string in a cached error message, logs it and destroys the message again.
void ErrorLogger::BSScript_ErrorLogger_PostError_8(const char* text, const void* context, int severity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = DAT_142d8dce0;
    message.capture = text;
    BSFixedString_ctor_2(&message.message);
    BSScript_ErrorLogger_PostCachedError(&message, context, severity);
    BSFixedString_dtor(&message.message);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142725ef0

// @f4 0x142725f70
// BSScript::ErrorLogger::PostError<char const [42]>   bsscripterrorlogger.h:249
namespace f4m_142725f80 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_9(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142725f80

// @f4 0x142726000
// BSScript::ErrorLogger::PostError<char const [43]>   bsscripterrorlogger.h:249
namespace f4m_142726010 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_10(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726010

// @f4 0x142726090
// BSScript::ErrorLogger::PostError<char const [44]>   bsscripterrorlogger.h:249
namespace f4m_1427260a0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_11(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427260a0

// @f4 0x142726120
// BSScript::ErrorLogger::PostError<char const [45]>   bsscripterrorlogger.h:249
namespace f4m_142726130 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_12(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726130

// @f4 0x1427261b0
// BSScript::ErrorLogger::PostError<char const [46]>   bsscripterrorlogger.h:249
namespace f4m_1427261c0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_13(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427261c0

// @f4 0x142726240
// BSScript::ErrorLogger::PostError<char const [47]>   bsscripterrorlogger.h:249
namespace f4m_142726250 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_14(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726250

// @f4 0x1427262d0
// BSScript::ErrorLogger::PostError<char const [48]>   bsscripterrorlogger.h:249
namespace f4m_1427262e0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_15(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427262e0

// @f4 0x142726360
// BSScript::ErrorLogger::PostError<char const [49]>   bsscripterrorlogger.h:249
namespace f4m_142726370 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_16(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726370

// @f4 0x1427263f0
// BSScript::ErrorLogger::PostError<char const [51]>   bsscripterrorlogger.h:249
namespace f4m_142726400 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_17(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726400

// @f4 0x142726480
// BSScript::ErrorLogger::PostError<char const [52]>   bsscripterrorlogger.h:249
namespace f4m_142726490 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_18(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726490

// @f4 0x142726510
// BSScript::ErrorLogger::PostError<char const [53]>   bsscripterrorlogger.h:249
namespace f4m_142726520 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_19(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726520

// @f4 0x1427265a0
// BSScript::ErrorLogger::PostError<char const [55]>   bsscripterrorlogger.h:249
namespace f4m_1427265b0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_20(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427265b0

// @f4 0x142726630
// BSScript::ErrorLogger::PostError<char const [56]>   bsscripterrorlogger.h:249
namespace f4m_142726640 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_21(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726640

// @f4 0x1427266c0
// BSScript::ErrorLogger::PostError<char const [57]>   bsscripterrorlogger.h:249
namespace f4m_1427266d0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_22(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427266d0

// @f4 0x142726750
// BSScript::ErrorLogger::PostError<char const [59]>   bsscripterrorlogger.h:249
namespace f4m_142726760 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_23(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726760

// @f4 0x1427267e0
// BSScript::ErrorLogger::PostError<char const [71]>   bsscripterrorlogger.h:249
namespace f4m_1427267f0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_24(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427267f0

// @f4 0x142726870
// BSScript::ErrorLogger::PostError<<lambda_0ea3f8189c538f92a2fb24da35641954> >   bsscripterrorlogger.h:249
namespace f4m_142726880 {
// A cached script error message: an interface pointer and the text the error
// was built from.  src: RTTI (the vtable installed here is a
// CachedErrorMessageImpl instantiation).
struct CachedErrorMessage
{
    const void* vtable;
    const char* text;
};

// A counted reference to the script runtime's error logger.  src: reasoned name
// (the constructor takes a global singleton and bumps a tagged refcount).
struct LoggerReference
{
    void* logger;
    void* reserved;
};

extern const unsigned char DAT_14307d2f0[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSScript_ErrorLogger_PostCachedError(void* logger, CachedErrorMessage* message, const char* text, int severity);
void BSFixedString_ctor_2(LoggerReference* reference);
void BSFixedString_dtor(LoggerReference* reference);

// src: reasoned name - reports a script error built from a text and a severity
// through the logger, holding the logger reference while the message is posted.
void ReportScriptError(void* logger, const char* text, const char* name, int severity)
{
    CachedErrorMessage message;
    LoggerReference reference;

    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = DAT_14307d2f0;
    message.text = text;

    BSFixedString_ctor_2(&reference);
    BSScript_ErrorLogger_PostCachedError(logger, &message, name, severity);
    BSFixedString_dtor(&reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142726880

// @f4 0x142726900
// BSScript::ErrorLogger::PostError<<lambda_17f62e19215467b2ae3e574ef40bb035> >   bsscripterrorlogger.h:249
namespace f4m_142726910 {
extern "C" {
extern uint8_t DAT_14307d440[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_25(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d440;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726910

// @f4 0x142726990
// BSScript::ErrorLogger::PostError<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >   bsscripterrorlogger.h:249
namespace f4m_1427269a0 {
extern "C" {
extern uint8_t DAT_14307d380[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_26(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d380;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427269a0

// @f4 0x142726a20
// BSScript::ErrorLogger::PostError<<lambda_2581fa4f947018961d67bc610901ce7f> >   bsscripterrorlogger.h:249
namespace f4m_142726a30 {
extern "C" {
extern uint8_t DAT_14307d4b8[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_27(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d4b8;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726a30

// @f4 0x142726ab0
// BSScript::ErrorLogger::PostError<<lambda_2f1b5f214f0a62905ff748180067474c> >   bsscripterrorlogger.h:236
namespace f4m_142726ac0 {
extern char DAT_14307d2d8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_2(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_28(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307d2d8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_2(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_142726ac0

// @f4 0x142726b30
// BSScript::ErrorLogger::PostError<<lambda_48fabceb832c00704fba06b82487f8cc> >   bsscripterrorlogger.h:249
namespace f4m_142726b40 {
extern "C" {
extern uint8_t DAT_14307d4d0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_29(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d4d0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726b40

// @f4 0x142726bc0
// BSScript::ErrorLogger::PostError<<lambda_495adafd421f29bc0da99c01b7e1121e> >   bsscripterrorlogger.h:249
namespace f4m_142726bd0 {
extern "C" {
extern uint8_t DAT_14307d4a0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_30(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d4a0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726bd0

// @f4 0x142726c50
// BSScript::ErrorLogger::PostError<<lambda_4d2c9b90743db4803968eafacce2b71e> >   bsscripterrorlogger.h:249
namespace f4m_142726c60 {
extern "C" {
extern uint8_t DAT_14307d3c8[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_31(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d3c8;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726c60

// @f4 0x142726ce0
// BSScript::ErrorLogger::PostError<<lambda_53122849be2cf3bfa715ea670b851a44> >   bsscripterrorlogger.h:249
namespace f4m_142726cf0 {
extern "C" {
extern uint8_t DAT_14307d428[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_32(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d428;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726cf0

// @f4 0x142726d70
// BSScript::ErrorLogger::PostError<<lambda_67b458e389b68dc567e66dccde93180f> >   bsscripterrorlogger.h:249
namespace f4m_142726d80 {
extern "C" {
extern uint8_t DAT_14307d3e0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_33(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d3e0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726d80

// @f4 0x142726e00
// BSScript::ErrorLogger::PostError<<lambda_6d057e0372eabecd40e1213b939db226> >   bsscripterrorlogger.h:249
namespace f4m_142726e10 {
extern "C" {
extern uint8_t DAT_14307d3b0[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_34(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d3b0;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726e10

// @f4 0x142726e90
// BSScript::ErrorLogger::PostError<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >   bsscripterrorlogger.h:249
namespace f4m_142726ea0 {
extern "C" {
extern uint8_t DAT_14307d488[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_35(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d488;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726ea0

// @f4 0x142726f20
// BSScript::ErrorLogger::PostError<<lambda_71bc88c464db362fd265ad074d8f8f68> >   bsscripterrorlogger.h:249
namespace f4m_142726f30 {
extern "C" {
extern uint8_t DAT_14307d3f8[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_36(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d3f8;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726f30

// @f4 0x142726fb0
// BSScript::ErrorLogger::PostError<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >   bsscripterrorlogger.h:249
namespace f4m_142726fc0 {
extern "C" {
extern uint8_t DAT_14307d368[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_37(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d368;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142726fc0

// @f4 0x142727040
// BSScript::ErrorLogger::PostError<<lambda_7ebb8ff6d1f3641795600d5299d81842> >   bsscripterrorlogger.h:249
namespace f4m_142727050 {
// Giant lambda functor vtable via the DAT address form (claim 155/180 rule).
extern char DAT_14307d398;

extern void BSScript_ICachedErrorMessage_ctor(void*, void*);
extern void BSFixedString_ctor_2(void*);
extern void BSScript_ErrorLogger_PostCachedError(void*, void*, void*, uint32_t);
extern void BSFixedString_dtor(void*);
extern void BSScript_ICachedErrorMessage_dtor(void*);

// 0x10-byte stack object A: functor vtable + capture.
struct FunA {
    void* vtbl;             // +0x00
    void* cap;              // +0x08
};

// 0x10-byte stack object B (helper-initialized, helper-cleaned).
struct FunB {
    char bytes[0x10];
};

void BSScript_ErrorLogger_PostError_38(void* p1, void* p2, void* p3, uint32_t p4)
{
    FunA a;
    BSScript_ICachedErrorMessage_ctor(&a, p2);
    a.cap = p2;
    a.vtbl = &DAT_14307d398;
    FunB b;
    BSFixedString_ctor_2(&b);
    BSScript_ErrorLogger_PostCachedError(p1, &a, p3, p4);
    BSFixedString_dtor(&b);
    BSScript_ICachedErrorMessage_dtor(&a);
}
}   // namespace f4m_142727050

// @f4 0x1427270d0
// BSScript::ErrorLogger::PostError<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >   bsscripterrorlogger.h:249
namespace f4m_1427270e0 {
extern "C" {
extern uint8_t DAT_14307d308[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_39(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d308;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427270e0

// @f4 0x142727160
// BSScript::ErrorLogger::PostError<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >   bsscripterrorlogger.h:249
namespace f4m_142727170 {
extern "C" {
extern uint8_t DAT_14307d338[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_40(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d338;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142727170

// @f4 0x1427271f0
// BSScript::ErrorLogger::PostError<<lambda_b541d1962f76df86bb0685999b0fbab4> >   bsscripterrorlogger.h:249
namespace f4m_142727200 {
extern "C" {
extern uint8_t DAT_14307d410[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_41(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d410;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142727200

// @f4 0x142727280
// BSScript::ErrorLogger::PostError<<lambda_c5582e3d579d368083e3ddddf8321e64> >   bsscripterrorlogger.h:249
namespace f4m_142727290 {
extern "C" {
extern uint8_t DAT_14307d320[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_42(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d320;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142727290

// @f4 0x142727310
// BSScript::ErrorLogger::PostError<<lambda_c7ee88db88fb475ee0275185b477b40d> >   bsscripterrorlogger.h:249
namespace f4m_142727320 {
extern "C" {
extern uint8_t DAT_14307d458[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_43(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d458;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142727320

// @f4 0x1427273a0
// BSScript::ErrorLogger::PostError<<lambda_de202769c8cb78fbd5d5b701638899ab> >   bsscripterrorlogger.h:236
namespace f4m_1427273b0 {
extern char DAT_14307d2c0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_2(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_44(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_14307d2c0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_2(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427273b0

// @f4 0x142727420
// BSScript::ErrorLogger::PostError<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >   bsscripterrorlogger.h:249
namespace f4m_142727430 {
extern "C" {
extern uint8_t DAT_14307d470[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_45(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d470;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142727430

// @f4 0x1427274b0
// BSScript::ErrorLogger::PostError<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >   bsscripterrorlogger.h:249
namespace f4m_1427274c0 {
extern "C" {
extern uint8_t DAT_14307d4e8[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_46(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d4e8;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_1427274c0

// @f4 0x142727540
// BSScript::ErrorLogger::PostError<<lambda_f393b1d39ec21987fc943edc572c1d9b> >   bsscripterrorlogger.h:249
namespace f4m_142727550 {
extern "C" {
extern uint8_t DAT_14307d350[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_2(void* ptr);
void BSScript_ErrorLogger_PostCachedError(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_47(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d350;
    BSFixedString_ctor_2(tmp + 2);
    BSScript_ErrorLogger_PostCachedError(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace f4m_142727550

// @f4 0x1427275d0
// BSStorage::Read<__int64>   bsstorage.h:177
namespace f4m_1427275e0 {
class Reader_1427275e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint32_t size, void* out);  // slot 4
};

// Reads 8 bytes through slot 4, storing them only on success.
int BSStorage_Read(Reader_1427275e0* reader, uint64_t* out)
{
    uint64_t value;
    int result = reader->Read(8, &value);
    if (!result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1427275e0

// @f4 0x142727600
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObj   bstbtree.h:966
namespace f4m_142727610 {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t BSFixedString_QString(const uint64_t& key);

bool BSTBTreePolicy_Search(Node* node, const uint64_t& key)
{
    do
    {
        uint32_t count = node->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = BSFixedString_QString(key);
            if (keyHash <= BSFixedString_QString(node->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && node->keys[hi] == key)
            return true;
        node = node->children[hi];
    } while (node);
    return false;
}
}   // namespace f4m_142727610

// @f4 0x1427276c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:438
namespace f4m_1427276d0 {
struct KeyObj_1427276d0 { void* pData; };
extern "C" void BSFixedString_ctor_3(KeyObj_1427276d0* dst, const KeyObj_1427276d0* src);

struct ScatterEntry_1427276d0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1427276d0* dst, ScatterEntry_1427276d0* next, const KeyObj_1427276d0* key, const uint8_t* value);

struct ScatterEntry_1427276d0 {
    KeyObj_1427276d0 key;
    uint8_t value;
    ScatterEntry_1427276d0* next;
    __forceinline ScatterEntry_1427276d0(ScatterEntry_1427276d0* nextEntry, const KeyObj_1427276d0& newKey, const uint8_t& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1427276d0;
extern ScatterEntry_1427276d0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1427276d0* table, ScatterEntry_1427276d0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1427276d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427276d0* sentinel;
    bool SetAt(ScatterEntry_1427276d0* entries, uint32_t hash, const KeyObj_1427276d0* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1427276d0
bool ScatterTable_1427276d0::SetAt(ScatterEntry_1427276d0* entries, uint32_t hash, const KeyObj_1427276d0* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427276d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427276d0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427276d0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427276d0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427276d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427276d0), entry, sizeof(ScatterEntry_1427276d0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427276d0

// @f4 0x142727830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:438
namespace f4m_142727840 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_142727840
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_142727840* m_next;     // 10

	ScatterEntry_142727840(const BSFixedString& a_key, void* const& a_value, ScatterEntry_142727840* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_142727840* a_entry, ScatterEntry_142727840* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_142727840
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_142727840* m_eolPtr;   // 10

	ScatterEntry_142727840* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_142727840* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_142727840* Find(ScatterEntry_142727840* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_142727840* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_142727840* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_142727840::BSTScatterTableKernel_SetAt(ScatterEntry_142727840* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_142727840* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_142727840(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_142727840* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_142727840* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_142727840* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_142727840* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_142727840), entry, sizeof(ScatterEntry_142727840));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_142727840

// @f4 0x1427279a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:438
namespace f4m_1427279b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1427279b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1427279b0* m_next;     // 10

	ScatterEntry_1427279b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1427279b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_1427279b0* a_entry, ScatterEntry_1427279b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1427279b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1427279b0* m_eolPtr;   // 10

	ScatterEntry_1427279b0* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry_1427279b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1427279b0* Find(ScatterEntry_1427279b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1427279b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_1427279b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1427279b0::BSTScatterTableKernel_SetAt_2(ScatterEntry_1427279b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1427279b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1427279b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1427279b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1427279b0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1427279b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1427279b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1427279b0), entry, sizeof(ScatterEntry_1427279b0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_3(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1427279b0

// @f4 0x142727b10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:438
namespace f4m_142727b20 {
struct FixedStr_142727b20 { const void* pData; };
struct ArgVal_142727b20 { uint64_t unk00[2]; };
extern "C" {
void BSFixedString_ctor_3(FixedStr_142727b20* dst, const FixedStr_142727b20* src);
void ByteCode_Argument_ctor(ArgVal_142727b20* dst, const ArgVal_142727b20* src);
void ByteCode_Argument_op_assign(ArgVal_142727b20* dst, const ArgVal_142727b20* src);
}
struct ScatterEntry_142727b20;
struct ScatterTable_142727b20;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_4(ScatterEntry_142727b20* dst, ScatterEntry_142727b20* next, const FixedStr_142727b20* key, const ArgVal_142727b20* value);
}
extern ScatterEntry_142727b20* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_142727b20* table, ScatterEntry_142727b20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142727b20 {
    FixedStr_142727b20 key;
    ArgVal_142727b20 value;
    ScatterEntry_142727b20* next;

    __forceinline ScatterEntry_142727b20(ScatterEntry_142727b20* nextEntry, const FixedStr_142727b20& newKey, const ArgVal_142727b20& newValue) {
        BSFixedString_ctor_3(&key, &newKey); ByteCode_Argument_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142727b20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142727b20* sentinel;

    bool SetAt(ScatterEntry_142727b20* entries, uint32_t hash, const FixedStr_142727b20* key, const ArgVal_142727b20* value);
};

// src: PC_PDB_2019 0x142727b20
bool ScatterTable_142727b20::SetAt(ScatterEntry_142727b20* entries, uint32_t hash, const FixedStr_142727b20* key, const ArgVal_142727b20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142727b20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142727b20(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142727b20* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    ByteCode_Argument_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142727b20* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142727b20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_4(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142727b20), entry, sizeof(ScatterEntry_142727b20));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_4(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727b20

// @f4 0x142727c80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:527
namespace f4m_142727c90 {
struct FixedStr_142727c90 { void* pData; };
extern "C" void BSFixedString_ctor_3(FixedStr_142727c90* dst, const FixedStr_142727c90* src);


struct ScatterEntry_142727c90;
extern "C" void BSTScatterTableKernel_ConstructEntry_5(ScatterEntry_142727c90* dst, ScatterEntry_142727c90* next, const FixedStr_142727c90* key, const uint64_t* value);

struct ScatterEntry_142727c90 {
    FixedStr_142727c90 key;
    uint64_t value;
    ScatterEntry_142727c90* next;
    __forceinline ScatterEntry_142727c90(ScatterEntry_142727c90* nextEntry, const FixedStr_142727c90& newKey, const uint64_t& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142727c90;
extern ScatterEntry_142727c90* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_142727c90* table, ScatterEntry_142727c90* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142727c90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142727c90* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142727c90* entries, uint32_t hash, const FixedStr_142727c90* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727c90
int ScatterTable_142727c90::SetAtIfNotPresent(ScatterEntry_142727c90* entries, uint32_t hash, const FixedStr_142727c90* key, const uint64_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142727c90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142727c90(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142727c90* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142727c90* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142727c90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_5(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142727c90), entry, sizeof(ScatterEntry_142727c90));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_5(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727c90

// @f4 0x142727df0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:527
namespace f4m_142727e00 {
struct FixedStr_142727e00 { void* pData; };
extern "C" void BSFixedString_ctor_3(FixedStr_142727e00* dst, const FixedStr_142727e00* src);


struct ScatterEntry_142727e00;
extern "C" void BSTScatterTableKernel_ConstructEntry_6(ScatterEntry_142727e00* dst, ScatterEntry_142727e00* next, const FixedStr_142727e00* key, const uint64_t* value);

struct ScatterEntry_142727e00 {
    FixedStr_142727e00 key;
    uint64_t value;
    ScatterEntry_142727e00* next;
    __forceinline ScatterEntry_142727e00(ScatterEntry_142727e00* nextEntry, const FixedStr_142727e00& newKey, const uint64_t& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142727e00;
extern ScatterEntry_142727e00* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_142727e00* table, ScatterEntry_142727e00* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142727e00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142727e00* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142727e00* entries, uint32_t hash, const FixedStr_142727e00* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727e00
int ScatterTable_142727e00::SetAtIfNotPresent(ScatterEntry_142727e00* entries, uint32_t hash, const FixedStr_142727e00* key, const uint64_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142727e00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142727e00(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142727e00* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142727e00* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142727e00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_6(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142727e00), entry, sizeof(ScatterEntry_142727e00));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_6(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727e00

// @f4 0x142727f60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:527
namespace f4m_142727f70 {
extern "C" {
void* __fastcall BSFixedString_ctor_3(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_7(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_7(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr {
    const char* data;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_3(this, &o); }
};
struct ObjVar {
    FixedStr name;
    uint32_t f08;
    uint8_t f0c;
    uint8_t pad0d[3];
    __forceinline ObjVar(const ObjVar& o) : name(o.name), f08(o.f08), f0c(o.f0c) {}
};
struct ScatterEntry {
    FixedStr key;
    ObjVar val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const FixedStr& k, const ObjVar& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x142727f70
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ObjVar& val, void* functor);
};

int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ObjVar& val, void* functor) {
    (void)functor;
    int result = 0;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = -1;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_7(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_7(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_7(slot, sentinel, &key, &val);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727f70

// @f4 0x1427280d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1098
namespace f4m_1427280e0 {
// Scatter-table header; only the table pointer is read here. src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    int uiSize;
    int uiFree;
    int uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    void* pTable;
};

void BSCRC32_GenerateCRC(unsigned int* out, unsigned __int64 data, unsigned int seed);
int BSTScatterTableKernel_SetAtIfNotPresent(ScatterTable* table, void* pTable, unsigned int hash, const BSFixedString* key,
                  void* const* value, void* previousValue);
void BSTScatterTableBase_Rehash(ScatterTable* table);

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl. src: PDB 1.10.155
bool BSTScatterTableBase_SetAtIfNotPresentImpl(ScatterTable* table, const BSFixedString* aKey, void* const* aValue,
                   void* arPreviousValue)
{
    unsigned int computedHash;
    BSCRC32_GenerateCRC(&computedHash, (unsigned __int64)aKey->pData, 0);
    unsigned int hash = computedHash;
    int status;
    for (status = BSTScatterTableKernel_SetAtIfNotPresent(table, table->pTable, hash, aKey, aValue, arPreviousValue);
         status == 0;
         status = BSTScatterTableKernel_SetAtIfNotPresent(table, table->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash(table);
    }
    return status == 1;
}
}   // namespace f4m_1427280e0

// @f4 0x142728170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1098
namespace f4m_142728180 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_142728180
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_2(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_2();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_142728180::BSTScatterTableBase_SetAtIfNotPresentImpl_2(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_2(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_2();
        result = BSTScatterTableKernel_SetAtIfNotPresent_2(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_142728180

// @f4 0x142728210
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1098
namespace f4m_142728220 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_142728220
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_3(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_3();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_3(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_142728220::BSTScatterTableBase_SetAtIfNotPresentImpl_3(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_3(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_3();
        result = BSTScatterTableKernel_SetAtIfNotPresent_3(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_142728220

// @f4 0x1427282b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1058
namespace f4m_1427282c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_1427282c0

// @f4 0x142728340
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1058
namespace f4m_142728350 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_142728350

// @f4 0x1427283d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1058
namespace f4m_1427283e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_1427283e0

// @f4 0x142728460
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1058
namespace f4m_142728470 {
struct TableKey;
struct TableValue;

struct TableEntry
{
    TableKey* key;
    TableValue* value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const* key, const TableValue* value, bool* inserted);
void BSTScatterTableBase_Rehash_7(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_4(PointerTable* table, TableKey* const* key, const TableValue* value, bool* inserted)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash_7(table);
}
}   // namespace f4m_142728470

// @f4 0x142728560
// BSTBTree<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,   bstbtree.h:1214
namespace f4m_142728570 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142728570

// @f4 0x1427285b0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectAren   bstbtree.h:227
namespace f4m_1427285c0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1427285c0

// @f4 0x142728600
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>   bstscraphashmap.h:63
namespace f4m_142728610 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142728610

// @f4 0x142728620
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Property *>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Property *>   bstscraphashmap.h:63
namespace f4m_142728630 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_142728630

// @f4 0x142728640
// BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>::BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::Unlin   bstscraphashmap.h:63
namespace f4m_142728650 {
void BSTScatterTableBase_ctor_3(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_3(void* apThis)
{
	BSTScatterTableBase_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_142728650

// @f4 0x142728660
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Function *>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Function *>   bstscraphashmap.h:61
namespace f4m_142728670 {
extern const char DAT_1438be1b0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_4(Entry* entry)
{
    entry->field_10 = DAT_1438be1b0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728670

// @f4 0x1427286c0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>   bstscraphashmap.h:63
namespace f4m_1427286d0 {
void BSTScatterTableBase_ctor_4(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_5(void* apThis)
{
	BSTScatterTableBase_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_1427286d0

// @f4 0x1427286e0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>   bstscraphashmap.h:61
namespace f4m_1427286f0 {
extern char DAT_1438cc980[];      // cbuffer
extern uint32_t DAT_1438cce00;    // uiinitFence
extern uint32_t DAT_1438be1a4;    // deadbeef sentinel

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

class BSFixedString { const char* data; };
namespace BSScript { namespace UnlinkedTypes { struct ObjVariable { uint32_t type; uint64_t value; }; } }

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()) {}
    ScrapHeap* pHeap;
    E* pEntries;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t capacity;
        if (auiSize) {
            capacity = 1;
            uint32_t n = 31;
            while (capacity < auiSize) {
                if (n-- == 0)
                    break;
                capacity += capacity;
            }
        } else {
            capacity = 0;
        }
        uiSize = capacity;
        uiFree = capacity;
        pSentinel = (entry_type*)&DAT_1438be1a4;
        uiLastFree = capacity;
    }
};

template <class Traits> class BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    BSTScatterTableBase(uint32_t auiSize) : BSTScatterTableKernel<Traits>(auiSize)
    {
        typename Traits::entry_type* table = auiSize
            ? (typename Traits::entry_type*)this->pHeap->Allocate((size_t)this->uiSize * sizeof(typename Traits::entry_type), 16)
            : 0;
        this->pEntries = table;
        if (auiSize && table) {
            uint32_t count = this->uiSize;
            if (count) {
                do {
                    table->next = 0;
                    ++table;
                } while (--count);
            }
        }
    }
};

template <class K, class V> class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
protected:
    BSTDefaultScrapScatterTable();
};

// src: PC_PDB_2019 0x1427286f0
template <>
BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTDefaultScrapScatterTable()
    : BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage> >, 8> >(0)
{
}
}   // namespace f4m_1427286f0

// @f4 0x142728740
// BSTDefaultScrapScatterTable<BSFixedString,BSFixedString>::BSTDefaultScrapScatterTable<BSFixedString,BSFixedString>   bstscraphashmap.h:61
namespace f4m_142728750 {
extern const char DAT_14382e0b0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_6(Entry* entry)
{
    entry->field_10 = DAT_14382e0b0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728750

// @f4 0x1427287a0
// BSTDefaultScrapScatterTable<BSFixedString,BSScript::ByteCode::Argument>::BSTDefaultScrapScatterTable<BSFixedString,BSScript::ByteCode::Argument>   bstscraphashmap.h:61
namespace f4m_1427287b0 {
extern const char DAT_1438be1a8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_7(Entry* entry)
{
    entry->field_10 = DAT_1438be1a8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427287b0

// @f4 0x142728800
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:153
namespace f4m_142728810 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_142728810

// @f4 0x142728820
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Property *> > >::BSTHashMapBase<BSTHashMapTraits<BS   bsthashmap.h:153
namespace f4m_142728830 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTHashMapBase_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_142728830

// @f4 0x142728840
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::Unl   bsthashmap.h:153
namespace f4m_142728850 {
// BSTScatterTableBase<...> constructor  // src: PDB 1.10.155
void BSTScatterTableBase_ctor_3(void* table, unsigned int baseSize);

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    char traitsBase[8];
    char table[1]; // BSTDefaultScrapScatterTable<...> at offset 8

    BSTHashMapBase* BSTHashMapBase_ctor_3(unsigned int auiBaseSize);
};

BSTHashMapBase* BSTHashMapBase::BSTHashMapBase_ctor_3(unsigned int auiBaseSize)
{
    BSTHashMapBase* self = this;
    BSTScatterTableBase_ctor_3(&this->table, auiBaseSize);
    return self;
}
}   // namespace f4m_142728850

// @f4 0x142728860
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Function *> > >::BSTHashMapBase<BSTHashMapTraits<BS   bsthashmap.h:151
namespace f4m_142728870 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_4(InitObject* self)
{
    self->vtable = &DAT_1438be1b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142728870

// @f4 0x1427288c0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:153
namespace f4m_1427288d0 {
void BSTScatterTableBase_ctor_4(void*);

void* BSTHashMapBase_ctor_5(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_4(ptr);
    return apArg1;
}
}   // namespace f4m_1427288d0

// @f4 0x1427288e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:151
namespace f4m_1427288f0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427288f0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427288f0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427288f0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a4;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427288f0* BSTHashMapBase_ctor_6(InitObject_1427288f0* self)
{
    self->vtable = &DAT_1438be1a4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427288f0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427288f0

// @f4 0x142728940
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapT   bsthashmap.h:153
namespace f4m_142728950 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_7(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142728950

// @f4 0x142728990
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTDefaultScrapScatterTable<BSFixedString,BSFixedString> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTDefaultScrapSca   bsthashmap.h:151
namespace f4m_1427289a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427289a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427289a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427289a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382e0b0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427289a0* BSTHashMapBase_ctor_8(InitObject_1427289a0* self)
{
    self->vtable = &DAT_14382e0b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427289a0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427289a0

// @f4 0x1427289f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::ByteCode::Argument,BSTDefaultScrapScatterTable<BSFixedString,BSScript::ByteCode::Argument> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BS   bsthashmap.h:151
namespace f4m_142728a00 {
// The two handles the object takes from the database.
struct DatabaseHandles_142728a00
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142728a00
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142728a00 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142728a00* BSTHashMapBase_ctor_9(InitObject_142728a00* self)
{
    self->vtable = &DAT_1438be1a8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142728a00 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142728a00

// @f4 0x142728a50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1012
namespace f4m_142728a60 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1b4;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728a60 {
    uint64_t payload[2];
    ScrapEntry_142728a60* next;
};

struct ScrapStorage_142728a60 {
    ScrapHeap* heap;
    ScrapEntry_142728a60* entries;

    ScrapStorage_142728a60() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728a60 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728a60 storage;

    void ClearEntries() {
        ScrapEntry_142728a60* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142728a60(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728a60(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728a60::ScrapTable_142728a60(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728a60(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1b4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728a60*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728a60), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728a60

// @f4 0x142728b40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1012
namespace f4m_142728b50 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1ac;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728b50 {
    uint64_t payload[2];
    ScrapEntry_142728b50* next;
};

struct ScrapStorage_142728b50 {
    ScrapHeap* heap;
    ScrapEntry_142728b50* entries;

    ScrapStorage_142728b50() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728b50 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728b50 storage;

    void ClearEntries() {
        ScrapEntry_142728b50* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142728b50(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728b50(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728b50::ScrapTable_142728b50(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728b50(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1ac),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728b50*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728b50), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728b50

// @f4 0x142728c30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1012
namespace f4m_142728c40 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1b8;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728c40 {
    uint64_t payload[2];
    ScrapEntry_142728c40* next;
};

struct ScrapStorage_142728c40 {
    ScrapHeap* heap;
    ScrapEntry_142728c40* entries;

    ScrapStorage_142728c40() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728c40 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728c40 storage;

    void ClearEntries() {
        ScrapEntry_142728c40* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142728c40(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728c40(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728c40::ScrapTable_142728c40(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728c40(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1b8),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728c40*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728c40), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728c40

// @f4 0x142728d20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1004
namespace f4m_142728d30 {
extern unsigned char DAT_1438be1b0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* cbuffer);

struct ScatterEntry;
struct ScrapHeap;

struct ScatterKernel
{
    char reserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
};

struct ScrapAllocator
{
    ScrapHeap* pThreadScrapHeap;
};

struct BSTScatterTableBase_ctor_5 : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    BSTScatterTableBase_ctor_5();
};

// Initializes an empty scatter table with the shared scrap heap.
BSTScatterTableBase_ctor_5::BSTScatterTableBase_ctor_5()
{
    pTerminator = (ScatterEntry*)DAT_1438be1b0;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    pThreadScrapHeap = (ScrapHeap*)MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    pTable = nullptr;
}
}   // namespace f4m_142728d30

// @f4 0x142728d80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1012
namespace f4m_142728d90 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1a4;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728d90 {
    uint64_t payload[3];
    ScrapEntry_142728d90* next;
};

struct ScrapStorage_142728d90 {
    ScrapHeap* heap;
    ScrapEntry_142728d90* entries;

    ScrapStorage_142728d90() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728d90 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728d90 storage;

    void ClearEntries() {
        ScrapEntry_142728d90* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_142728d90(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728d90(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728d90::ScrapTable_142728d90(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728d90(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1a4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728d90*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728d90), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728d90

// @f4 0x142728e70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1004
namespace f4m_142728e80 {
extern const char DAT_1438be1a4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_6(Entry* entry)
{
    entry->field_10 = DAT_1438be1a4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728e80

// @f4 0x142728ed0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1004
namespace f4m_142728ee0 {
extern const char DAT_14382e0b0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_7(Entry* entry)
{
    entry->field_10 = DAT_14382e0b0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728ee0

// @f4 0x142728f30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1004
namespace f4m_142728f40 {
extern const char DAT_1438be1a8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_8(Entry* entry)
{
    entry->field_10 = DAT_1438be1a8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728f40

// @f4 0x142728f90
// BSTScatterTableDefaultKVStorage<BSFixedString,unsigned char>::BSTScatterTableDefaultKVStorage<BSFixedString,unsigned char>   bstscattertable.h:1611
namespace f4m_142728fa0 {
extern "C" {
    void BSFixedString_ctor_3(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTScatterTableDefaultKVStorage_ctor(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    BSFixedString_ctor_3(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_142728fa0

// @f4 0x142728fc0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>   bstscattertable.h:1611
namespace f4m_142728fd0 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142728fd0

// @f4 0x142728ff0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::Property *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::Property *>   bstscattertable.h:1611
namespace f4m_142729000 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142729000

// @f4 0x142729020
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSTScrapHashMap<BSFixedString,BSScrip   bstscattertable.h:1611
namespace f4m_142729030 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_4(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142729030

// @f4 0x142729050
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::Function *>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::Function *>   bstscattertable.h:1611
namespace f4m_142729060 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_5(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142729060

// @f4 0x142729080
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>   bstscattertable.h:1611
namespace f4m_142729090 {
// A BSFixedString holds a pool entry pointer; copying one goes through the engine's copy constructor.
class BSFixedString {
public:
    void* pData;
    BSFixedString(BSFixedString const& aOther);
};

namespace BSScript {
namespace UnlinkedTypes {

struct ObjVariable {
    BSFixedString sType;
    unsigned int uiUserFlags;
    bool bIsConst;
};

} // namespace UnlinkedTypes
} // namespace BSScript

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
    BSTScatterTableDefaultKVStorage(TKey const& aKey, TValue const& aValue);
};

// src: PC_PDB_2019 0x142729090
BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTScatterTableDefaultKVStorage(
    BSFixedString const& aKey,
    BSScript::UnlinkedTypes::ObjVariable const& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_142729090

// @f4 0x1427290d0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ByteCode::Argument>::BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ByteCode::Argument>   bstscattertable.h:1611
namespace f4m_1427290e0 {
struct Object_1427290e0 {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_3(Object_1427290e0* object);
void ByteCode_Argument_ctor(void* value, void* source);

// Constructs the object (BSFixedString_ctor_3) with its value at +8 built from the source.
Object_1427290e0* BSTScatterTableDefaultKVStorage_ctor_6(Object_1427290e0* object, void* unused, void* source)
{
    BSFixedString_ctor_3(object);
    ByteCode_Argument_ctor(object->value, source);
    return object;
}
}   // namespace f4m_1427290e0

// @f4 0x142729100
// BSTScatterTableEntry<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_142729110 {
struct BSFixedString
{
    uint8_t unknown000[0x8];
};

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void BSFixedString_ctor_3(BSFixedString* self, BSFixedString* source);

Object* BSTScatterTableEntry_ctor(Object* object, uint64_t value, BSFixedString* source, const bool& flag)
{
    BSFixedString_ctor_3(&object->first, source);
    object->flag = flag;
    object->value = value;
    return object;
}
}   // namespace f4m_142729110

// @f4 0x142729140
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefault   bstscattertable.h:70
namespace f4m_142729150 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_142729150

// @f4 0x142729180
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_142729190 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_3(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_3(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_142729190

// @f4 0x1427291c0
// BSTScatterTableEntry<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTScrapHashMap<BSFixedStri   bstscattertable.h:70
namespace f4m_1427291d0 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_4(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_4(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1427291d0

// @f4 0x142729200
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKV   bstscattertable.h:70
namespace f4m_142729210 {
extern "C" {
void BSFixedString_ctor_3(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_5(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_5(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_3(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_142729210

// @f4 0x142729240
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefault   bstscattertable.h:70
namespace f4m_142729250 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

namespace BSScript { namespace UnlinkedTypes {
struct ObjVariable
{
    BSFixedString kName;
    uint32_t uiType;
    bool bFlag;
};
}}

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142729250
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const BSScript::UnlinkedTypes::ObjVariable&);
}   // namespace f4m_142729250

// @f4 0x1427292a0
// BSTScatterTableEntry<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1427292b0 {
extern "C" void BSFixedString_ctor_3(void *guard, void *lock);
extern "C" void ByteCode_Argument_ctor(void *payload, void *value);

struct GuardedStub
{
    void *lock;
    void *payload;
    void *unk10;
    void *value;

    // src: reasoned name - arms the guard, initialises the payload beside it and stores the value that belongs to it.
    GuardedStub *Initialise(void *value_, void *lock_, void *payload_);
};

GuardedStub *GuardedStub::Initialise(void *value_, void *lock_, void *payload_)
{
    BSFixedString_ctor_3(this, lock_);
    ByteCode_Argument_ctor(&this->payload, payload_);
    this->value = value_;
    return this;
}
}   // namespace f4m_1427292b0

// @f4 0x1427294b0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStri   bstscraphashmap.h:32
namespace f4m_1427294c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427294c0

// @f4 0x1427294f0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStrin   bstscraphashmap.h:32
namespace f4m_142729500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_2(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729500

// @f4 0x142729530
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<   bstscraphashmap.h:32
namespace f4m_142729540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_3(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729540

// @f4 0x142729570
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStrin   bstscraphashmap.h:32
namespace f4m_142729580 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_4(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729580

// @f4 0x1427295b0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedStri   bstscraphashmap.h:32
namespace f4m_1427295c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_5(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427295c0

// @f4 0x1427295f0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,BSScr   bstscraphashmap.h:32
namespace f4m_142729600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_6(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729600

// @f4 0x142729630
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *>   bstscraphashmap.h:83
namespace f4m_142729640 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_142729640

// @f4 0x142729650
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Property *>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Property *>   bstscraphashmap.h:83
namespace f4m_142729660 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTScrapHashMap_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_142729660

// @f4 0x142729670
// BSTScrapHashMap<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>::BSTScrapHashMap<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *>   bstscraphashmap.h:83
namespace f4m_142729680 {
void BSTScatterTableBase_ctor_3(void*);

void* BSTScrapHashMap_ctor_3(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_3(ptr);
    return apArg1;
}
}   // namespace f4m_142729680

// @f4 0x142729690
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *>   bstscraphashmap.h:81
namespace f4m_1427296a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427296a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427296a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427296a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427296a0* BSTScrapHashMap_ctor_4(InitObject_1427296a0* self)
{
    self->vtable = &DAT_1438be1b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427296a0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427296a0

// @f4 0x1427296f0
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>   bstscraphashmap.h:83
namespace f4m_142729700 {
void BSTScatterTableBase_ctor_4(void*);

void* BSTScrapHashMap_ctor_5(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_4(ptr);
    return apArg1;
}
}   // namespace f4m_142729700

// @f4 0x142729710
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>::BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>   bstscraphashmap.h:81
namespace f4m_142729720 {
// The two handles the object takes from the database.
struct DatabaseHandles_142729720
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142729720
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142729720 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a4;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142729720* BSTScrapHashMap_ctor_6(InitObject_142729720* self)
{
    self->vtable = &DAT_1438be1a4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142729720 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142729720

// @f4 0x142729770
// BSTScrapHashMap<BSFixedString,BSFixedString>::BSTScrapHashMap<BSFixedString,BSFixedString>   bstscraphashmap.h:81
namespace f4m_142729780 {
// The two handles the object takes from the database.
struct DatabaseHandles_142729780
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142729780
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142729780 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382e0b0;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_142729780* BSTScrapHashMap_ctor_7(InitObject_142729780* self)
{
    self->vtable = &DAT_14382e0b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142729780 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142729780

// @f4 0x1427297d0
// BSTScrapHashMap<BSFixedString,BSScript::ByteCode::Argument>::BSTScrapHashMap<BSFixedString,BSScript::ByteCode::Argument>   bstscraphashmap.h:81
namespace f4m_1427297e0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427297e0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427297e0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427297e0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_1427297e0* BSTScrapHashMap_ctor_8(InitObject_1427297e0* self)
{
    self->vtable = &DAT_1438be1a8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427297e0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427297e0

// @f4 0x142729830
// BSTScrapSet<BSFixedString>::BSTScrapSet<BSFixedString>   bstscrapset.h:49
namespace f4m_142729840 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142729840

// @f4 0x1427298a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0ea3f8189c538f92a2fb24da35641954> >::CachedErrorMessageImpl<<lambda_0ea3f8189c538f92a2fb24da35641954> >   bsscripterrorlogger.h:159
namespace f4m_1427298b0 {
extern void* DAT_14307d2f0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d2f0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427298b0

// @f4 0x1427298e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_17f62e19215467b2ae3e574ef40bb035> >::CachedErrorMessageImpl<<lambda_17f62e19215467b2ae3e574ef40bb035> >   bsscripterrorlogger.h:159
namespace f4m_1427298f0 {
extern void* DAT_14307d440[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d440;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427298f0

// @f4 0x142729920
// BSScript::Internal::CachedErrorMessageImpl<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >::CachedErrorMessageImpl<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >   bsscripterrorlogger.h:159
namespace f4m_142729930 {
extern void* DAT_14307d380[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_3(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d380;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729930

// @f4 0x142729960
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2581fa4f947018961d67bc610901ce7f> >::CachedErrorMessageImpl<<lambda_2581fa4f947018961d67bc610901ce7f> >   bsscripterrorlogger.h:159
namespace f4m_142729970 {
extern void* DAT_14307d4b8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4b8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729970

// @f4 0x1427299a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f1b5f214f0a62905ff748180067474c> >::CachedErrorMessageImpl<<lambda_2f1b5f214f0a62905ff748180067474c> >   bsscripterrorlogger.h:159
namespace f4m_1427299b0 {
extern void* DAT_14307d2d8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d2d8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427299b0

// @f4 0x1427299e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fabceb832c00704fba06b82487f8cc> >::CachedErrorMessageImpl<<lambda_48fabceb832c00704fba06b82487f8cc> >   bsscripterrorlogger.h:159
namespace f4m_1427299f0 {
extern void* DAT_14307d4d0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4d0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427299f0

// @f4 0x142729a20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_495adafd421f29bc0da99c01b7e1121e> >::CachedErrorMessageImpl<<lambda_495adafd421f29bc0da99c01b7e1121e> >   bsscripterrorlogger.h:159
namespace f4m_142729a30 {
extern void* DAT_14307d4a0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_7(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4a0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729a30

// @f4 0x142729a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d2c9b90743db4803968eafacce2b71e> >::CachedErrorMessageImpl<<lambda_4d2c9b90743db4803968eafacce2b71e> >   bsscripterrorlogger.h:159
namespace f4m_142729a70 {
extern void* DAT_14307d3c8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_8(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d3c8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729a70

// @f4 0x142729aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_53122849be2cf3bfa715ea670b851a44> >::CachedErrorMessageImpl<<lambda_53122849be2cf3bfa715ea670b851a44> >   bsscripterrorlogger.h:159
namespace f4m_142729ab0 {
extern void* DAT_14307d428[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_9(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d428;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729ab0

// @f4 0x142729ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_67b458e389b68dc567e66dccde93180f> >::CachedErrorMessageImpl<<lambda_67b458e389b68dc567e66dccde93180f> >   bsscripterrorlogger.h:159
namespace f4m_142729af0 {
extern void* DAT_14307d3e0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_10(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d3e0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729af0

// @f4 0x142729b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d057e0372eabecd40e1213b939db226> >::CachedErrorMessageImpl<<lambda_6d057e0372eabecd40e1213b939db226> >   bsscripterrorlogger.h:159
namespace f4m_142729b30 {
extern void* DAT_14307d3b0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_11(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d3b0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729b30

// @f4 0x142729b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >::CachedErrorMessageImpl<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >   bsscripterrorlogger.h:159
namespace f4m_142729b70 {
extern void* DAT_14307d488[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_12(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d488;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729b70

// @f4 0x142729ba0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71bc88c464db362fd265ad074d8f8f68> >::CachedErrorMessageImpl<<lambda_71bc88c464db362fd265ad074d8f8f68> >   bsscripterrorlogger.h:159
namespace f4m_142729bb0 {
// Data and helpers bound by address in the executable.
extern "C" {
void BSScript_ICachedErrorMessage_ctor(void* self);
void BSFixedString_ctor_2(void* self);
extern char DAT_14307d3f8;
}

// CachedErrorMessageImpl<lambda>:: layout.  src: RTTI
struct CachedErrorImpl {
    void* vfptr;
    void* context;
    void* message;
};

// Constructs the cached-error implementation chosen for this lambda.  // src: RTTI
void* CachedErrorMessageImpl_CachedErrorMessageImpl(CachedErrorImpl* self, void* context)
{
    CachedErrorImpl* p = self;
    void* ctx = context;
    BSScript_ICachedErrorMessage_ctor(p);
    p->vfptr = &DAT_14307d3f8;
    p->context = ctx;
    BSFixedString_ctor_2(&p->message);
    return p;
}
}   // namespace f4m_142729bb0

// @f4 0x142729be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >::CachedErrorMessageImpl<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >   bsscripterrorlogger.h:159
namespace f4m_142729bf0 {
extern void* DAT_14307d368[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_13(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d368;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729bf0

// @f4 0x142729c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ebb8ff6d1f3641795600d5299d81842> >::CachedErrorMessageImpl<<lambda_7ebb8ff6d1f3641795600d5299d81842> >   bsscripterrorlogger.h:159
namespace f4m_142729c30 {
extern void* DAT_14307d398[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_14(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d398;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729c30

// @f4 0x142729c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >::CachedErrorMessageImpl<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >   bsscripterrorlogger.h:159
namespace f4m_142729c70 {
extern void* DAT_14307d308[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_15(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d308;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729c70

// @f4 0x142729ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >::CachedErrorMessageImpl<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >   bsscripterrorlogger.h:159
namespace f4m_142729cb0 {
extern void* DAT_14307d338[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_16(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d338;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729cb0

// @f4 0x142729ce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b541d1962f76df86bb0685999b0fbab4> >::CachedErrorMessageImpl<<lambda_b541d1962f76df86bb0685999b0fbab4> >   bsscripterrorlogger.h:159
namespace f4m_142729cf0 {
extern void* DAT_14307d410[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_17(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d410;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729cf0

// @f4 0x142729d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c5582e3d579d368083e3ddddf8321e64> >::CachedErrorMessageImpl<<lambda_c5582e3d579d368083e3ddddf8321e64> >   bsscripterrorlogger.h:159
namespace f4m_142729d30 {
extern void* DAT_14307d320[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_18(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d320;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729d30

// @f4 0x142729d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7ee88db88fb475ee0275185b477b40d> >::CachedErrorMessageImpl<<lambda_c7ee88db88fb475ee0275185b477b40d> >   bsscripterrorlogger.h:159
namespace f4m_142729d70 {
extern void* DAT_14307d458[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_19(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d458;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729d70

// @f4 0x142729da0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de202769c8cb78fbd5d5b701638899ab> >::CachedErrorMessageImpl<<lambda_de202769c8cb78fbd5d5b701638899ab> >   bsscripterrorlogger.h:159
namespace f4m_142729db0 {
extern void* DAT_14307d2c0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_20(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d2c0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729db0

// @f4 0x142729de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >::CachedErrorMessageImpl<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >   bsscripterrorlogger.h:159
namespace f4m_142729df0 {
extern void* DAT_14307d470[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_21(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d470;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729df0

// @f4 0x142729e20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >::CachedErrorMessageImpl<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >   bsscripterrorlogger.h:159
namespace f4m_142729e30 {
extern void* DAT_14307d4e8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_22(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4e8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729e30

// @f4 0x142729e60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f393b1d39ec21987fc943edc572c1d9b> >::CachedErrorMessageImpl<<lambda_f393b1d39ec21987fc943edc572c1d9b> >   bsscripterrorlogger.h:159
namespace f4m_142729e70 {
// The object constructed at 0x10 into the implementation object.  src: reasoned name
struct MessageMember {
    void* unknown00;  // 0x00
};

// The implementation object: its vtable, the context and the member.  src: reasoned name
struct MessageImpl {
    void* vtbl;             // 0x00
    void* field08;          // 0x08
    MessageMember member;   // 0x10
};

extern "C" void BSScript_ICachedErrorMessage_ctor(MessageImpl* self);
extern "C" void* DAT_14307d350;  // ??_7CachedErrorMessageImpl<lambda_f393b1d3...>
extern "C" void BSFixedString_ctor_2(MessageMember* member);

// Builds the implementation object: base constructor, context, vtable and member.
// src: RTTI (CachedErrorMessageImpl)
MessageImpl* MakeCachedErrorMessageImpl(MessageImpl* self, void* context)
{
    BSScript_ICachedErrorMessage_ctor(self);
    self->field08 = context;
    self->vtbl = &DAT_14307d350;
    BSFixedString_ctor_2(&self->member);
    return self;
}
}   // namespace f4m_142729e70

// @f4 0x142729ea0
// BSScript::ByteCode::Argument::Argument   bsscriptbytecode.h:196
namespace f4m_142729eb0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    const char* pData;
};

namespace BSScript { namespace ByteCode {

class Argument
{
public:
    enum Type { kNone = 0, kString = 1, kIdentifier = 2, kInt = 3, kFloat = 4, kBool = 5, kLocal = 6, kNull = 7, kVarName = 8 };

    Argument(const Argument& arOther);

    Type kType;                         // 0x00
    int& iVal() { return *(int*)cValBuffer; }
    int iVal() const { return *(const int*)cValBuffer; }
    char cValBuffer[8];
};

// src: PC_PDB_2019 0x142729eb0
Argument::Argument(const Argument& arOther)
{
    kType = arOther.kType;
    memset(cValBuffer, 0, sizeof(cValBuffer));
    switch (kType)
    {
    case kString:
    case kIdentifier:
    case kVarName:
        new (cValBuffer) BSFixedString(*(const BSFixedString*)arOther.cValBuffer);
        break;
    case kNone:
    case kInt:
    case kFloat:
    case kBool:
    case kLocal:
    case kNull:
        iVal() = arOther.iVal();
        break;
    }
}

}}
}   // namespace f4m_142729eb0

// @f4 0x142729f60
// BSScript::UnlinkedTypes::FunctionDebugInfo::FunctionDebugInfo   bsscriptunlinkedtypes.h:404
namespace f4m_142729f70 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	Member10_Object k10;
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void BSFixedString_ctor_2(void*);
void BSTArrayBase_ctor(void*);

Object* UnlinkedTypes_FunctionDebugInfo_ctor(Object* apThis)
{
	apThis->u0 = 0;
	BSFixedString_ctor_2(&apThis->k8);
	BSFixedString_ctor_2(&apThis->k10);
	BSFixedString_ctor_2(&apThis->k18);
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	BSTArrayBase_ctor(&apThis->k38);
	return apThis;
}
}   // namespace f4m_142729f70

// @f4 0x142729fe0
// BSScript::UnlinkedTypes::ObjStruct::ObjStruct
namespace f4m_142729ff0 {
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() { if(DAT_1438cce00!=2) UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return *reinterpret_cast<MemoryManager*>(DAT_1438cc980); }
    ScrapHeap* GetThreadScrapHeap();
protected: static void UpdateInitState(char*,unsigned int*);
};
class BSFixedString;
namespace BSScript {namespace UnlinkedTypes {class ObjVariable;} namespace ByteCode {class Argument;}}
extern char DAT_1438be1a4[],DAT_1438be1a8[],DAT_14382e0b0[];
template<class K,class V> struct ScrapMapTerminator;
template<> struct ScrapMapTerminator<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> {static const void* Get(){return DAT_1438be1a4;}};
template<> struct ScrapMapTerminator<BSFixedString,BSScript::ByteCode::Argument> {static const void* Get(){return DAT_1438be1a8;}};
template<> struct ScrapMapTerminator<BSFixedString,BSFixedString> {static const void* Get(){return DAT_14382e0b0;}};
class ScrapMapAllocator { public: ScrapMapAllocator():pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()){} ScrapHeap* pHeap; };
template<class K,class V> class BSTScrapHashMap {
public:
    BSTScrapHashMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(ScrapMapTerminator<K,V>::Get()),pTable(0) {}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    ScrapMapAllocator allocator;
    void* pTable;
};
namespace BSScript { namespace UnlinkedTypes {
struct ObjStruct {
    ObjStruct();
    BSTScrapHashMap<BSFixedString,ObjVariable> Variables;
    BSTScrapHashMap<BSFixedString,ByteCode::Argument> InitialValues;
    BSTScrapHashMap<BSFixedString,BSFixedString> DocStrings;
};
// src: PC_PDB_2019 0x142729ff0
ObjStruct::ObjStruct() {}
}}


}   // namespace f4m_142729ff0

// @f4 0x14272a0d0
// BSScript::UnlinkedTypes::ObjVariable::ObjVariable
namespace f4m_14272a0e0 {
void BSFixedString_ctor_3(void*, void*);

void* UnlinkedTypes_ObjVariable_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_3(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace f4m_14272a0e0

// @f4 0x14272a100
// BSScript::UnlinkedTypes::ObjVariable::ObjVariable   bsscriptunlinkedtypes.h:367
namespace f4m_14272a110 {
extern "C" {
    void BSFixedString_ctor_2(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

TargetObject* UnlinkedTypes_ObjVariable_ctor_2(TargetObject* self) {
    BSFixedString_ctor_2(self);
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_14272a110

// @f4 0x14272a130
// BSScript::UnlinkedTypes::Property::Property   bsscriptunlinkedtypes.h:347
namespace f4m_14272a140 {
struct InternedName
{
    const void* entry;
};

struct NamedRequest
{
    uint32_t type;
    InternedName name;
    void* source;
    void* target;
    InternedName sourceName;
    InternedName targetName;
    uint32_t flags;

    NamedRequest* UnlinkedTypes_Property_ctor();
};

extern InternedName DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor_2(InternedName* name);
void BSFixedString_ctor(InternedName* name, const char* text);
void BSFixedString_ctor_3(InternedName* name, const InternedName& source);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*cleanup)());

NamedRequest* NamedRequest::UnlinkedTypes_Property_ctor()
{
    type = 3;
    BSFixedString_ctor_2(&name);
    source = 0;
    target = 0;
    BSFixedString_ctor_2(&sourceName);

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedString_ctor_3(&targetName, DAT_1458d4170);
    flags = 0;
    return this;
}
}   // namespace f4m_14272a140

// @f4 0x14272a1c0
// BSScript::UnlinkedTypes::PropertyGroupInfo::PropertyGroupInfo   bsscriptunlinkedtypes.h:438
namespace f4m_14272a1d0 {
// Scrap-heap block of the array below: the heap, its block and the block's size.  src: PDB 1.10.155
struct ScrapHeap;
// Array that allocates from the scrap heap.  src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSFixedString_ctor_2(BSFixedString* self);
void BSTArrayBase_ctor(uint32_t* count);  // BSTArrayBase::BSTArrayBase

namespace BSScript {
namespace UnlinkedTypes {

// One named group of property descriptions of a compiled script; the loader fills the names and flags
// while reading the group's byte code.  src: PDB 1.10.155
struct PropertyGroupInfo {
    PropertyGroupInfo();

    BSFixedString sObjName;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> PropertyNamesA;
};

// Starts empty: three empty names, no user flags, an unallocated, empty property-name array.
PropertyGroupInfo::PropertyGroupInfo()
{
    BSFixedString_ctor_2(&sObjName);
    BSFixedString_ctor_2(&sGroupName);
    BSFixedString_ctor_2(&sDocString);
    uiUserFlags = 0;
    PropertyNamesA.heap = 0;
    PropertyNamesA.data = 0;
    PropertyNamesA.capacity = 0;
    BSTArrayBase_ctor(&PropertyNamesA.size);
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace f4m_14272a1d0

// @f4 0x14272a210
// BSScript::UnlinkedTypes::StructOrderInfo::StructOrderInfo   bsscriptunlinkedtypes.h:472
namespace f4m_14272a220 {
struct Object_14272a220 {
    char a[8];       // 00
    char b[8];       // 08
    void* first;     // 10
    void* second;    // 18
    uint32_t count;  // 20
    char pad24[4];
    char array[8];   // 28
};
void BSFixedString_ctor_2(void* member);
void BSTArrayBase_ctor(void* member);

// Constructs the object: both names, the cleared fields at +0x10, then the array at +0x28.
Object_14272a220* UnlinkedTypes_StructOrderInfo_ctor(Object_14272a220* object)
{
    BSFixedString_ctor_2(object->a);
    BSFixedString_ctor_2(object->b);
    object->first = 0;
    object->second = 0;
    object->count = 0;
    BSTArrayBase_ctor(object->array);
    return object;
}
}   // namespace f4m_14272a220

// @f4 0x14272a310
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1024
namespace f4m_14272a320 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a320

// @f4 0x14272a3b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1024
namespace f4m_14272a3c0 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_2(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a3c0

// @f4 0x14272a450
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1024
namespace f4m_14272a460 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_3(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a460

// @f4 0x14272a4f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1024
namespace f4m_14272a500 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_4(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_4(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_14272a500

// @f4 0x14272a590
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1024
namespace f4m_14272a5a0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_14272a5a0
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_14272a5a0* next;       // 0x18
};

// src: reasoned name
struct HashMap_14272a5a0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_14272a5a0* buckets;    // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(void* string);
void BSTScatterTableKernel_NoOpFunctor_5(MapEntry_14272a5a0* entry, uint64_t* value);

void BSTScatterTableBase_dtor_5(HashMap_14272a5a0* map)
{
    MapEntry_14272a5a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_14272a5a0

// @f4 0x14272a650
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1024
namespace f4m_14272a660 {
struct ScrapHeap;
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* ptr);
extern void BSFixedString_dtor(BSFixedString* str);

namespace BSScript {
namespace ByteCode {

struct Argument {
    enum Type : uint32_t {
        kNone = 0,
        kString = 1,
        kIdentifier = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kLocal = 6,
        kNull = 7,
        kVarName = 8
    };

    Type type;
    char valueBuffer[8];

    void Destroy() {
        switch (type) {
        case kString:
        case kIdentifier:
        case kVarName:
            BSFixedString_dtor(reinterpret_cast<BSFixedString*>(valueBuffer));
            break;
        default:
            break;
        }
    }
};

}
}

struct ScatterEntry {
    BSFixedString key;
    BSScript::ByteCode::Argument value;
    ScatterEntry* next;
};

extern void BSTScatterTableKernel_NoOpFunctor_6(const BSFixedString& key, const BSScript::ByteCode::Argument& value);

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    ScrapHeap* heap;
    ScatterEntry* table;

    void BSTScatterTableBase_dtor_6();
};

void ScatterTable::BSTScatterTableBase_dtor_6()
{
    ScatterEntry* entries = table;
    if (entries) {
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entries->next) {
                BSTScatterTableKernel_NoOpFunctor_6(entries->key, entries->value);
                entries->next = 0;
                entries->value.Destroy();
                BSFixedString_dtor(&entries->key);
            }
            ++entries;
        }
        ScrapHeap_Deallocate(heap, table);
        capacity = 0;
        freeCount = 0;
        table = 0;
        lastFree = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        lastFree = 0;
    }
}
}   // namespace f4m_14272a660

// @f4 0x14272a770
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::UnlinkedTypes::ObjVariable>
namespace f4m_14272a780 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_14272a780

// @f4 0x14272a790
// BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ByteCode::Argument>::~BSTScatterTableDefaultKVStorage<BSFixedString,BSScript::ByteCode::Argument>
namespace f4m_14272a7a0 {
struct Object_14272a7a0 {
    char name[8];     // 00
    uint32_t kind;    // 08
    char text[8];     // 0C
};
void BSFixedString_dtor(void* member);

// Releases the text at +0xc for kinds 1, 2 and 8, then the name.
void BSTScatterTableDefaultKVStorage_dtor_2(Object_14272a7a0* object)
{
    uint32_t kind = object->kind;
    if (kind - 1 <= 1 || kind == 8) {
        BSFixedString_dtor(object->text);
    }
    BSFixedString_dtor(object);
}
}   // namespace f4m_14272a7a0

// @f4 0x14272a800
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaul   bstscattertable.h:73
namespace f4m_14272a810 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_14272a810

// @f4 0x14272a830
// BSTScatterTableEntry<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_14272a840 {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTScatterTableEntry_dtor_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        BSFixedString_dtor(p + 0xC);
    }
    BSFixedString_dtor(p);
}
}   // namespace f4m_14272a840

// @f4 0x14272a990
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0ea3f8189c538f92a2fb24da35641954> >::~CachedErrorMessageImpl<<lambda_0ea3f8189c538f92a2fb24da35641954> >
namespace f4m_14272a9a0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272a9a0

// @f4 0x14272a9b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_17f62e19215467b2ae3e574ef40bb035> >::~CachedErrorMessageImpl<<lambda_17f62e19215467b2ae3e574ef40bb035> >
namespace f4m_14272a9c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272a9c0

// @f4 0x14272a9d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >::~CachedErrorMessageImpl<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >
namespace f4m_14272a9e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272a9e0

// @f4 0x14272a9f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2581fa4f947018961d67bc610901ce7f> >::~CachedErrorMessageImpl<<lambda_2581fa4f947018961d67bc610901ce7f> >
namespace f4m_14272aa00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aa00

// @f4 0x14272aa10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f1b5f214f0a62905ff748180067474c> >::~CachedErrorMessageImpl<<lambda_2f1b5f214f0a62905ff748180067474c> >
namespace f4m_14272aa20 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aa20

// @f4 0x14272aa30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fabceb832c00704fba06b82487f8cc> >::~CachedErrorMessageImpl<<lambda_48fabceb832c00704fba06b82487f8cc> >
namespace f4m_14272aa40 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aa40

// @f4 0x14272aa50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_495adafd421f29bc0da99c01b7e1121e> >::~CachedErrorMessageImpl<<lambda_495adafd421f29bc0da99c01b7e1121e> >
namespace f4m_14272aa60 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aa60

// @f4 0x14272aa70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d2c9b90743db4803968eafacce2b71e> >::~CachedErrorMessageImpl<<lambda_4d2c9b90743db4803968eafacce2b71e> >
namespace f4m_14272aa80 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aa80

// @f4 0x14272aa90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_53122849be2cf3bfa715ea670b851a44> >::~CachedErrorMessageImpl<<lambda_53122849be2cf3bfa715ea670b851a44> >
namespace f4m_14272aaa0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aaa0

// @f4 0x14272aab0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_67b458e389b68dc567e66dccde93180f> >::~CachedErrorMessageImpl<<lambda_67b458e389b68dc567e66dccde93180f> >
namespace f4m_14272aac0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_10();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_10()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aac0

// @f4 0x14272aad0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d057e0372eabecd40e1213b939db226> >::~CachedErrorMessageImpl<<lambda_6d057e0372eabecd40e1213b939db226> >
namespace f4m_14272aae0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_11();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_11()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aae0

// @f4 0x14272aaf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >::~CachedErrorMessageImpl<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >
namespace f4m_14272ab00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_12();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_12()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ab00

// @f4 0x14272ab10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71bc88c464db362fd265ad074d8f8f68> >::~CachedErrorMessageImpl<<lambda_71bc88c464db362fd265ad074d8f8f68> >
namespace f4m_14272ab20 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_13();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_13()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ab20

// @f4 0x14272ab30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >::~CachedErrorMessageImpl<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >
namespace f4m_14272ab40 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_14();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_14()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ab40

// @f4 0x14272ab50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ebb8ff6d1f3641795600d5299d81842> >::~CachedErrorMessageImpl<<lambda_7ebb8ff6d1f3641795600d5299d81842> >
namespace f4m_14272ab60 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_15();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_15()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ab60

// @f4 0x14272ab70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >::~CachedErrorMessageImpl<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >
namespace f4m_14272ab80 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_16();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_16()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ab80

// @f4 0x14272ab90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >::~CachedErrorMessageImpl<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >
namespace f4m_14272aba0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_17();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_17()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272aba0

// @f4 0x14272abb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b541d1962f76df86bb0685999b0fbab4> >::~CachedErrorMessageImpl<<lambda_b541d1962f76df86bb0685999b0fbab4> >
namespace f4m_14272abc0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_18();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_18()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272abc0

// @f4 0x14272abd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c5582e3d579d368083e3ddddf8321e64> >::~CachedErrorMessageImpl<<lambda_c5582e3d579d368083e3ddddf8321e64> >
namespace f4m_14272abe0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_19();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_19()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272abe0

// @f4 0x14272abf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7ee88db88fb475ee0275185b477b40d> >::~CachedErrorMessageImpl<<lambda_c7ee88db88fb475ee0275185b477b40d> >
namespace f4m_14272ac00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_20();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_20()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ac00

// @f4 0x14272ac10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de202769c8cb78fbd5d5b701638899ab> >::~CachedErrorMessageImpl<<lambda_de202769c8cb78fbd5d5b701638899ab> >
namespace f4m_14272ac20 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_21();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_21()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ac20

// @f4 0x14272ac30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >::~CachedErrorMessageImpl<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >
namespace f4m_14272ac40 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_22();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_22()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ac40

// @f4 0x14272ac50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >::~CachedErrorMessageImpl<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >
namespace f4m_14272ac60 {
extern void BSFixedString_dtor(void* member);
extern void BSScript_ICachedErrorMessage_dtor(void* object);

// src: reasoned name (no symbol known)
void Internal_CachedErrorMessageImpl_dtor_23(char* object)
{
    BSFixedString_dtor(object + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_14272ac60

// @f4 0x14272ac70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f393b1d39ec21987fc943edc572c1d9b> >::~CachedErrorMessageImpl<<lambda_f393b1d39ec21987fc943edc572c1d9b> >
namespace f4m_14272ac80 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_24();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_24()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_14272ac80

// @f4 0x14272acd0
// BSScript::UnlinkedTypes::FunctionDebugInfo::~FunctionDebugInfo
namespace f4m_14272ace0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray_14272ace0 : BSScrapArrayAllocator {
    BSTArrayBase entries;

    ~ScrapArray_14272ace0() throw()
    {
        if (data) {
            Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
    }
};

struct Record_14272ace0 {
    char pad00[8];
    BSFixedString first;                // 0x08
    BSFixedString second;               // 0x10
    BSFixedString third;                // 0x18
    ScrapArray_14272ace0 values;        // 0x20

    ~Record_14272ace0() throw();
};

// src: destructor of a record of three names and a scrap array
Record_14272ace0::~Record_14272ace0() throw() {}

void UnlinkedTypes_FunctionDebugInfo_dtor(Record_14272ace0* self) throw()
{
    self->~Record_14272ace0();
}
}   // namespace f4m_14272ace0

// @f4 0x14272ad60
// BSScript::UnlinkedTypes::Property::~Property   bsscriptunlinkedtypes.h:348
namespace f4m_14272ad70 {
struct Object_14272ad70 {
    char pad00[8];
    char a[0x18];  // 08
    char b[8];     // 20
    char c[8];     // 28
};
void UnlinkedTypes_Property_Clear(Object_14272ad70* object);
void BSFixedString_dtor(void* member);

// Tears down the object: UnlinkedTypes_Property_Clear, then its strings at +0x28, +0x20 and +8.
void UnlinkedTypes_Property_dtor(Object_14272ad70* object)
{
    UnlinkedTypes_Property_Clear(object);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace f4m_14272ad70

// @f4 0x14272ae20
// BSScript::UnlinkedTypes::StructOrderInfo::~StructOrderInfo
namespace f4m_14272ae30 {
// Destructor of a record with two names and a scrap-allocated array of names (class name unknown): destroys the
// array's strings, frees its block, then the two names.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator14272ae30
{
public:
    void BSScrapArrayAllocator_Deallocate() throw();   // Deallocate

    void* heap;          // 00
    void* data;          // 08
    uint32_t capacity;   // 10
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct NameScrapArray14272ae30
{
    ~NameScrapArray14272ae30() throw()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~BSFixedString();
                ++items;
            }
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator14272ae30 allocator;   // 00
    BSTArrayBase base;                          // 18
};

struct NamedRecord14272ae30
{
    ~NamedRecord14272ae30();

    BSFixedString first;               // 00
    BSFixedString second;              // 08
    NameScrapArray14272ae30 names;     // 10
};

NamedRecord14272ae30::~NamedRecord14272ae30()
{
}
}   // namespace f4m_14272ae30

// @f4 0x14272aea0
// BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *>::operator new   bstscraphashmap.h:75
namespace f4m_14272aeb0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* BSTScrapHashMap_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_14272aeb0

// @f4 0x14272af10
// BSScript::UnlinkedTypes::Function::operator new   bsscriptunlinkedtypes.h:161
namespace f4m_14272af20 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* UnlinkedTypes_Function_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_14272af20

// @f4 0x14272af80
// BSScript::UnlinkedTypes::Property::operator new   bsscriptunlinkedtypes.h:345
namespace f4m_14272af90 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* UnlinkedTypes_Property_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_14272af90

// @f4 0x14272b010
// BSTSmartPointer<BSScript::IStore,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14272b020 {
// BSTSmartPointer<BSScript::IStore,BSTSmartPointerIntrusiveRefCount>::operator= // src: PDB 1.10.155

struct IStore
{
    void* vtable;           // 0
    volatile long refCount; // 8
};

struct SmartPtr
{
    IStore* pPtr; // 0
};

typedef void(__fastcall* DestroyFn)(IStore*, __int64);

SmartPtr* BSTSmartPointer_op_assign(SmartPtr* thisPtr, const SmartPtr* rhs)
{
    IStore* pPtr = rhs->pPtr;
    IStore* previous = thisPtr->pPtr;
    if (pPtr != previous)
    {
        if (pPtr != nullptr)
            _InterlockedIncrement(&pPtr->refCount);
        thisPtr->pPtr = pPtr;
        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            ((DestroyFn*)previous->vtable)[0](previous, 1);
    }
    return thisPtr;
}
}   // namespace f4m_14272b020

// @f4 0x14272b170
// BSContainer::HashMapDeleter<BSFixedString,BSScript::UnlinkedTypes::Function *>::operator()   bsthashmaputils.h:36
namespace f4m_14272b180 {
void UnlinkedTypes_Function_dtor(void* object);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object and frees its block (the heap pointer sits 8 bytes before it); answers 1.
uint32_t BSContainer_HashMapDeleter_op_call(void* a, void* b, char* object)
{
    if (object) {
        UnlinkedTypes_Function_dtor(object);
        void** block = reinterpret_cast<void**>(object - 8);
        ScrapHeap_Deallocate(*block, block);
    }
    return 1;
}
}   // namespace f4m_14272b180

// @f4 0x14272b1b0
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14272b1c0 {
struct MemoryManager;
struct RecordPayload
{
    uint32_t kind;
    uint32_t primaryValue;
    uint32_t secondaryValue;
};

struct OwnedRecord
{
    RecordPayload payload;
    void* owner;

    OwnedRecord* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(RecordPayload* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseRecordStorage(OwnedRecord* record)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, record, false);
}

OwnedRecord* OwnedRecord::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    owner = 0;
    BSFixedString_dtor(&payload);
    if (flags & 1)
        ReleaseRecordStorage(this);
    return this;
}
}   // namespace f4m_14272b1c0

// @f4 0x14272b210
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14272b220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14272b220

// @f4 0x14272b270
// BSTScatterTableEntry<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14272b280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14272b280

// @f4 0x14272b2d0
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14272b2e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14272b2e0

// @f4 0x14272b330
// BSTScatterTableEntry<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14272b340 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member type; its destructor is BSFixedString_dtor.
class Part_FUN_141b41e60
{
public:
    ~Part_FUN_141b41e60() throw();

    void* data;
};

class Holder_14272b340
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    ~Holder_14272b340() throw() { tail = 0; }

    void* BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t flags);

    Part_FUN_141b41e60 first;    // 0x00
    Part_FUN_141b41e60 second;   // 0x08
    void* pad10;
    void* tail;                  // 0x18
};

void* Holder_14272b340::BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t flags)
{
    this->Holder_14272b340::~Holder_14272b340();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14272b340

// @f4 0x14272b3a0
// BSTScatterTableEntry<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14272b3b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
    uint8_t padd[0xb];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    if (((unsigned int)(apArg1->m8 - 1)) <= 1 || apArg1->m8 == 8)
    {
        BSFixedString_dtor(&apArg1->mc);
    }
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14272b3b0

// @f4 0x14272b420
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0ea3f8189c538f92a2fb24da35641954> >::`scalar deleting destructor'
namespace f4m_14272b430 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0ea3f818 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0ea3f818* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0ea3f818* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0ea3f818* CachedErrorMessageImpl_0ea3f818::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b430

// @f4 0x14272b490
// BSScript::Internal::CachedErrorMessageImpl<<lambda_17f62e19215467b2ae3e574ef40bb035> >::`scalar deleting destructor'
namespace f4m_14272b4a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_17f62e19 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_17f62e19* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_17f62e19* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_17f62e19* CachedErrorMessageImpl_17f62e19::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b4a0

// @f4 0x14272b500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >::`scalar deleting destructor'
namespace f4m_14272b510 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_23f831893d8eb6d1de2c3f97c98ebf21>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_23f83189 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_23f83189* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_23f83189...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_23f83189* CachedErrorMessageImpl_23f83189::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_23f83189::~CachedErrorMessageImpl_23f83189();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14272b510

// @f4 0x14272b570
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2581fa4f947018961d67bc610901ce7f> >::`scalar deleting destructor'
namespace f4m_14272b580 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2581fa4f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2581fa4f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2581fa4f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2581fa4f* CachedErrorMessageImpl_2581fa4f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b580

// @f4 0x14272b5e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f1b5f214f0a62905ff748180067474c> >::`scalar deleting destructor'
namespace f4m_14272b5f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2f1b5f21 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2f1b5f21* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2f1b5f21* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2f1b5f21* CachedErrorMessageImpl_2f1b5f21::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b5f0

// @f4 0x14272b650
// BSScript::Internal::CachedErrorMessageImpl<<lambda_48fabceb832c00704fba06b82487f8cc> >::`scalar deleting destructor'
namespace f4m_14272b660 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_48fabceb {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_48fabceb* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_48fabceb* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_48fabceb* CachedErrorMessageImpl_48fabceb::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b660

// @f4 0x14272b6c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_495adafd421f29bc0da99c01b7e1121e> >::`scalar deleting destructor'
namespace f4m_14272b6d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_495adafd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_495adafd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_495adafd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_495adafd* CachedErrorMessageImpl_495adafd::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b6d0

// @f4 0x14272b730
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d2c9b90743db4803968eafacce2b71e> >::`scalar deleting destructor'
namespace f4m_14272b740 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4d2c9b90 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4d2c9b90* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4d2c9b90* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4d2c9b90* CachedErrorMessageImpl_4d2c9b90::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b740

// @f4 0x14272b7a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_53122849be2cf3bfa715ea670b851a44> >::`scalar deleting destructor'
namespace f4m_14272b7b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_53122849 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_53122849* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_53122849* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_53122849* CachedErrorMessageImpl_53122849::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b7b0

// @f4 0x14272b810
// BSScript::Internal::CachedErrorMessageImpl<<lambda_67b458e389b68dc567e66dccde93180f> >::`scalar deleting destructor'
namespace f4m_14272b820 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_67b458e3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_67b458e3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_67b458e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_67b458e3* CachedErrorMessageImpl_67b458e3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b820

// @f4 0x14272b880
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d057e0372eabecd40e1213b939db226> >::`scalar deleting destructor'
namespace f4m_14272b890 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6d057e03 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6d057e03* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6d057e03* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6d057e03* CachedErrorMessageImpl_6d057e03::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b890

// @f4 0x14272b8f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >::`scalar deleting destructor'
namespace f4m_14272b900 {
struct MemoryManager;
struct ResourceRecord;
struct FixedString
{
    const char* entry;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(ResourceRecord* record);

struct ResourceRecord
{
    void* dispatch;
    void* owner;
    FixedString name;

    ResourceRecord* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t flags);
};

ResourceRecord* ResourceRecord::Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t flags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b900

// @f4 0x14272b960
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71bc88c464db362fd265ad074d8f8f68> >::`scalar deleting destructor'
namespace f4m_14272b970 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_71bc88c4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_71bc88c4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_71bc88c4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_71bc88c4* CachedErrorMessageImpl_71bc88c4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b970

// @f4 0x14272b9d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >::`scalar deleting destructor'
namespace f4m_14272b9e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_73eb13ee {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_73eb13ee* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_73eb13ee* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_73eb13ee* CachedErrorMessageImpl_73eb13ee::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272b9e0

// @f4 0x14272ba40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7ebb8ff6d1f3641795600d5299d81842> >::`scalar deleting destructor'
namespace f4m_14272ba50 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7ebb8ff6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7ebb8ff6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7ebb8ff6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7ebb8ff6* CachedErrorMessageImpl_7ebb8ff6::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272ba50

// @f4 0x14272bab0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >::`scalar deleting destructor'
namespace f4m_14272bac0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_8e0f4ac9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_8e0f4ac9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_8e0f4ac9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_8e0f4ac9* CachedErrorMessageImpl_8e0f4ac9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bac0

// @f4 0x14272bb20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >::`scalar deleting destructor'
namespace f4m_14272bb30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ad73c806 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ad73c806* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ad73c806* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ad73c806* CachedErrorMessageImpl_ad73c806::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bb30

// @f4 0x14272bb90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b541d1962f76df86bb0685999b0fbab4> >::`scalar deleting destructor'
namespace f4m_14272bba0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b541d196 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b541d196* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b541d196* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b541d196* CachedErrorMessageImpl_b541d196::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bba0

// @f4 0x14272bc00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c5582e3d579d368083e3ddddf8321e64> >::`scalar deleting destructor'
namespace f4m_14272bc10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c5582e3d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c5582e3d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c5582e3d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c5582e3d* CachedErrorMessageImpl_c5582e3d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bc10

// @f4 0x14272bc70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7ee88db88fb475ee0275185b477b40d> >::`scalar deleting destructor'
namespace f4m_14272bc80 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c7ee88db {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c7ee88db* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c7ee88db* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c7ee88db* CachedErrorMessageImpl_c7ee88db::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bc80

// @f4 0x14272bce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de202769c8cb78fbd5d5b701638899ab> >::`scalar deleting destructor'
namespace f4m_14272bcf0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_de202769 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_de202769* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_de202769* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_de202769* CachedErrorMessageImpl_de202769::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bcf0

// @f4 0x14272bd50
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >::`scalar deleting destructor'
namespace f4m_14272bd60 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_eb086da3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_eb086da3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_eb086da3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_eb086da3* CachedErrorMessageImpl_eb086da3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bd60

// @f4 0x14272bdc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >::`scalar deleting destructor'
namespace f4m_14272bdd0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_eca80361 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_eca80361* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_eca80361* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_eca80361* CachedErrorMessageImpl_eca80361::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272bdd0

// @f4 0x14272be30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f393b1d39ec21987fc943edc572c1d9b> >::`scalar deleting destructor'
namespace f4m_14272be40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f393b1d3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f393b1d3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f393b1d3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f393b1d3* CachedErrorMessageImpl_f393b1d3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14272be40

// @f4 0x14272bea0
// BSScript::CompiledScriptLoader::`scalar deleting destructor'
namespace f4m_14272beb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSScript_CompiledScriptLoader_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_CompiledScriptLoader_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_CompiledScriptLoader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14272beb0

// @f4 0x14272bf00
// BSScript::UnlinkedTypes::Function::`scalar deleting destructor'
namespace f4m_14272bf10 {
void UnlinkedTypes_Function_dtor(void* object);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (UnlinkedTypes_Function_dtor), freeing its block (header 8 bytes before it) when flags bit 0 is set.
void* UnlinkedTypes_Function_scalar_deleting_destructor(char* object, uint32_t flags)
{
    UnlinkedTypes_Function_dtor(object);
    if ((flags & 1) && object) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(object - 8), object - 8);
    }
    return object;
}
}   // namespace f4m_14272bf10

// @f4 0x14272bf50
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14272bf60 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14272bf60

// @f4 0x14272bfb0
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14272bfc0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14272bfc0

// @f4 0x14272c010
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14272c020 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_3(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14272c020

// @f4 0x14272c070
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14272c080 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14272c080

// @f4 0x14272c0b0
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14272c0c0 {
struct BSScript_UnlinkedTypes_PropertyGroupInfo;  // BSScript::UnlinkedTypes::PropertyGroupInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_PropertyGroupInfo*));
}
}   // namespace f4m_14272c0c0

// @f4 0x14272c0f0
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14272c100 {
struct BSScript_UnlinkedTypes_StructOrderInfo;  // BSScript::UnlinkedTypes::StructOrderInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_StructOrderInfo*));
}
}   // namespace f4m_14272c100

// @f4 0x14272c310
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14272c320 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14272c320

// @f4 0x14272c340
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:209
namespace f4m_14272c350 {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace f4m_14272c350

// @f4 0x14272c380
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:209
namespace f4m_14272c390 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_3(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_5(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_3(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14272c390

// @f4 0x14272c520
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:209
namespace f4m_14272c530 {
extern "C" void BSFixedString_ctor_3(void* self, void* a);
extern "C" void ByteCode_Argument_ctor(void* self, void* a);

struct Cls_14272c530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_4(Cls_14272c530* self, void* a, void* b, void* c)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_3(self, b);
    ByteCode_Argument_ctor(&self->unk08, c);
    self->ptr18 = a;
}
}   // namespace f4m_14272c530

// @f4 0x14272c630
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:211
namespace f4m_14272c640 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace f4m_14272c640

// @f4 0x14272c660
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:211
namespace f4m_14272c670 {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTScatterTableKernel_DestructEntry_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        BSFixedString_dtor(p + 0xC);
    }
    BSFixedString_dtor(p);
}
}   // namespace f4m_14272c670

// @f4 0x14272c780
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::Unl   bsthashmap.h:388
namespace f4m_14272c790 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c790

// @f4 0x14272c7d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Function *> > >::GetAt   bsthashmap.h:388
namespace f4m_14272c7e0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_2(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c7e0

// @f4 0x14272c820
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:301
namespace f4m_14272c830 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14272c830

// @f4 0x14272c880
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:301
namespace f4m_14272c890 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14272c890

// @f4 0x14272c8e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1406
namespace f4m_14272c8f0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c8f0

// @f4 0x14272c920
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1133
namespace f4m_14272c930 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14272c930

// @f4 0x14272c9c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1406
namespace f4m_14272c9d0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_3(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14272c9d0

// @f4 0x14272ca00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1133
namespace f4m_14272ca10 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14272ca10
{
    uint64_t key;
    uint64_t value;
    HashEntry_14272ca10* next;
};

struct HashMap_14272ca10
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14272ca10* sentinel;
    uint64_t unk18;
    HashEntry_14272ca10* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(HashMap_14272ca10* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14272ca10* found = nullptr;
    if (map->entries) {
        HashEntry_14272ca10* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14272ca10

// @f4 0x14272caa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_0ea3f8189c538f92a2fb24da35641954> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272cab0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, int, int, int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Version number is too new. Expected %u.%u or lower, found %u.%u", 3, 9, apArg1->m8->m0->m30, apArg1->m8->m0->m31);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272cab0

// @f4 0x14272cb70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_17f62e19215467b2ae3e574ef40bb035> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272cb80 {
extern "C" void BSFixedString_ctor(void* a, void* b);
extern "C" void atexit_f(void* a);
extern "C" void* BSFixedString_QString(void* a);
extern "C" int BSsprintf(char* buf, uint64_t size, const char* fmt, ...);
extern "C" void BSFixedString_op_shift_left(void* a, void* b);
extern "C" void BSFixedString_op_assign(void* a, void* b);
extern "C" uint32_t DAT_1458d4178;
extern "C" void* DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char QEmptyString_2_destroy_empty_2;

struct Cls_14272cb80 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void Internal_CachedErrorMessageImpl_GetErrorMsg_2(Cls_14272cb80* self, void* arg)
{
    if ((DAT_1458d4178 & 1U) == 0) {
        DAT_1458d4178 |= 1U;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty_2);
    }
    if (self->unk10 == DAT_1458d4170) {
        void* p = *static_cast<void**>(self->unk08);
        void* name = BSFixedString_QString(static_cast<uint8_t*>(p) + 0xC0);
        char buf[0x400];
        BSsprintf(buf, 0x400, "Object \"%s\" must have at least the empty state", name);
        BSFixedString_op_shift_left(&self->unk10, buf);
    }
    BSFixedString_op_assign(arg, &self->unk10);
}
}   // namespace f4m_14272cb80

// @f4 0x14272cc30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_23f831893d8eb6d1de2c3f97c98ebf21> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272cc40 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_23f83189_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_23f83189_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272cc40

// @f4 0x14272ccb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2581fa4f947018961d67bc610901ce7f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272ccc0 {
struct FixedString {
    const char* data;
};

struct NameHolder {
    FixedString* name;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
    FixedString* GetMessage(FixedString* result);
};

extern FixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
void BSFixedString_ctor(FixedString* string, const char* text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*function)());
const char* BSFixedString_QString(FixedString* string);
void BSFixedString_op_shift_left(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, FixedString* source);
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

FixedString* CachedErrorMessage::GetMessage(FixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.data == DAT_1458d4170.data) {
        char buffer[1024];
        FixedString* nameString = holder->name;
        const char* functionName = BSFixedString_QString(nameString);
        FormatTextBuffer(buffer, 1024, "Native function\"%s\" cannot have locals", functionName);
        BSFixedString_op_shift_left(&message, buffer);
    }
    return BSFixedString_op_assign(result, &message);
}
}   // namespace f4m_14272ccc0

// @f4 0x14272cd60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f1b5f214f0a62905ff748180067474c> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272cd70 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307c1d8[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_2f1b5f214f0a62905ff748180067474c>
class CachedErrorMessage_14272cd70 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_2f1b5f21...>; format "Cannot open store for class '%s', missing file?")
void CachedErrorMessage_14272cd70::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307c1d8, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_14272cd70

// @f4 0x14272cf70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d2c9b90743db4803968eafacce2b71e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272cf80 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_4d2c9b90_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_4d2c9b90_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272cf80

// @f4 0x14272cff0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_53122849be2cf3bfa715ea670b851a44> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d000 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_53122849_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_53122849_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d000

// @f4 0x14272d070
// BSScript::Internal::CachedErrorMessageImpl<<lambda_67b458e389b68dc567e66dccde93180f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d080 {
struct InternedName
{
    const char* entry;
};

struct NameSource;

extern InternedName DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(InternedName* name, const char* text);
InternedName& BSFixedString_op_assign(InternedName* name, const InternedName& source);
void lambda_67b458e3_op_call(NameSource* source, InternedName& name);
int atexit_f(void (*cleanup)());
void QEmptyString_2_destroy_empty();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    InternedName name;

    InternedName& Internal_CachedErrorMessageImpl_GetErrorMsg_6(InternedName& output);
};

InternedName& NamedObject::Internal_CachedErrorMessageImpl_GetErrorMsg_6(InternedName& output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (name.entry == DAT_1458d4170.entry)
        lambda_67b458e3_op_call(source, name);

    return BSFixedString_op_assign(&output, name);
}
}   // namespace f4m_14272d080

// @f4 0x14272d0f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d057e0372eabecd40e1213b939db226> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d100 {
// BSScript::Internal::CachedErrorMessageImpl<...>::GetErrorMsg  // src: PDB 1.10.155

extern const unsigned char DAT_142c4bb83[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned DAT_1458d4178;

extern "C" void BSFixedString_ctor(unsigned __int64* aDest, const char* apSrc);
extern "C" void BSFixedString_op_assign(unsigned __int64* aDest, const unsigned __int64* apSrc);
extern "C" void lambda_6d057e03_op_call(void* apFunctor, unsigned __int64* apCached);
extern "C" void atexit_f(void (*apFunc)());
extern "C" void QEmptyString_2_destroy_empty();

struct CachedErrorMessageImpl {
  void* vtable;                  // 0x00
  void* functor;                 // 0x08
  unsigned __int64 cachedData;   // 0x10
};

void Internal_CachedErrorMessageImpl_GetErrorMsg_7(CachedErrorMessageImpl* apThis, unsigned __int64* arMessage)
{
  unsigned guard = DAT_1458d4178;
  if ((guard & 1) == 0) {
    DAT_1458d4178 = guard | 1;
    BSFixedString_ctor(&DAT_1458d4170, (const char*)DAT_142c4bb83);
    atexit_f(QEmptyString_2_destroy_empty);
  }
  if (apThis->cachedData == DAT_1458d4170) {
    lambda_6d057e03_op_call(apThis->functor, &apThis->cachedData);
  }
  BSFixedString_op_assign(arMessage, &apThis->cachedData);
}
}   // namespace f4m_14272d100

// @f4 0x14272d170
// BSScript::Internal::CachedErrorMessageImpl<<lambda_6d40ed7ee267343454ab84bc01d2f95a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d180 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_6d40ed7e_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_8(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_6d40ed7e_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d180

// @f4 0x14272d1f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71bc88c464db362fd265ad074d8f8f68> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d200 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_71bc88c4_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_9(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_71bc88c4_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d200

// @f4 0x14272d270
// BSScript::Internal::CachedErrorMessageImpl<<lambda_73eb13eee84cacb82b9f3e1f98e3b7ad> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d280 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_73eb13ee_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_10(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_73eb13ee_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d280

// @f4 0x14272d3a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_8e0f4ac913fe95ab0895d1bc17cabb82> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d3b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_11(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Version number is too old. Expected 3.0 or higher, found %u.%u", apArg1->m8->m0->m30, apArg1->m8->m0->m31);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272d3b0

// @f4 0x14272d450
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad73c806e9b712d198cfb9e11b13a9dc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d460 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ad73c806_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_12(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ad73c806_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d460

// @f4 0x14272d4d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_b541d1962f76df86bb0685999b0fbab4> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d4e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, void*);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* BSFixedString_QString(void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_13(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            void* result3 = BSFixedString_QString(&apArg1->m8->m0->mc0);
            BSsprintf(tmp, 0x400, "Duplicate empty state in object \"%s\"", result3);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272d4e0

// @f4 0x14272d590
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c5582e3d579d368083e3ddddf8321e64> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d5a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned short m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* BSsprintf(void*, int, const char*, int, int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_shift_left(void*, void*);
void BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void Internal_CachedErrorMessageImpl_GetErrorMsg_14(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            BSsprintf(tmp, 0x400, "Game ID number doesn't match. Expected 0x%Xh found 0x%Xh", 2, apArg1->m8->m0->m0);
            BSFixedString_op_shift_left(&apArg1->m10, tmp);
        }
    }
    BSFixedString_op_assign(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272d5a0

// @f4 0x14272d640
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7ee88db88fb475ee0275185b477b40d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d650 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_c7ee88db_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_15(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_c7ee88db_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d650

// @f4 0x14272d6c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_de202769c8cb78fbd5d5b701638899ab> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d6d0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_op_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307c1b0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab>
class CachedErrorMessage_14272d6d0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_de202769...>; format "Cannot load class '%s' without a store")
void CachedErrorMessage_14272d6d0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307c1b0, **capture);
        message = buffer;
    }
    BSFixedString_op_assign(out, &message);
}
}   // namespace f4m_14272d6d0

// @f4 0x14272d770
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eb086da3861952ef5b629e6a82e8ce8f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d780 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_eb086da3_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_16(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_eb086da3_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d780

// @f4 0x14272d7f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eca8036104a77a1532b8fd022f0d0ee3> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d800 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_eca80361_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_17(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_eca80361_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d800

// @f4 0x14272d870
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f393b1d39ec21987fc943edc572c1d9b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14272d880 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f393b1d3_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_18(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f393b1d3_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14272d880

// @f4 0x14272d950
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:236
namespace f4m_14272d960 {
// BSTScatterTableEntry<BSFixedString, uchar>: one slot of the hash table.
struct BSFixedStringUcharEntry {
    void* key;
    uint8_t value;
    BSFixedStringUcharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uchar: the counts of a hash table.
struct BSFixedStringUcharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUcharEntry* GetNewEntry(BSFixedStringUcharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUcharEntry* BSFixedStringUcharEntryKernel::GetNewEntry(BSFixedStringUcharEntry* entries)
{
    BSFixedStringUcharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14272d960

// @f4 0x14272d9b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:236
namespace f4m_14272d9c0 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::ObjStruct*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14272d9c0

// @f4 0x14272da10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:236
namespace f4m_14272da20 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Property*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14272da20

// @f4 0x14272da70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:236
namespace f4m_14272da80 {
// BSTScatterTableEntry<BSFixedString, BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*>: one slot of the hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*: the counts of a hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries)
{
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14272da80

// @f4 0x14272dad0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:236
namespace f4m_14272dae0 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Function*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14272dae0

// @f4 0x14272db30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:236
namespace f4m_14272db40 {
struct HashSlot
{
    unsigned __int64 key;
    unsigned __int64 value;
    unsigned __int64 hash;
    void* occupied;
};

struct HashSlotPool
{
    unsigned int state;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchIndex;
};

// src: reasoned name; scans backward through a power-of-two table for an unused slot.
HashSlot* AcquireUnusedHashSlot(HashSlotPool* pool, HashSlot* slots)
{
    HashSlot* result = 0;
    if (pool->freeCount) {
        unsigned int mask = pool->capacity - 1;
        do {
            pool->freeSearchIndex = (pool->freeSearchIndex - 1) & mask;
            HashSlot* candidate = &slots[pool->freeSearchIndex];
            if (!candidate->occupied)
                result = candidate;
        } while (!result);
        --pool->freeCount;
    }
    return result;
}
}   // namespace f4m_14272db40

// @f4 0x14272db80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:236
namespace f4m_14272db90 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_14272db90

// @f4 0x14272dbd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:171
namespace f4m_14272dbe0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14272dbe0

// @f4 0x14272dbf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:171
namespace f4m_14272dc00 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14272dc00

// @f4 0x14272dc10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:217
namespace f4m_14272dc20 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc20

// @f4 0x14272dc30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:217
namespace f4m_14272dc40 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc40

// @f4 0x14272dc50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:217
namespace f4m_14272dc60 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc60

// @f4 0x14272dc70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:217
namespace f4m_14272dc80 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc80

// @f4 0x14272dc90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:215
namespace f4m_14272dca0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dca0

// @f4 0x14272dcb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:217
namespace f4m_14272dcc0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dcc0

// @f4 0x14272dcd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:215
namespace f4m_14272dce0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_7(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dce0

// @f4 0x14272dcf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:217
namespace f4m_14272dd00 {
namespace BSScript
{
    struct ScatterBucketState
    {
        uint32_t reserved;
        uint32_t capacity;
    };

    struct ScatterBucket
    {
        unsigned char valueStorage[24];
        ScatterBucket* next;
    };

    // src: Reasoned from the capacity mask, entry size, and adjacent scatter-table lookup routines.
    ScatterBucket* GetBucketForHash(const ScatterBucketState& state, ScatterBucket* buckets, uint32_t hash)
    {
        const size_t mask = state.capacity - 1;
        return buckets + (mask & hash);
    }
}
}   // namespace f4m_14272dd00

// @f4 0x14272dd10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:217
namespace f4m_14272dd20 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_8(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_14272dd20

// @f4 0x14272dd30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:213
namespace f4m_14272dd40 {
// BSTScatterTableKernel<...> layout: uiSize at offset +4.  // src: PDB 1.10.155
struct ScatterTableKernel
{
    unsigned char reserved;
    unsigned int uiSize;
};

// BSTScatterTableKernel<...>::HashToIndex  // src: PDB 1.10.155
unsigned int BSTScatterTableKernel_HashToIndex(ScatterTableKernel* kernel, unsigned int auiHashValue)
{
    return (kernel->uiSize - 1) & auiHashValue;
}
}   // namespace f4m_14272dd40

// @f4 0x14272dd40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:213
namespace f4m_14272dd50 {
uint32_t BSTScatterTableKernel_HashToIndex_2(const void *object, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
}
}   // namespace f4m_14272dd50

// @f4 0x14272dd50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:213
namespace f4m_14272dd60 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd60

// @f4 0x14272dd60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:213
namespace f4m_14272dd70 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_4(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd70

// @f4 0x14272dd70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:213
namespace f4m_14272dd80 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_5(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd80

// @f4 0x14272dd80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:213
namespace f4m_14272dd90 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_6(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd90

// @f4 0x14272dd90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:213
namespace f4m_14272dda0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_7(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dda0

// @f4 0x14272dda0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:701
namespace f4m_14272ddb0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14272ddb0

// @f4 0x14272ddc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:701
namespace f4m_14272ddd0 {
// BSTScatterTableKernel_InitializeTable_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272ddd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272ddd0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_2(Entry_14272ddd0* a_entries);
};

void Table_14272ddd0::BSTScatterTableKernel_InitializeTable_2(Entry_14272ddd0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272ddd0

// @f4 0x14272dde0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:701
namespace f4m_14272ddf0 {
// BSTScatterTableKernel_InitializeTable_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272ddf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272ddf0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_3(Entry_14272ddf0* a_entries);
};

void Table_14272ddf0::BSTScatterTableKernel_InitializeTable_3(Entry_14272ddf0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272ddf0

// @f4 0x14272de00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:701
namespace f4m_14272de10 {
// BSTScatterTableKernel_InitializeTable_4: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272de10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272de10 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_4(Entry_14272de10* a_entries);
};

void Table_14272de10::BSTScatterTableKernel_InitializeTable_4(Entry_14272de10* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272de10

// @f4 0x14272de20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:701
namespace f4m_14272de30 {
// BSTScatterTableKernel_InitializeTable_5: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272de30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272de30 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_5(Entry_14272de30* a_entries);
};

void Table_14272de30::BSTScatterTableKernel_InitializeTable_5(Entry_14272de30* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272de30

// @f4 0x14272de40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:701
namespace f4m_14272de50 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_6(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_14272de50

// @f4 0x14272de60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:701
namespace f4m_14272de70 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_7(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_14272de70

// @f4 0x14272de80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:148
namespace f4m_14272de90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14272de90

// @f4 0x14272de90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:148
namespace f4m_14272dea0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14272dea0

// @f4 0x14272dea0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:148
namespace f4m_14272deb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14272deb0

// @f4 0x14272deb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:148
namespace f4m_14272dec0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_14272dec0

// @f4 0x14272dec0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:148
namespace f4m_14272ded0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_14272ded0

// @f4 0x14272ded0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:148
namespace f4m_14272dee0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_14272dee0

// @f4 0x14272dee0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTDefaultScrapScatterTable<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::Unl   bsthashmap.h:216
namespace f4m_14272def0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_14272def0

// @f4 0x14272def0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTDefaultScrapScatterTable<BSFixedString,BSScript::UnlinkedTypes::Function *> > >::QContainsKey   bsthashmap.h:216
namespace f4m_14272df00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_2(void*);

void BSTHashMapBase_QContainsKey_2(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_2(&apArg1->m8);
}
}   // namespace f4m_14272df00

// @f4 0x14272df00
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSFixedString,BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::QContainsKey   bsthashmap.h:216
namespace f4m_14272df10 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const void* entry;
};
struct BSTObjectArenaScrapAlloc;

template <class Key>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;
typedef BSTHashMapTraits<BSFixedString, BSFixedString, ScrapSetPolicy> ScrapSetTraits;

// src: PC_PDB_2019 0x14272df10
template <>
bool BSTHashMapBase<ScrapSetTraits>::QContainsKey(const BSFixedString& key) const {
    return QContainsKeyImpl(key);
}
}   // namespace f4m_14272df10

// @f4 0x14272df20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:360
namespace f4m_14272df30 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14272df30
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_14272df30* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14272df30

// @f4 0x14272df90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:360
namespace f4m_14272dfa0 {
struct ResourceEntry {
    uint64_t key;
    void* value;
    ResourceEntry* next;
};

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_QContainsKey_2(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const;
};

bool ResourceTable::BSTScatterTableKernel_QContainsKey_2(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const
{
    ResourceEntry* found = 0;
    if (buckets) {
        ResourceEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14272dfa0

// @f4 0x14272e020
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1138
namespace f4m_14272e030 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14272e030 { uint64_t key; void* value; ScatterEntry_14272e030* next; };

struct ScatterTable_14272e030 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14272e030* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14272e030* entries;

    __forceinline ScatterEntry_14272e030* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_14272e030* result = 0;
        if (entries) {
            ScatterEntry_14272e030* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_14272e030(ScatterTable_14272e030* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14272e030

// @f4 0x14272e0b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1138
namespace f4m_14272e0c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14272e0c0 { uint64_t key; void* value; ScatterEntry_14272e0c0* next; };

struct ScatterTable_14272e0c0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14272e0c0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14272e0c0* entries;

    __forceinline ScatterEntry_14272e0c0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_14272e0c0* result = 0;
        if (entries) {
            ScatterEntry_14272e0c0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_14272e0c0(ScatterTable_14272e0c0* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14272e0c0

// @f4 0x14272e420
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:916
namespace f4m_14272e430 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_5(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_4(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_14272e430

// @f4 0x14272e4f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:916
namespace f4m_14272e500 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_6(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_14272e500

// @f4 0x14272e5c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:916
namespace f4m_14272e5d0 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_7(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_2(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_7(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_14272e5d0

// @f4 0x14272e690
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:916
namespace f4m_14272e6a0 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_8(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_5(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_8(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_14272e6a0

// @f4 0x14272e760
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:916
namespace f4m_14272e770 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_9(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_6(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_9(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace f4m_14272e770

// @f4 0x14272e830
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:916
namespace f4m_14272e840 {
struct ResourceAllocator;
struct ResourceEntry {
    uint64_t key;
    uint64_t resourceData[2];
    ResourceEntry* next;
};

ResourceEntry* ScrapHeap_Allocate(ResourceAllocator*, size_t bytes, uint32_t alignment);
void ScrapHeap_Deallocate(ResourceAllocator*, ResourceEntry*);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* endOfChain;
    ResourceAllocator* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_SetAt_10(ResourceEntry* destination, uint32_t hash, const ResourceEntry* entry);
    void BSTScatterTableBase_Rehash_3();
};

void ResourceTable::BSTScatterTableBase_Rehash_3()
{
    uint32_t oldCapacity = capacity;
    ResourceEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    ResourceEntry* newEntries = ScrapHeap_Allocate(allocator, sizeof(ResourceEntry) * newCapacity, 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeSlotHint = newCapacity;

    if (newEntries && newCapacity) {
        ResourceEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        do {
            entry->next = 0;
            ++entry;
        } while (--remaining);
    }

    if (oldEntries) {
        ResourceEntry* entry = oldEntries;
        if (oldCapacity) {
            do {
                --oldCapacity;
                if (entry->next) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC(&hash, entry->key, 0);
                    BSTScatterTableKernel_SetAt_10(entries, hash, entry);
                }
                ++entry;
            } while (oldCapacity);
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_14272e840

// @f4 0x14272e900
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:916
namespace f4m_14272e910 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_11(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_7();
};

void HashTable::BSTScatterTableBase_Rehash_7()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_14272e910

// @f4 0x14272ea90
// BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14272eaa0 {
// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    void** entries;
    uint32_t capacity;
};

// A BSTArray of pointer-sized items on the scrap allocator: the allocator followed by the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Grows the block so it can hold the requested number of items and returns whether it could.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t itemSize);

// Reserves room for the requested number of items, growing the block when it is too small.
bool BSTArray_SetAllocSize(ScrapPointerArray* array, uint32_t requested)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    return BSTArrayBase_SetAllocSize(&array->base, &allocator, capacity, requested, sizeof(void*));
}
}   // namespace f4m_14272eaa0

// @f4 0x14272ead0
// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14272eae0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14272eae0

// @f4 0x14272eb10
// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14272eb20 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14272eb20

// @f4 0x14272eb90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:370
namespace f4m_14272eba0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14272eba0

// @f4 0x14272ece0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:370
namespace f4m_14272ecf0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14272ecf0

// @f4 0x14272ee30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:370
namespace f4m_14272ee40 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14272ee40

// @f4 0x14272ef80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:370
namespace f4m_14272ef90 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14272ef90

// @f4 0x14272f0d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloca   bstscattertable.h:370
namespace f4m_14272f0e0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14272f0e0

// @f4 0x14272f220
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAlloc   bstscattertable.h:370
namespace f4m_14272f230 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14272f230

// @f4 0x14272f3c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BST   bstscattertable.h:370
namespace f4m_14272f3d0 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_11(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14272f3d0

// @f4 0x14272f590
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1120
namespace f4m_14272f5a0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_14272f5a0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_14272f5a0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_14272f5a0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14272f5a0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14272f5a0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent(ScatterEntry_14272f5a0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_4(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_14272f5a0::BSTScatterTableBase_SetAtIfNotPresentImpl_4(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash();
	return result == 1;
}
}   // namespace f4m_14272f5a0

// @f4 0x14272f630
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1120
namespace f4m_14272f640 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_14272f640
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_14272f640* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_14272f640
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14272f640* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14272f640* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_2(ScatterEntry_14272f640* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_2();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_5(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_14272f640::BSTScatterTableBase_SetAtIfNotPresentImpl_5(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_2(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_2();
	return result == 1;
}
}   // namespace f4m_14272f640

// @f4 0x14272f6d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1120
namespace f4m_14272f6e0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_14272f6e0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_14272f6e0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_14272f6e0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14272f6e0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14272f6e0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_3(ScatterEntry_14272f6e0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_3();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_6(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_14272f6e0::BSTScatterTableBase_SetAtIfNotPresentImpl_6(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_3(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_3();
	return result == 1;
}
}   // namespace f4m_14272f6e0

// @f4 0x14272f770
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_14272f780 {
struct HashMap_14272f780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14272f780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_14272f780* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_14272f780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_14272f780

// @f4 0x14272f800
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1077
namespace f4m_14272f810 {
struct Entry;
struct Resource;

struct ResourceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(ResourceTable* table, Entry* entries, uint32_t hash,
    const char* const& key, Resource* resource, bool* inserted);
void BSTScatterTableBase_Rehash_5(ResourceTable* table);

void BSTScatterTableBase_SetAtImpl_6(ResourceTable* table, const char* const& key, Resource* resource)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, resource, &inserted))
        BSTScatterTableBase_Rehash_5(table);
}
}   // namespace f4m_14272f810

// @f4 0x14272f890
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1077
namespace f4m_14272f8a0 {
struct HashMap_14272f8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_14272f8a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_14272f8a0* map);

void BSTScatterTableBase_SetAtImpl_7(HashMap_14272f8a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_14272f8a0

// @f4 0x14272f920
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::ByteCode::Argument,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_14272f930 {
struct HashMap_14272f930
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_14272f930* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_7(HashMap_14272f930* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_14272f930* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_7(map);
}
}   // namespace f4m_14272f930

// @f4 0x14272ff10
// BSScript::UnlinkedTypes::Function::Swap   bsscriptunlinkedtypes.h:169
namespace f4m_14272ff20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

void BSFixedString_ctor_4(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign_2(void*, void*);
void UnlinkedTypes_InstructionStream_Swap(void*, void*);

void UnlinkedTypes_Function_Swap(Object2* apArg1, Object* apArg2)
{
    {
        __int64 tmp;
        BSFixedString_ctor_4(&tmp, apArg2);
        BSFixedString_op_assign_2(apArg2, apArg1);
        BSFixedString_op_assign_2(apArg1, &tmp);
        BSFixedString_dtor(&tmp);
        BSFixedString_ctor_4(&tmp, &apArg2->m8);
        BSFixedString_op_assign_2(&apArg2->m8, &apArg1->m8);
        BSFixedString_op_assign_2(&apArg1->m8, &tmp);
        BSFixedString_dtor(&tmp);
    }
    int value = apArg2->m10;
    (&apArg2->m10)[0] = apArg1->m10;
    (&apArg1->m10)[0] = value;
    int value3 = apArg2->m11;
    (&apArg2->m11)[0] = apArg1->m11;
    (&apArg1->m11)[0] = value3;
    int value5 = apArg2->m14;
    (&apArg2->m14)[0] = apArg1->m14;
    (&apArg1->m14)[0] = value5;
    int value7 = apArg2->m18;
    (&apArg2->m18)[0] = apArg1->m18;
    (&apArg1->m18)[0] = value7;
    int value9 = apArg2->m38;
    (&apArg2->m38)[0] = apArg1->m38;
    (&apArg1->m38)[0] = value9;
    void* value11 = apArg2->m20;
    (&apArg2->m20)[0] = apArg1->m20;
    (&apArg1->m20)[0] = value11;
    void* value13 = apArg2->m28;
    (&apArg2->m28)[0] = apArg1->m28;
    (&apArg1->m28)[0] = value13;
    int value15 = apArg2->m30;
    (&apArg2->m30)[0] = apArg1->m30;
    (&apArg1->m30)[0] = value15;
    int value17 = apArg2->m58;
    (&apArg2->m58)[0] = apArg1->m58;
    (&apArg1->m58)[0] = value17;
    void* value19 = apArg2->m40;
    (&apArg2->m40)[0] = apArg1->m40;
    (&apArg1->m40)[0] = value19;
    void* value21 = apArg2->m48;
    (&apArg2->m48)[0] = apArg1->m48;
    (&apArg1->m48)[0] = value21;
    int value23 = apArg2->m50;
    (&apArg2->m50)[0] = apArg1->m50;
    (&apArg1->m50)[0] = value23;
    int value25 = apArg2->m78;
    (&apArg2->m78)[0] = apArg1->m78;
    (&apArg1->m78)[0] = value25;
    void* value27 = apArg2->m60;
    (&apArg2->m60)[0] = apArg1->m60;
    (&apArg1->m60)[0] = value27;
    void* value29 = apArg2->m68;
    (&apArg2->m68)[0] = apArg1->m68;
    (&apArg1->m68)[0] = value29;
    int value31 = apArg2->m70;
    (&apArg2->m70)[0] = apArg1->m70;
    (&apArg1->m70)[0] = value31;
    int value33 = apArg2->m98;
    (&apArg2->m98)[0] = apArg1->m98;
    (&apArg1->m98)[0] = value33;
    void* value35 = apArg2->m80;
    (&apArg2->m80)[0] = apArg1->m80;
    (&apArg1->m80)[0] = value35;
    void* value37 = (&apArg2->m88)[0];
    (&apArg2->m88)[0] = apArg1->m88;
    (&apArg1->m88)[0] = value37;
    int value39 = apArg2->m90;
    (&apArg2->m90)[0] = apArg1->m90;
    (&apArg1->m90)[0] = value39;
    UnlinkedTypes_InstructionStream_Swap(&apArg1->ma0, &apArg2->ma0);
}
}   // namespace f4m_14272ff20

// @f4 0x142730100
// BSScript::UnlinkedTypes::FunctionDebugInfo::Swap   bsscriptunlinkedtypes.h:420
namespace f4m_142730110 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

void BSFixedString_ctor_4(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign_2(void*, void*);

void UnlinkedTypes_FunctionDebugInfo_Swap(Object* apArg1, Object2* apArg2)
{
    __int64 tmp;
    int value = apArg2->m0;
    apArg2->m0 = apArg1->m0;
    apArg1->m0 = value;
    BSFixedString_ctor_4(&tmp, &apArg2->m8);
    BSFixedString_op_assign_2(&apArg2->m8, &apArg1->m8);
    BSFixedString_op_assign_2(&apArg1->m8, &tmp);
    BSFixedString_dtor(&tmp);
    BSFixedString_ctor_4(&tmp, &apArg2->m10);
    BSFixedString_op_assign_2(&apArg2->m10, &apArg1->m10);
    BSFixedString_op_assign_2(&apArg1->m10, &tmp);
    BSFixedString_dtor(&tmp);
    BSFixedString_ctor_4(&tmp, &apArg2->m18);
    BSFixedString_op_assign_2(&apArg2->m18, &apArg1->m18);
    BSFixedString_op_assign_2(&apArg1->m18, &tmp);
    BSFixedString_dtor(&tmp);
    int value3 = apArg2->m38;
    apArg2->m38 = apArg1->m38;
    apArg1->m38 = value3;
    void* value5 = (&apArg2->m20)[0];
    (&apArg2->m20)[0] = (&apArg1->m20)[0];
    (&apArg1->m20)[0] = value5;
    void* value7 = apArg2->m28;
    apArg2->m28 = apArg1->m28;
    apArg1->m28 = value7;
    int value9 = apArg2->m30;
    apArg2->m30 = (&apArg1->m30)[0];
    int value10 = apArg1->m30;
    apArg1->m30 = value9;
}
}   // namespace f4m_142730110

// @f4 0x142730320
// BSScript::UnlinkedTypes::StructOrderInfo::Swap   bsscriptunlinkedtypes.h:486
namespace f4m_142730330 {
// UnlinkedTypes_StructOrderInfo_Swap: 198 bytes.
// Swap two engine records that own two pointer-sized handles plus several scalar fields.

extern "C" {
void* BSFixedString_ctor_4(void* dst, void* src);
void* BSFixedString_op_assign_2(void* lhs, void* rhs);
void BSFixedString_dtor(void* holder);
}

struct SwapRecord {
    uint64_t handle0;
    uint64_t handle1;
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    uint32_t padding24;
    uint32_t field28;
};

template <class T>
static void swapValue(T& lhs, T& rhs)
{
    T saved = lhs;
    lhs = rhs;
    rhs = saved;
}

void UnlinkedTypes_StructOrderInfo_Swap(SwapRecord* first, SwapRecord* second)
{
    uint64_t temporary;

    BSFixedString_ctor_4(&temporary, &second->handle0);
    BSFixedString_op_assign_2(&second->handle0, &first->handle0);
    BSFixedString_op_assign_2(&first->handle0, &temporary);
    BSFixedString_dtor(&temporary);

    BSFixedString_ctor_4(&temporary, &second->handle1);
    BSFixedString_op_assign_2(&second->handle1, &first->handle1);
    BSFixedString_op_assign_2(&first->handle1, &temporary);
    BSFixedString_dtor(&temporary);

    swapValue(second->field28, first->field28);
    swapValue(second->field10, first->field10);
    swapValue(second->field18, first->field18);
    swapValue(second->field20, first->field20);
}
}   // namespace f4m_142730330

// @f4 0x142730620
// BSScript::CompiledScriptLoader::VersionOlderThan   bsscriptcompiledscriptloader.h:67
namespace f4m_142730630 {
struct Version_142730630
{
    char pad[0x30];
    uint8_t major;
    uint8_t minor;
};

bool BSScript_CompiledScriptLoader_VersionOlderThan(Version_142730630* self, uint8_t major, uint8_t minor)
{
    if (self->major < major || (self->major == major && self->minor < minor)) return true;
    return false;
}
}   // namespace f4m_142730630

// @f4 0x142b48990
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b489a0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b489a0

// @f4 0x142b489c0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b489d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b489d0

// @f4 0x142b489f0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sEmptyStatePrintableNameC''   bsscriptcompiledscriptloader.cpp:22
namespace f4m_142b48a00 {
class BSFixedString;

extern BSFixedString sEmptyStatePrintableNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sEmptyStatePrintableNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sEmptyStatePrintableNameC()
{
    BSFixedString_ctor(&sEmptyStatePrintableNameC_f, "<empty state>");
    atexit_f(BSScript_destroy_sEmptyStatePrintableNameC);
}
}   // namespace f4m_142b48a00

// @f4 0x142b48a20
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b48a30 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b48a30

// @f4 0x142b48a50
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b48a60 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b48a60

// @f4 0x142b48a80
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b48a90 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b48a90

// @f4 0x142b48ab0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sUnknownComputerNameC''   bsscriptcompiledscriptloader.cpp:25
namespace f4m_142b48ac0 {
class BSFixedString;

extern BSFixedString sUnknownComputerNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sUnknownComputerNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sUnknownComputerNameC()
{
    BSFixedString_ctor(&sUnknownComputerNameC_f, "<unknown computer>");
    atexit_f(BSScript_destroy_sUnknownComputerNameC);
}
}   // namespace f4m_142b48ac0

// @f4 0x142b48ae0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sUnknownFilenameC''   bsscriptcompiledscriptloader.cpp:23
namespace f4m_142b48af0 {
class BSFixedString;

extern BSFixedString sUnknownFilenameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sUnknownFilenameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sUnknownFilenameC()
{
    BSFixedString_ctor(&sUnknownFilenameC_f, "<unknown file>");
    atexit_f(BSScript_destroy_sUnknownFilenameC);
}
}   // namespace f4m_142b48af0

// @f4 0x142b48b10
// BSScript::`anonymous namespace'::`dynamic initializer for 'sUnknownUsernameC''   bsscriptcompiledscriptloader.cpp:24
namespace f4m_142b48b20 {
class BSFixedString;

extern BSFixedString sUnknownUsernameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sUnknownUsernameC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sUnknownUsernameC()
{
    BSFixedString_ctor(&sUnknownUsernameC_f, "<unknown user>");
    atexit_f(BSScript_destroy_sUnknownUsernameC);
}
}   // namespace f4m_142b48b20

// @f4 0x142c07970
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07980

// @f4 0x142c07980
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07990

// @f4 0x142c07990
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sEmptyStatePrintableNameC''
namespace f4m_142c079a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStatePrintableNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sEmptyStatePrintableNameC() { BSFixedString_dtor(&sEmptyStatePrintableNameC_f); }
}   // namespace f4m_142c079a0

// @f4 0x142c079a0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c079b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c079b0

// @f4 0x142c079b0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c079c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c079c0

// @f4 0x142c079c0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c079d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c079d0

// @f4 0x142c079d0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sUnknownComputerNameC''
namespace f4m_142c079e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownComputerNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sUnknownComputerNameC() { BSFixedString_dtor(&sUnknownComputerNameC_f); }
}   // namespace f4m_142c079e0

// @f4 0x142c079e0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sUnknownFilenameC''
namespace f4m_142c079f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFilenameC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sUnknownFilenameC() { BSFixedString_dtor(&sUnknownFilenameC_f); }
}   // namespace f4m_142c079f0

// @f4 0x142c079f0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sUnknownUsernameC''
namespace f4m_142c07a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownUsernameC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sUnknownUsernameC() { BSFixedString_dtor(&sUnknownUsernameC_f); }
}   // namespace f4m_142c07a00

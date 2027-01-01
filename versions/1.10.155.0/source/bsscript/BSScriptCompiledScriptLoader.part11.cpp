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

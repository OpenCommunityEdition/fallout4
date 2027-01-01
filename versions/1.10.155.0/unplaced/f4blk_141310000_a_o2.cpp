#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x14131a1f0
namespace f4m_14131a1f0 {
struct BSFixedString_14131a1f0 {
    const char* data;
    bool operator==(const BSFixedString_14131a1f0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_14131a1f0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8f660[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_14131a1f0* FUN_141b41d40(BSFixedString_14131a1f0* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_14131a1f0* FUN_141b41e70(BSFixedString_14131a1f0* self, const char* s);
    BSFixedString_14131a1f0* FUN_141b41ed0(BSFixedString_14131a1f0* self, const BSFixedString_14131a1f0& rhs);
}

struct BSStringT_14131a1f0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_14131a1f0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_14131a1f0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_14131a1f0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14131a1f0
    void GetErrorMsg(BSFixedString_14131a1f0* arMessage) const;
};

void CachedErrorMessageImpl_14131a1f0::GetErrorMsg(BSFixedString_14131a1f0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_14131a1f0 b;
            FUN_140550b00(&b, DAT_142d8f660, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_14131a1f0*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_14131a1f0

// 1.10.163: 0x14131a2c0
namespace f4m_14131a2c0 {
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
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141315f20(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14131a2c0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141315f20(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14131a2c0

// 1.10.163: 0x14131a340
namespace f4m_14131a340 {
// BSScript interned text: one pointer to the shared characters.  src: RTTI / matched twin
struct BSFixedString {
    void* entry;

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
};

// The error whose parts are formatted into the message.  src: RTTI (class key)
struct ErrorSource;

// Stand-in for ?$CachedErrorMessageImpl@V<lambda_a57a479d66a0a79461bdfe3100fb0f41>@@@Internal@BSScript.
// src: RTTI, virtual function slot 1 (GetErrorMessage).
class CachedErrorMessageImpl_a57a479d {
public:
    BSFixedString& GetErrorMessage(BSFixedString& out);

    void* vtable;           // +0x00
    void*** source;         // +0x08
    BSFixedString message;  // +0x10
};

extern BSFixedString DAT_1458d4170;   // shared empty name
extern uint32_t DAT_1458d4178;        // set once the shared empty name exists
extern const char DAT_142c4bb83;      // the empty name text
void DAT_142b57d10();                 // release of the shared name at exit
extern char DAT_142d8f570;            // formatting input

void FUN_141b41d40(BSFixedString* text, const char* chars);
int FUN_142936bcc(void (*release)());
void FUN_140550b00(void* buffer, const char* input, void* value);
void FUN_141b41e70(BSFixedString* text, const char* chars);
BSFixedString& FUN_141b41ed0(BSFixedString& dst, BSFixedString& src);

// Scratch used while formatting, with the produced text tagged on the end.
struct FormatScratch {
    char buffer[0x400];
    const char* text;
    int length;

    FormatScratch() : text(nullptr), length(0) {}
};

BSFixedString& CachedErrorMessageImpl_a57a479d::GetErrorMessage(BSFixedString& out)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }

    if (message == DAT_1458d4170) {
        FormatScratch scratch;
        FUN_140550b00(&scratch, &DAT_142d8f570, **source);
        FUN_141b41e70(&message, scratch.text ? scratch.text : &DAT_142c4bb83);
    }

    return FUN_141b41ed0(out, message);
}
}   // namespace f4m_14131a340

// 1.10.163: 0x14131a410
namespace f4m_14131a410 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142d8f610[];

void FUN_141b41d40(BSFixedString* message, const char* text);
void FUN_141b41e70(BSFixedString* message, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142b57d10();
void* FUN_140550b00(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* FUN_141b41ed0(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* FUN_14131a410(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        FUN_141b41d40(&DAT_1458d4170, text);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        FUN_140550b00(&buffer, DAT_142d8f610, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        FUN_141b41e70(&self->name, text);
    }
    return FUN_141b41ed0(name, &self->name);
}
}   // namespace f4m_14131a410

// 1.10.163: 0x14131a4e0
namespace f4m_14131a4e0 {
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
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413156a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14131a4e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413156a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14131a4e0

// 1.10.163: 0x14131a560
namespace f4m_14131a560 {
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
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413159a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14131a560(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413159a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14131a560

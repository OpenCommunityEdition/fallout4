#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "Setting.h"
#include <chrono>


// 1.10.163: 0x1426c5420
namespace f4m_1426c5420 {
extern void (*DAT_1465a34c0)(void*);

// src: reasoned
struct JsonErrorMessage
{
    char* heapBegin;
    char* heapEnd;
    char* heapCapacity;
    size_t inlineLength;
    char inlineText[64];

    JsonErrorMessage() : heapBegin(0), heapCapacity(0), inlineLength(0)
    {
        inlineText[0] = '\0';
        // Q14: Initialization order.
        heapEnd = heapBegin;
    }

    ~JsonErrorMessage()
    {
        if (heapBegin)
            DAT_1465a34c0(heapBegin);
    }

    const char* c_str() const
    {
        return heapCapacity == heapBegin ? inlineText : heapBegin;
    }
};

struct JsonValue;

// src: reasoned
struct JsonErrorSink
{
    char* storage;
    size_t length;
    char firstCharacter;

    void Assign(const char* text);
};

int FUN_14269f8a0(JsonValue* object, const char* key, int32_t* seconds);
JsonErrorMessage* FUN_1426c5b90(JsonErrorMessage* message, const char* format, ...);
void FUN_14260caf0(JsonErrorSink* error, const char* text);

inline void JsonErrorSink::Assign(const char* text)
{
    length = 0;
    firstCharacter = '\0';
    FUN_14260caf0(this, text);
}

// src: reasoned
struct JsonLookup
{
    JsonValue* object;
    JsonErrorSink* error;

    std::chrono::system_clock::time_point FUN_1426c5420(const char* key);
};

// src: reasoned
std::chrono::system_clock::time_point JsonLookup::FUN_1426c5420(const char* key)
{
    int32_t seconds;
    if (FUN_14269f8a0(object, key, &seconds) == 0) {
        return std::chrono::system_clock::now() + std::chrono::seconds(seconds);
    } else {
        JsonErrorMessage message;
        error->Assign(FUN_1426c5b90(&message, "\"%s\" not found in Json", key)->c_str());
    }

    return std::chrono::system_clock::time_point();
}
}   // namespace f4m_1426c5420

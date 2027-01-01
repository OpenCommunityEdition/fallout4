#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245f590
// png_warning_parameter
#pragma push_macro("PNG_WARNING_PARAMETER_COUNT")
#pragma push_macro("PNG_WARNING_PARAMETER_SIZE")
namespace f4m_14245f5a0 {
// src: PDB 1.10.155 (libpng pngerror.c)
#define PNG_WARNING_PARAMETER_SIZE 32
#define PNG_WARNING_PARAMETER_COUNT 8

typedef char png_warning_parameters[PNG_WARNING_PARAMETER_COUNT][PNG_WARNING_PARAMETER_SIZE];

static size_t png_safecat(char* buffer, size_t bufsize, size_t pos, const char* string)
{
    if (buffer != NULL && pos < bufsize) {
        if (string != NULL)
            while (*string != '\0' && pos < bufsize - 1)
                buffer[pos++] = *string++;

        buffer[pos] = '\0';
    }

    return pos;
}

extern "C" void png_warning_parameter(png_warning_parameters p, int number, const char* string)
{
    if (number > 0 && number <= PNG_WARNING_PARAMETER_COUNT)
        (void)png_safecat(p[number - 1], (sizeof p[number - 1]), 0, string);
}
}   // namespace f4m_14245f5a0
#pragma pop_macro("PNG_WARNING_PARAMETER_COUNT")
#pragma pop_macro("PNG_WARNING_PARAMETER_SIZE")

// @f4 0x14245f840
// png_longjmp
namespace f4m_14245f850 {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int code);

// Reasoned: runs the shutdown callback (0x100) if any, then exits the process.
struct FUN_14245f850_Context
{
    uint8_t unk00[0x100];
    void (*shutdown)(); // 0x100
};

__declspec(noreturn) void png_longjmp_f(FUN_14245f850_Context* context)
{
    if (context && context->shutdown)
        context->shutdown();
    ExitProcess(0);
}
}   // namespace f4m_14245f850

// @f4 0x14245f8d0
// png_warning
namespace f4m_14245f8e0 {
extern "C" void* __iob_func(void);
extern "C" int fprintf(void* stream, const char* format, ...);

extern const char DAT_142c55330[];

struct WarningContext_14245f8e0
{
    uint8_t unk00[0x110];
    void (*unk110)(WarningContext_14245f8e0*, const char*);
};

void png_warning_f(WarningContext_14245f8e0* context, const char* message)
{
    int offset = 0;
    const char* original = message;

    if (context != 0)
    {
        if (*message == '#')
        {
            offset = 1;
            int index = 1;
            do
            {
                if (message[index] == ' ')
                    break;
                ++index;
                ++offset;
            } while (index < 15);
        }

        if (context->unk110 != 0)
        {
            context->unk110(context, original + offset);
            return;
        }
    }

    const char* adjusted = original + offset;
    fprintf((uint8_t*)__iob_func() + 0x60, "libpng warning: %s", adjusted);
    fprintf((uint8_t*)__iob_func() + 0x60, DAT_142c55330);
}
}   // namespace f4m_14245f8e0

// @f4 0x14245fc30
// png_error
namespace f4m_14245fc40 {
struct FileStream
{
    char* cursor;
    int available;
    char* buffer;
    int flags;
    int descriptor;
    int characterBuffer;
    int bufferSize;
    char* temporaryName;
};

extern "C" FileStream* __iob_func();
extern "C" int fprintf(FileStream* stream, const char* format, ...);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int exitCode);

struct PngContext
{
    uint64_t jumpBuffer[32];
    void (*jump)(void* buffer, int code);
    void (*onError)(PngContext* context, const char* message);
};

void png_error_f(PngContext* context, const char* message)
{
    if (context && context->onError)
        context->onError(context, message);

    const char* diagnostic = message ? message : "undefined";
    fprintf(&__iob_func()[2], "libpng error: %s", diagnostic);
    fprintf(&__iob_func()[2], "\n");

    if (context && context->jump)
        context->jump(context->jumpBuffer, 1);
    ExitProcess(0);
}
}   // namespace f4m_14245fc40

// @f4 0x14245fcc0
// png_benign_error
namespace f4m_14245fcd0 {
struct Object {
    uint8_t pad0[0x158];
    uint32_t flags;
};

void png_warning_f(Object*);
__declspec(noreturn) void png_error_f(Object*);

void png_benign_error_f(Object* obj)
{
    if ((obj->flags & 0x800000) != 0)
    {
        png_warning_f(obj);
    }
    else
    {
        png_error_f(obj);
    }
}
}   // namespace f4m_14245fcd0

// @f4 0x14245fce0
// png_chunk_error
namespace f4m_14245fcf0 {
__declspec(noreturn) void png_error_f(void* png_ptr, const char* message); // png_error
void FUN_14245f730(void* png_ptr, char* buffer, const char* message);          // png_format_buffer

// libpng png_chunk_error
__declspec(noreturn) void png_chunk_error_f(void* png_ptr, const char* error_message)
{
    char msg[18 + 64];
    if (png_ptr == NULL)
    {
        png_error_f(png_ptr, error_message);
    }
    else
    {
        FUN_14245f730(png_ptr, msg, error_message);
        png_error_f(png_ptr, msg);
    }
}
}   // namespace f4m_14245fcf0

// @f4 0x14245fd20
// png_chunk_benign_error
namespace f4m_14245fd30 {
struct FUN_14245fd30_Object;
void png_chunk_warning(FUN_14245fd30_Object* object);
__declspec(noreturn) void png_chunk_error_f();

// Reasoned: proceeds when flag 0x800000 (0x158) is set; otherwise a fatal error.
struct FUN_14245fd30_Object
{
    void png_chunk_benign_error_f();

    uint8_t  unk00[0x158];
    uint32_t flags; // 0x158
};

void FUN_14245fd30_Object::png_chunk_benign_error_f()
{
    if (flags & 0x800000)
        png_chunk_warning(this);
    else
        png_chunk_error_f();
}
}   // namespace f4m_14245fd30

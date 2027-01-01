#include "f4_common.h"
#include <string.h>

// @f4 0x14245fd40
// png_fixed_error
#pragma push_macro("PNG_MAX_ERROR_TEXT")
#pragma push_macro("fixed_message")
#pragma push_macro("fixed_message_ln")
namespace f4m_14245fd50 {
// src: libpng 1.6 (png.c, png_fixed_error; the "fixed point overflow in " message is in the executable):
// reports a fixed-point overflow in the named computation and does not return.

#define PNG_MAX_ERROR_TEXT 64
#define fixed_message "fixed point overflow in "
#define fixed_message_ln ((sizeof fixed_message) - 1)

struct png_struct_def;
typedef const png_struct_def* png_const_structrp;
typedef const char* png_const_charp;

// png_error
__declspec(noreturn) void png_error_f(png_const_structrp png_ptr, png_const_charp error_message);

__declspec(noreturn) void png_fixed_error(png_const_structrp png_ptr, png_const_charp name)
{
    int iin;
    char msg[fixed_message_ln + PNG_MAX_ERROR_TEXT];
    memcpy(msg, fixed_message, fixed_message_ln);
    iin = 0;
    if (name != NULL)
    {
        while (iin < (PNG_MAX_ERROR_TEXT - 1) && name[iin] != 0)
        {
            msg[fixed_message_ln + iin] = name[iin];
            ++iin;
        }
    }
    *(msg + fixed_message_ln + iin) = 0;
    png_error_f(png_ptr, msg);
}
}   // namespace f4m_14245fd50
#pragma pop_macro("PNG_MAX_ERROR_TEXT")
#pragma pop_macro("fixed_message")
#pragma pop_macro("fixed_message_ln")

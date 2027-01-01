#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>

// @f4 0x14245f410
// png_safecat
namespace f4m_14245f420 {
/* libpng 1.5.13, pngerror.c: png_safecat, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */


// src: libpng 1.5.13 pngconf.h
#    define PNG_CONST const
#  define FAR
typedef char                      FAR * png_charp;
typedef PNG_CONST char            FAR * png_const_charp;

// src: f4decomp symbol map
/* Utility to safely appends strings to a buffer.  This never errors out so
 * error checking is not required in the caller.
 */
size_t
png_safecat(png_charp buffer, size_t bufsize, size_t pos,
   png_const_charp string)
{
   if (buffer != NULL && pos < bufsize)
   {
      if (string != NULL)
         while (*string != '\0' && pos < bufsize-1)
           buffer[pos++] = *string++;

      buffer[pos] = '\0';
   }

   return pos;
}
}   // namespace f4m_14245f420

// @f4 0x14245f450
// png_format_number
namespace f4m_14245f460 {
extern const char DAT_14302aaf8[];

// src: PDB 1.10.155 - libpng 1.5.13 png_format_number
char* png_format_number(const char* start, char* end, int format, size_t number)
{
    int count = 0;    // number of characters written
    int mincount = 1; // minimum number required
    int output = 0;   // a digit has been output (fixed format)

    *--end = '\0';

    while (end > start && (number != 0 || count < mincount))
    {
        switch (format)
        {
        case 5: // fixed
            mincount = 5;
            if (output || number % 10 != 0)
            {
                *--end = DAT_14302aaf8[number % 10];
                output = 1;
            }
            number /= 10;
            break;

        case 2: // 02u
            mincount = 2;
            /* fall through */

        case 1: // u
            *--end = DAT_14302aaf8[number % 10];
            number /= 10;
            break;

        case 4: // 02x
            mincount = 2;
            /* fall through */

        case 3: // x
            *--end = DAT_14302aaf8[number & 0xf];
            number >>= 4;
            break;

        default:
            number = 0;
            break;
        }

        ++count;

        if (format == 5)
            if (count == 5)
                if (end > start)
                {
                    if (output)
                        *--end = '.';
                    else if (number == 0)
                        *--end = '0';
                }
    }

    return end;
}
}   // namespace f4m_14245f460

// @f4 0x14245f5e0
// png_warning_parameter_unsigned
namespace f4m_14245f5f0 {
/* libpng 1.5.13, pngerror.c: png_warning_parameter_unsigned, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */


// src: libpng 1.5.13 pngconf.h
#    define PNG_CONST const
typedef size_t png_size_t;
#  define FAR
typedef char                      FAR * png_charp;
typedef PNG_CONST char            FAR * png_const_charp;
       typedef png_size_t    png_alloc_size_t;

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern

PNG_EXTERN size_t png_safecat(png_charp buffer, size_t bufsize, size_t pos,
    png_const_charp string);

PNG_EXTERN png_charp png_format_number(png_const_charp start, png_charp end,
   int format, png_alloc_size_t number);
#define PNG_FORMAT_NUMBER(buffer,format,number) png_format_number(buffer, buffer + (sizeof buffer), format, number)
#define PNG_NUMBER_BUFFER_SIZE 24
#define PNG_NUMBER_FORMAT_u     1 /* chose unsigned API! */
#define PNG_NUMBER_FORMAT_02u   2
#define PNG_NUMBER_FORMAT_x     3
#define PNG_NUMBER_FORMAT_02x   4
#define PNG_NUMBER_FORMAT_fixed 5 /* choose the signed API */
#  define PNG_WARNING_PARAMETER_SIZE 32
#  define PNG_WARNING_PARAMETER_COUNT 8

typedef char png_warning_parameters[PNG_WARNING_PARAMETER_COUNT][
   PNG_WARNING_PARAMETER_SIZE];

PNG_EXTERN void png_warning_parameter(png_warning_parameters p, int number,
    png_const_charp string);

// src: libpng 1.5.13 pngerror.c
/* Utility to safely appends strings to a buffer.  This never errors out so
 * error checking is not required in the caller.
 */
size_t
png_safecat(png_charp buffer, size_t bufsize, size_t pos,
   png_const_charp string)
{
   if (buffer != NULL && pos < bufsize)
   {
      if (string != NULL)
         while (*string != '\0' && pos < bufsize-1)
           buffer[pos++] = *string++;

      buffer[pos] = '\0';
   }

   return pos;
}

// src: libpng 1.5.13 pngerror.c
/* Utility to dump an unsigned value into a buffer, given a start pointer and
 * and end pointer (which should point just *beyond* the end of the buffer!)
 * Returns the pointer to the start of the formatted string.
 */
png_charp
png_format_number(png_const_charp start, png_charp end, int format,
   png_alloc_size_t number)
{
   int count = 0;    /* number of digits output */
   int mincount = 1; /* minimum number required */
   int output = 0;   /* digit output (for the fixed point format) */

   *--end = '\0';

   /* This is written so that the loop always runs at least once, even with
    * number zero.
    */
   while (end > start && (number != 0 || count < mincount))
   {

      static const char digits[] = "0123456789ABCDEF";

      switch (format)
      {
         case PNG_NUMBER_FORMAT_fixed:
            /* Needs five digits (the fraction) */
            mincount = 5;
            if (output || number % 10 != 0)
            {
               *--end = digits[number % 10];
               output = 1;
            }
            number /= 10;
            break;

         case PNG_NUMBER_FORMAT_02u:
            /* Expects at least 2 digits. */
            mincount = 2;
            /* fall through */

         case PNG_NUMBER_FORMAT_u:
            *--end = digits[number % 10];
            number /= 10;
            break;

         case PNG_NUMBER_FORMAT_02x:
            /* This format expects at least two digits */
            mincount = 2;
            /* fall through */

         case PNG_NUMBER_FORMAT_x:
            *--end = digits[number & 0xf];
            number >>= 4;
            break;

         default: /* an error */
            number = 0;
            break;
      }

      /* Keep track of the number of digits added */
      ++count;

      /* Float a fixed number here: */
      if (format == PNG_NUMBER_FORMAT_fixed) if (count == 5) if (end > start)
      {
         /* End of the fraction, but maybe nothing was output?  In that case
          * drop the decimal point.  If the number is a true zero handle that
          * here.
          */
         if (output)
            *--end = '.';
         else if (number == 0) /* and !output */
            *--end = '0';
      }
   }

   return end;
}

// src: libpng 1.5.13 pngerror.c
/* These functions support 'formatted' warning messages with up to
 * PNG_WARNING_PARAMETER_COUNT parameters.  In the format string the parameter
 * is introduced by @<number>, where 'number' starts at 1.  This follows the
 * standard established by X/Open for internationalizable error messages.
 */
void
png_warning_parameter(png_warning_parameters p, int number,
   png_const_charp string)
{
   if (number > 0 && number <= PNG_WARNING_PARAMETER_COUNT)
      (void)png_safecat(p[number-1], (sizeof p[number-1]), 0, string);
}

// src: f4decomp symbol map
void
png_warning_parameter_unsigned(png_warning_parameters p, int number, int format,
   png_alloc_size_t value)
{
   char buffer[PNG_NUMBER_BUFFER_SIZE];
   png_warning_parameter(p, number, PNG_FORMAT_NUMBER(buffer, format, value));
}
}   // namespace f4m_14245f5f0

// @f4 0x14245f670
// png_warning_parameter_signed
namespace f4m_14245f680 {
/* libpng 1.5.13, pngerror.c: png_warning_parameter_signed, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */


// src: libpng 1.5.13 pngconf.h
#    define PNG_CONST const
typedef int png_int_32;
typedef size_t png_size_t;
#  define FAR
typedef char                      FAR * png_charp;
typedef PNG_CONST char            FAR * png_const_charp;
       typedef png_size_t    png_alloc_size_t;

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern

PNG_EXTERN size_t png_safecat(png_charp buffer, size_t bufsize, size_t pos,
    png_const_charp string);

PNG_EXTERN png_charp png_format_number(png_const_charp start, png_charp end,
   int format, png_alloc_size_t number);
#define PNG_FORMAT_NUMBER(buffer,format,number) png_format_number(buffer, buffer + (sizeof buffer), format, number)
#define PNG_NUMBER_BUFFER_SIZE 24
#  define PNG_WARNING_PARAMETER_SIZE 32
#  define PNG_WARNING_PARAMETER_COUNT 8

typedef char png_warning_parameters[PNG_WARNING_PARAMETER_COUNT][
   PNG_WARNING_PARAMETER_SIZE];

PNG_EXTERN void png_warning_parameter(png_warning_parameters p, int number,
    png_const_charp string);

// src: libpng 1.5.13 pngerror.c
/* Utility to safely appends strings to a buffer.  This never errors out so
 * error checking is not required in the caller.
 */
size_t
png_safecat(png_charp buffer, size_t bufsize, size_t pos,
   png_const_charp string)
{
   if (buffer != NULL && pos < bufsize)
   {
      if (string != NULL)
         while (*string != '\0' && pos < bufsize-1)
           buffer[pos++] = *string++;

      buffer[pos] = '\0';
   }

   return pos;
}

// src: libpng 1.5.13 pngerror.c
/* These functions support 'formatted' warning messages with up to
 * PNG_WARNING_PARAMETER_COUNT parameters.  In the format string the parameter
 * is introduced by @<number>, where 'number' starts at 1.  This follows the
 * standard established by X/Open for internationalizable error messages.
 */
void
png_warning_parameter(png_warning_parameters p, int number,
   png_const_charp string)
{
   if (number > 0 && number <= PNG_WARNING_PARAMETER_COUNT)
      (void)png_safecat(p[number-1], (sizeof p[number-1]), 0, string);
}

// src: f4decomp symbol map
void
png_warning_parameter_signed(png_warning_parameters p, int number, int format,
   png_int_32 value)
{
   png_alloc_size_t u;
   png_charp str;
   char buffer[PNG_NUMBER_BUFFER_SIZE];

   /* Avoid overflow by doing the negate in a png_alloc_size_t: */
   u = (png_alloc_size_t)value;
   if (value < 0)
      u = ~u + 1;

   str = PNG_FORMAT_NUMBER(buffer, format, u);

   if (value < 0 && str > buffer)
      *--str = '-';

   png_warning_parameter(p, number, str);
}
}   // namespace f4m_14245f680

// @f4 0x14245f960
// png_formatted_warning
namespace f4m_14245f970 {
/* libpng 1.5.13, pngerror.c: png_formatted_warning with the declarations it uses (png.h, pngconf.h, pngpriv.h) */

typedef __declspec(align(16)) struct _SETJMP_FLOAT128 {
    unsigned __int64 Part[2];
} SETJMP_FLOAT128;
typedef SETJMP_FLOAT128 _JBTYPE;
typedef _JBTYPE jmp_buf[16];
typedef unsigned int png_uint_32;
typedef int png_int_32;
typedef unsigned short png_uint_16;
typedef unsigned char png_byte;
typedef size_t png_size_t;
typedef png_int_32 png_fixed_point;
typedef void                       * png_voidp;
typedef png_byte                   * png_bytep;
typedef const png_byte         * png_const_bytep;
typedef png_uint_16                * png_uint_16p;
typedef char                       * png_charp;
typedef const char             * png_const_charp;
typedef png_byte         *  * png_bytepp;
typedef png_uint_16      *  * png_uint_16pp;
typedef char             *  * png_charpp;
typedef png_size_t    png_alloc_size_t;
typedef struct png_color_struct
{
   png_byte red;
   png_byte green;
   png_byte blue;
} png_color;
typedef png_color  * png_colorp;
typedef struct png_color_16_struct
{
   png_byte index;    
   png_uint_16 red;   
   png_uint_16 green;
   png_uint_16 blue;
   png_uint_16 gray;  
} png_color_16;
typedef struct png_color_8_struct
{
   png_byte red;   
   png_byte green;
   png_byte blue;
   png_byte gray;  
   png_byte alpha; 
} png_color_8;
typedef struct png_sPLT_entry_struct
{
   png_uint_16 red;
   png_uint_16 green;
   png_uint_16 blue;
   png_uint_16 alpha;
   png_uint_16 frequency;
} png_sPLT_entry;
typedef png_sPLT_entry  * png_sPLT_entryp;
typedef struct png_sPLT_struct
{
   png_charp name;           
   png_byte depth;           
   png_sPLT_entryp entries;  
   png_int_32 nentries;      
} png_sPLT_t;
typedef png_sPLT_t  * png_sPLT_tp;
typedef struct png_text_struct
{
   int  compression;       
   png_charp key;          
   png_charp text;         
   png_size_t text_length; 
   png_size_t itxt_length; 
   png_charp lang;         
   png_charp lang_key;     
} png_text;
typedef png_text  * png_textp;
typedef struct png_time_struct
{
   png_uint_16 year; 
   png_byte month;   
   png_byte day;     
   png_byte hour;    
   png_byte minute;  
   png_byte second;  
} png_time;
typedef struct png_unknown_chunk_t
{
    png_byte name[5];
    png_byte *data;
    png_size_t size;
    png_byte location; 
}
png_unknown_chunk;
typedef png_unknown_chunk  * png_unknown_chunkp;
typedef struct png_info_def png_info;
typedef png_info  * png_infop;
typedef struct png_row_info_struct
{
   png_uint_32 width;    
   png_size_t rowbytes;  
   png_byte color_type;  
   png_byte bit_depth;   
   png_byte channels;    
   png_byte pixel_depth; 
} png_row_info;
typedef png_row_info  * png_row_infop;
typedef struct png_struct_def png_struct;
typedef png_struct  * png_structp;
typedef void (__cdecl *png_error_ptr) (png_structp, png_const_charp);
typedef void (__cdecl *png_rw_ptr) (png_structp, png_bytep, png_size_t);
typedef void (__cdecl *png_flush_ptr) (png_structp);
typedef void (__cdecl *png_read_status_ptr) (png_structp, png_uint_32, int);
typedef void (__cdecl *png_write_status_ptr) (png_structp, png_uint_32, int);
typedef void (__cdecl *png_progressive_info_ptr) (png_structp, png_infop);
typedef void (__cdecl *png_progressive_end_ptr) (png_structp, png_infop);
typedef void (__cdecl *png_progressive_row_ptr) (png_structp, png_bytep, png_uint_32, int);
typedef void (__cdecl *png_user_transform_ptr) (png_structp, png_row_infop, png_bytep);
typedef int (__cdecl *png_user_chunk_ptr) (png_structp, png_unknown_chunkp);
typedef void (__cdecl *png_longjmp_ptr) (jmp_buf, int);
typedef png_voidp (__cdecl *png_malloc_ptr) (png_structp, png_alloc_size_t);
typedef void (__cdecl *png_free_ptr) (png_structp, png_voidp);
extern  void (__cdecl png_warning) (png_structp png_ptr, png_const_charp warning_message);
struct png_info_def
{
   png_uint_32 width;  
   png_uint_32 height; 
   png_uint_32 valid;  
   png_size_t rowbytes; 
   png_colorp palette;      
   png_uint_16 num_palette; 
   png_uint_16 num_trans;   
   png_byte bit_depth;      
   png_byte color_type;     
   png_byte compression_type; 
   png_byte filter_type;    
   png_byte interlace_type; 
   png_byte channels;       
   png_byte pixel_depth;    
   png_byte spare_byte;     
   png_byte signature[8];   
   png_fixed_point gamma;
   png_byte srgb_intent; 
   int num_text; 
   int max_text; 
   png_textp text; 
   png_time mod_time;
   png_color_8 sig_bit; 
   png_bytep trans_alpha;    
   png_color_16 trans_color; 
   png_color_16 background;
   png_int_32 x_offset; 
   png_int_32 y_offset; 
   png_byte offset_unit_type; 
   png_uint_32 x_pixels_per_unit; 
   png_uint_32 y_pixels_per_unit; 
   png_byte phys_unit_type; 
   png_uint_16p hist;
   png_fixed_point x_white;
   png_fixed_point y_white;
   png_fixed_point x_red;
   png_fixed_point y_red;
   png_fixed_point x_green;
   png_fixed_point y_green;
   png_fixed_point x_blue;
   png_fixed_point y_blue;
   png_charp pcal_purpose;  
   png_int_32 pcal_X0;      
   png_int_32 pcal_X1;      
   png_charp pcal_units;    
   png_charpp pcal_params;  
   png_byte pcal_type;      
   png_byte pcal_nparams;   
   png_uint_32 free_me;     
   png_unknown_chunkp unknown_chunks;
   int unknown_chunks_num;
   png_charp iccp_name;     
   png_bytep iccp_profile;  
   png_uint_32 iccp_proflen;  
   png_byte iccp_compression; 
   png_sPLT_tp splt_palettes;
   png_uint_32 splt_palettes_num;
   png_byte scal_unit;         
   png_charp scal_s_width;     
   png_charp scal_s_height;    
   png_bytepp row_pointers;        
};
typedef unsigned char Byte;
typedef Byte Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef void* voidpf;
typedef struct z_stream_s { Bytef* next_in; uInt avail_in; uLong total_in; Bytef* next_out; uInt avail_out; uLong total_out;
  char* msg; void* state; voidpf zalloc; voidpf zfree; voidpf opaque; int data_type; uLong adler; uLong reserved; } z_stream;
struct png_struct_def
{
   jmp_buf longjmp_buffer;    
   png_longjmp_ptr longjmp_fn;
   png_error_ptr error_fn;    
   png_error_ptr warning_fn;  
   png_voidp error_ptr;       
   png_rw_ptr write_data_fn;  
   png_rw_ptr read_data_fn;   
   png_voidp io_ptr;          
   png_user_transform_ptr read_user_transform_fn; 
   png_user_transform_ptr write_user_transform_fn; 
   png_voidp user_transform_ptr; 
   png_byte user_transform_depth;    
   png_byte user_transform_channels; 
   png_uint_32 mode;          
   png_uint_32 flags;         
   png_uint_32 transformations; 
   z_stream zstream;          
   png_bytep zbuf;            
   uInt zbuf_size;            
   png_uint_32 zlib_state;       
   int zlib_level;            
   int zlib_method;           
   int zlib_window_bits;      
   int zlib_mem_level;        
   int zlib_strategy;         
   int zlib_text_level;            
   int zlib_text_method;           
   int zlib_text_window_bits;      
   int zlib_text_mem_level;        
   int zlib_text_strategy;         
   png_uint_32 width;         
   png_uint_32 height;        
   png_uint_32 num_rows;      
   png_uint_32 usr_width;     
   png_size_t rowbytes;       
   png_uint_32 iwidth;        
   png_uint_32 row_number;    
   png_uint_32 chunk_name;    
   png_bytep prev_row;        
   png_bytep row_buf;         
   png_bytep sub_row;         
   png_bytep up_row;          
   png_bytep avg_row;         
   png_bytep paeth_row;       
   png_size_t info_rowbytes;  
   png_uint_32 idat_size;     
   png_uint_32 crc;           
   png_colorp palette;        
   png_uint_16 num_palette;   
   int num_palette_max;       
   png_uint_16 num_trans;     
   png_byte compression;      
   png_byte filter;           
   png_byte interlaced;       
   png_byte pass;             
   png_byte do_filter;        
   png_byte color_type;       
   png_byte bit_depth;        
   png_byte usr_bit_depth;    
   png_byte pixel_depth;      
   png_byte channels;         
   png_byte usr_channels;     
   png_byte sig_bytes;        
   png_byte maximum_pixel_depth;
   png_byte transformed_pixel_depth;
   png_byte io_chunk_string[5];
   png_uint_16 filler;           
   png_byte background_gamma_type;
   png_fixed_point background_gamma;
   png_color_16 background;   
   png_color_16 background_1; 
   png_flush_ptr output_flush_fn; 
   png_uint_32 flush_dist;    
   png_uint_32 flush_rows;    
   int gamma_shift;      
   png_fixed_point gamma;        
   png_fixed_point screen_gamma; 
   png_bytep gamma_table;     
   png_uint_16pp gamma_16_table; 
   png_bytep gamma_from_1;    
   png_bytep gamma_to_1;      
   png_uint_16pp gamma_16_from_1; 
   png_uint_16pp gamma_16_to_1; 
   png_color_8 sig_bit;       
   png_color_8 shift;         
   png_bytep trans_alpha;           
   png_color_16 trans_color;  
   png_read_status_ptr read_row_fn;   
   png_write_status_ptr write_row_fn; 
   png_progressive_info_ptr info_fn; 
   png_progressive_row_ptr row_fn;   
   png_progressive_end_ptr end_fn;   
   png_bytep save_buffer_ptr;        
   png_bytep save_buffer;            
   png_bytep current_buffer_ptr;     
   png_bytep current_buffer;         
   png_uint_32 push_length;          
   png_uint_32 skip_length;          
   png_size_t save_buffer_size;      
   png_size_t save_buffer_max;       
   png_size_t buffer_size;           
   png_size_t current_buffer_size;   
   int process_mode;                 
   int cur_palette;                  
   png_bytep palette_lookup; 
   png_bytep quantize_index; 
   png_uint_16p hist;                
   png_byte heuristic_method;        
   png_byte num_prev_filters;        
   png_bytep prev_filters;           
   png_uint_16p filter_weights;      
   png_uint_16p inv_filter_weights;  
   png_uint_16p filter_costs;        
   png_uint_16p inv_filter_costs;    
   char time_buffer[29]; 
   png_uint_32 free_me;    
   png_voidp user_chunk_ptr;
   png_user_chunk_ptr read_user_chunk_fn; 
   int num_chunk_list;
   png_bytep chunk_list;
   png_byte is_sRGB;
   png_byte rgb_to_gray_status;
   png_byte rgb_to_gray_coefficients_set;
   png_uint_16 rgb_to_gray_red_coeff;
   png_uint_16 rgb_to_gray_green_coeff;
   png_uint_32 mng_features_permitted;
   png_byte filter_type;
   png_voidp mem_ptr;             
   png_malloc_ptr malloc_fn;      
   png_free_ptr free_fn;          
   png_bytep big_row_buf;         
   png_bytep quantize_sort;          
   png_bytep index_to_palette;       
   png_bytep palette_to_index;       
   png_byte compression_type;
   png_uint_32 user_width_max;
   png_uint_32 user_height_max;
   png_uint_32 user_chunk_cache_max;
   png_alloc_size_t user_chunk_malloc_max;
   png_unknown_chunk unknown_chunk;
  png_size_t old_big_row_buf_size;
  png_charp chunkdata;  
   png_uint_32 io_state;
   png_bytep big_prev_row;
   void (*read_filter[5-1])(png_row_infop row_info,
      png_bytep row, png_const_bytep prev_row);
};
typedef char png_warning_parameters[8][
   32];
extern void png_formatted_warning(png_structp png_ptr,
    png_warning_parameters p, png_const_charp message);
void __cdecl
png_warning(png_structp png_ptr, png_const_charp warning_message)
;




/* src: libpng 1.5.13 pngerror.c (name bound in the shared map) */
void
png_formatted_warning(png_structp png_ptr, png_warning_parameters p,
   png_const_charp message)
{
   size_t i = 0; 
   char msg[192];
   while (i<(sizeof msg)-1 && *message != '\0')
   {
      if (p != NULL && *message == '@' && message[1] != '\0')
      {
         int parameter_char = *++message;
         static const char valid_parameters[] = "123456789";
         int parameter = 0;
         while (valid_parameters[parameter] != parameter_char &&
            valid_parameters[parameter] != '\0')
            ++parameter;
         if (parameter < 8)
         {
            png_const_charp parm = p[parameter];
            png_const_charp pend = p[parameter] + (sizeof p[parameter]);
            while (i<(sizeof msg)-1 && *parm != '\0' && parm < pend)
               msg[i++] = *parm++;
            ++message;
            continue;
         }
      }
      msg[i++] = *message++;
   }
   msg[i] = '\0';
   /* png_warning(png_ptr, msg) and png_default_warning, inlined here as in the original */
   {
      png_const_charp warning_message = msg;
      int offset = 0;
      if (png_ptr != NULL)
      {
         {
            if (*warning_message == 0x23)
            {
               for (offset = 1; offset < 15; offset++)
                  if (warning_message[offset] == ' ')
                     break;
            }
         }
      }
      if (png_ptr != NULL && png_ptr->warning_fn != NULL)
         (*(png_ptr->warning_fn))(png_ptr, warning_message + offset);
      else
      {
         fprintf(stderr, "libpng warning: %s", warning_message + offset);
         fprintf(stderr, "\n");
      }
   }
}
}   // namespace f4m_14245f970

// @f4 0x14245faf0
// png_chunk_warning
namespace f4m_14245fb00 {
// src: libpng 1.5.13 pngerror.c (stock), png_chunk_warning
typedef struct _iobuf { char pad[0x30]; } FILE;
#define NULL 0
extern FILE *__cdecl __iob_func(void);
extern int __cdecl fprintf(FILE *, const char *, ...);
#define stderr (__iob_func() + 2)

typedef unsigned int png_uint_32;
typedef char *png_charp;
typedef const char *png_const_charp;
typedef unsigned char png_byte;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef void (*png_error_ptr)(png_structp, png_const_charp);

struct png_struct_def {
  char pad000[0x110];
  png_error_ptr warning_fn;   /* 0x110 */
};

extern void png_format_buffer(png_structp, png_charp, png_const_charp);
extern void png_warning(png_structp, png_const_charp);

#define PNG_MAX_ERROR_TEXT 64

static __inline void png_warning_inline(png_structp png_ptr,
    png_const_charp warning_message)
{
   int offset = 0;

   if (png_ptr != NULL)
   {
      if (*warning_message == '#')
      {
         for (offset = 1; offset < 15; offset++)
            if (warning_message[offset] == ' ')
               break;
      }
   }

   if (png_ptr != NULL && png_ptr->warning_fn != NULL)
      (*(png_ptr->warning_fn))(png_ptr, warning_message + offset);

   else
   {
      fprintf(stderr, "libpng warning: %s", warning_message + offset);
      fprintf(stderr, "\n");
   }
}

void png_chunk_warning(png_structp png_ptr, png_const_charp warning_message)
{
   char msg[18 + PNG_MAX_ERROR_TEXT];

   if (png_ptr == NULL)
      png_warning(png_ptr, warning_message);

   else
   {
      png_format_buffer(png_ptr, msg, warning_message);
      png_warning_inline(png_ptr, msg);
   }
}
}   // namespace f4m_14245fb00

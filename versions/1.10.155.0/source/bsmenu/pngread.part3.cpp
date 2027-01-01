#include "f4_common.h"


// @f4 0x14245c190
// png_read_update_info
namespace f4m_14245c1a0 {
void png_read_transform_info(void*, void*);
void png_read_start_row(void*);

void png_read_update_info_f(void* object, void* object2)
{
    if (object != 0) {
        png_read_start_row(object);
        png_read_transform_info(object, object2);
    }
}
}   // namespace f4m_14245c1a0

// @f4 0x14245c1d0
// png_start_read_image
namespace f4m_14245c1e0 {
struct Dummy
{
    int x;
};

void png_read_start_row(void*, Dummy);

void png_start_read_image_f(void* obj, Dummy d)
{
    if (obj != 0)
    {
        png_read_start_row(obj, d);
    }
}
}   // namespace f4m_14245c1e0

// @f4 0x14245cfb0
// png_create_read_struct
namespace f4m_14245cfc0 {
void png_create_read_struct_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void png_create_read_struct_f(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	png_create_read_struct_2(auiArg0, auiArg1, auiArg2, auiArg3, 0, 0, 0);
}
}   // namespace f4m_14245cfc0

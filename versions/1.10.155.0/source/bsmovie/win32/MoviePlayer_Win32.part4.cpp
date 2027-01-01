#include "f4_common.h"
#include <string.h>

// @f4 0x142485a70
// Create_texture   movieplayer_win32.cpp:176
namespace f4m_142485a80 {
// Temporary heap buffer released when it goes out of scope.
struct TempBuffer
{
	TempBuffer(uint32_t a_size, uint32_t a_alignment) { MemoryManager_AutoScrapBuffer_ctor(a_size, a_alignment); }
	~TempBuffer() { MemoryManager_AutoScrapBuffer_dtor(); }

	void MemoryManager_AutoScrapBuffer_ctor(uint32_t a_size, uint32_t a_alignment);
	void MemoryManager_AutoScrapBuffer_dtor();

	void*    data;  // 00
	uint64_t unk08; // 08
};

struct Texture;

struct Renderer
{
	Texture* BSGraphics_Renderer_CreateTextureFromBuffer(uint32_t a_width, uint32_t a_height, void* a_data, bool a_arg4, bool a_arg5,
	                       uint32_t a_mipLevels, uint32_t a_format, bool a_arg8);
};

extern Renderer BSGraphics_gRenderer;

// src: reasoned - creates a width x height texture (format 0x1C) whose pixels start zeroed.
Texture* Create_texture_f(void* a_unused, uint32_t a_bytesPerPixel, uint32_t a_width, uint32_t a_height)
{
	TempBuffer buffer(a_bytesPerPixel * a_width * a_height, 8);
	memset(buffer.data, 0, a_bytesPerPixel * a_width * a_height);
	return BSGraphics_gRenderer.BSGraphics_Renderer_CreateTextureFromBuffer(a_width, a_height, buffer.data, false, false, 2, 0x1C, false);
}
}   // namespace f4m_142485a80

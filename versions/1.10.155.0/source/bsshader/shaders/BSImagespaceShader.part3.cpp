#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8af0
// BSImagespaceShader::ReloadShaders   bsimagespaceshader.cpp:221
namespace f4m_1428c8b00 {
void BSShader_ReloadShaders();

void BSImagespaceShader_ReloadShaders(void)
{
    BSShader_ReloadShaders();
    return;
}
}   // namespace f4m_1428c8b00

// @f4 0x1428c8b00
// BSImagespaceShader::GetTechniqueName   bsimagespaceshader.cpp:235
namespace f4m_1428c8b10 {
void BSsprintf(void* buffer, uint32_t size, const char* text);

// Writes "Imagespace" into the buffer.
void BSImagespaceShader_GetTechniqueName(void* unused1, void* unused2, void* buffer, uint32_t size)
{
    BSsprintf(buffer, size, "Imagespace");
}
}   // namespace f4m_1428c8b10

// @f4 0x1428c8d80
// BSImagespaceShader::Dispatch   bsimagespaceshader.cpp:533
namespace f4m_1428c8d90 {
struct RenderView
{
	char unk00[0x0C];
	bool clearTarget;
	char unk0D[0x10 - 0x0D];
	float clearColor[4];
	char unk20[0x80 - 0x20];
	uint32_t width;
	uint32_t height;
};

struct PassObject;

struct PassObjectVtbl
{
	char unk00[0x38];
	void (*Apply)(PassObject* self, uint32_t mode);
};

struct PassObject
{
	PassObjectVtbl* vtbl;
};

struct PassHolder
{
	void* unk00;
	PassObject* pass;
};

struct RenderOwner;

struct RenderOwnerVtbl
{
	char unk00[0x68];
	void (*SetDefaultPass)(RenderOwner* self, bool useDefault);
	void (*Begin)(RenderOwner* self);
	void (*End)(RenderOwner* self);
};

struct RenderOwner
{
	RenderOwnerVtbl* vtbl;
};

struct RenderTargetSet
{
	char unk000[0x48];
	void** targets;
	char unk050[0xA4 - 0x50];
	uint32_t targetCount;
};

extern RenderView* DAT_146733330;
extern RenderView BSImagespaceShader_DefaultParam;
extern bool DAT_146541f91;
extern char BSGraphics_gRenderer;
extern char BSGraphics_gRenderTargetManager;
extern void* BSShader_pCurrentComputeShader;
extern const float DAT_142c48d60;

int ImageSpaceTexture_GetRenderTarget(void* target);
void BSGraphics_Renderer_SetClearColor(void* renderer, float r, float g, float b, float a);
void BSGraphics_Renderer_ClearColor(void* renderer);
void BSGraphics_Renderer_RestorePreviousClearColor(void* renderer);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* state, int slot, int value, int mode);
void BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget(void* state, uint32_t slot, int value);
void BSGraphics_Renderer_RunComputeShader(void* renderer, void* target, uint32_t width, uint32_t height, int mode);
void BSBatchRenderer_EndPass();

void BSImagespaceShader_Dispatch(RenderTargetSet* self, RenderView* view, void* unused, uint32_t mode, PassHolder* holder)
{
	DAT_146733330 = view ? view : &BSImagespaceShader_DefaultParam;
	int target = ImageSpaceTexture_GetRenderTarget(self->targets[0]);
	bool clear = DAT_146733330->clearTarget;
	if (target == 0 && DAT_146541f91)
	{
		clear = true;
		BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, DAT_142c48d60);
	}
	else if (DAT_146733330->clearTarget)
	{
		RenderView* current = DAT_146733330;
		BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, current->clearColor[0], current->clearColor[1], current->clearColor[2], current->clearColor[3]);
	}
	if (clear)
	{
		BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, target, 0);
		BSGraphics_Renderer_ClearColor(&BSGraphics_gRenderer);
	}
	BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);

	RenderOwner* owner = (RenderOwner*)((char*)self - 0x118);
	owner->vtbl->Begin(owner);
	PassObject* pass = holder ? holder->pass : 0;
	owner->vtbl->SetDefaultPass(owner, pass == 0);
	if (!BSShader_pCurrentComputeShader)
		return;
	for (uint32_t i = 0; i < self->targetCount; ++i)
		BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget(&BSGraphics_gRenderTargetManager, i, ImageSpaceTexture_GetRenderTarget(self->targets[i]));
	if (pass)
		pass->vtbl->Apply(pass, mode);
	BSGraphics_Renderer_RunComputeShader(&BSGraphics_gRenderer, BSShader_pCurrentComputeShader, DAT_146733330->width, DAT_146733330->height, 1);
	owner->vtbl->End(owner);
	for (uint32_t i = 0; i < self->targetCount; ++i)
		BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget(&BSGraphics_gRenderTargetManager, i, -1);
	if (clear || DAT_146733330->clearTarget != clear)
		BSGraphics_Renderer_RestorePreviousClearColor(&BSGraphics_gRenderer);
	DAT_146733330 = 0;
	BSBatchRenderer_EndPass();
}
}   // namespace f4m_1428c8d90

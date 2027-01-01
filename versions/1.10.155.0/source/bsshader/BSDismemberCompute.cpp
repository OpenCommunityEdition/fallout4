#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14283afc0
// BSDismemberCompute::InitSDM   bsdismembercompute.cpp:54
namespace f4m_14283afd0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 BSDismemberCompute_pDismemberCS;
extern char DAT_143097ad8[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSDismemberCompute_InitSDM(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = BSComputeShader_ctor(r1, DAT_143097ad8);
	v0 = r2;
	}
	BSDismemberCompute_pDismemberCS = v0;
	BSComputeShader_LoadTechniquesFromStream(v0, auiArg0);
}
}   // namespace f4m_14283afd0

// @f4 0x14283b030
// BSDismemberCompute::ReloadShaders   bsdismembercompute.cpp:40
namespace f4m_14283b040 {
extern void* BSDismemberCompute_pDismemberCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDismemberCompute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSDismemberCompute_pDismemberCS);
}
}   // namespace f4m_14283b040

// @f4 0x14283b050
// BSDismemberCompute::KillSDM   bsdismembercompute.cpp:68
namespace f4m_14283b060 {
extern void* BSDismemberCompute_pDismemberCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDismemberCompute_KillSDM()
{
    BSComputeShader_FreeComputeShaders(BSDismemberCompute_pDismemberCS);
}
}   // namespace f4m_14283b060

// @f4 0x14283b070
// BSDismemberCompute::CompileShaders   bsdismembercompute.cpp:22
namespace f4m_14283b080 {
// Does nothing (an empty override or callback).
void BSDismemberCompute_CompileShaders()
{
}
}   // namespace f4m_14283b080

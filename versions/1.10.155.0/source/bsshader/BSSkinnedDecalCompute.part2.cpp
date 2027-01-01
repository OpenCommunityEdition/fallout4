#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1428604a0
// BSSkinnedDecalCompute::InitSDM   bsskinneddecalcompute.cpp:54
namespace f4m_1428604b0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 BSSkinnedDecalCompute_pSkinnedDecalCS;
extern char DAT_1430982f0[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSSkinnedDecalCompute_InitSDM(unsigned __int64 auiArg0)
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
	unsigned __int64 r2 = BSComputeShader_ctor(r1, DAT_1430982f0);
	v0 = r2;
	}
	BSSkinnedDecalCompute_pSkinnedDecalCS = v0;
	BSComputeShader_LoadTechniquesFromStream(v0, auiArg0);
}
}   // namespace f4m_1428604b0

// @f4 0x142860510
// BSSkinnedDecalCompute::ReloadShaders   bsskinneddecalcompute.cpp:40
namespace f4m_142860520 {
extern void* BSSkinnedDecalCompute_pSkinnedDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSSkinnedDecalCompute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSSkinnedDecalCompute_pSkinnedDecalCS);
}
}   // namespace f4m_142860520

// @f4 0x142860530
// BSSkinnedDecalCompute::KillSDM   bsskinneddecalcompute.cpp:68
namespace f4m_142860540 {
extern void* BSSkinnedDecalCompute_pSkinnedDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSSkinnedDecalCompute_KillSDM()
{
    BSComputeShader_FreeComputeShaders(BSSkinnedDecalCompute_pSkinnedDecalCS);
}
}   // namespace f4m_142860540

// @f4 0x142860550
// BSSkinnedDecalCompute::CompileShaders   bsskinneddecalcompute.cpp:22
namespace f4m_142860560 {
// Does nothing (an empty override or callback).
void BSSkinnedDecalCompute_CompileShaders()
{
}
}   // namespace f4m_142860560

#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x1428602f0
// BSDFDecals_Compute::InitSDM   bsdfdecals_compute.cpp:44
namespace f4m_142860300 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 BSDFDecals_Compute_pDFDecalCS;
extern char DAT_1430982e0[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSComputeShader_ctor(unsigned __int64, void*);
void BSComputeShader_LoadTechniquesFromStream(unsigned __int64, unsigned __int64);

void BSDFDecals_Compute_InitSDM(unsigned __int64 auiArg0)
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
	unsigned __int64 r2 = BSComputeShader_ctor(r1, DAT_1430982e0);
	v0 = r2;
	}
	BSDFDecals_Compute_pDFDecalCS = v0;
	BSComputeShader_LoadTechniquesFromStream(v0, auiArg0);
}
}   // namespace f4m_142860300

// @f4 0x142860360
// BSDFDecals_Compute::ReloadShaders   bsdfdecals_compute.cpp:35
namespace f4m_142860370 {
extern void* BSDFDecals_Compute_pDFDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDFDecals_Compute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSDFDecals_Compute_pDFDecalCS);
}
}   // namespace f4m_142860370

// @f4 0x142860380
// BSDFDecals_Compute::KillSDM   bsdfdecals_compute.cpp:55
namespace f4m_142860390 {
extern void* BSDFDecals_Compute_pDFDecalCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDFDecals_Compute_KillSDM()
{
    BSComputeShader_FreeComputeShaders(BSDFDecals_Compute_pDFDecalCS);
}
}   // namespace f4m_142860390

// @f4 0x1428603a0
// BSDFDecals_Compute::CompileShaders   bsdfdecals_compute.cpp:21
namespace f4m_1428603b0 {
// Does nothing (an empty override or callback).
void BSDFDecals_Compute_CompileShaders()
{
}
}   // namespace f4m_1428603b0

// @f4 0x1428603b0
// <lambda_83ea7b8ef56500546442dda80ac2d809>::<lambda_83ea7b8ef56500546442dda80ac2d809>   bsqueuedresourcecollection.h:216
namespace f4m_1428603c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_83ea7b8e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428603c0

// @f4 0x1428603c0
// <lambda_83ea7b8ef56500546442dda80ac2d809>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428603d0 {
struct DeferredObject;
struct DeferredWorkTable;

struct WorkPool
{
    DeferredWorkTable* GetDeferredWork()
    {
        return reinterpret_cast<DeferredWorkTable*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }
};

struct WorkSubmission
{
    uint32_t key;
};

extern WorkPool* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(DeferredWorkTable* table, DeferredObject* object, uint32_t key);

bool lambda_83ea7b8e_op_call(const WorkSubmission* submission, DeferredObject* const* objectReference)
{
    DeferredObject* object = *objectReference;
    if (object)
        BSResource_Streamer_RescheduleEntry(DAT_1458d0800->GetDeferredWork(), object, submission->key);

    return false;
}
}   // namespace f4m_1428603d0

// @f4 0x142860450
// <lambda_1d13599e5ca2db04581fcb6dc847bdb5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_142860460 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1d13599e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142860460

// @f4 0x142860470
// <lambda_1d13599e5ca2db04581fcb6dc847bdb5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_142860480 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_1d13599e(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142860480

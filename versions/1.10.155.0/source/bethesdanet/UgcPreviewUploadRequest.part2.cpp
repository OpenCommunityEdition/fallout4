#include "f4_common.h"
#include <vector>
#include <string.h>

// @f4 0x14263ddb0
// ??0UgcPreviewUploadRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@1@@Z
namespace f4m_14263ddc0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_143056de8[];
extern void* DAT_143056d78[];
void bnet_UgcUploadRequest_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* bnet_UgcPreviewUploadRequest_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	bnet_UgcUploadRequest_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, DAT_143056de8, auiArg7);
	apThis->pVtable = DAT_143056d78;
	return apThis;
}
}   // namespace f4m_14263ddc0

// @f4 0x14263de30
// ??_GUgcPreviewUploadRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263de40 {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14263de30(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14263de40

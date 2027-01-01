#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142628dd0
// ??0UgcImageUploadRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2PEBE_KAEBV?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@1@@Z
namespace f4m_142628de0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_143053738[];
extern void* DAT_1430537b8[];
void bnet_UgcUploadRequest_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* bnet_UgcImageUploadRequest_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	bnet_UgcUploadRequest_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, DAT_143053738, auiArg7);
	apThis->pVtable = DAT_1430537b8;
	return apThis;
}
}   // namespace f4m_142628de0

// @f4 0x142628e50
// ??_GUgcImageUploadRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142628e60 {
void bnet_UgcUploadRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142628e50(void* apArg1, int apArg2)
{
    bnet_UgcUploadRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142628e60

// @f4 0x142628e80
// ?BuildUrl@?A0x919df7a4@bnet@@YA?AVUrl@2@PEBD@Z
namespace f4m_142628e90 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace UploadImageFile
{
// src: PDB 1.10.155 0x142628e90
Url BuildUrl(const char* mediaId)
{
    Url url("/ugc-content/upload-image");
    bnet_Url_AppendQuery(&url, "media_id", mediaId);
    return url;
}
}
}
}   // namespace f4m_142628e90

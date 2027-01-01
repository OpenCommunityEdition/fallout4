#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e65a0
// BSPlatform::BSAsyncRequestBase::BSAsyncRequestBase   bsasyncrequest.h:63
namespace f4m_1425e65b0 {
// BSPlatform::BSAsyncRequestBase's move constructor: moves the bnet operation proxy and the name, copies the rest.
// src: the class and constructor names are from the shared map; member names are reasoned.
class BSFixedString { public: BSFixedString(); BSFixedString(BSFixedString&& other); ~BSFixedString(); const char* data; };
template <class T> inline T&& move_1425e65b0(T& v) { return static_cast<T&&>(v); }
namespace bnet {
class AsyncOperationProxy_FUN_1425ada40 {
public:
    AsyncOperationProxy_FUN_1425ada40(AsyncOperationProxy_FUN_1425ada40&& other);
    ~AsyncOperationProxy_FUN_1425ada40();
    void* observer[3];
    void* operation;
};
typedef AsyncOperationProxy_FUN_1425ada40 AsyncOperationProxy;
}
namespace BSPlatform {
class BSAsyncRequestBase {
public:
    BSAsyncRequestBase(BSAsyncRequestBase&& other);
    virtual ~BSAsyncRequestBase();
protected:
    bnet::AsyncOperationProxy operation;
    __int64 startTime;
    BSFixedString name;
    int state;
};
BSAsyncRequestBase::BSAsyncRequestBase(BSAsyncRequestBase&& other)
    : operation(move_1425e65b0(other.operation)), startTime(other.startTime), name(move_1425e65b0(other.name)),
      state(other.state)
{
}
}
}   // namespace f4m_1425e65b0

// @f4 0x1425e66c0
// BSPlatform::BSUploadRequest::~BSUploadRequest
namespace f4m_1425e66d0 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
	char pad68[0x8];
	unsigned __int64 u70;
};

class Type1_60
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor(Object*);

void BSPlatform_BSUploadRequest_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u70;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	Type1_60* v1 = apThis->p60;
	if (v1)
	{
	v1->V0(1);
	}
	BSPlatform_BSAsyncRequest_dtor(apThis);
}
}   // namespace f4m_1425e66d0

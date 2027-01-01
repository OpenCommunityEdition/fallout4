#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d48970
// `anonymous namespace'::VMInitThread::~VMInitThread
namespace f4m_140d48980 {
extern "C" {
    void* imp_CloseHandle[];
    void BSThread_dtor(void* self);
}

struct HandleContainer {
    uint8_t unk00[0x50];
    void* handle;
};

void VMInitThread_dtor(HandleContainer* self) {
    void* handle = self->handle;
    typedef int32_t (__stdcall *CloseHandleFunc)(void*);
    CloseHandleFunc CloseHandle = (CloseHandleFunc)imp_CloseHandle[0];
    
    CloseHandle(handle);
    BSThread_dtor(self);
}
}   // namespace f4m_140d48980

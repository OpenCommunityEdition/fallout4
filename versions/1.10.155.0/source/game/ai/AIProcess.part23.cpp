#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140e33e10
// BGSVisitProceduresProcess::`scalar deleting destructor'
namespace f4m_140e33e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresProcess@@)
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresProcess() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresProcess's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresProcess::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresProcess::~BGSVisitProceduresProcess();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e33e20

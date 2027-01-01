#include "bscore/bsassert.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsscript/bsscriptinternalvdesctable.h"

#undef BS_FILE
#define BS_FILE "BSScriptInternalVDescTable.cpp"

namespace BSScript { namespace Internal { namespace {

unsigned short CheckedConvert32(unsigned int auiValue) {
    BSASSERT(31, auiValue <= 0xFFFF, "Value out of 16-bit range");
    return static_cast<unsigned short>(auiValue);
}

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

VDescTable::VDescTable() : pEntries(0), usParamCount(0), usTotalEntries(0) {}

VDescTable::~VDescTable() {
    RemoveTable();
}

void VDescTable::Adopt(VDescTable &arDescTable) {
    RemoveTable();
    pEntries = arDescTable.pEntries;
    usParamCount = arDescTable.usParamCount;
    usTotalEntries = arDescTable.usTotalEntries;
    arDescTable.pEntries = 0;
    arDescTable.usParamCount = 0;
    arDescTable.usTotalEntries = 0;
}

StackIndexMap::Slot::Slot() : uiIndex(0x1FFFF) {}

StackIndexMap::Slot::~Slot() {}

StackIndexMap::StackIndexMap() : pkSlots(0), uiSize(0) {}

StackIndexMap::~StackIndexMap() {
    if (pkSlots)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pkSlots);
}

}}  // namespace BSScript::Internal

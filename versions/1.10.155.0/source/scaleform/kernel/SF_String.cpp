#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/memoryheap.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace Alg { unsigned char UpperBit(unsigned __int64); } }
namespace Scaleform { int SFstricmp(const char *, const char *); }
namespace Scaleform { namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char **); } }

namespace Scaleform {

unsigned long String::GetNextChar(const char **apString) const {
    unsigned long ulDecodeNextChar_Advance0 = UTF8Util::DecodeNextChar_Advance0(apString);
    if (ulDecodeNextChar_Advance0 == 0) {
        --*apString;
        return 0;
    }
    return ulDecodeNextChar_Advance0;
}

int String::CompareNoCase(const char *apString, const char *apString2) {
    return SFstricmp(apString, apString2);
}

StringBuffer::StringBuffer(MemoryHeap *apMemoryHeap) : pData(0), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false),
                           pHeap(apMemoryHeap) {}

StringBuffer::StringBuffer(unsigned __int64 aiValue, MemoryHeap *apMemoryHeap) : pData(0), Size(0), BufferSize(0), GrowSize(512),
                           LengthIsSize(false), pHeap(apMemoryHeap) {
    if (aiValue <= 16) {
        GrowSize = 16;
    } else {
        unsigned char ucUpperBit = Alg::UpperBit(static_cast<unsigned int>(aiValue) - 1);
        GrowSize = 1 << ucUpperBit == aiValue ? aiValue : 1 << ucUpperBit;
    }
}

StringBuffer::StringBuffer(const char *apString, unsigned __int64 aiValue, MemoryHeap *apMemoryHeap) : pData(0), Size(0), BufferSize(0),
                           GrowSize(512), LengthIsSize(false), pHeap(apMemoryHeap) {
    AppendString(apString, aiValue);
}

StringBuffer::StringBuffer(const StringBuffer &arStringBuffer, MemoryHeap *apMemoryHeap) : pData(0), Size(0), BufferSize(0), GrowSize(512),
                           LengthIsSize(false), pHeap(apMemoryHeap) {
    AppendString(arStringBuffer.pData ? arStringBuffer.pData : "", arStringBuffer.Size);
    LengthIsSize = arStringBuffer.LengthIsSize;
}

StringBuffer::~StringBuffer() {
    if (pData)
        Memory::pGlobalHeap->Free(pData);
}

void StringBuffer::SetGrowSize(unsigned __int64 aiValue) {
    if (aiValue <= 16) {
        GrowSize = 16;
    } else {
        unsigned char ucUpperBit = Alg::UpperBit(static_cast<unsigned int>(aiValue) - 1);
        GrowSize = 1 << ucUpperBit == aiValue ? aiValue : 1 << ucUpperBit;
    }
}

void StringBuffer::Clear() {
    Resize(0);
}

void StringBuffer::operator=(const StringBuffer &arStringBuffer) {
    pHeap = arStringBuffer.pHeap;
    GrowSize = arStringBuffer.GrowSize;
    Resize(arStringBuffer.Size);
    memcpy(pData, arStringBuffer.pData ? arStringBuffer.pData : "", arStringBuffer.Size);
    LengthIsSize = arStringBuffer.LengthIsSize;
}

}  // namespace Scaleform

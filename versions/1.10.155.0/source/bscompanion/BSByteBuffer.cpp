#include <functional>
#include <string.h>
#include <xtr1common>
#include "bscompanion/bsbytebuffer.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"

const BSFixedString BSByteBuffer::DEFAULT_NAME("unnamed");

BSByteBuffer::BSByteBuffer(unsigned __int64 aCapacity, float aExpansionFactor, const BSFixedString &arName) : Name(arName),
    ExpansionFactor(aExpansionFactor) {
    unsigned char *mem = new unsigned char[aCapacity];
    Capacity = aCapacity;
    Offset = 0;
    pData = mem;
}

BSByteBuffer::~BSByteBuffer() {
    unsigned char *block = pData;
    delete[] block;
}

bool BSByteBuffer::Write(std::function<void __cdecl(unsigned char *, unsigned __int64, unsigned __int64 &)> aSource,
    unsigned __int64 aSize) {
    HandleExpansion(aSize);
    unsigned __int64 readCount;
    unsigned __int64 totalReadCount;
    for (totalReadCount = 0; totalReadCount < aSize; totalReadCount += readCount) {
        unsigned __int64 remaining = aSize - totalReadCount;
        unsigned char *destination = &pData[Offset];
        (*reinterpret_cast<std::_Func_class<void, unsigned char *, unsigned __int64, unsigned __int64 &, std::_Nil, std::_Nil,
            std::_Nil, std::_Nil> *>(&aSource))(destination, remaining, readCount);
        if (!readCount)
            break;
        Offset += readCount;
    }
    return totalReadCount >= aSize;
}

void BSByteBuffer::Write(const void *apSource, unsigned __int64 aSize) {
    HandleExpansion(aSize);
    int iValue = memcpy_s(&pData[Offset], Capacity - Offset, apSource, aSize);
    Offset += aSize;
}

void BSByteBuffer::Clear() {
    Offset = 0;
}

void BSByteBuffer::CopyDataTo(unsigned char *aBuffer, unsigned __int64 aSize) const {
    BSmemcpy(aBuffer, aSize, pData, BSMIN(aSize, Offset));
}

void BSByteBuffer::ExpandBy(unsigned __int64 aAmount) {
    unsigned __int64 newCapacity = Capacity + aAmount;
    unsigned char *pnewData = new unsigned char[newCapacity];
    BSmemcpy(pnewData, newCapacity, pData, Capacity);
    delete[] pData;
    pData = pnewData;
    Capacity = newCapacity;
    BSCoreMessage::Warning("ByteBuffer '%s' was expanded, consider increasing it's initial capacity for better performance.",
        Name.QString());
}

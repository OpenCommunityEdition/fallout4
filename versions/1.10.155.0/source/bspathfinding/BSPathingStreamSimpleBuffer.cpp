#include "bscore/bsassert.h"
#include "bscore/win32/bsstring_win32.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamsimplebuffer.h"
#include "bspathfinding/imovementselectidle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "BSPathingStreamSimpleBuffer.cpp"

bool BSPathingStreamRead::DoReadPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) { return false; }

bool BSPathingStreamRead::DoReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) { return false; }

bool BSPathingStreamRead::DoReadPlayIdleResult(BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) { return false; }

bool BSPathingStreamWrite::DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) { return false; }

bool BSPathingStreamWrite::DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) { return false; }

bool BSPathingStreamWrite::DoWritePlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) { return false; }

unsigned int BSPathingStreamSimpleBufferRead::GetType() const { return GetClassType(); }

namespace {

// Takes a value from the buffer, if all of it is there.
template <class T>
bool ReadFromBuffer(const char *pBuffer, const char *&rpPointer, unsigned int auiBufferSize, T &arOutVal) {
    bool bret = rpPointer <= pBuffer - sizeof(T) + auiBufferSize;
    if (bret) {
        arOutVal = *reinterpret_cast<const T *>(rpPointer);
        rpPointer += sizeof(T);
    }
    return bret;
}

template <class T>
bool WriteToBuffer(char *pBuffer, char *&rpPointer, unsigned int auiBufferSize, T aVal) {
    bool bret = rpPointer <= pBuffer - sizeof(T) + auiBufferSize;
    if (bret) {
        *reinterpret_cast<T *>(rpPointer) = aVal;
        rpPointer += sizeof(T);
    }
    return bret;
}

}  // namespace

bool BSPathingStreamSimpleBufferRead::DoRead(bool &arRetBool) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetBool); }

bool BSPathingStreamSimpleBufferRead::DoRead(char &arRetChar) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetChar); }

bool BSPathingStreamSimpleBufferRead::DoRead(unsigned char &arRetByte) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetByte); }

bool BSPathingStreamSimpleBufferRead::DoRead(short &arRetShort) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetShort); }

bool BSPathingStreamSimpleBufferRead::DoRead(unsigned short &arRetWord) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetWord); }

bool BSPathingStreamSimpleBufferRead::DoRead(int &arRetInt) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetInt); }

bool BSPathingStreamSimpleBufferRead::DoRead(unsigned int &arRetUInt) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetUInt); }

bool BSPathingStreamSimpleBufferRead::DoRead(__int64 &arRetInt64) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetInt64); }

bool BSPathingStreamSimpleBufferRead::DoRead(unsigned __int64 &arRetUInt64) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetUInt64); }

bool BSPathingStreamSimpleBufferRead::DoRead(float &arRetFloat) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetFloat); }

bool BSPathingStreamSimpleBufferRead::DoReadNumericID(unsigned int &arRetID) { return ReadFromBuffer(pBuffer, pPointer, uiBufferSize, arRetID); }

bool BSPathingStreamSimpleBufferRead::DoReadNumericID(unsigned int &arRetID, bool &arRetFlag) { return DoReadNumericID(arRetID); }

bool BSPathingStreamSimpleBufferRead::DoRead(BSFixedString &arRetText) {
    bool bret = pPointer < pBuffer + uiBufferSize - sizeof(unsigned int);
    if (bret) {
        // The length comes first, with the 0 at the end.
        unsigned int uilength = *reinterpret_cast<const unsigned int *>(pPointer);
        pPointer += sizeof(unsigned int);
        bret = pPointer < pBuffer + uiBufferSize - uilength;
        if (bret) {
            arRetText = BSFixedString(pPointer);
            pPointer += uilength;
        }
    }
    return bret;
}

unsigned int BSPathingStreamSimpleBufferRead::GetStaticDataVersionNumber() const {
    BSASSERT(239, false, "This stream type doesn't return a static version number");
    return 0;
}

unsigned int BSPathingStreamSimpleBufferRead::GetDynamicDataVersionNumber() const {
    BSASSERT(248, false, "This stream type doesn't return a dynamic version number");
    return 0;
}

unsigned int BSPathingStreamSimpleBufferWrite::GetType() const { return GetClassType(); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(bool aBool) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aBool); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(char aChar) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aChar); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(unsigned char aByte) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aByte); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(short aShort) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aShort); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(unsigned short aWord) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aWord); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(int aInt) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aInt); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(unsigned int aUInt) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aUInt); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(__int64 aInt64) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aInt64); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(unsigned __int64 aUInt64) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aUInt64); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(float aFloat) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aFloat); }

bool BSPathingStreamSimpleBufferWrite::DoWriteNumericID(unsigned int aID) { return WriteToBuffer(pBuffer, pPointer, uiBufferSize, aID); }

bool BSPathingStreamSimpleBufferWrite::DoWrite(const BSFixedString &arText) {
    unsigned int uilength = arText.QLength() + 1;
    bool bret = pPointer < pBuffer + uiBufferSize - uilength - sizeof(unsigned int);
    if (bret) {
        *reinterpret_cast<unsigned int *>(pPointer) = uilength;
        pPointer += sizeof(unsigned int);
        BSstrcpy(pPointer, uilength, arText);
        pPointer += uilength;
    }
    return bret;
}

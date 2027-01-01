#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/memoryheap.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_std.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_utf8util.h"

namespace Scaleform { namespace Alg { unsigned char UpperBit(unsigned __int64); } }
namespace Scaleform { int SFstricmp(const char *, const char *); }
namespace Scaleform { namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char **); } }

namespace Scaleform {

String::String() {
    pData = &NullData;
    pData->AddRef();
}

String::String(const char *pdata) {
    UPInt size = pdata ? strlen(pdata) : 0;
    pData = AllocDataCopy1(Memory::GetGlobalHeap(), size, 0, pdata, size);
}

String::String(const char *pdata1, const char *pdata2, const char *pdata3) {
    UPInt size1 = pdata1 ? strlen(pdata1) : 0;
    UPInt size2 = pdata2 ? strlen(pdata2) : 0;
    UPInt size3 = pdata3 ? strlen(pdata3) : 0;

    DataDesc *pdesc = AllocDataCopy2(Memory::GetGlobalHeap(), size1 + size2 + size3, 0, pdata1, size1, pdata2, size2);
    memcpy(pdesc->Data + size1 + size2, pdata3, size3);
    pData = pdesc;
}

String::String(const char *pdata, UPInt size) {
    pData = AllocDataCopy1(Memory::GetGlobalHeap(), size, 0, pdata, size);
}

String::String(const InitStruct &src, UPInt size) {
    pData = AllocData(Memory::GetGlobalHeap(), size, 0);
    src.InitString(GetData()->Data, size);
}

String::String(const String &src) {
    DataDesc *pdata = src.GetData();

    // Data of the global heap can be shared.
    if (src.GetHeap() == Memory::GetGlobalHeap()) {
        pData = pdata;
        pData->AddRef();
    } else {
        UPInt size = pdata->GetSize();
        pData = AllocDataCopy1(Memory::GetGlobalHeap(), size, pdata->GetLengthFlag(), pdata->Data, size);
    }
}

String::String(const StringDataPtr src) {
    pData = AllocDataCopy1(Memory::GetGlobalHeap(), src.GetSize(), 0, src.ToCStr(), src.GetSize());
}

String::String(const StringBuffer &src) {
    pData = AllocDataCopy1(Memory::GetGlobalHeap(), src.GetSize(), 0, src.ToCStr(), src.GetSize());
}

String::String(const wchar_t *data) {
    pData = &NullData;
    pData->AddRef();
    if (data)
        *this = data;
}

String::DataDesc *String::AllocData(MemoryHeap *pheap, UPInt size, UPInt lengthIsSize) {
    DataDesc *pdesc;
    if (size == 0) {
        pdesc = &NullData;
        pdesc->AddRef();
        return pdesc;
    }

    pdesc = (DataDesc *)pheap->Alloc(sizeof(DataDesc) + size);
    pdesc->Data[size] = 0;
    pdesc->RefCount = 1;
    pdesc->Size = size | lengthIsSize;
    return pdesc;
}

String::DataDesc *String::AllocDataCopy1(MemoryHeap *pheap, UPInt size, UPInt lengthIsSize, const char *pdata, UPInt copySize) {
    DataDesc *pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata, copySize);
    return pdesc;
}

String::DataDesc *String::AllocDataCopy2(MemoryHeap *pheap, UPInt size, UPInt lengthIsSize, const char *pdata1, UPInt copySize1,
    const char *pdata2, UPInt copySize2) {
    DataDesc *pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata1, copySize1);
    memcpy(pdesc->Data + copySize1, pdata2, copySize2);
    return pdesc;
}

MemoryHeap *String::GetHeap() const {
    MemoryHeap *pheap = NULL;
    switch (GetHeapType()) {
    case HT_Global:
        pheap = Memory::GetGlobalHeap();
        break;
    case HT_Local:
        pheap = Memory::GetHeapByAddress(this);
        break;
    case HT_Dynamic:
        pheap = ((const StringDH *)this)->GetHeap();
        break;
    }
    return pheap;
}

UPInt String::GetLength() const {
    DataDesc *pdata = GetData();
    UPInt size = pdata->GetSize();

    if (pdata->LengthIsSize())
        return size;

    UPInt length = (UPInt)UTF8Util::GetLength(pdata->Data, (SPInt)size);
    if (length == size)
        pdata->Size |= pdata->GetLengthFlagBit();
    return length;
}

UInt32 String::GetCharAt(UPInt index) const {
    DataDesc *pdata = GetData();
    const char *buf = pdata->Data;

    if (pdata->LengthIsSize()) {
        buf += index;
        return UTF8Util::DecodeNextChar_Advance0(&buf);
    }
    return UTF8Util::GetCharAt(index, buf, pdata->GetSize());
}

UInt32 String::GetFirstCharAt(UPInt index, const char **offset) const {
    DataDesc *pdata = GetData();
    const char *buf = pdata->Data;
    const char *end = buf + pdata->GetSize();
    UInt32 c;

    do {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
        --index;
        if (buf >= end)
            return c;
    } while ((SPInt)index >= 0);

    *offset = buf;
    return c;
}

unsigned long String::GetNextChar(const char **apString) const {
    unsigned long ulDecodeNextChar_Advance0 = UTF8Util::DecodeNextChar_Advance0(apString);
    if (ulDecodeNextChar_Advance0 == 0) {
        --*apString;
        return 0;
    }
    return ulDecodeNextChar_Advance0;
}

void String::AppendChar(UInt32 ch) {
    DataDesc *pdata = GetData();
    UPInt size = pdata->GetSize();
    char buff[8];
    SPInt encodeSize = 0;

    UTF8Util::EncodeChar(buff, &encodeSize, ch);

    SetData(AllocDataCopy2(GetHeap(), size + (UPInt)encodeSize, 0, pdata->Data, size, buff, (UPInt)encodeSize));
    pdata->Release();
}

void String::AppendString(const wchar_t *pstr, SPInt len) {
    if (!pstr)
        return;

    DataDesc *pdata = GetData();
    UPInt oldSize = pdata->GetSize();
    UPInt encodeSize = (UPInt)UTF8Util::GetEncodeStringSize(pstr, len);

    DataDesc *pnewData = AllocDataCopy1(GetHeap(), oldSize + encodeSize, 0, pdata->Data, oldSize);
    UTF8Util::EncodeString(pnewData->Data + oldSize, pstr, len);

    SetData(pnewData);
    pdata->Release();
}

void String::AppendString(const char *putf8str, SPInt utf8StrSz) {
    if (!putf8str || !utf8StrSz)
        return;
    if (utf8StrSz == -1)
        utf8StrSz = (SPInt)strlen(putf8str);

    DataDesc *pdata = GetData();
    UPInt oldSize = pdata->GetSize();

    SetData(AllocDataCopy2(GetHeap(), oldSize + (UPInt)utf8StrSz, 0, pdata->Data, oldSize, putf8str, (UPInt)utf8StrSz));
    pdata->Release();
}

void String::AssignString(const InitStruct &src, UPInt size) {
    DataDesc *poldData = GetData();
    DataDesc *pnewData = AllocData(GetHeap(), size, 0);
    src.InitString(pnewData->Data, size);
    SetData(pnewData);
    poldData->Release();
}

void String::AssignString(const char *putf8str, UPInt size) {
    DataDesc *poldData = GetData();
    SetData(AllocDataCopy1(GetHeap(), size, 0, putf8str, size));
    poldData->Release();
}

void String::operator=(const char *pstr) {
    AssignString(pstr, pstr ? strlen(pstr) : 0);
}

void String::operator=(const wchar_t *pwstr) {
    DataDesc *poldData = GetData();
    UPInt size = pwstr ? (UPInt)UTF8Util::GetEncodeStringSize(pwstr) : 0;

    DataDesc *pnewData = AllocData(GetHeap(), size, 0);
    UTF8Util::EncodeString(pnewData->Data, pwstr);
    SetData(pnewData);
    poldData->Release();
}

void String::operator=(const String &src) {
    MemoryHeap *pheap = GetHeap();
    DataDesc *psdata = src.GetData();
    DataDesc *pdata = GetData();

    if (pheap == src.GetHeap()) {
        SetData(psdata);
        psdata->AddRef();
    } else {
        SetData(AllocDataCopy1(pheap, psdata->GetSize(), psdata->GetLengthFlag(), psdata->Data, psdata->GetSize()));
    }

    pdata->Release();
}

void String::operator=(const StringBuffer &src) {
    DataDesc *polddata = GetData();
    SetData(AllocDataCopy1(GetHeap(), src.GetSize(), 0, src.ToCStr(), src.GetSize()));
    polddata->Release();
}

void String::operator+=(const String &src) {
    DataDesc *pourData = GetData();
    DataDesc *psrcData = src.GetData();
    UPInt ourSize = pourData->GetSize();
    UPInt srcSize = psrcData->GetSize();
    UPInt lflag = pourData->GetLengthFlag() & psrcData->GetLengthFlag();

    SetData(AllocDataCopy2(GetHeap(), ourSize + srcSize, lflag, pourData->Data, ourSize, psrcData->Data, srcSize));
    pourData->Release();
}

String String::operator+(const char *str) const {
    String tmp1(*this);
    tmp1 += (str ? str : "");
    return tmp1;
}

String String::operator+(const String &src) const {
    String tmp1(*this);
    tmp1 += src;
    return tmp1;
}

void String::Remove(UPInt posAt, SPInt removeLength) {
    DataDesc *pdata = GetData();
    UPInt oldSize = pdata->GetSize();
    UPInt length = GetLength();

    if (posAt >= length)
        return;
    if (posAt + removeLength > length)
        removeLength = length - posAt;

    UPInt bytePos = (UPInt)UTF8Util::GetByteIndex(posAt, pdata->Data, oldSize);
    UPInt removeSize = (UPInt)UTF8Util::GetByteIndex(removeLength, pdata->Data + bytePos, oldSize - bytePos);

    SetData(AllocDataCopy2(GetHeap(), oldSize - removeSize, pdata->GetLengthFlag(), pdata->Data, bytePos,
        pData->Data + bytePos + removeSize, oldSize - bytePos - removeSize));
    pdata->Release();
}

String String::Substring(UPInt start, UPInt end) const {
    if (start >= GetLength() || start >= end)
        return String();

    DataDesc *pdata = GetData();

    // With one byte for each character the positions are offsets.
    if (pdata->LengthIsSize())
        return String(pdata->Data + start, end - start);

    SPInt byteStart = UTF8Util::GetByteIndex(start, pdata->Data, pdata->GetSize());
    SPInt byteSize = UTF8Util::GetByteIndex(end - start, pdata->Data + byteStart, pdata->GetSize() - byteStart);
    return String(pdata->Data + byteStart, (UPInt)byteSize);
}

void String::Clear() {
    NullData.AddRef();
    GetData()->Release();
    SetData(&NullData);
}

String String::ToUpper() const {
    UInt32 c;
    const char *psource = GetData()->Data;
    const char *pend = psource + GetData()->GetSize();
    String str;
    SPInt bufferOffset = 0;
    char buffer[512];

    while (psource < pend) {
        do {
            c = UTF8Util::DecodeNextChar_Advance0(&psource);
            UTF8Util::EncodeChar(buffer, &bufferOffset, SFtowupper(wchar_t(c)));
        } while (psource < pend && bufferOffset < SPInt(sizeof(buffer) - 8));

        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

String String::ToLower() const {
    UInt32 c;
    const char *psource = GetData()->Data;
    const char *pend = psource + GetData()->GetSize();
    String str;
    SPInt bufferOffset = 0;
    char buffer[512];

    while (psource < pend) {
        do {
            c = UTF8Util::DecodeNextChar_Advance0(&psource);
            UTF8Util::EncodeChar(buffer, &bufferOffset, SFtowlower(wchar_t(c)));
        } while (psource < pend && bufferOffset < SPInt(sizeof(buffer) - 8));

        str.AppendString(buffer, bufferOffset);
        bufferOffset = 0;
    }
    return str;
}

String &String::Insert(const char *substr, UPInt posAt, SPInt strSize) {
    DataDesc *poldData = GetData();
    UPInt oldSize = poldData->GetSize();
    UPInt insertSize = (strSize < 0) ? strlen(substr) : (UPInt)strSize;
    UPInt byteIndex = poldData->LengthIsSize() ? posAt : (UPInt)UTF8Util::GetByteIndex(posAt, poldData->Data, oldSize);

    DataDesc *pnewData = AllocDataCopy2(GetHeap(), oldSize + insertSize, 0, poldData->Data, byteIndex, substr, insertSize);
    memcpy(pnewData->Data + byteIndex + insertSize, poldData->Data + byteIndex, oldSize - byteIndex);
    SetData(pnewData);
    poldData->Release();
    return *this;
}

UPInt String::InsertCharAt(UInt32 c, UPInt posAt) {
    char buf[8];
    SPInt len = 0;
    UTF8Util::EncodeChar(buf, &len, c);
    buf[(UPInt)len] = 0;

    Insert(buf, posAt, len);
    return (UPInt)len;
}

int String::CompareNoCase(const char *apString, const char *apString2) {
    return SFstricmp(apString, apString2);
}

int String::CompareNoCase(const char *a, const char *b, SPInt len) {
    if (len) {
        SPInt f, l;
        SPInt slen = len;
        const char *s = b;
        do {
            f = (SPInt)SFtolower((int)(*(a++)));
            l = (SPInt)SFtolower((int)(*(b++)));
        } while (--len && f && f == l && *b != 0);

        if (f == l && (len != 0 || *b != 0)) {
            f = (SPInt)slen;
            l = (SPInt)strlen(s);
            return int(f - l);
        }
        return int(f - l);
    }
    return (0 - (int)strlen(b));
}

UPInt String::BernsteinHashFunction(const void *pdataIn, UPInt size, UPInt seed) {
    const UByte *pdata = (const UByte *)pdataIn;
    UPInt h = seed;
    while (size > 0) {
        size--;
        h = ((h << 5) + h) ^ (UPInt)pdata[size];
    }
    return h;
}

UPInt String::BernsteinHashFunctionCIS(const void *pdataIn, UPInt size, UPInt seed) {
    const UByte *pdata = (const UByte *)pdataIn;
    UPInt h = seed;
    while (size > 0) {
        size--;
        h = ((h << 5) + h) ^ SFtolower(pdata[size]);
    }
    return h;
}

void String::EscapeSpecialHTML(const char *psrc, UPInt length, String *pescapedStr) {
    StringBuffer buf(Memory::GetGlobalHeap());
    const char *pend = psrc + length;

    for (UInt32 ch = UTF8Util::DecodeNextChar_Advance0(&psrc); psrc < pend; ch = UTF8Util::DecodeNextChar_Advance0(&psrc)) {
        if (ch == '<')
            buf.AppendString("&lt;", 4);
        else if (ch == '>')
            buf.AppendString("&gt;", 4);
        else if (ch == '\"')
            buf.AppendString("&quot;", 6);
        else if (ch == '\'')
            buf.AppendString("&apos;", 6);
        else if (ch == '&')
            buf.AppendString("&amp;", 5);
        else
            buf.AppendChar(ch);
    }
    *pescapedStr = buf;
}

StringLH::StringLH() : String(NoConstructor()) {
    NullData.AddRef();
    SetDataLcl(&NullData);
}

StringLH::StringLH(const char *pdata) : String(NoConstructor()) {
    UPInt size = pdata ? strlen(pdata) : 0;
    SetDataLcl(AllocDataCopy1(Memory::GetHeapByAddress(this), size, 0, pdata, size));
}

StringLH::StringLH(const char *pdata, UPInt size) : String(NoConstructor()) {
    SetDataLcl(AllocDataCopy1(Memory::GetHeapByAddress(this), size, 0, pdata, size));
}

StringLH::StringLH(const InitStruct &src, UPInt size) : String(NoConstructor()) {
    SetDataLcl(AllocData(Memory::GetHeapByAddress(this), size, 0));
    src.InitString(GetData()->Data, size);
}

void StringLH::CopyConstructHelper(const String &src) {
    DataDesc *pdata = src.GetData();
    MemoryHeap *pheap = Memory::GetHeapByAddress(this);

    if (src.GetHeap() == pheap) {
        pdata->AddRef();
        SetDataLcl(pdata);
    } else {
        UPInt size = pdata->GetSize();
        SetDataLcl(AllocDataCopy1(pheap, size, pdata->GetLengthFlag(), pdata->Data, size));
    }
}

StringLH::StringLH(const wchar_t *pdata) {
    if (pdata)
        *this = pdata;
}

StringDH::StringDH(MemoryHeap *pheap) : String(NoConstructor()) {
    pHeap = pheap;
    NullData.AddRef();
    SetDataLcl(&NullData);
}

StringDH::StringDH(MemoryHeap *pheap, const char *pdata) : String(NoConstructor()) {
    UPInt size = pdata ? strlen(pdata) : 0;
    pHeap = pheap;
    SetDataLcl(AllocDataCopy1(pheap, size, 0, pdata, size));
}

StringDH::StringDH(MemoryHeap *pheap, const char *pdata1, const char *pdata2, const char *pdata3) {
    UPInt size1 = pdata1 ? strlen(pdata1) : 0;
    UPInt size2 = pdata2 ? strlen(pdata2) : 0;
    UPInt size3 = pdata3 ? strlen(pdata3) : 0;

    DataDesc *pdesc = AllocDataCopy2(pheap, size1 + size2 + size3, 0, pdata1, size1, pdata2, size2);
    memcpy(pdesc->Data + size1 + size2, pdata3, size3);
    pHeap = pheap;
    SetDataLcl(pdesc);
}

StringDH::StringDH(MemoryHeap *pheap, const char *pdata, UPInt size) : String(NoConstructor()) {
    pHeap = pheap;
    SetDataLcl(AllocDataCopy1(pheap, size, 0, pdata, size));
}

StringDH::StringDH(MemoryHeap *pheap, const InitStruct &src, UPInt size) : String(NoConstructor()) {
    pHeap = pheap;
    SetDataLcl(AllocData(pheap, size, 0));
    src.InitString(GetData()->Data, size);
}

void StringDH::CopyConstructHelper(const String &src, MemoryHeap *pheap) {
    DataDesc *pdata = src.GetData();
    MemoryHeap *psrcHeap = src.GetHeap();

    if (!pheap)
        pheap = psrcHeap;
    pHeap = pheap;

    if (psrcHeap == pheap) {
        pdata->AddRef();
        SetDataLcl(pdata);
    } else {
        UPInt size = pdata->GetSize();
        SetDataLcl(AllocDataCopy1(pheap, size, pdata->GetLengthFlag(), pdata->Data, size));
    }
}

StringDH::StringDH(MemoryHeap *pheap, const wchar_t *pdata) {
    pHeap = pheap;
    if (pdata)
        *this = pdata;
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

StringBuffer::StringBuffer(const char *data, MemoryHeap *pheap)
    : pData(NULL), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false), pHeap(pheap) {
    *this = data;
}

StringBuffer::StringBuffer(const char *apString, unsigned __int64 aiValue, MemoryHeap *apMemoryHeap) : pData(0), Size(0), BufferSize(0),
                           GrowSize(512), LengthIsSize(false), pHeap(apMemoryHeap) {
    AppendString(apString, aiValue);
}

StringBuffer::StringBuffer(const String &src, MemoryHeap *pheap)
    : pData(NULL), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false), pHeap(pheap) {
    AppendString(src.ToCStr(), src.GetSize());
}

StringBuffer::StringBuffer(const StringBuffer &arStringBuffer, MemoryHeap *apMemoryHeap) : pData(0), Size(0), BufferSize(0), GrowSize(512),
                           LengthIsSize(false), pHeap(apMemoryHeap) {
    AppendString(arStringBuffer.pData ? arStringBuffer.pData : "", arStringBuffer.Size);
    LengthIsSize = arStringBuffer.LengthIsSize;
}

StringBuffer::StringBuffer(const wchar_t *data, MemoryHeap *pheap)
    : pData(NULL), Size(0), BufferSize(0), GrowSize(512), LengthIsSize(false), pHeap(pheap) {
    *this = data;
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

UPInt StringBuffer::GetLength() const {
    if (LengthIsSize)
        return Size;

    UPInt length = (UPInt)UTF8Util::GetLength(pData, (SPInt)Size);
    if (length == Size)
        const_cast<StringBuffer *>(this)->LengthIsSize = true;
    return length;
}

void StringBuffer::Reserve(UPInt _size) {
    if (_size >= BufferSize) {
        BufferSize = (_size + GrowSize) & ~(GrowSize - 1);
        if (!pData)
            pData = (char *)pHeap->Alloc(BufferSize);
        else
            pData = (char *)Memory::Realloc(pData, BufferSize);
    }
}

void StringBuffer::Resize(UPInt _size) {
    Reserve(_size);
    LengthIsSize = false;
    Size = _size;
    if (pData)
        pData[Size] = 0;
}

void StringBuffer::Clear() {
    Resize(0);
}

void StringBuffer::AppendChar(UInt32 ch) {
    char buff[8];
    UPInt origSize = GetSize();
    SPInt srcSize = 0;

    UTF8Util::EncodeChar(buff, &srcSize, ch);

    UPInt size = origSize + srcSize;
    Resize(size);
    memcpy(pData + origSize, buff, srcSize);
}

void StringBuffer::AppendString(const wchar_t *pstr, SPInt len) {
    if (!pstr)
        return;

    SPInt srcSize = UTF8Util::GetEncodeStringSize(pstr, len);
    UPInt origSize = GetSize();
    Resize(origSize + srcSize);
    UTF8Util::EncodeString(pData + origSize, pstr, len);
}

void StringBuffer::AppendString(const char *putf8str, SPInt utf8StrSz) {
    if (!putf8str || !utf8StrSz)
        return;
    if (utf8StrSz == -1)
        utf8StrSz = (SPInt)strlen(putf8str);

    UPInt origSize = GetSize();
    Resize(origSize + utf8StrSz);
    memcpy(pData + origSize, putf8str, utf8StrSz);
}

void StringBuffer::operator=(const char *pstr) {
    pstr = pstr ? pstr : "";
    UPInt size = strlen(pstr);
    Resize(size);
    memcpy(pData, pstr, size);
}

void StringBuffer::operator=(const wchar_t *pstr) {
    pstr = pstr ? pstr : L"";
    UPInt size = (UPInt)UTF8Util::GetEncodeStringSize(pstr);
    Resize(size);
    UTF8Util::EncodeString(pData, pstr);
}

void StringBuffer::operator=(const String &src) {
    Resize(src.GetSize());
    memcpy(pData, src.ToCStr(), src.GetSize());
}

void StringBuffer::operator=(const StringBuffer &arStringBuffer) {
    pHeap = arStringBuffer.pHeap;
    GrowSize = arStringBuffer.GrowSize;
    Resize(arStringBuffer.Size);
    memcpy(pData, arStringBuffer.pData ? arStringBuffer.pData : "", arStringBuffer.Size);
    LengthIsSize = arStringBuffer.LengthIsSize;
}

void StringBuffer::Insert(const char *substr, UPInt posAt, SPInt len) {
    UPInt oldSize = Size;
    UPInt insertSize = (len < 0) ? strlen(substr) : (UPInt)len;
    UPInt byteIndex = LengthIsSize ? posAt : (UPInt)UTF8Util::GetByteIndex(posAt, pData, (SPInt)Size);

    Reserve(oldSize + insertSize);

    memmove(pData + byteIndex + insertSize, pData + byteIndex, oldSize - byteIndex + 1);
    memcpy(pData + byteIndex, substr, insertSize);
    LengthIsSize = false;
    Size = oldSize + insertSize;
    pData[Size] = 0;
}

UPInt StringBuffer::InsertCharAt(UInt32 c, UPInt posAt) {
    char buf[8];
    SPInt len = 0;
    UTF8Util::EncodeChar(buf, &len, c);
    buf[(UPInt)len] = 0;

    Insert(buf, posAt, len);
    return (UPInt)len;
}

bool StringDataPtr::IsWhiteSpace(UInt32 c) {
    return c == 0x20 || (c >= 0x09 && c <= 0x0D) || (c >= 0x2000 && c <= 0x200B) || c == 0x2028 || c == 0x2029 || c == 0x205F || c == 0x3000;
}

StringDataPtr StringDataPtr::GetTruncateWhitespace() const {
    const char *b = ToCStr();
    const char *pstart = b;
    const char *e = b + GetSize();
    bool found = false;

    while (b < e) {
        pstart = b;
        if (!IsWhiteSpace(UTF8Util::DecodeNextChar_Advance0(&b))) {
            found = true;
            break;
        }
    }

    if (b == e && !found)
        return StringDataPtr();

    const char *l = b;
    const char *pend = b;
    while (l < e) {
        if (!IsWhiteSpace(UTF8Util::DecodeNextChar_Advance0(&l)))
            pend = l;
    }

    if (pstart == ToCStr() && pend == e)
        return *this;
    return StringDataPtr(pstart, pend - pstart);
}

SPInt StringDataPtr::FindLastChar(char c, UPInt init_ind) const {
    if (init_ind == (UPInt)-1 || init_ind > GetSize())
        init_ind = GetSize();
    else
        ++init_ind;

    for (UPInt i = init_ind; i > 0; --i) {
        if (pStr[i - 1] == c)
            return (SPInt)(i - 1);
    }
    return -1;
}

SPInt StringDataPtr::FindSubstring(const StringDataPtr &s, UPInt init_ind) const {
    if (s.GetSize() == 0)
        return -1;

    const UPInt last = s.GetSize() - 1;
    UPInt matched = 0;
    char c = s.ToCStr()[0];
    for (UPInt i = init_ind; i < GetSize(); ++i) {
        if (pStr[i] == c) {
            if (matched == last)
                return (SPInt)(i - s.GetSize());
            ++matched;
            c = s.ToCStr()[matched];
        } else if (matched > 0) {
            matched = 0;
            c = s.ToCStr()[0];
        }
    }
    return -1;
}

StringDataPtr StringDataPtr::GetNextToken(char separator) const {
    UPInt ind = 0;
    const char *str = ToCStr();
    for (; ind < GetSize() && str[ind]; ++ind) {
        if (str[ind] == separator)
            break;
    }
    return StringDataPtr(str, ind);
}

}  // namespace Scaleform

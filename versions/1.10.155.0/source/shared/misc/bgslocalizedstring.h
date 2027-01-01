#pragma once
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"

class BGSLocalizedString;
class TESFile;
namespace BGSLocalizedStrings { struct ScrapStringBuffer; }

class BGSLocalizedString {
public:
    BGSLocalizedString(const char * apString);
    BGSLocalizedString();
    const char * QString() const;
    void SetString(const char * apData);
    unsigned int QLength() const;
    bool QEmpty() const;
    bool GetEquals(const char * arOtherString) const;
    bool GetEquals(const BGSLocalizedString & arOtherString) const;
    void LoadChunk(TESFile & arFile);
    static const BGSLocalizedString & QEmptyString();
private:
    BSFixedStringCS StringData;  // 0x0
};

class BGSLocalizedStringDL {
public:
    BGSLocalizedStringDL();
    void LoadChunk(TESFile & arFile);
    BGSLocalizedStrings::ScrapStringBuffer GetText(TESFile & arFile) const;
private:
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(const TESFile & arFile) const;
    unsigned int uiID;  // 0x0
};

class BGSLocalizedStringIL {
public:
    BGSLocalizedStringIL();
    void LoadChunk(TESFile & arFile);
    const char * QString() const;
    unsigned int QLength() const;
private:
    void ResolveID(const TESFile & arFile, unsigned int auiID);
    BSFixedStringCS StringData;  // 0x0
};

namespace BGSLocalizedStrings {

struct ScrapStringBuffer {
private:
    ScrapStringBuffer(const BGSLocalizedStrings::ScrapStringBuffer & amBuffer);
public:
    ScrapStringBuffer(BGSLocalizedStrings::ScrapStringBuffer && amBuffer);
    ScrapStringBuffer(unsigned __int64 aByteSize, const char * apText);
    ScrapStringBuffer(unsigned __int64 amBuffer) : Buffer(amBuffer, 8), Offset(0) {}
    ScrapStringBuffer() : Offset(0) {}
private:
    BGSLocalizedStrings::ScrapStringBuffer & operator=(const BGSLocalizedStrings::ScrapStringBuffer & amBuffer);
public:
    BGSLocalizedStrings::ScrapStringBuffer & operator=(BGSLocalizedStrings::ScrapStringBuffer && amBuffer);
    const char * QString() const;
    char *QBufPtr() const { return static_cast<char *>(Buffer.QPtr()); }
    void SetStartOffset(unsigned int aOffsetChars) { Offset = aOffsetChars; }
private:
    MemoryManager::AutoScrapBuffer Buffer;  // 0x0
    unsigned __int64 Offset;  // 0x8
};

}  // namespace BGSLocalizedStrings

#pragma once

class AddressSpaceInfo {
public:
    enum TYPE {
        TYPE_HEAP,
        TYPE_MODULE,
        TYPE_STACK,
        TYPE_GRAPHICS,
        NUM_TYPES,
    };
    enum PAGE_STATE {
        PAGE_STATE_RESERVED,
        PAGE_STATE_COMMITTED,
    };
    AddressSpaceInfo(void * apBaseAddress, const char * apNameC, AddressSpaceInfo::TYPE aeType, unsigned __int64 auiNumPages, unsigned __int64 auiPageSize, bool abPagingEnabled);
    void SetName(const char * apNameC);
    unsigned __int64 GetReserved() const;
    static const unsigned __int64 uiMaxNameLenSC;
    void * pBaseAddress;  // 0x0
    char NameA[64];  // 0x8
    AddressSpaceInfo::TYPE eType;  // 0x48
    unsigned __int64 uiNumPages;  // 0x50
    unsigned __int64 uiPageSize;  // 0x58
    bool bPagingEnabled;  // 0x60
};

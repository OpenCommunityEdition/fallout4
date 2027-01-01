#pragma once

namespace bnet {

namespace VCCS {

namespace Catalog {

class PageInfo {
public:
    PageInfo(const unsigned __int64, const unsigned __int64);
    PageInfo(const unsigned __int64);
    PageInfo();
    unsigned __int64 GetStartRow() const;
    unsigned __int64 GetEndRow() const;
    unsigned __int64 GetPageSize() const;
private:
    unsigned __int64 m_startRow;  // 0x0
    unsigned __int64 m_pageSize;  // 0x8
};

}  // namespace Catalog

}  // namespace VCCS

}  // namespace bnet

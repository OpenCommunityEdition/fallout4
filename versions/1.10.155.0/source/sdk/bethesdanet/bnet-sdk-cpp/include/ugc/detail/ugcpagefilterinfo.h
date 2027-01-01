#pragma once
#include "sdk/sdkenums.h"

namespace bnet {

namespace _detail {

class UgcPageFilterInfo {
public:
    UgcPageFilterInfo(bnet::UgcType::Sort sort, bnet::UgcType::Order order, int page, int resultCount);
    UgcPageFilterInfo(bnet::UgcType::Sort, int, int);
    bnet::UgcType::Sort GetSort() const;
    void SetSort(bnet::UgcType::Sort);
    bnet::UgcType::Order GetOrder() const;
    void SetOrder(bnet::UgcType::Order);
    int GetPage() const;
    void SetPage(int);
    int GetResultCount() const;
    void SetResultCount(int);
protected:
    ~UgcPageFilterInfo();
private:
    bnet::UgcType::Sort m_sort;  // 0x0
    bnet::UgcType::Order m_order;  // 0x4
    int m_page;  // 0x8
    int m_resultCount;  // 0xc
};

}  // namespace _detail

}  // namespace bnet

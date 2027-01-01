#pragma once
#include "sdk/sdkenums.h"

namespace bnet {

namespace _detail {

class UgcPageFilterInfo {
public:
    UgcPageFilterInfo(UgcType::Sort sort, UgcType::Order order, int page, int resultCount)
        : m_sort(sort), m_order(order), m_page(page), m_resultCount(resultCount) {}
    UgcPageFilterInfo(UgcType::Sort, int, int);
    UgcType::Sort GetSort() const;
    void SetSort(UgcType::Sort);
    UgcType::Order GetOrder() const;
    void SetOrder(UgcType::Order);
    int GetPage() const;
    void SetPage(int);
    int GetResultCount() const;
    void SetResultCount(int);
protected:
    ~UgcPageFilterInfo() {  }
private:
    UgcType::Sort m_sort;
    UgcType::Order m_order;
    int m_page;
    int m_resultCount;
};

}  // namespace _detail

}  // namespace bnet

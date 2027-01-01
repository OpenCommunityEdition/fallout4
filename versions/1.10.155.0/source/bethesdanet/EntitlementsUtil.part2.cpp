#include "f4_common.h"
#include <new>
#include <string.h>
#include <type_traits>

// @f4 0x1426ccb90
// ?AppendSearchParams@?A0x42b748e4@Entitlements@bnet@@YAXAEAVUrl@3@AEBVSearchParameters@23@@Z
namespace f4m_1426ccba0 {
namespace bnet {
extern void (*DAT_1465a34c0)(void *);
class Url;
extern void bnet_Url_AppendQuery(Url *, const char *, const char *);
class SmallString {
public:
  SmallString() {
    m_pHeapBegin = 0;
    m_pHeapCapacity = 0;
    m_uiLength = 0;
    m_acBuffer[0] = 0;
    m_pHeapEnd = 0;
  }

  ~SmallString() {
    if (m_pHeapBegin) {
      DAT_1465a34c0(m_pHeapBegin);
      m_pHeapBegin = 0;
      m_pHeapEnd = 0;
      m_pHeapCapacity = 0;
    }
  }

  const char *c_str() const {
    return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin;
  }

  char *m_pHeapBegin;
  char *m_pHeapEnd;
  char *m_pHeapCapacity;
  uint64_t m_uiLength;
  char m_acBuffer[16];
};

SmallString &detail_FixedString_format(SmallString &arString, const char *apFormat, ...);

namespace Entitlements {
template <class T> struct OptionalStorage {
  std::_Align_type<T, sizeof(T)> m_data;
  bool present;
  T &get() { return *reinterpret_cast<T *>(&m_data); }
  const T &get() const { return *reinterpret_cast<const T *>(&m_data); }
  OptionalStorage() : present(false) {}
  OptionalStorage(const OptionalStorage &rhs) : present(rhs.present) {
    if (present)
      new (&m_data) T(rhs.get());
  }
  ~OptionalStorage() {
    if (present) {
      get().~T();
      present = false;
    }
  }
};
class OptionalInt : public OptionalStorage<int> {};
class SearchParameters {
public:
  template <size_t N> struct Text {
    char *first, *last, *limit;
    size_t length;
    char local[N];
    const char *data() const {
      if (limit != first)
        return first;
      return local;
    }
  };
  OptionalInt m_productId, m_categoryId, m_franchiseId, m_platformId;
  Text<128> m_productName;
  Text<40> m_categoryName;
  Text<40> m_franchiseName;
  struct IngameId {
    size_t length, metadata;
    char text[256];
  } m_ingameId;
  OptionalInt m_page, m_pageSize;
  OptionalInt Entitlements_SearchParameters_GetProductId() const;
  OptionalInt Entitlements_SearchParameters_GetCategoryId() const;
  OptionalInt Entitlements_SearchParameters_GetFranchiseId() const;
  OptionalInt Entitlements_SearchParameters_GetPlatformId() const;
  OptionalInt Entitlements_SearchParameters_GetPage() const;
  OptionalInt Entitlements_SearchParameters_GetPageSize() const;
};

// src: PC_PDB_2019 0x1426ccba0
void AppendSearchParams(Url &url, const SearchParameters &params) {
  auto addOptional = [&url](const char *key, const OptionalInt &opt) {
    if (opt.present) {
      SmallString value;
      bnet_Url_AppendQuery(&url, key, detail_FixedString_format(value, "%d", opt.get()).c_str());
    }
  };

  addOptional("productID", params.Entitlements_SearchParameters_GetProductId());
  addOptional("categoryID", params.Entitlements_SearchParameters_GetCategoryId());
  addOptional("franchiseID", params.Entitlements_SearchParameters_GetFranchiseId());
  addOptional("platformID", params.Entitlements_SearchParameters_GetPlatformId());
  {
    const char *text = params.m_productName.data();
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "productName", text);
  }
  {
    const char *text = params.m_categoryName.data();
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "categoryName", text);
  }
  {
    const char *text = params.m_franchiseName.data();
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "franchiseName", text);
  }
  {
    const char *text = params.m_ingameId.text;
    if (strlen(text))
      bnet_Url_AppendQuery(&url, "inGameId", text);
  }
  addOptional("page", params.Entitlements_SearchParameters_GetPage());
  addOptional("size", params.Entitlements_SearchParameters_GetPageSize());
}
} // namespace Entitlements
} // namespace bnet
}   // namespace f4m_1426ccba0

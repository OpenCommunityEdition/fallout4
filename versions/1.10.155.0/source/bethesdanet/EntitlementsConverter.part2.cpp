#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>

// @f4 0x1426c87d0
// ??$?RV?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAHAEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAll
namespace f4m_1426c87e0 {
extern void* (*impl_Memory_s_allocator)(size_t);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        public:
            typedef T value_type;
            typedef T* pointer;
            typedef const T* const_pointer;
            typedef T& reference;
            typedef const T& const_reference;
            typedef size_t size_type;
            typedef ptrdiff_t difference_type;
            template <class U> struct rebind { typedef StdAllocator<U> other; };

            StdAllocator() {}
            template <class U> StdAllocator(const StdAllocator<U>&) {}

            pointer allocate(size_type uiCount) { return (pointer)impl_Memory_s_allocator(uiCount * sizeof(T)); }
            void deallocate(pointer p, size_type) { DAT_1465a34c0(p); }
            size_type max_size() const { return (size_t)-1 / sizeof(T); }
        };

        // Vector with N items stored inline; the heap part is used once it outgrows them.
        template <class T, unsigned N, bool B, class A>
        class FixedVector : public std::vector<T, A>
        {
        public:
            typedef std::vector<T, A> Base;

            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // real inline buffer: raw bytes for the first N items (constructed in place)

            FixedVector() : uiSize(0) {}

            bool UsesHeap() const { return this->_Myfirst != this->_Mylast; }
            T* begin() { return UsesHeap() ? this->_Myfirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? this->_Myfirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t size() const { return uiSize; }
            uint64_t capacity() const { return UsesHeap() ? Base::capacity() : N; }

            void clear()
            {
                if (UsesHeap())
                    this->_Mylast = this->_Myfirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                    Base::reserve(auiCount);
            }

            void HeapPushBack(const T& arValue)
            {
                if (&arValue < this->_Mylast && this->_Myfirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - this->_Myfirst;
                    if (this->_Mylast == this->_Myend)
                        this->_Reserve(1);
                    ::new ((void*)this->_Mylast) T(this->_Myfirst[uiIndex]);
                    ++this->_Mylast;
                }
                else
                {
                    if (this->_Mylast == this->_Myend)
                        this->_Reserve(1);
                    ::new ((void*)this->_Mylast) T(arValue);
                    ++this->_Mylast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = this->_Mylast - this->_Myfirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        Base::reserve(uiNewSize);
                        for (uint64_t i = 0; i < uiSize; ++i)
                            HeapPushBack(((T*)aStorage)[i]);
                        HeapPushBack(arValue);
                        uiSize = this->_Mylast - this->_Myfirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;
    typedef _impl::FixedVector<int, 8, true, _impl::StdAllocator<int> > IntVector;
}

struct ParseContext_1426c87e0
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

typedef void (*IntFn_1426c87e0)(const bnet::ElementNode* apNode, int* apValue, uint64_t* apErrorOut, void* apLog);

int* impl_FixedVector_emplace_back(bnet::IntVector* apArray);   // appends a zero item, returns it
int* impl_FixedVector_back(bnet::IntVector* apArray);   // last item
void* detail_FixedString_format(void* apLog, const char* apFormat, ...);   // formatted log line

bool ConversionUtil_ConvertArrayT_operator(ParseContext_1426c87e0* apCtx, const char* apName, IntFn_1426c87e0 apFn, bnet::IntVector* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        apArray->reserve(kNodes.size());

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            impl_FixedVector_emplace_back(apArray);
            apFn(*ppIt, impl_FixedVector_back(apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        detail_FixedString_format(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace f4m_1426c87e0

// @f4 0x1426c8f80
// ??$?RW4Status@EntitlementsType@bnet@@@ConvertEnumT@ConversionUtil@bnet@@QEBA_NPEBDP6A?AV?$Optional@W4Status@EntitlementsType@bnet@@$00@2@0@ZAEAW4Status@EntitlementsType@2@_N@Z
namespace f4m_1426c8f90 {
struct JsonObject;
struct ErrorMessage;
struct EscapedStringView {
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
extern int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
extern ErrorMessage *detail_FixedString_format(ErrorMessage *, const char *, ...);

extern void (*DAT_1465a34c0)(void *);
extern void detail_FixedString_Append(void *, const char *, size_t);
extern size_t impl_StringUtil_UTF16toUTF8(const char *, size_t, void *);
extern char bnet_JsonSubString_GetSpecialChar(char);
struct EnumString {
  char *begin, *end, *heapEnd;
  size_t capacity;
  char local[32];
  EnumString() : begin(0), heapEnd(0), capacity(0) {
    local[0] = 0;
    end = begin;
  }
  ~EnumString() {
    if (begin)
      DAT_1465a34c0(begin);
  }
  const char *text() const {
    return size_t(heapEnd) - size_t(begin) ? begin : local;
  }
  void Unescape(const EscapedStringView &view) {
    const char *p = view.data;
    const char *last = p + view.size;
    bool escaped = false;
    for (; p != last; ++p) {
      char c;
      if (escaped) {
        if (*p == 'u') {
          p += impl_StringUtil_UTF16toUTF8(p - 1, 6, this) - 2;
          escaped = false;
          continue;
        }
        escaped = false;
        c = bnet_JsonSubString_GetSpecialChar(*p);
      } else {
        if (*p == '\\') {
          escaped = true;
          continue;
        }
        c = *p;
      }
      detail_FixedString_Append(this, &c, 1);
    }
  }
};
struct JsonRead {
  ErrorMessage *message;
  unsigned __int64 *status;
  const JsonObject *object;
  __forceinline bool optional(const char *key, EnumString &out,
                              EscapedStringView &&view) const {
    if (bnet_ElementNode_GetString(object, key, &view) == 0) {
      out.Unescape(view);
      return true;
    }
    return false;
  }
  __forceinline bool required(const char *key, EnumString &out,
                              EscapedStringView &&view) const {
    if (bnet_ElementNode_GetString(object, key, &view) == 0) {
      out.Unescape(view);
      return true;
    }
    detail_FixedString_format(message, "%s: \"%s\" not found in JSON", "ConvertEnum", key);
    *status = 0x2000000000005ULL;
    return false;
  }
};
namespace bnet {
struct EntitlementsType {
  enum Status : int;
};
template <class T, int> class Optional {
public:
  typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
  bool valid;
  T &value() { return *(reinterpret_cast<T *>(&storage)); }
  Optional(Optional &&o) : valid(o.valid) {
    if (valid) {
      ::new (reinterpret_cast<T *>(&storage)) T(o.value());
      o.reset();
    }
  }
  void reset() {
    if (valid) {
      value().~T();
      valid = false;
    }
  }
  ~Optional() { reset(); }
};
namespace ConversionUtil {
class ConvertEnumT {
public:
  const char *name;
  JsonObject *object;
  unsigned __int64 *status;
  ErrorMessage *message;
  template <class T>
  bool operator()(const char *key, Optional<T, 1> (*convert)(const char *),
                  T &output, bool optional) const;
};
// src: PDB 1.10.155 0x1426c8f90
template <>
bool ConvertEnumT::operator()<EntitlementsType::Status>(
    const char *key,
    Optional<EntitlementsType::Status, 1> (*convert)(const char *),
    EntitlementsType::Status &output, bool optional) const {
  typedef EntitlementsType::Status T;
  JsonRead reader = {message, status, object};
  EnumString text;
  if (optional ? reader.optional(key, text, EscapedStringView())
               : reader.required(key, text, EscapedStringView())) {
    Optional<T, 1> result(static_cast<Optional<T, 1> &&>(convert(text.text())));
    if (!result.valid) {
      *status = 0x2000000000006ULL;
      detail_FixedString_format(message,
                    "%s: \"%s\": \"%s\" could not be converted to a valid "
                    "enumeration value",
                    name, key, text.text());
      return false;
    }
    output = result.value();
    return true;
  }
  return false;
}
} // namespace ConversionUtil
} // namespace bnet
}   // namespace f4m_1426c8f90

// @f4 0x1426cb900
// ?ConvertItem@Converter@Entitlements@bnet@@SAXAEBVElementNode@3@AEAVItem@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cb910 {
namespace bnet {
namespace _impl {

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    StringRef(const StringRef& arOther) : pText(arOther.pText), uiLength(arOther.uiLength) {}
    void clear()
    {
        pText = 0;
        uiLength = 0;
    }

    // Copies into the in-game id or the annotation.
    void bnet_JsonSubString_CopyTo(_impl::TextBuffer<0x100>* apText) const;
    // Copies into the name.
    void bnet_JsonSubString_CopyTo_2(_impl::TextBuffer<0x48>* apText) const;
    // Copies into the description.
    void bnet_JsonSubString_CopyTo_3(_impl::TextBuffer<0xd8>* apText) const;
    // Copies into the business id.
    void bnet_JsonSubString_CopyTo_4(_impl::TextBuffer<0x60>* apText) const;
    // Copies into the buid.
    void bnet_JsonSubString_CopyTo_5(_impl::TextBuffer<0x38>* apText) const;
    // Reads the creation date.
    void bnet_JsonSubString_CopyTo_6(_impl::TextBuffer<0x38>* apDate) const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode bnet_ElementNode_GetString(const char* apName, StringRef* apValue) const;
};

// A value that may be unset, kept in raw storage.  src: f4decomp_symbols.json (mangled names)
template <class T, int N>
class __declspec(align(16)) Optional {
public:
    bool IsSet() const { return m_bSet; }
    const T& Get() const { return *reinterpret_cast<const T*>(m_acStorage); }

private:
    char m_acStorage[sizeof(T)];
    bool m_bSet;
};

namespace EntitlementsType {

// An entitlement's status.  src: f4decomp_symbols.json (mangled names)
enum Status {
};

}  // namespace EntitlementsType

typedef _impl::TextBuffer<0x200> ErrorText;

namespace ConversionUtil {

// Reads an enum child through its parse function, reporting a missing one in the caller's name.
// src: f4decomp_symbols.json (mangled names)
struct ConvertEnumT {
    template <class T>
    bool operator()(const char* apName, Optional<T, 1> (*apParse)(const char*), T& arValue, bool abOptional) const;

    const char* pFunction;
    const ElementNode* pNode;
    uint64_t* pError;
    ErrorText* pErrorText;
};

}  // namespace ConversionUtil
}  // namespace bnet

// Reads an int child.
struct Unknown1426cb910ConvertInt {
    bool ConversionUtil_ConvertIntegerT_operator(const char* apName, int& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads a bool child.
struct Unknown1426cb910ConvertBool {
    bool ConversionUtil_ConvertBoolT_operator(const char* apName, bool& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads a 64-bit child.
struct Unknown1426cb910ConvertUInt64 {
    bool ConversionUtil_ConvertInteger64T_operator(const char* apName, uint64_t& arValue, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// The platform ids of an item.
struct Unknown1426cb910PlatformIds {
    void* apHeader[4];
    int aiFixed[8];
};

// A platform id, parsed from its name.
struct Unknown1426cb910PlatformId;

// Reads an array of enum children.
struct Unknown1426cb910ConvertEnumArray {
    bool ConversionUtil_ConvertArrayT_operator(const char* apName, bnet::Optional<int, 1> (*apParse)(const char*),
        Unknown1426cb910PlatformIds* apValues, bool abOptional) const;
    const char* pFunction;
    const bnet::ElementNode* pNode;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// Reads the not-yet-valid and expired flags into a validity state.
struct Unknown1426cb910ConvertValidity {
    bnet::Optional<int, 1> FUN_1426caed0(const char* apNotYetValid, const char* apExpired) const;

    Unknown1426cb910ConvertBool kConvert;
    uint64_t* pError;
    bnet::ErrorText* pErrorText;
};

// An entitlement item.  src: layout from the code
struct Unknown1426cb910Item {
    int iEntitlementId;                                 // 000
    int iEntitlementValidity;                           // 004
    int iMappingId;                                     // 008
    int iMappingValidity;                               // 00c
    bnet::_impl::TextBuffer<0x100> kInGameId;           // 010
    bnet::_impl::TextBuffer<0x48> kName;                // 120
    bnet::_impl::TextBuffer<0xd8> kDescription;         // 178
    bnet::_impl::TextBuffer<0x60> kBusinessId;          // 260
    bnet::EntitlementsType::Status eStatus;             // 2d0
    int iFranchiseId;                                   // 2d4
    int iProductId;                                     // 2d8
    int iPublisherId;                                   // 2dc
    int iCategoryId;                                    // 2e0
    bnet::_impl::TextBuffer<0x38> kCreationDate;        // 2e8
    bool bConsumable;                                   // 330
    bool bStackable;                                    // 331
    bool bConsumed;                                     // 332
    uint64_t uiQuantity;                                // 338
    bnet::_impl::TextBuffer<0x38> kBuid;                // 340
    bnet::_impl::TextBuffer<0x100> kAnnotation;         // 388
    Unknown1426cb910PlatformIds kPlatformIds;           // 498
    char acPlatforms[0x10];                             // 4d8
};

// Parses an entitlement status name.
bnet::Optional<bnet::EntitlementsType::Status, 1> bnet_Entitlements_ItemStatusStringToEnum(const char* apName);
// Parses a platform name.
bnet::Optional<int, 1> FUN_1426cbe10(const char* apName);
// Reads the platforms list.
void FUN_1426c9b50(bnet::StringRef aPlatforms, char* apPlatforms);
// Formats into the error text.
void detail_FixedString_format(bnet::ErrorText* apText, const char* apFormat, ...);

// The reply's field names, the caller's name ("ConvertItem") and the "%s: \"%s\" not found in JSON" format.
extern const char DAT_1430723f8[];
extern const char DAT_142df56c0[];
extern const char DAT_143072408[];
extern const char DAT_143072418[];
extern const char DAT_143072430[];
extern const char DAT_143072448[];
extern const char DAT_143072460[];
extern const char DAT_143072470[];
extern const char DAT_142d1edac[];
extern const char DAT_142d1bce0[];
extern const char DAT_143072488[];
extern const char DAT_1430723c8[];
extern const char DAT_1430723b8[];
extern const char DAT_1430723a8[];
extern const char DAT_143072398[];
extern const char DAT_143072498[];
extern const char DAT_1430605f8[];
extern const char DAT_142ec7020[];
extern const char DAT_1430724a8[];
extern const char DAT_1430724b8[];
extern const char DAT_1430724c8[];
extern const char DAT_1430724d8[];
extern const char DAT_1430682b8[];
extern const char DAT_1430724e8[];
extern const char DAT_1430543c0[];
extern const char DAT_14306a278[];

// Reads an entitlement item: ids, validity, names, flags, quantity and platforms.
// src: reasoned from the code (bnet SDK ConvertItem, named by its own error text)
void Entitlements_Converter_ConvertItem(const bnet::ElementNode* apNode, Unknown1426cb910Item* apItem, uint64_t* apError,
    bnet::ErrorText* apErrorText)
{
    const char* const pFunction = DAT_1430723f8;
    Unknown1426cb910ConvertInt kConvertInt = { pFunction, apNode, apError, apErrorText };
    Unknown1426cb910ConvertUInt64 kConvertUInt64 = { pFunction, apNode, apError, apErrorText };
    Unknown1426cb910ConvertBool kConvertBool = { pFunction, apNode, apError, apErrorText };
    Unknown1426cb910ConvertEnumArray kConvertArray;
    {
        bnet::ConversionUtil::ConvertEnumT kConvertEnum = { pFunction, apNode, apError, apErrorText };
        kConvertArray.pFunction = pFunction;
        kConvertArray.pNode = apNode;
        kConvertArray.pError = apError;
        kConvertArray.pErrorText = apErrorText;
        if (!kConvertEnum(DAT_142df56c0, bnet_Entitlements_ItemStatusStringToEnum, apItem->eStatus, false)) {
            return;
        }
    }
    if (!kConvertInt.ConversionUtil_ConvertIntegerT_operator(DAT_143072408, apItem->iEntitlementId, false)) {
        return;
    }
    if (!kConvertInt.ConversionUtil_ConvertIntegerT_operator(DAT_143072418, apItem->iMappingId, false)) {
        return;
    }
    Unknown1426cb910ConvertValidity kConvertValidity = { kConvertBool, apError, apErrorText };
    {
        bnet::Optional<int, 1> kValidity = kConvertValidity.FUN_1426caed0(DAT_143072448, DAT_143072430);
        if (!kValidity.IsSet()) {
            return;
        }
        apItem->iEntitlementValidity = kValidity.Get();
    }
    {
        bnet::Optional<int, 1> kValidity = kConvertValidity.FUN_1426caed0(DAT_143072470, DAT_143072460);
        if (!kValidity.IsSet()) {
            return;
        }
        apItem->iMappingValidity = kValidity.Get();
    }
    {
        bnet::StringRef kValue;
        if (apNode->bnet_ElementNode_GetString(DAT_142d1edac, &kValue) == bnet::ElementNode::kOK) {
            kValue.bnet_JsonSubString_CopyTo_2(&apItem->kName);
            kValue.clear();
            if (apNode->bnet_ElementNode_GetString(DAT_142d1bce0, &kValue) == bnet::ElementNode::kOK) {
                kValue.bnet_JsonSubString_CopyTo_3(&apItem->kDescription);
                kValue.clear();
                if (apNode->bnet_ElementNode_GetString(DAT_143072488, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_4(&apItem->kBusinessId);
                }
                if (!kConvertInt.ConversionUtil_ConvertIntegerT_operator(DAT_1430723c8, apItem->iFranchiseId, false)) {
                    return;
                }
                if (!kConvertInt.ConversionUtil_ConvertIntegerT_operator(DAT_1430723b8, apItem->iProductId, false)) {
                    return;
                }
                if (!kConvertInt.ConversionUtil_ConvertIntegerT_operator(DAT_1430723a8, apItem->iCategoryId, false)) {
                    return;
                }
                if (!kConvertInt.ConversionUtil_ConvertIntegerT_operator(DAT_143072398, apItem->iPublisherId, false)) {
                    return;
                }
                kValue.clear();
                if (apNode->bnet_ElementNode_GetString(DAT_143072498, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo(&apItem->kInGameId);
                }
                kValue.clear();
                if (apNode->bnet_ElementNode_GetString(DAT_1430605f8, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_5(&apItem->kBuid);
                    kValue.clear();
                    if (apNode->bnet_ElementNode_GetString(DAT_142ec7020, &kValue) == bnet::ElementNode::kOK) {
                        kValue.bnet_JsonSubString_CopyTo_6(&apItem->kCreationDate);
                        if (!kConvertBool.ConversionUtil_ConvertBoolT_operator(DAT_1430724a8, apItem->bConsumable, false)) {
                            return;
                        }
                        if (!kConvertBool.ConversionUtil_ConvertBoolT_operator(DAT_1430724b8, apItem->bStackable, false)) {
                            return;
                        }
                        kConvertBool.ConversionUtil_ConvertBoolT_operator(DAT_1430724c8, apItem->bConsumed, true);
                        kConvertUInt64.ConversionUtil_ConvertInteger64T_operator(DAT_1430724d8, apItem->uiQuantity, true);
                        kValue.clear();
                        if (apNode->bnet_ElementNode_GetString(DAT_1430682b8, &kValue) == bnet::ElementNode::kOK) {
                            kValue.bnet_JsonSubString_CopyTo(&apItem->kAnnotation);
                        }
                        kConvertArray.ConversionUtil_ConvertArrayT_operator(DAT_1430724e8, FUN_1426cbe10, &apItem->kPlatformIds, true);
                        kValue.clear();
                        if (apNode->bnet_ElementNode_GetString(DAT_1430543c0, &kValue) == bnet::ElementNode::kOK) {
                            FUN_1426c9b50(kValue, apItem->acPlatforms);
                        }
                        *apError = 0;
                    } else {
                        detail_FixedString_format(apErrorText, DAT_14306a278, pFunction, DAT_142ec7020);
                        *apError = 0x0002000000000005ull;
                    }
                } else {
                    detail_FixedString_format(apErrorText, DAT_14306a278, pFunction, DAT_1430605f8);
                    *apError = 0x0002000000000005ull;
                }
            } else {
                detail_FixedString_format(apErrorText, DAT_14306a278, pFunction, DAT_142d1bce0);
                *apError = 0x0002000000000005ull;
            }
        } else {
            detail_FixedString_format(apErrorText, DAT_14306a278, pFunction, DAT_142d1edac);
            *apError = 0x0002000000000005ull;
        }
    }
}
}   // namespace f4m_1426cb910

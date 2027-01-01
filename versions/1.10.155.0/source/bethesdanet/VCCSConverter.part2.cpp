#include "f4_common.h"
#include <new>
#include <algorithm>
#include <vector>

// @f4 0x1426d8550
// ?ConvertPrice@Converter@VCCS@bnet@@SAXAEBVElementNode@3@AEAVPrice@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426d8560 {
// Strings and data the function reads.
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_1430682a8[];  // "price_id"
extern const char DAT_143073250[];  // "associated_media"
extern const char DAT_143078304[];  // "tag"
extern const char DAT_143078308[];  // "ConvertPrice"
extern const char DAT_143078318[];  // "ConvertPrice: \"price_id\" had invalid value %lld"
extern const char DAT_143078348[];  // "amount"
extern const char DAT_143078350[];  // "original_amount"
extern const char DAT_143078360[];  // "sale"
extern const char DAT_143078368[];  // "start_time"
extern const char DAT_143078378[];  // "end_time"

struct ElementNode;
struct AssociatedMedia;

// src: PDB 1.10.155 bnet::BNetError is a 64-bit error code.
struct BNetError
{
    unsigned __int64 code;
};

// src: PDB 1.10.155 bnet::_impl::FixedString<512,0,0,bnet::_impl::StdAllocator<char> >
struct ServerMessage
{
    __int64 m_begin;
    __int64 m_end;
    __int64 m_capacity;
    __int64 m_length;
    char m_buffer[512];
};

// A character range inside the parsed document.  // src: PDB 1.10.155 bnet::JsonSubString
struct JsonSubString
{
    const char* m_begin;
    const char* m_end;
};

// src: PDB 1.10.155 bnet::_impl::FixedString<16,1,0,bnet::_impl::StdAllocator<char> >
struct CurrencyString
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    size_t m_length;
    char m_buffer[16];

    CurrencyString() : m_begin(0), m_capacity(0)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_end = m_begin;
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedString<80,1,1,bnet::_impl::StdAllocator<char> >
struct CurrencyExternalId
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    size_t m_length;
    char m_buffer[80];

    CurrencyExternalId() : m_begin(0), m_capacity(0)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_end = m_begin;
    }
};

// src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,512,0,0,...>::format
char detail_FixedString_format(ServerMessage* message, const char* format, ...);
// src: PDB 1.10.155 bnet::VCCS::Currency::Info::~Info(void)
void Currency_Info_dtor(void* self);

// src: PDB 1.10.155 bnet::VCCS::Currency::Info, 0x0d8 bytes
struct StringRecord_142611f30
{
    CurrencyString m_currency;                // 0x000
    CurrencyString m_currencyType;            // 0x030
    int m_currencyId;                         // 0x060
    CurrencyExternalId m_currencyExternalId;  // 0x068

    StringRecord_142611f30()
    {
    }

    // src: PDB 1.10.155 Info::Info(Info&) and Info::operator=(Info&)
    StringRecord_142611f30(const StringRecord_142611f30& other);
    StringRecord_142611f30& operator=(const StringRecord_142611f30& other);

    ~StringRecord_142611f30()
    {
        Currency_Info_dtor(this);
    }
};

typedef StringRecord_142611f30 CurrencyInfo;

// src: PDB 1.10.155 bnet::detail::Optional<bnet::VCCS::Currency::Info>
struct CurrencyInfoSlot
{
    unsigned char m_data[216];  // std::_Align_type<double,216>
    bool m_hasData;             // 0x0d8

    CurrencyInfo* Get()
    {
        return reinterpret_cast<CurrencyInfo*>(m_data);
    }

    void Set(CurrencyInfo& value)
    {
        if (m_hasData)
            *Get() = value;
        else
        {
            new (Get()) CurrencyInfo(value);
            m_hasData = true;
        }
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia,1,1,...>
struct AssociatedMediaArray
{
    unsigned char m_data[0x518];
};

// src: PDB 1.10.155 bnet::_impl::FixedString<200,1,1,bnet::_impl::StdAllocator<char> >
struct PriceTag
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    __int64 m_length;
    char m_buffer[200];
};

// src: PDB 1.10.155 bnet::VCCS::Price
struct Price
{
    int m_id;                          // 0x000
    unsigned __int64 m_amount;         // 0x008
    unsigned __int64 m_originalAmount; // 0x010
    bool m_isOnSale;                   // 0x018
    PriceTag m_tag;                    // 0x020
    __int64 m_startTime;               // 0x108
    __int64 m_endTime;                 // 0x110
    AssociatedMediaArray m_media;      // 0x118
    CurrencyInfoSlot m_currencyInfo;   // 0x630
};

// The reader every conversion helper in this file carries: the name it reports errors under, the node it
// reads, where the error goes and where the message goes.  // src: PDB 1.10.155 bnet::ConversionUtil
struct ConvertBase
{
    const char* m_readerName;
    ElementNode* m_node;
    BNetError* m_error;
    ServerMessage* m_message;

    ConvertBase(const char* readerName, ElementNode& node, BNetError& error, ServerMessage& message)
        : m_readerName(readerName), m_node(&node), m_error(&error), m_message(&message)
    {
    }
};

bool ConversionUtil_ConvertInteger64T_operator(ConvertBase* self, const char* fieldName, __int64& value, bool required);
bool ConversionUtil_ConvertSizeTypeT_operator(ConvertBase* self, const char* fieldName, unsigned __int64& value, bool required);
bool ConversionUtil_ConvertBoolT_operator(ConvertBase* self, const char* fieldName, bool& value, bool required);
void ConversionUtil_ConvertArrayT_operator(ConvertBase* self, const char* fieldName,
                   void (*convert)(ElementNode&, AssociatedMedia&, BNetError&, ServerMessage&),
                   AssociatedMediaArray& value, bool required);
// src: PDB 1.10.155 bnet::VCCS::Converter::ConvertAssociatedMedia
void VCCS_Converter_ConvertAssociatedMedia(ElementNode& node, AssociatedMedia& media, BNetError& error, ServerMessage& message);
// src: PDB 1.10.155 bnet::VCCS::Currency::Converter::ConvertInfo
void Currency_Converter_ConvertInfo(ElementNode* node, CurrencyInfo* info, BNetError& error, ServerMessage& message);
// src: PDB 1.10.155 bnet::ElementNode::GetString
int bnet_ElementNode_GetString(ElementNode* self, const char* fieldName, JsonSubString& value);
// src: PDB 1.10.155 bnet::JsonSubString::CopyTo<bnet::_impl::FixedString<200,1,1,...> >
void bnet_JsonSubString_CopyTo(JsonSubString* self, PriceTag& value);
// src: PDB 1.10.155 bnet::ElementNode::GetInteger
int bnet_ElementNode_GetInteger(ElementNode* self, const char* fieldName, int& value);
// src: PDB 1.10.155 bnet::ElementNode::GetNode
int bnet_ElementNode_GetNode(ElementNode* self, const char* fieldName, ElementNode** value);

namespace bnet
{
namespace VCCS
{
struct Converter
{
    // src: PDB 1.10.155
    static void ConvertPrice(ElementNode& node, Price& price, BNetError& error, ServerMessage& message);
};
}
}

// src: PDB 1.10.155 (bnet::VCCS::Converter::ConvertPrice) 0x1426d8560
void bnet::VCCS::Converter::ConvertPrice(ElementNode& node, Price& price, BNetError& error,
                                         ServerMessage& message)
{
    ConvertBase priceIdConverter(DAT_143078308, node, error, message);
    ConvertBase amountConverter(DAT_143078308, node, error, message);
    ConvertBase saleConverter(DAT_143078308, node, error, message);
    ConvertBase mediaConverter(DAT_143078308, node, error, message);

    error.code = 0;

    {
        __int64 priceId = 0;
        if (!ConversionUtil_ConvertInteger64T_operator(&priceIdConverter, DAT_1430682a8, priceId, false))
            return;

        if (priceId < 0)
        {
            error.code = 0x2000000000006ui64;
            detail_FixedString_format(&message, DAT_143078318, priceId);
            return;
        }

        price.m_id = static_cast<int>(priceId);
    }

    if (!ConversionUtil_ConvertSizeTypeT_operator(&amountConverter, DAT_143078348, price.m_amount, false))
        return;

    if (!ConversionUtil_ConvertSizeTypeT_operator(&amountConverter, DAT_143078350, price.m_originalAmount, false))
        return;

    if (!ConversionUtil_ConvertBoolT_operator(&saleConverter, DAT_143078360, price.m_isOnSale, false))
        return;

    {
        JsonSubString tag;
        tag.m_begin = 0;
        tag.m_end = 0;
        if (bnet_ElementNode_GetString(&node, DAT_143078304, tag) == 0)
            bnet_JsonSubString_CopyTo(&tag, price.m_tag);
    }

    ConversionUtil_ConvertArrayT_operator(&mediaConverter, DAT_143073250, VCCS_Converter_ConvertAssociatedMedia, price.m_media, true);

    int startTime = 0;
    if (bnet_ElementNode_GetInteger(&node, DAT_143078368, startTime) == 0)
        price.m_startTime = static_cast<__int64>(startTime) * 10000000;

    int endTime = 0;
    if (bnet_ElementNode_GetInteger(&node, DAT_143078378, endTime) == 0)
        price.m_endTime = static_cast<__int64>(endTime) * 10000000;

    {
        CurrencyInfo info;
        bool ok = false;
        {
            ElementNode* priceNode;
            if (bnet_ElementNode_GetNode(&node, reinterpret_cast<const char*>(DAT_142c4bb83), &priceNode) == 0)
            {
                Currency_Converter_ConvertInfo(priceNode, &info, error, message);
                ok = error.code == 0;
            }
        }
        if (ok)
            price.m_currencyInfo.Set(info);
    }
}
}   // namespace f4m_1426d8560

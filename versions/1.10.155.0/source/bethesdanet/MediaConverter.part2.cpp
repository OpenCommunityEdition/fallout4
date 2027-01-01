#include "f4_common.h"
#include <intrin.h>

// @f4 0x1426d62e0
// ?ConvertImage@MediaConverter@bnet@@SAXAEBVElementNode@2@AEAVMediaImage@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426d62f0 {
extern "C" {
extern uint64_t bnet_MediaConverter_FILE_SIZE_ARRAY[3];
extern void (*DAT_1465a34c0)(void*);
}

struct Item_1426d77a0
{
    void*    pHandle;        // 0x00 released through DAT_1465a34c0
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    char     acText[0x130];  // 0x20 inline text buffer
    uint32_t uiUnknown150;
    uint64_t uiUnknown158;
    uint32_t uiUnknown160;
    uint64_t uiUnknown168;
    uint64_t uiUnknown170;

    Item_1426d77a0()
        : pHandle(0), uiUnknown10(0), uiUnknown18(0)
    {
        acText[0] = 0;
        uiUnknown08 = 0;
        uiUnknown150 = 0;
        uiUnknown158 = 0;
        uiUnknown160 = 0;
        uiUnknown168 = 0x300;
        uiUnknown170 = 0x1b0;
    }

    ~Item_1426d77a0()
    {
        if (pHandle)
            DAT_1465a34c0(pHandle);
    }
};

struct DynArray_1426d6a70
{
    Item_1426d77a0* pBegin;
    Item_1426d77a0* pEnd;
    uint64_t        uiUnknown10;
    uint64_t        uiCount;
    Item_1426d77a0  aInline[3];

    // heap storage when in use, otherwise the inline items
    Item_1426d77a0& back()
    {
        if (pBegin != pEnd)
            return pBegin[uiCount - 1];
        return aInline[uiCount - 1];
    }
};

struct Buffer_1426d62f0
{
    uint64_t           uiBegin;
    uint64_t           uiMark;
    uint64_t           uiUnknown10;
    uint64_t           uiLength;
    char               acData[0x48];   // fixed inline text buffer
    DynArray_1426d6a70 kStack;
};

struct Source_1426d62f0
{
    uint64_t uiUnknown00;
    void*    pData;
    uint64_t uiLength;
};

void detail_FixedString_Append(Buffer_1426d62f0* pBuffer, void* pData, uint64_t uiLength);
int bnet_ElementNode_GetNode(Source_1426d62f0* pSource, uint64_t uiEntry, void** ppFound);
void impl_FixedVector_push_back(DynArray_1426d6a70* pArray, Item_1426d77a0* pItem);
void bnet_MediaConverter_ConvertImageFile(void* pFound, Item_1426d77a0* pBack, uint64_t* pResult, void* pExtra);

void bnet_MediaConverter_ConvertImage(Source_1426d62f0* pSource, Buffer_1426d62f0* pBuffer, uint64_t* pResult, void* pExtra)
{
    uint64_t uiLength = pSource->uiLength;
    void* pData = pSource->pData;
    pBuffer->uiLength = 0;
    pBuffer->acData[0] = 0;
    pBuffer->uiMark = pBuffer->uiBegin;
    detail_FixedString_Append(pBuffer, pData, uiLength);

    void* pFound = 0;
    for (uint64_t i = 0; i < 3; i++)
    {
        if (bnet_ElementNode_GetNode(pSource, bnet_MediaConverter_FILE_SIZE_ARRAY[i], &pFound) != 0 || !pFound)
            continue;

        {
            Item_1426d77a0 kItem;
            impl_FixedVector_push_back(&pBuffer->kStack, &kItem);
        }

        bnet_MediaConverter_ConvertImageFile(pFound, &pBuffer->kStack.back(), pResult, pExtra);
        if (*pResult != 0)
            break;
    }
}
}   // namespace f4m_1426d62f0

// @f4 0x1426d66e0
// ?ConvertMedia@MediaConverter@bnet@@SAXAEBV?$Array@VElementNode@bnet@@V?$CustomArrayAllocator@VElementNode@bnet@@@2@@_impl@2@AEAV?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@
namespace f4m_1426d66f0 {
struct JsonMediaValue
{
    uint8_t storage[0x48];
};

struct JsonMediaArray
{
    uint8_t pad00[8];
    size_t count;
    const JsonMediaValue* values;
};

struct MediaTypeView
{
    const char* text;
    size_t length;
};

struct MediaErrorText
{
    char* allocation;
    size_t length;
    char text[1];
};

struct ElementContainer;
struct ElementStorage;
struct ImageMedia;
struct VideoMedia;

size_t impl_StringUtil_CodePointLength(const char*);
int impl_StringUtil_Compare(const char*, const char*, size_t);
void detail_FixedString_Append_2(MediaErrorText*, const char*, size_t);
void ClearElementResources(ElementContainer*);
void std_vector_Tidy(ElementStorage*);
void std_vector_clear(ElementContainer*);
int bnet_ElementNode_GetString(const JsonMediaValue*, const char*, MediaTypeView*);
void bnet_MediaConverter_ConvertImage(const JsonMediaValue*, uint64_t, uint64_t*, MediaErrorText*);
void bnet_MediaConverter_ConvertLink(const JsonMediaValue*, uint64_t, uint64_t*, MediaErrorText*);
uint64_t LastSlotAddressStride4F0(const uint64_t*);
uint64_t LastSlotAddressStride1C0(const uint64_t*);
void impl_FixedVector_push_back_2(uint64_t*, ImageMedia*);
void impl_FixedVector_push_back_3(uint64_t*, VideoMedia*);
extern void (*DAT_1465a34c0)(void*);

template <size_t Size>
struct MediaBuffer
{
    char* allocation;
    size_t length;
    size_t capacity;
    size_t reserved;
    char text[Size - 0x20];

    MediaBuffer()
    {
        allocation = 0;
        capacity = 0;
        reserved = 0;
        text[0] = '\0';
        length = 0;
    }

    ~MediaBuffer() throw()
    {
        if (allocation)
            DAT_1465a34c0(allocation);
    }
};

struct ElementStorage
{
    void* begin;
    struct
    {
        void* end;
        void* limit;
    } bounds;
    uint64_t count;

    ElementStorage()
    {
        begin = 0;
        _mm_store_si128(reinterpret_cast<__m128i*>(&bounds),
                        _mm_castps_si128(_mm_setzero_ps()));
        count = 0;
    }

    ~ElementStorage()
    {
        std_vector_Tidy(this);
    }
};

struct ElementContainer : ElementStorage
{
    ~ElementContainer()
    {
        if (begin == bounds.end)
            ClearElementResources(this);
        else
            std_vector_clear(this);
        count = 0;
    }
};

struct ImageMedia
{
    MediaBuffer<0x68> source;
    ElementContainer elements;
    uint8_t pad88[0x468];
};

struct VideoMedia
{
    MediaBuffer<0x68> source;
    uint32_t flags;
    uint8_t pad6c[4];
    MediaBuffer<0x150> description;

    VideoMedia() : flags(0) {}
};

static inline bool MediaTypeEquals(const MediaTypeView& type, const char* text)
{
    const size_t length = impl_StringUtil_CodePointLength(text);
    return type.length == length && impl_StringUtil_Compare(type.text, text, type.length) == 0;
}

void bnet_MediaConverter_ConvertMedia(const JsonMediaArray& media, uint64_t* images, uint64_t* videos,
                  uint64_t* status, MediaErrorText* error)
{
    *status = 0;
    const JsonMediaValue* item = media.values;
    const JsonMediaValue* end = item + media.count;
    for (; item != end; ++item)
    {
        MediaTypeView type = { 0, 0 };
        if (bnet_ElementNode_GetString(item, "type", &type) != 0)
        {
            *status = 0x2000000000005ULL;
            error->length = 0;
            error->text[0] = '\0';
            const char* message = "Media converter: \"type\" not found in Json";
            detail_FixedString_Append_2(error, message, impl_StringUtil_CodePointLength(message));
            return;
        }

        if (MediaTypeEquals(type, "preview") || MediaTypeEquals(type, "image"))
        {
            {
                ImageMedia image;
                impl_FixedVector_push_back_2(images, &image);
            }
            bnet_MediaConverter_ConvertImage(item, LastSlotAddressStride4F0(images), status, error);
        }
        else if (MediaTypeEquals(type, "video"))
        {
            {
                VideoMedia video;
                impl_FixedVector_push_back_3(videos, &video);
            }
            bnet_MediaConverter_ConvertLink(item, LastSlotAddressStride1C0(videos), status, error);
        }
        else
        {
            continue;
        }

        if (*status != 0)
            return;
    }
}
}   // namespace f4m_1426d66f0

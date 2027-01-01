#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <stdint.h>

// @f4 0x1426d3880
// ??$Convert@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$09$00$00V?$StdAllocator
namespace f4m_1426d3890 {
// ConversionUtil_ConvertStringT_Convert: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426d3890

// @f4 0x1426d3910
// ??$Convert@V?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0BPE@$00$00V?$StdAll
namespace f4m_1426d3920 {
// ConversionUtil_ConvertStringT_Convert_2: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_2. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_2(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_2(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_2(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426d3920

// @f4 0x1426d39a0
// ??$CopyTo@V?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426d39b0 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_2(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        detail_FixedString_Append(output, &value, 1);
    }
}
}   // namespace f4m_1426d39b0

// @f4 0x1426d3a50
// ??$UTF16toUTF8@V?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@StringUtil@_impl@bnet@@SA_KQEBD_KAEAV?$FixedString@$0BPE@$00$00V?$StdAllocator@D@_impl@bnet@@@12@@Z
namespace f4m_1426d3a60 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d3a60

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void detail_FixedString_Append(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t impl_StringUtil_UTF16toUTF8(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                detail_FixedString_Append(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                detail_FixedString_Append(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                detail_FixedString_Append(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            detail_FixedString_Append(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d3a60

// @f4 0x1426d3bd0
// ?ConvertMessage@Converter@CMS@bnet@@SA_NAEBVElementNode@3@AEAVMessage@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426d3be0 {
struct JsonObject;
struct ErrorMessage;
struct EscapedStringView {
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
template <unsigned N> struct MessageString {
  char *begin;
  char *end;
  char *heapEnd;
  size_t capacity;
  char local[N];
  const char *text() const { return heapEnd == begin ? local : begin; }
};
struct BalanceMessage {
  unsigned typeID, messageID, language;
  MessageString<64> title;
  MessageString<504> content;
  MessageString<32> version;
  MessageString<40> creationTime;
  MessageString<64> creationAuthor;
  MessageString<40> updateTime;
  MessageString<64> updateAuthor;
  MessageString<16> languageName;
};
static const unsigned __int64 missingJsonField = 0x2000000000005ULL;

struct Conversion {
  const char *name;
  const JsonObject *object;
  unsigned __int64 *status;
  ErrorMessage *message;
  bool ConversionUtil_ConvertIntegerT_operator(const char *, unsigned &, bool) const;
};
int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
void bnet_JsonSubString_CopyTo(const EscapedStringView *, MessageString<16> *);
void bnet_JsonSubString_CopyTo_3(const EscapedStringView *, MessageString<64> *);
void bnet_JsonSubString_CopyTo_2(const EscapedStringView *, MessageString<504> *);
void UnescapeString(const EscapedStringView *, void *);
void bnet_JsonSubString_CopyTo_4(const EscapedStringView *, MessageString<40> *);
unsigned bnet_LanguageStringToEnum(const char *);
ErrorMessage *detail_FixedString_format(ErrorMessage *, const char *, ...);

// src: STRING "ConvertBalance"
bool ConvertBalance(const JsonObject *object, BalanceMessage *output,
                    unsigned __int64 *status, ErrorMessage *message) {
  Conversion conversion = {"ConvertBalance", object, status, message};
  auto missing = [message, status](const char *key) {
    detail_FixedString_format(message, "%s: \"%s\" not found in JSON", "ConvertBalance",
                  key);
    *status = missingJsonField;
    return false;
  };
  unsigned typeID;
  if (!conversion.ConversionUtil_ConvertIntegerT_operator("type_id", typeID, false))
    return false;
  output->typeID = typeID;
  unsigned messageID;
  if (!conversion.ConversionUtil_ConvertIntegerT_operator("message_id", messageID, false))
    return false;
  output->messageID = messageID;

  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "lang", &value) == 0) {
      bnet_JsonSubString_CopyTo(&value, &output->languageName);
      output->language = bnet_LanguageStringToEnum(output->languageName.text());
    } else {
      return missing("lang");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "title", &value) == 0) {
      bnet_JsonSubString_CopyTo_3(&value, &output->title);
    } else {
      return missing("title");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "content", &value) == 0) {
      bnet_JsonSubString_CopyTo_2(&value, &output->content);
    } else {
      return missing("content");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "version", &value) == 0) {
      UnescapeString(&value, &output->version);
    } else {
      return missing("version");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "ctime", &value) == 0) {
      bnet_JsonSubString_CopyTo_4(&value, &output->creationTime);
    } else {
      return missing("ctime");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "cauthor", &value) == 0) {
      bnet_JsonSubString_CopyTo_3(&value, &output->creationAuthor);
    } else {
      return missing("cauthor");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "utime", &value) == 0) {
      bnet_JsonSubString_CopyTo_4(&value, &output->updateTime);
    } else {
      return missing("utime");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "uauthor", &value) == 0) {
      bnet_JsonSubString_CopyTo_3(&value, &output->updateAuthor);
    } else {
      return missing("uauthor");
    }
  }
  *status = 0;
  return true;
}
}   // namespace f4m_1426d3be0

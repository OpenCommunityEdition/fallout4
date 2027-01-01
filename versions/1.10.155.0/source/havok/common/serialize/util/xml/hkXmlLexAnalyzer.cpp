#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1419eb9d0
// hkXmlLexAnalyzer::hkXmlLexAnalyzer   hkxmllexanalyzer.cpp:33
namespace f4m_1419eb9e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    int m50; // +0x50
};

extern unsigned char DAT_142df05b8[];
void hkParserBuffer_ctor(void*);

void* hkXmlLexAnalyzer_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142df05b8;
    hkParserBuffer_ctor(&apArg1->m10);
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1419eb9e0

// @f4 0x1419eba10
// hkXmlLexAnalyzer::advance   hkxmllexanalyzer.cpp:278
namespace f4m_1419eba20 {
struct Object_1419eba20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t flags;      
};

void hkParserBuffer_lexemeCommit(void* sub);
void hkXmlLexAnalyzer_matchInBrackets(Object_1419eba20* self);
void hkXmlLexAnalyzer_matchOutsideBrackets(Object_1419eba20* self);

void hkXmlLexAnalyzer_advance(Object_1419eba20* self)
{
    hkParserBuffer_lexemeCommit(&self->unk10);
    if (self->flags & 1)
        hkXmlLexAnalyzer_matchInBrackets(self);
    else
        hkXmlLexAnalyzer_matchOutsideBrackets(self);
}
}   // namespace f4m_1419eba20

// @f4 0x1419eba50
// hkXmlLexAnalyzer::_lexComment   hkxmllexanalyzer.cpp:37
namespace f4m_1419eba60 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

	protected:

		Token _lexComment();
		Token _handleError(const char* desc);

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419eba60
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexComment()
{
	const char endComment[] = "-->";
	hk_size_t matched = 0;
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (endComment[matched] == c)
		{
			matched++;
			if (matched == 3)
			{
				return TOKEN_COMMENT;
			}
		}
		else
		{
			matched = 0;
		}
	}
	return _handleError("Badly formed comment");
}
}   // namespace f4m_1419eba60

// @f4 0x1419ebb00
// hkXmlLexAnalyzer::_matchInBrackets   hkxmllexanalyzer.cpp:159
namespace f4m_1419ebb10 {
class hkStreamReader;
class hkParserBuffer : public hkReferencedObject {
public:
  int m_bufferStart, m_lexemeStart;
  char *m_pos;
  hkArray<char> m_buffer;
  hkStreamReader *m_reader;
  int m_row, m_col;
  int read(int);
  void lexemeCommit();
  char getChar() {
    if (m_pos >= m_buffer.end()) {
      read(256);
      if (m_pos >= m_buffer.end())
        return 0;
    }
    return *m_pos++;
  }
  void rewindChar() {
    if (m_pos > m_buffer.begin() + m_lexemeStart)
      --m_pos;
  }
};
class hkXmlLexAnalyzer : public hkReferencedObject {
public:
  enum Token {
    TOKEN_EOF = 5,
    TOKEN_END_BRACKET,
    TOKEN_END_PROCESSING,
    TOKEN_EQUALS = 9,
    TOKEN_SLASH = 11
  };

protected:
  hkParserBuffer m_buffer;
  int m_state;
  Token _matchInBrackets(), _lexWhiteSpace(), _lexIdentifier(),
      _lexQuotedString(), _handleError(const char *);
};
// src: PC_PDB_2019 0x1419ebb10
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_matchInBrackets() {
  for (;;) {
    char c = m_buffer.getChar();
    switch (c) {
    case ' ':
    case '\t':
    case '\r':
    case '\n':
      _lexWhiteSpace();
      m_buffer.lexemeCommit();
      break;
    case '?':
      if (m_state & 2) {
        if (m_buffer.getChar() == '>') {
          m_state &= ~3;
          return TOKEN_END_PROCESSING;
        }
        m_buffer.rewindChar();
      }
      break;
    case 0:
      return TOKEN_EOF;
    case '=':
      return TOKEN_EQUALS;
    case '>':
      if (m_state & 2)
        return _handleError("Expecting ?> to close <? section");
      m_state &= ~1;
      return TOKEN_END_BRACKET;
    case '/':
      return TOKEN_SLASH;
    case '"':
      return _lexQuotedString();
    default:
      if ((static_cast<unsigned char>(c - 'a') <= 'z' - 'a') ||
          (static_cast<unsigned char>(c - 'A') <= 'Z' - 'A') || c == '_' ||
          c == ':')
        return _lexIdentifier();
      return _handleError("Unexpected token");
    }
  }
}
}   // namespace f4m_1419ebb10

// @f4 0x1419ebd70
// hkXmlLexAnalyzer::_lexText   hkxmllexanalyzer.cpp:128
namespace f4m_1419ebd80 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline void rewindChar()
		{
			if (m_pos > m_buffer.begin() + m_lexemeStart)
			{
				m_pos--;
			}
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

	protected:

		__forceinline static hkBool isWhiteSpace(char c) { return c == ' ' || c == '\t' || c == 0xd || c == 0xa; }

		Token _lexText();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebd80
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexText()
{
	m_buffer.rewindChar();
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (c == '<' || isWhiteSpace(c))
		{
			m_buffer.rewindChar();
			break;
		}
	}
	return TOKEN_TEXT;
}
}   // namespace f4m_1419ebd80

// @f4 0x1419ebe20
// hkXmlLexAnalyzer::_matchOutsideBrackets   hkxmllexanalyzer.cpp:231
namespace f4m_1419ebe30 {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h, hkParserBuffer.inl
class hkParserBuffer : public hkReferencedObject
{
	public:

		hkBool matchAndConsume(const char* text);

		inline char getChar();

		__forceinline char nextChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

__forceinline char hkParserBuffer::nextChar()
{
	if (m_pos >= m_buffer.end())
	{
		// Try reading
		read(MIN_READ_SIZE);
		if (m_pos >= m_buffer.end())
		{
			return 0;
		}
	}
	return *m_pos++;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum
		{
			IN_BRACKETS = 0x1,
			IN_QBLOCK   = 0x2
		};

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isWhiteSpace(char c) { return c == ' ' || c == '\t' || c == 0xd || c == 0xa; }

	protected:

		Token _lexComment();
		Token _lexText();
		Token _matchOutsideBrackets();
		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebe30
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_matchOutsideBrackets()
{
	const char c = m_buffer.nextChar();
	switch (c)
	{
		case 0:
		{
			return TOKEN_EOF;
		}
		case '<':
		{
			if (m_buffer.getChar() == '?')
			{
				m_buffer.nextChar();
				m_state |= IN_BRACKETS | IN_QBLOCK;
				return TOKEN_START_QBLOCK;
			}
			if (m_buffer.matchAndConsume("!--"))
			{
				return _lexComment();
			}
			m_state |= IN_BRACKETS;
			return TOKEN_START_BLOCK;
		}
		default:
		{
			if (isWhiteSpace(c))
			{
				return _lexWhiteSpace();
			}
			return _lexText();
		}
	}
}
}   // namespace f4m_1419ebe30

// @f4 0x1419ebf80
// hkXmlLexAnalyzer::_lexQuotedString   hkxmllexanalyzer.cpp:64
namespace f4m_1419ebf90 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

	protected:

		Token _lexQuotedString();
		Token _handleError(const char* desc);

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebf90
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexQuotedString()
{
	hkBool escaped = false;
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (escaped)
		{
			escaped = false;
		}
		else if (c == '\\')
		{
			escaped = true;
		}
		else if (c == '"')
		{
			return TOKEN_QUOTED_STRING;
		}
	}
	return _handleError("Didn't hit terminating \"");
}
}   // namespace f4m_1419ebf90

// @f4 0x1419ec030
// hkXmlLexAnalyzer::_handleError   hkxmllexanalyzer.cpp:272
namespace f4m_1419ec040 {
// _handleError reports a lexical error token to the caller.
int hkXmlLexAnalyzer_handleError(char const* desc) {
    return 12;
}
}   // namespace f4m_1419ec040

// @f4 0x1419ec040
// hkXmlLexAnalyzer::_lexIdentifier   hkxmllexanalyzer.cpp:96
namespace f4m_1419ec050 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexIdentifier();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec050
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexIdentifier()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (isAlphaNumeric(c) || c == '_' || c == ':')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_IDENTIFIER;
		}
	}
}
}   // namespace f4m_1419ec050

// @f4 0x1419ec0d0
// hkXmlLexAnalyzer::_lexWhiteSpace   hkxmllexanalyzer.cpp:112
namespace f4m_1419ec0e0 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec0e0
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexWhiteSpace()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_WHITESPACE;
		}
	}
}
}   // namespace f4m_1419ec0e0

// @f4 0x1419ec160
// hkXmlLexAnalyzer::operator delete   hkxmllexanalyzer.h:16
namespace f4m_1419ec170 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkXmlLexAnalyzer_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419ec170

// @f4 0x1419ec1b0
// hkXmlLexAnalyzer::`scalar deleting destructor'
namespace f4m_1419ec1c0 {
void hkParserBuffer_dtor(void* self);

extern char DAT_142c4a7c0;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct Allocator_1419ec1c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1419ec1c0 {
    char pad00[0x58];
    Allocator_1419ec1c0* allocator;
};

struct Object_1419ec1c0 {
    void* vtable;
    char pad08[0x2];
    uint16_t size0a;
};

Object_1419ec1c0* hkXmlLexAnalyzer_scalar_deleting_destructor(Object_1419ec1c0* self, int flags)
{
    hkParserBuffer_dtor((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x58;
        if (self->size0a != 0xffff)
            size = self->size0a;

        TlsBlock_1419ec1c0* tls = (TlsBlock_1419ec1c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator_1419ec1c0* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_1419ec1c0

// @f4 0x1419ec230
// hkParserBuffer::getChar   hkparserbuffer.inl:11
namespace f4m_1419ec240 {
extern void hkParserBuffer_read(uint64_t, uint64_t);

char hkParserBuffer_getChar(int64_t argument1)
{
  char value1;

  value1 = **(char **)(argument1 + 0x18);
  if (value1 == '\0') {
    hkParserBuffer_read((uint64_t)(argument1), (uint64_t)(0x100));
    value1 = **(char **)(argument1 + 0x18);
  }
  return value1;
}
}   // namespace f4m_1419ec240

// @f4 0x1419ec2b0
// hkParserBuffer::nextChar   hkparserbuffer.inl:60
namespace f4m_1419ec2c0 {
struct Reader_1419ec2c0 {
    uint8_t unk00[0x18];
    const uint8_t* cursor;   
    uint8_t* base;           
    int32_t length;          
};

void hkParserBuffer_read(Reader_1419ec2c0* reader, int32_t count);

uint8_t hkParserBuffer_nextChar(Reader_1419ec2c0* reader)
{
    if (reader->cursor >= reader->base + reader->length)
    {
        hkParserBuffer_read(reader, 0x100);
        if (reader->cursor >= reader->base + reader->length)
            return 0;
    }

    uint8_t value = *reader->cursor;
    reader->cursor++;
    return value;
}
}   // namespace f4m_1419ec2c0

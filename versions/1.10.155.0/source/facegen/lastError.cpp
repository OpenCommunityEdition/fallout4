#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x14292da40
// futSetLastError   lasterror.cpp:61
namespace f4m_14292da50 {
enum FutErrorCodeE : int { FUT_ERROR_NONE = 0 };
extern int lastError_f;
extern char DAT_146734584;
void fr2Assert_f(const char* file, int line);
void FreeDefaultAlignedAllocation(void* block);
// src: PC_PDB_2019 0x14292da50
void futSetLastError(FutErrorCodeE err, std::basic_string<char, std::char_traits<char>, std::allocator<char> > txt)
{
    {
        if (lastError_f == 0)
        {
            uint64_t n = *(uint64_t*)((uint8_t*)&txt + 0x10);
            lastError_f = err;
            if ((uint32_t)n >= 0x100)
                fr2Assert_f("lastError.cpp", 0x44);
            uint32_t len = (uint32_t)n < 0x100 ? (uint32_t)n : 0xff;
            const char* src = *(uint64_t*)((uint8_t*)&txt + 0x18) >= 0x10 ? *(const char**)&txt : (const char*)&txt;
            memcpy(&DAT_146734584, src, len);
            (&DAT_146734584)[len] = 0;
        }
    }
}
}   // namespace f4m_14292da50

// @f4 0x14292db00
// futGetLastError   lasterror.cpp:78
namespace f4m_14292db10 {
enum FutErrorCodeE
{
    FUT_ERROR_NONE = 0
};

struct FutErrorC
{
    FutErrorCodeE code;
    char text[1];
};

extern FutErrorC lastError_f;

// src: PC_PDB_2019 0x14292db10
FutErrorCodeE futGetLastError(std::string& txt)
{
    txt.assign(lastError_f.text);
    return lastError_f.code;
}
}   // namespace f4m_14292db10

// @f4 0x14292db50
// futGetLastErrorMessage   lasterror.cpp:84
namespace f4m_14292db60 {
void std_basic_string_assign(void* message, const char* text, size_t length);
void std_basic_string_append(void* message, const char* text, size_t length);

extern const char DAT_142d4bc7c[];  // " : "
extern int lastError_f;          // lastError.code
extern char DAT_146734584[];       // lastError.txt

bool futGetLastErrorMessage(std::string& txt)  // src: PC_PDB_2019 0x14292db60
{
    switch (lastError_f)
    {
    case 0:
        std_basic_string_assign(&txt, "No errors", 9);
        break;
    case 1:
        std_basic_string_assign(&txt, "File corrupt", 12);
        break;
    case 2:
        std_basic_string_assign(&txt, "File of incorrect type", 22);
        break;
    case 3:
        std_basic_string_assign(&txt, "File not found", 14);
        break;
    case 4:
        std_basic_string_assign(&txt, "File not readable", 17);
        break;
    case 5:
        std_basic_string_assign(&txt, "File not writeable", 18);
        break;
    case 6:
        std_basic_string_assign(&txt, "File write error", 16);
        break;
    case 7:
        std_basic_string_assign(&txt, "File seek error", 15);
        break;
    case 8:
        std_basic_string_assign(&txt, "OpenGL initialization error", 27);
        break;
    case 9:
        std_basic_string_assign(&txt, "Cannot load incompatible model", 30);
        break;
    case 10:
        std_basic_string_assign(&txt, "Out of memory", 13);
        break;
    case 11:
        std_basic_string_assign(&txt, "Error", 5);
        break;
    case 12:
        std_basic_string_assign(&txt, "Dimension of the image is not power of 2", 40);
        break;
    default:
        std_basic_string_assign(&txt, "Undocumented error", 18);
        break;
    }

    if (lastError_f == 0)
        return true;

    size_t iLen = (size_t)-1;
    size_t iEnd = strlen(DAT_146734584);
    if (iEnd != 0)
    {
        std_basic_string_append(&txt, DAT_142d4bc7c, 3);
        if (DAT_146734584[0] == 0)
        {
            iLen = 0;
        }
        else
        {
            iLen = strlen(DAT_146734584);
        }
        std_basic_string_append(&txt, DAT_146734584, iLen);
    }
    return false;
}
}   // namespace f4m_14292db60

// @f4 0x14292dd40
// futPrintLastError   lasterror.cpp:167
namespace f4m_14292dd50 {
// The C++ library's string as far as this unit uses it (VS2012 layout).  src: PC_PDB_2019 (class name)
namespace std {
    template <class Elem>
    struct char_traits;
    template <class T>
    class allocator;

    template <class Elem, class Traits, class Alloc>
    class basic_string {
    public:
        enum {
            _BUF_SIZE = 16
        };

        basic_string() { _Tidy(); }
        ~basic_string() { _Tidy(true); }

        void _Tidy(bool _Built = false)
        {
            if (_Built && _BUF_SIZE <= _Myres) {
                ::operator delete(_Bx._Ptr);
            }
            _Myres = _BUF_SIZE - 1;
            _Mysize = 0;
            _Bx._Buf[0] = Elem();
        }

        union {
            Elem _Buf[_BUF_SIZE];
            Elem* _Ptr;
        } _Bx;
        size_t _Mysize;
        size_t _Myres;
    };
}

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > String;

// src: PC_PDB_2019 (function names)
bool futGetLastErrorMessage(String& arMessage);

// fr2Assert (bound in the shared symbol map)
void fr2Error(const char* apSystem, int aiLine, const char* apMessage);

// src: PC_PDB_2019 0x14292dd50
void futPrintLastError()
{
    String txt;
    futGetLastErrorMessage(txt);
    fr2Error("FUT System", 0, "Error");
}
}   // namespace f4m_14292dd50

// @f4 0x14292ddb0
// futAssertLastError   lasterror.cpp:179
namespace f4m_14292ddc0 {
void FreeDefaultAlignedAllocation(void* ptr);

namespace std
{
	template<class _Elem> struct char_traits;
	template<class _Ty> class allocator;
	template<class _Elem, class _Traits, class _Alloc> class basic_string;
	typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

extern int lastError_f;

bool futGetLastErrorMessage(std::string& a1);
void fr2Error(const char* a1, int a2, const char* a3);

struct LocalString
{
	char buf[16];
	size_t size;
	size_t capacity;

	LocalString()
	{
		capacity = 15;
		size = 0;
		buf[0] = 0;
	}

	~LocalString()
	{
		if (capacity >= 0x10)
		{
			FreeDefaultAlignedAllocation(*(void**)&buf[0]);
		}
	}
};

// src: PC_PDB_2019 0x14292ddc0
void futAssertLastError()
{
	if (lastError_f != 0)
	{
		{
			LocalString str;
			futGetLastErrorMessage(*(std::string*)&str);
			fr2Error("FUT System", 0, "Error");
		}
		exit(-1);
	}
}
}   // namespace f4m_14292ddc0

// @f4 0x142b50ad0
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b50ae0 {
void atexit_f(void (*)());
void destroy_Generic_object();

void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b50ae0

// @f4 0x142b50ae0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b50af0 {
void destroy_Iostream_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Iostream_object()
{
    atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b50af0

// @f4 0x142b50af0
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b50b00 {
void destroy_System_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_System_object()
{
    atexit_f(destroy_System_object);
}
}   // namespace f4m_142b50b00

// @f4 0x142b50b00
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocnum:155
namespace f4m_142b50b10 {
extern void* std_num_put_id;

void init_id()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142b50b10

// @f4 0x142b50b10
// `dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::id''   xlocnum:155
namespace f4m_142b50b20 {
extern void* std_num_put_id_2;

void init_id_2()
{
    std_num_put_id_2 = 0;
}
}   // namespace f4m_142b50b20

// @f4 0x142c0be40
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0be50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0be50

// @f4 0x142c0be50
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0be60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0be60

// @f4 0x142c0be60
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0be70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0be70

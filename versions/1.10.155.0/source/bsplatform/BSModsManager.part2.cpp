#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <xutility>

// @f4 0x142593f80
// bnet::UgcCreationInfo::AddCategory   ugccreationinfo.h:88
namespace f4m_142593f90 {
// src: reasoned names for the logging controls and string length routine
extern "C"
{
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern void (*DAT_1465a34c0)(void*);
size_t impl_StringUtil_CodePointLength(const char* text);
}

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_FUN_142591640 : std::_Container_base0
{
    CharBlock_FUN_142591640() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_FUN_142591640()
    {
        if (m_begin)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
// src: PC_PDB_2019 0x142577820
class BdkMemoryLogT;
enum LoggerSeverity
{
    kWarning = 4 // src: reasoned name for the null-string diagnostic severity
};

class Logger
{
public:
    template <class Sink>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: PC_PDB_2019 0x142593f90
template <class T>
class StdAllocator;

namespace _detail
{
// src: PC_PDB_2019 0x142594c00
template <class Char, size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString
{
public:
    explicit FixedString(const Char* text) : m_length(0)
    {
        m_buffer[0] = Char();
        m_block.Clear();
        Append(text);
    }

    ~FixedString() {}

private:
    void Append(const Char* text)
    {
        if (!text)
        {
            if (LogNull && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        else
        {
            Append(text, impl_StringUtil_CodePointLength(text));
        }
    }

    void Append(const Char* text, size_t length);

    // src: reasoned names for the string bounds, overflow state and inline buffer
    CharBlock_FUN_142591640 m_block;
    size_t m_length;
    Char m_buffer[Capacity];
};
}

template <size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator>
{
    typedef _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator> Base;

public:
    explicit FixedString(const char* text) : Base(text) {}
};

// src: PC_PDB_2019 0x14259a530
template <class T, size_t Capacity, bool AllowOverflow, class Allocator>
class FixedVector
{
public:
    void push_back(T&& value);

private:
    // src: reasoned names for the vector bounds, overflow state and inline storage
    T* m_begin;
    T* m_end;
    T* m_capacityEnd;
    void* m_allocation;
    typename ::std::aligned_storage<sizeof(T) * Capacity, __alignof(T)>::type m_buffer;
};
}

enum Platform : int; // src: PC_PDB_2019 0x142593f90

template <class T, bool>
class Optional
{
    // src: reasoned names for the presence flag and value
    bool m_hasValue;
    T m_value;
};

// src: PC_PDB_2019 0x142593f90
class UgcCreationInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::StdAllocator<char> CharAllocator;
    typedef _impl::FixedString<64, true, true, CharAllocator> CategoryString;
    typedef _impl::FixedString<10, true, true, CharAllocator> ModString;
    typedef _impl::FixedString<32, true, true, CharAllocator> DlcString;

    _impl::FixedString<128, true, true, CharAllocator> m_title;
    _impl::FixedString<512, true, false, CharAllocator> m_description;
    bool m_notesSet;
    _impl::FixedString<256, true, true, CharAllocator> m_notes;
    _impl::FixedVector<CategoryString, 40, true, _impl::StdAllocator<CategoryString>> m_categories;
    bool m_langSet;
    _impl::FixedString<50, true, true, CharAllocator> m_lang;
    bool m_productNameSet;
    _impl::FixedString<128, true, true, CharAllocator> m_productName;
    _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform>> m_platforms;
    _impl::FixedVector<ModString, 16, true, _impl::StdAllocator<ModString>> m_requiredMods;
    _impl::FixedVector<DlcString, 16, true, _impl::StdAllocator<DlcString>> m_requiredDlcs;
    Optional<bool, true> m_wip;
    Optional<bool, true> m_cc_isCreationClubContent;
    Optional<bool, true> m_isBundle;
    _impl::FixedString<96, true, true, CharAllocator> m_cc_authorEmail;
};

// src: PC_PDB_2019 0x142593f90
void UgcCreationInfo::AddCategory(const char* category)
{
    m_categories.push_back(CategoryString(category));
}
}
}   // namespace f4m_142593f90

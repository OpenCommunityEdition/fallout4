#include "f4_common.h"
#include <new>
#include "Setting.h"


// 1.10.163: 0x142aee3b0
namespace f4m_142aee3b0 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73890;

void FUN_142aee3b0()
{
    new (&DAT_145a73890) std::locale::id(0);
}
}   // namespace f4m_142aee3b0

// 1.10.163: 0x142aee3c0
namespace f4m_142aee3c0 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73898;

void FUN_142aee3c0()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142aee3c0

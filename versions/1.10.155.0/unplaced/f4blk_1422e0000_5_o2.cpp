#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>


// 1.10.163: 0x1422e5010
namespace f4m_1422e5010 {
namespace Scaleform
{
    struct MemoryHeap
    {
        virtual void vfn00();
        virtual void vfn08();
        virtual void vfn10();
        virtual void vfn18();
        virtual void vfn20();
        virtual void vfn28();
        virtual void vfn30();
        virtual void vfn38();
        virtual void vfn40();
        virtual void vfn48();
        virtual void vfn50();
        virtual void vfn58();
        virtual void Free(void* ptr);
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
            NoCaseKey(const String& str) : pStr(&str) {}
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            return (DataDesc*)(HeapTypeBits & ~(size_t)3);
        }

        void Release();
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

void FUN_142122cc0(Scaleform::String* self, const char* pstr);
size_t FUN_142124630(const void* pdataIn, size_t size, size_t seed);
void FUN_142123730(Scaleform::String* self, const Scaleform::String& src);

inline void Scaleform::String::Release()
{
    DataDesc* data = GetData();
    if (_InterlockedExchangeAdd(&data->RefCount, -1) - 1 == 0)
    {
        DAT_146577eb0->Free(data);
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class State
        {
        public:
            uint64_t vtbl;
            uint64_t refCount;
            uint64_t stateType;
        };

        class FontMapImpl;

        class FontMap : public State
        {
        public:
            enum MapFontFlags
            {
                MFF_Original = 0
            };

            class MapEntry
            {
            public:
                String Name;
                float ScaleFactor;
                MapFontFlags Flags;
            };

            FontMapImpl* pImpl;

            // src: PC_PDB_2019 0x1422e5010
            bool GetFontMapping(MapEntry* pentry, const char* pfontName);
        };

        struct FontMapNode
        {
            uint64_t keyOrNext;
            FontMap::MapEntry value;
            uint64_t pad18;
            uint64_t pad20;
        };

        struct FontMapTable
        {
            uint64_t entryCount;
            size_t sizeMask;
            uint64_t unk10;
            uint64_t unk18;
            FontMapNode entries[1];
        };

        class FontMapImpl
        {
        public:
            FontMapTable* pTable;

            inline FontMap::MapEntry* GetAlt(const String::NoCaseKey& key) const;
            inline FontMap::MapEntry* Get(const String& str) const
            {
                String::NoCaseKey key(str);
                return GetAlt(key);
            }
        };
    }
}

int64_t FUN_1422e45d0(const Scaleform::GFx::FontMapImpl* table, const Scaleform::String::NoCaseKey& key, size_t hash);

inline Scaleform::GFx::FontMap::MapEntry* Scaleform::GFx::FontMapImpl::GetAlt(const String::NoCaseKey& key) const
{
    if (pTable == 0)
        return 0;

    String::DataDesc* data = key.pStr->GetData();
    size_t hash = FUN_142124630(data->Data, data->Size & 0x7fffffffffffffffULL, 0x1505);
    int64_t index = FUN_1422e45d0(this, key, pTable->sizeMask & hash);
    if (index >= 0)
    {
        FontMapNode* node = &pTable->entries[index];
        return node ? &node->value : 0;
    }
    return 0;
}

bool Scaleform::GFx::FontMap::GetFontMapping(MapEntry* pentry, const char* pfontName)
{
    if (pImpl)
    {
        String fontName;
        FUN_142122cc0(&fontName, pfontName);

        MapEntry* found = pImpl->Get(fontName);

        fontName.Release();

        if (found)
        {
            FUN_142123730(&pentry->Name, found->Name);
            pentry->ScaleFactor = found->ScaleFactor;
            pentry->Flags = found->Flags;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1422e5010

// 1.10.163: 0x1422e54a0
namespace f4m_1422e54a0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1422e4140(void*, void*, void*);

void FUN_1422e54a0(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1422e4140(apArg1, apArg1, &tmp);
}
}   // namespace f4m_1422e54a0

// 1.10.163: 0x1422e5810
namespace f4m_1422e5810 {
struct LogMessageId { unsigned int Id; LogMessageId(unsigned int i) : Id(i) {} };

class Log
{
public:
    virtual void v0();
    virtual void LogMessageVarg(const LogMessageId& type, const char* pfmt, va_list argList);
};

class LogBase_Stream
{
public:
    virtual void vfn0();
    void FUN_1422e5810(const char* pfmt, ...) const;
};

Log* FUN_1422fa150(const LogBase_Stream* self);

void LogBase_Stream::FUN_1422e5810(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Log* log = FUN_1422fa150(this);
    if (log)
        log->LogMessageVarg(LogMessageId(0x31000), pfmt, argList);
    va_end(argList);
}
}   // namespace f4m_1422e5810

#include "f4_common.h"
#include <new>

// @f4 0x14149a2b0
// std::deque<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> >::pop_front   deque:1454
namespace f4m_14149a2c0 {
extern "C" void op_delete(void* ptr);

struct FUN_14149a2c0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct FUN_14149a2c0_Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" void std_deque_pop_front(FUN_14149a2c0_Struct* self)
{
    if (self->unk20 == 0)
        return;

    uint64_t index = (self->unk10 - 1) & self->unk18;
    FUN_14149a2c0_Entry* entry = reinterpret_cast<FUN_14149a2c0_Entry*>(
        reinterpret_cast<uint64_t*>(self->unk08)[index]);

    if (entry->unk30 >= 0x10)
        op_delete(reinterpret_cast<void*>(entry->unk18));

    entry->unk30 = 0xF;
    entry->unk28 = 0;
    *reinterpret_cast<uint8_t*>(&entry->unk18) = 0;

    if (--self->unk20 == 0)
    {
        self->unk18 = 0;
        return;
    }
    ++self->unk18;
}
}   // namespace f4m_14149a2c0

// @f4 0x14149a320
// std::deque<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo> >::pop_front   deque:1454
namespace f4m_14149a330 {
extern "C" void op_delete(void* ptr);

struct FUN_14149a2c0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct FUN_14149a2c0_Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" void std_deque_pop_front_2(FUN_14149a2c0_Struct* self)
{
    if (self->unk20 == 0)
        return;

    uint64_t index = (self->unk10 - 1) & self->unk18;
    FUN_14149a2c0_Entry* entry = reinterpret_cast<FUN_14149a2c0_Entry*>(
        reinterpret_cast<uint64_t*>(self->unk08)[index]);

    if (entry->unk30 >= 0x10)
        op_delete(reinterpret_cast<void*>(entry->unk18));

    entry->unk30 = 0xF;
    entry->unk28 = 0;
    *reinterpret_cast<uint8_t*>(&entry->unk18) = 0;

    if (--self->unk20 == 0)
    {
        self->unk18 = 0;
        return;
    }
    ++self->unk18;
}
}   // namespace f4m_14149a330

// @f4 0x14149a8f0
// std::deque<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> >::push_back   deque:1485
namespace f4m_14149a900 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// ::operator new (bound in the shared symbol map under the engine's allocator name)
void* op_new(size_t _Size);

namespace Json {
    // src: PC_PDB_2019 (class names and copy constructor)
    class OurReader {
    public:
        class ErrorInfo {
        public:
            ErrorInfo(const ErrorInfo& arOther);

            uint8_t unk00[0x40];
        };
    };
}

typedef Json::OurReader::ErrorInfo ErrorInfo;

// std::deque<ErrorInfo> (VS2012: proxy, block map, map size, first offset, size; one element per block).
// src: PC_PDB_2019 (class name)
class ErrorInfoDeque {
public:
    enum {
        _DEQUESIZ = 1   // sizeof(ErrorInfo) > 16
    };

    // The allocator wrapper's construct, which forwards to the allocator's (std::_Wrap_alloc).
    struct ElementAllocator {
        void construct(ErrorInfo* _Ptr, const ErrorInfo& _Val) { ::new (static_cast<void*>(_Ptr)) ErrorInfo(_Val); }
    };
    struct WrapAlloc {
        ErrorInfo* allocate(size_t _Count)
        {
            void* _Ptr = nullptr;
            if (_Count == 0) {
            } else if ((static_cast<size_t>(-1) / sizeof(ErrorInfo) < _Count) || (_Ptr = op_new(_Count * sizeof(ErrorInfo))) == nullptr) {
                std::_Xbad_alloc();
            }
            return static_cast<ErrorInfo*>(_Ptr);
        }
        void construct(ErrorInfo* _Ptr, const ErrorInfo& _Val)
        {
            ElementAllocator al;
            al.construct(_Ptr, _Val);
        }
    };

    WrapAlloc _Getal() const { return WrapAlloc(); }
    size_t _Getblock(size_t _Off) const { return (_Off / _DEQUESIZ) & (_Mapsize - 1); }

    void push_back(const ErrorInfo& _Val);
    void _Growmap(size_t _Count);

    void* _Myproxy;
    ErrorInfo** _Map;
    size_t _Mapsize;
    size_t _Myoff;
    size_t _Mysize;
};

// std::deque<ErrorInfo>::_Growmap (bound in the shared symbol map)
void std_deque_Growmap(ErrorInfoDeque* apDeque, size_t _Count);

// src: PC_PDB_2019 0x14149a900 (std::deque<Json::OurReader::ErrorInfo>::push_back)
void ErrorInfoDeque::push_back(const ErrorInfo& _Val)
{
    if ((_Myoff + _Mysize) % _DEQUESIZ == 0 && _Mapsize <= (_Mysize + _DEQUESIZ) / _DEQUESIZ) {
        std_deque_Growmap(this, 1);
    }
    _Myoff &= _Mapsize * _DEQUESIZ - 1;
    const size_t _Newoff = _Myoff + _Mysize;
    const size_t _Block = _Getblock(_Newoff);
    if (_Map[_Block] == nullptr) {
        _Map[_Block] = _Getal().allocate(_DEQUESIZ);
    }
    _Getal().construct(_Map[_Block] + _Newoff % _DEQUESIZ, _Val);
    ++_Mysize;
}
}   // namespace f4m_14149a900

// @f4 0x14149aa70
// std::vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >::push_back   vector:836
namespace f4m_14149aa80 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_14149aa80

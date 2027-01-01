#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <algorithm>
#include <stdio.h>
#include <stdarg.h>
#include <xutility>


// 1.10.163: 0x140551ab8
namespace f4m_140551ab8 {
// The stream classes the run-time library supplies, laid out the way the executable uses them (the layout is the one
// the constructor of the string stream at 0x140549340 stores its tables at).
namespace std
{
    template <class E> struct char_traits;
    template <class E> class allocator;

    // flags and settings that every stream shares
    class ios_base
    {
    public:
        virtual ~ios_base();

        unsigned long long _Stdstr;   // 0x08
        int _Mystate;                 // 0x10
        int _Except;                  // 0x14
        int _Fmtfl;                   // 0x18
        unsigned long long _Prec;     // 0x20
        unsigned long long _Wide;     // 0x28
        void* _Arr;                   // 0x30
        void* _Calls;                 // 0x38
        void* _Ploc;                  // 0x40
    };

    // the state an input stream and an output stream share
    template <class E, class T>
    class basic_ios : public ios_base
    {
    public:
        virtual ~basic_ios();
        virtual void _Add_vtordisp1();
        virtual void _Add_vtordisp2();

        void* _Mystrbuf;   // 0x48
        void* _Tiestr;     // 0x50
        E _Fillch;         // 0x58
    };

    // a stream buffer
    template <class E>
    class basic_streambuf
    {
    public:
        basic_streambuf()
        {
        }

        virtual ~basic_streambuf();

        E* _Gfirst;      // 0x08
        E* _Pfirst;      // 0x10
        E** _IGfirst;    // 0x18
        E** _IPfirst;    // 0x20
        E* _Gnext;       // 0x28
        E* _Pnext;       // 0x30
        E** _IGnext;     // 0x38
        E** _IPnext;     // 0x40
        int _Gcount;     // 0x48
        int _Pcount;     // 0x4c
        int* _IGcount;   // 0x50
        int* _IPcount;   // 0x58
        void* _Plocale;  // 0x60
    };

    // the input half of a stream pair: it replaces the first of the two shared helpers
    template <class E, class T>
    class basic_istream : virtual public basic_ios<E, T>
    {
    public:
        virtual ~basic_istream();
        __declspec(dllimport) virtual void _Add_vtordisp1();

    protected:
        unsigned long long _Chcount;   // 0x08
    };

    // the output half of a stream pair: it replaces the second of the two shared helpers
    template <class E, class T>
    class basic_ostream : virtual public basic_ios<E, T>
    {
    public:
        virtual ~basic_ostream();
        __declspec(dllimport) virtual void _Add_vtordisp2();
    };

    // the stream buffer as the library's stream pair sees it
    namespace FUN_142c17750
    {
        struct streambuf;
    }

    // each half of a pair overrides a different helper of the shared state, so the pair inherits both by dominance
#pragma warning(push)
#pragma warning(disable: 4250)

    // a stream that reads and writes; its constructor is the library's
    template <class E, class T>
    class basic_iostream : public basic_istream<E, T>, public basic_ostream<E, T>
    {
    public:
        __declspec(dllimport) basic_iostream(FUN_142c17750::streambuf* _Strbuf);

        virtual ~basic_iostream();
    };

    // a stream buffer that keeps its characters in a string of its own
    template <class E>
    class basic_stringbuf : public basic_streambuf<E>
    {
    public:
        basic_stringbuf(int)
        {
        }

        virtual ~basic_stringbuf();

        unsigned long long _Seekhigh;   // 0x68
        int _Mystate;                   // 0x70
    };

    // a stream over a string of its own; its table for the shared state holds the input half's and the output half's
    // helper, each reached from the shared state by a compiler-written entry (0x140551aa4 and 0x140551ab8)
    template <class E, class T, class A>
    class basic_stringstream : public basic_iostream<E, T>
    {
    public:
        basic_stringstream(int _Mode)
            : basic_iostream<E, T>((FUN_142c17750::streambuf*)&_Stringbuffer), _Stringbuffer(_Mode)
        {
        }

        virtual ~basic_stringstream();

        basic_stringbuf<E> _Stringbuffer;   // 0x18
    };

#pragma warning(pop)
}

// The table of the string stream is built where its constructor is used.
template std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>::basic_stringstream(int);
}   // namespace f4m_140551ab8

// 1.10.163: 0x140551ad0
namespace f4m_140551ad0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142ca2408[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142ca2408), kCallable(a) {}
};

void* FUN_140551ad0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_140551ad0

// 1.10.163: 0x140551b50
namespace f4m_140551b50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_13e98d26...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2708;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda13e98d26
{
};

struct Lambda13e98d26FuncImpl
{
    template <class Other>
    Lambda13e98d26FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2708), callee(func), allocator(al)
    {
    }
    Lambda13e98d26FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda13e98d26 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda13e98d26FuncImpl* Lambda13e98d26FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda13e98d26FuncImpl(callee);
    return static_cast<Lambda13e98d26FuncImpl*>(where);
}
}   // namespace f4m_140551b50

// 1.10.163: 0x140551bc0
namespace f4m_140551bc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2448;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2d6b8ee094eebaded7bb8a988c4d0739>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_2d6b8ee0_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2448;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140551bc0

// 1.10.163: 0x140551ce0
namespace f4m_140551ce0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_37beb9fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2748;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda37beb9fc
{
};

struct Lambda37beb9fcFuncImpl
{
    template <class Other>
    Lambda37beb9fcFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2748), callee(func), allocator(al)
    {
    }
    Lambda37beb9fcFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda37beb9fc callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda37beb9fcFuncImpl* Lambda37beb9fcFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda37beb9fcFuncImpl(callee);
    return static_cast<Lambda37beb9fcFuncImpl*>(where);
}
}   // namespace f4m_140551ce0

// 1.10.163: 0x140551d50
namespace f4m_140551d50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_48efb91e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2788;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda48efb91e
{
};

struct Lambda48efb91eFuncImpl
{
    template <class Other>
    Lambda48efb91eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2788), callee(func), allocator(al)
    {
    }
    Lambda48efb91eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda48efb91e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda48efb91eFuncImpl* Lambda48efb91eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda48efb91eFuncImpl(callee);
    return static_cast<Lambda48efb91eFuncImpl*>(where);
}
}   // namespace f4m_140551d50

// 1.10.163: 0x140551dc0
namespace f4m_140551dc0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2588;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4ebcbf817bc4f7282d9d2977d2448ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_4ebcbf81_Copy(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2588;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140551dc0

// 1.10.163: 0x140551e60
namespace f4m_140551e60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142ca22c8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct RenderCallback
{
    const void* dispatch;
    uint8_t callable;
    uint8_t allocator;

    RenderCallback* FUN_140551e60(void* destination) const;
};

RenderCallback* RenderCallback::FUN_140551e60(void* destination) const
{
    if (!destination)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        destination = FUN_141b0efd0(&DAT_1438cc980, sizeof(RenderCallback), 0, false);
        if (!destination)
            std::_Xbad_alloc();
    }
    RenderCallback* copy = static_cast<RenderCallback*>(destination);
    copy->dispatch = DAT_142ca22c8;
    return copy;
}
}   // namespace f4m_140551e60

// 1.10.163: 0x140551ec0
namespace f4m_140551ec0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_8011a55e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2648;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda8011a55e
{
};

struct Lambda8011a55eFuncImpl
{
    template <class Other>
    Lambda8011a55eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2648), callee(func), allocator(al)
    {
    }
    Lambda8011a55eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda8011a55e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda8011a55eFuncImpl* Lambda8011a55eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda8011a55eFuncImpl(callee);
    return static_cast<Lambda8011a55eFuncImpl*>(where);
}
}   // namespace f4m_140551ec0

// 1.10.163: 0x140551f30
namespace f4m_140551f30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_80b87164...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca26c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda80b87164
{
};

struct Lambda80b87164FuncImpl
{
    template <class Other>
    Lambda80b87164FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca26c8), callee(func), allocator(al)
    {
    }
    Lambda80b87164FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda80b87164 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda80b87164FuncImpl* Lambda80b87164FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda80b87164FuncImpl(callee);
    return static_cast<Lambda80b87164FuncImpl*>(where);
}
}   // namespace f4m_140551f30

// 1.10.163: 0x140551fa0
namespace f4m_140551fa0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142ca2548[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142ca2548), kCallable(a) {}
};

void* FUN_140551fa0(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_140551fa0

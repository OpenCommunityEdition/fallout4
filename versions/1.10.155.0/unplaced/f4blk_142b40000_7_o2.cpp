#include "f4_common.h"
#include <new>
#include <stdlib.h>


// 1.10.163: 0x142b47000
namespace f4m_142b47000 {
void FUN_142936bcc(void (*)());
void FUN_142c06ef0();

void FUN_142b47000()
{
    FUN_142936bcc(FUN_142c06ef0);
}
}   // namespace f4m_142b47000

// 1.10.163: 0x142b47010
namespace f4m_142b47010 {
void FUN_142936bcc(void (*)());
void FUN_142c06f00();

void FUN_142b47010()
{
    FUN_142936bcc(FUN_142c06f00);
}
}   // namespace f4m_142b47010

// 1.10.163: 0x142b47020
namespace f4m_142b47020 {
void FUN_142936bcc(void (*)());
void FUN_142c06f10();

void FUN_142b47020()
{
    FUN_142936bcc(FUN_142c06f10);
}
}   // namespace f4m_142b47020

// 1.10.163: 0x142b47030
namespace f4m_142b47030 {
extern void* DAT_145a73890;

void FUN_142b47030()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b47030

// 1.10.163: 0x142b47040
namespace f4m_142b47040 {
extern void* DAT_145a73898;

void FUN_142b47040()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b47040

// 1.10.163: 0x142b47050
namespace f4m_142b47050 {
void FUN_142936bcc(void (*)());
void FUN_142c06f20();

void FUN_142b47050()
{
    FUN_142936bcc(FUN_142c06f20);
}
}   // namespace f4m_142b47050

// 1.10.163: 0x142b47060
namespace f4m_142b47060 {
void FUN_142936bcc(void (*)());
void FUN_142c06f30();

void FUN_142b47060()
{
    FUN_142936bcc(FUN_142c06f30);
}
}   // namespace f4m_142b47060

// 1.10.163: 0x142b47070
namespace f4m_142b47070 {
void FUN_142936bcc(void (*)());
void FUN_142c06f40();

void FUN_142b47070()
{
    FUN_142936bcc(FUN_142c06f40);
}
}   // namespace f4m_142b47070

// 1.10.163: 0x142b47080
namespace f4m_142b47080 {
extern void* DAT_145a73890;

void FUN_142b47080()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b47080

// 1.10.163: 0x142b47090
namespace f4m_142b47090 {
extern void* DAT_145a73898;

void FUN_142b47090()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b47090

// 1.10.163: 0x142b470a0
namespace f4m_142b470a0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f50();

void FUN_142b470a0()
{
    FUN_142936bcc(FUN_142c06f50);
}
}   // namespace f4m_142b470a0

// 1.10.163: 0x142b470b0
namespace f4m_142b470b0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f60();

void FUN_142b470b0()
{
    FUN_142936bcc(FUN_142c06f60);
}
}   // namespace f4m_142b470b0

// 1.10.163: 0x142b470c0
namespace f4m_142b470c0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f70();

void FUN_142b470c0()
{
    FUN_142936bcc(FUN_142c06f70);
}
}   // namespace f4m_142b470c0

// 1.10.163: 0x142b470d0
namespace f4m_142b470d0 {
extern void* DAT_145a73890;

void FUN_142b470d0()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b470d0

// 1.10.163: 0x142b470e0
namespace f4m_142b470e0 {
extern void* DAT_145a73898;

void FUN_142b470e0()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b470e0

// 1.10.163: 0x142b470f0
namespace f4m_142b470f0 {
void FUN_142936bcc(void (*)());
void FUN_142c06f80();

void FUN_142b470f0()
{
    FUN_142936bcc(FUN_142c06f80);
}
}   // namespace f4m_142b470f0

// 1.10.163: 0x142b47100
namespace f4m_142b47100 {
void FUN_142936bcc(void (*)());
void FUN_142c06f90();

void FUN_142b47100()
{
    FUN_142936bcc(FUN_142c06f90);
}
}   // namespace f4m_142b47100

// 1.10.163: 0x142b47110
namespace f4m_142b47110 {
void FUN_142936bcc(void (*)());
void FUN_142c06fa0();

void FUN_142b47110()
{
    FUN_142936bcc(FUN_142c06fa0);
}
}   // namespace f4m_142b47110

// 1.10.163: 0x142b47120
namespace f4m_142b47120 {
extern void* DAT_145a73890;

void FUN_142b47120()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b47120

// 1.10.163: 0x142b47130
namespace f4m_142b47130 {
extern void* DAT_145a73898;

void FUN_142b47130()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b47130

// 1.10.163: 0x142b47140
namespace f4m_142b47140 {
// The pool's allocator: a pair of callbacks, built and copied by out-of-line helpers.
namespace FUN_1425a7e60
{
    struct PoolCallbacks
    {
        PoolCallbacks(void* allocateFn, void* releaseFn);
        PoolCallbacks() {}
        ~PoolCallbacks() {}

        void* allocate;
        void* release;
    };
}
using FUN_1425a7e60::PoolCallbacks;

PoolCallbacks* FUN_1425a7e40(PoolCallbacks* dest, const PoolCallbacks& src);  // copies the pair

extern char DAT_14257a1b0;
extern char DAT_14257ab30;

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (vtable ??_7IPool@_impl@bnet@@6B@): the pool interface.
        class IPool
        {
        public:
            virtual ~IPool();
        };

        // src: RTTI (vtable ??_7?$FixedPool@$0CIAAA@$02@_impl@bnet@@6B@): COUNT blocks of SIZE bytes.
        template <unsigned int SIZE, unsigned int COUNT>
        class FixedPool : public IPool
        {
        public:
            FixedPool(const PoolCallbacks& callbacks)
            {
                FUN_1425a7e40(&m_callbacks, callbacks);
                memset(&m_used, 0, sizeof(m_used));
                for (unsigned int i = 0; i < COUNT; ++i)
                    m_free[i] = m_blocks[i];
            }

            virtual void* Allocate();

            PoolCallbacks m_callbacks;          // +0x08
            unsigned char m_blocks[COUNT][SIZE]; // +0x18
            unsigned char* m_free[COUNT];       // +0x78018
            unsigned __int64 m_used;            // +0x78030
        };
    }
}

extern bnet::_impl::FixedPool<0x28000, 3> DAT_1466a4cf0;

void FUN_142c06fb0();  // atexit destructor of the pool

// src: reasoned. Static initializer of bnet's fixed 3 x 160 KB block pool.
void FUN_142b47140()
{
    DAT_1466a4cf0.FixedPool<0x28000, 3>::FixedPool(PoolCallbacks(&DAT_14257a1b0, &DAT_14257ab30));
    atexit(FUN_142c06fb0);
}
}   // namespace f4m_142b47140

// 1.10.163: 0x142b474a0
namespace f4m_142b474a0 {
class BSFixedString;

extern BSFixedString DAT_14671e570;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07170();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b474a0()
{
    FUN_141b41d40(&DAT_14671e570, "ScriptObject");
    FUN_142936bcc(FUN_142c07170);
}
}   // namespace f4m_142b474a0

// 1.10.163: 0x142b474d0
namespace f4m_142b474d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e550[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07180();

void FUN_142b474d0()
{
    FUN_141b41d40(DAT_14671e550, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07180);
}
}   // namespace f4m_142b474d0

// 1.10.163: 0x142b47500
namespace f4m_142b47500 {
class BSFixedString;

extern BSFixedString DAT_14671e568;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07190();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47500()
{
    FUN_141b41d40(&DAT_14671e568, "self");
    FUN_142936bcc(FUN_142c07190);
}
}   // namespace f4m_142b47500

// 1.10.163: 0x142b47530
namespace f4m_142b47530 {
class BSFixedString;

extern BSFixedString DAT_14671e560;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47530()
{
    FUN_141b41d40(&DAT_14671e560, "::State");
    FUN_142936bcc(FUN_142c071a0);
}
}   // namespace f4m_142b47530

// 1.10.163: 0x142b47560
namespace f4m_142b47560 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e558[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c071b0();

void FUN_142b47560()
{
    FUN_141b41d40(DAT_14671e558, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c071b0);
}
}   // namespace f4m_142b47560

// 1.10.163: 0x142b47590
namespace f4m_142b47590 {
class BSFixedString;

extern BSFixedString DAT_14671e5a0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071c0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47590()
{
    FUN_141b41d40(&DAT_14671e5a0, "ScriptObject");
    FUN_142936bcc(FUN_142c071c0);
}
}   // namespace f4m_142b47590

// 1.10.163: 0x142b475c0
namespace f4m_142b475c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e580[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c071d0();

void FUN_142b475c0()
{
    FUN_141b41d40(DAT_14671e580, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c071d0);
}
}   // namespace f4m_142b475c0

// 1.10.163: 0x142b475f0
namespace f4m_142b475f0 {
class BSFixedString;

extern BSFixedString DAT_14671e598;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071e0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b475f0()
{
    FUN_141b41d40(&DAT_14671e598, "self");
    FUN_142936bcc(FUN_142c071e0);
}
}   // namespace f4m_142b475f0

// 1.10.163: 0x142b47620
namespace f4m_142b47620 {
class BSFixedString;

extern BSFixedString DAT_14671e590;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c071f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b47620()
{
    FUN_141b41d40(&DAT_14671e590, "::State");
    FUN_142936bcc(FUN_142c071f0);
}
}   // namespace f4m_142b47620

// 1.10.163: 0x142b47650
namespace f4m_142b47650 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671e588[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07200();

void FUN_142b47650()
{
    FUN_141b41d40(DAT_14671e588, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07200);
}
}   // namespace f4m_142b47650

// 1.10.163: 0x142b47680
namespace f4m_142b47680 {
void FUN_142936bcc(void (*)());
void FUN_142c07210();

void FUN_142b47680()
{
    FUN_142936bcc(FUN_142c07210);
}
}   // namespace f4m_142b47680

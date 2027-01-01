#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142110080
// SWFToCodeFunctionHandler::~SWFToCodeFunctionHandler   swftocodefunctionhandler.cpp:27
namespace f4m_142110090 {
struct DispatchObject142110090 { const void* dispatch; };
extern const char DAT_142d274e0[];
void Scaleform_RefCountImplCore_dtor(DispatchObject142110090* self);

void SWFToCodeFunctionHandler_dtor(DispatchObject142110090* self)
{
    self->dispatch = DAT_142d274e0;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_142110090

// @f4 0x1421100a0
// SWFToCodeFunctionHandler::RegisterCodeObject   swftocodefunctionhandler.cpp:34
namespace f4m_1421100b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern unsigned char strCodeObjName_f[];
extern unsigned char strCreateFuncName_f[];
extern void* nsSWFFunctionHandler_spMovie;
extern void* nsSWFFunctionHandler_CodeObj;
extern int DAT_146577ef0;
extern void* DAT_146577ef8;
void* BSFixedString_QString(void*);
unsigned char Value_ObjectInterface_GetMember(void*, void*, void*, void*, unsigned char);
unsigned char Value_ObjectInterface_HasMember(void*, void*, void*, unsigned char);
void* Value_ObjectInterface_Invoke(void*, void*, void*, void*, __int64, __int64, unsigned char);
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* GFx_Movie_Release(void*);
void* Scaleform_RefCountImpl_AddRef(void*);

void SWFToCodeFunctionHandler_RegisterCodeObject(Object2* apArg1, void* apArg2, Object* apArg3)
{
    if ((apArg3->m8 & 0x8f) != 0)
    {
        void* result = BSFixedString_QString(strCodeObjName_f);
        unsigned char isDisplayObject = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
        unsigned char result2 = Value_ObjectInterface_GetMember(apArg3->m0, apArg3->m10, result, &nsSWFFunctionHandler_CodeObj, isDisplayObject);
        if (result2 != 0)
        {
            if ((DAT_146577ef0 & 0x8f) != 1)
            {
                if (apArg2 != 0)
                {
                    Scaleform_RefCountImpl_AddRef(apArg2);
                }
                if (nsSWFFunctionHandler_spMovie != 0)
                {
                    GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
                }
                nsSWFFunctionHandler_spMovie = apArg2;
                apArg1->vf2();
                void* result6 = BSFixedString_QString(strCreateFuncName_f);
                unsigned char isDisplayObject2 = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
                unsigned char result7 = Value_ObjectInterface_HasMember(apArg3->m0, apArg3->m10, result6, isDisplayObject2);
                if (result7 != 0)
                {
                    void* result8 = BSFixedString_QString(strCreateFuncName_f);
                    unsigned char isDisplayObject3 = ((apArg3->m8 & 0x8f) == 0xa) ? 1 : 0;
                    Value_ObjectInterface_Invoke(apArg3->m0, apArg3->m10, 0, result8, 0, 0, isDisplayObject3);
                }
                if (nsSWFFunctionHandler_spMovie != 0)
                {
                    GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
                }
                nsSWFFunctionHandler_spMovie = 0;
                unsigned int flags = DAT_146577ef0;
                if ((((uint8_t)(flags >> 6) & 1)) != 0)
                {
                    Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, DAT_146577ef8);
                    nsSWFFunctionHandler_CodeObj = 0;
                }
                DAT_146577ef0 = 0;
            }
        }
    }
}
}   // namespace f4m_1421100b0

// @f4 0x142110210
// SWFToCodeFunctionHandler::UnregisterCodeObject   swftocodefunctionhandler.cpp:54
namespace f4m_142110220 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

extern unsigned int DAT_146577ef0;
extern unsigned char strCodeObjName_f[];
extern unsigned char strCleanupFuncName_f[];
extern void* nsSWFFunctionHandler_CodeObj;
extern void* DAT_146577ef8;
void* BSFixedString_QString(void*);
unsigned char Value_ObjectInterface_GetMember(void*, void*, void*, void*, unsigned char);
unsigned char Value_ObjectInterface_HasMember(void*, void*, void*, bool);
void* Value_ObjectInterface_Invoke(void*, void*, int, void*, __int64, __int64, unsigned char);
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Value_ObjectInterface_SetMember(void*, void*, void*, void*, unsigned char);

void SWFToCodeFunctionHandler_UnregisterCodeObject(void* apArg1, Object* apArg2)
{
    if ((apArg2->m8 & 0x8f) != 0)
    {
        void* result = BSFixedString_QString(strCodeObjName_f);
        unsigned char result2 = Value_ObjectInterface_GetMember(apArg2->m0, apArg2->m10, result, &nsSWFFunctionHandler_CodeObj, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
        if (result2 != 0)
        {
            if ((DAT_146577ef0 & 0x8f) != 1)
            {
                void* result3 = BSFixedString_QString(strCleanupFuncName_f);
                unsigned char result4 = Value_ObjectInterface_HasMember(apArg2->m0, apArg2->m10, result3, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
                if (result4 != 0)
                {
                    void* result5 = BSFixedString_QString(strCleanupFuncName_f);
                    Value_ObjectInterface_Invoke(apArg2->m0, apArg2->m10, 0, result5, 0, 0, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
                }
                if ((((uint8_t)(DAT_146577ef0 >> 6) & 1)) != 0)
                {
                    Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, DAT_146577ef8);
                    nsSWFFunctionHandler_CodeObj = 0;
                }
                DAT_146577ef0 = 0;
                void* result8 = BSFixedString_QString(strCodeObjName_f);
                Value_ObjectInterface_SetMember(apArg2->m0, apArg2->m10, result8, &nsSWFFunctionHandler_CodeObj, (((*(int*)&apArg2->m8) & 0x8f) == 0xa));
            }
        }
    }
}
}   // namespace f4m_142110220

// @f4 0x142110360
// SWFToCodeFunctionHandler::MapCodeObjectFunctions   swftocodefunctionhandler.cpp:84
namespace f4m_142110370 {
class ButtonBarMenu;

// src: RTTI (slot 2 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void SWFToCodeFunctionHandler_MapCodeObjectFunctions(ButtonBarMenu* object)
{
}
}   // namespace f4m_142110370

// @f4 0x142110370
// SWFToCodeFunctionHandler::Call   swftocodefunctionhandler.cpp:93
namespace f4m_142110380 {
class ButtonBarMenu;

// src: RTTI (slot 1 of ButtonBarMenu's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void SWFToCodeFunctionHandler_Call(ButtonBarMenu* object)
{
}
}   // namespace f4m_142110380

// @f4 0x142110380
// SWFToCodeFunctionHandler::MapCodeMethodToASFunction   swftocodefunctionhandler.cpp:71
namespace f4m_142110390 {
struct ScratchBuffer {
    void* data;
    uint32_t flags;
    void* owner;

    bool IsHeapAllocated() const
    {
        return (flags >> 6) & 1;
    }

    ScratchBuffer()
        : data(0)
    {
        flags = 0;
    }
};

extern void* nsSWFFunctionHandler_spMovie;
extern void* nsSWFFunctionHandler_CodeObj;
extern uint32_t DAT_146577ef0;
extern void* DAT_146577ef8;

void GFx_Movie_CreateFunction(void* context, ScratchBuffer* buffer, void* source, int64_t length);
void Value_ObjectInterface_SetMember(void* target, void* extra, void* destination, ScratchBuffer* buffer, bool flag);
void Value_ObjectInterface_ObjectRelease(void* data, ScratchBuffer* buffer, void* owner);

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* source, void* destination, int length)
{
    if (nsSWFFunctionHandler_spMovie && (DAT_146577ef0 & 0x8f) != 1) {
        ScratchBuffer buffer;
        GFx_Movie_CreateFunction(nsSWFFunctionHandler_spMovie, &buffer, source, length);
        Value_ObjectInterface_SetMember(nsSWFFunctionHandler_CodeObj, DAT_146577ef8, destination, &buffer, (DAT_146577ef0 & 0x8f) == 10);
        if (buffer.IsHeapAllocated())
            Value_ObjectInterface_ObjectRelease(buffer.data, &buffer, buffer.owner);
    }
}
}   // namespace f4m_142110390

// @f4 0x142b153e0
// nsSWFFunctionHandler::`dynamic initializer for 'CodeObj''   swftocodefunctionhandler.cpp:22
namespace f4m_142b153f0 {
void nsSWFFunctionHandler_destroy_CodeObj();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void nsSWFFunctionHandler_init_CodeObj()
{
    atexit_f(nsSWFFunctionHandler_destroy_CodeObj);
}
}   // namespace f4m_142b153f0

// @f4 0x142b153f0
// nsSWFFunctionHandler::`dynamic initializer for 'spMovie''   swftocodefunctionhandler.cpp:21
namespace f4m_142b15400 {
void nsSWFFunctionHandler_destroy_spMovie();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void nsSWFFunctionHandler_init_spMovie()
{
    atexit_f(nsSWFFunctionHandler_destroy_spMovie);
}
}   // namespace f4m_142b15400

// @f4 0x142b15400
// nsSWFFunctionHandler::`dynamic initializer for 'strCleanupFuncName''   swftocodefunctionhandler.cpp:19
namespace f4m_142b15410 {
class BSFixedString;

extern BSFixedString strCleanupFuncName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void nsSWFFunctionHandler_destroy_strCleanupFuncName();
extern int atexit_f(void (*cleanup)());

void nsSWFFunctionHandler_init_strCleanupFuncName()
{
    BSFixedString_ctor(&strCleanupFuncName_f, "onCodeObjDestruction");
    atexit_f(nsSWFFunctionHandler_destroy_strCleanupFuncName);
}
}   // namespace f4m_142b15410

// @f4 0x142b15430
// nsSWFFunctionHandler::`dynamic initializer for 'strCodeObjName''   swftocodefunctionhandler.cpp:17
namespace f4m_142b15440 {
class BSFixedString;

extern BSFixedString strCodeObjName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void nsSWFFunctionHandler_destroy_strCodeObjName();
extern int atexit_f(void (*cleanup)());

void nsSWFFunctionHandler_init_strCodeObjName()
{
    BSFixedString_ctor(&strCodeObjName_f, "BGSCodeObj");
    atexit_f(nsSWFFunctionHandler_destroy_strCodeObjName);
}
}   // namespace f4m_142b15440

// @f4 0x142b15460
// nsSWFFunctionHandler::`dynamic initializer for 'strCreateFuncName''   swftocodefunctionhandler.cpp:18
namespace f4m_142b15470 {
class BSFixedString;

extern BSFixedString strCreateFuncName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void nsSWFFunctionHandler_destroy_strCreateFuncName();
extern int atexit_f(void (*cleanup)());

void nsSWFFunctionHandler_init_strCreateFuncName()
{
    BSFixedString_ctor(&strCreateFuncName_f, "onCodeObjCreate");
    atexit_f(nsSWFFunctionHandler_destroy_strCreateFuncName);
}
}   // namespace f4m_142b15470

// @f4 0x142c01170
// nsSWFFunctionHandler::`dynamic atexit destructor for 'CodeObj''
namespace f4m_142c01180 {
extern void* nsSWFFunctionHandler_CodeObj;
extern uint32_t DAT_146577ef0;
extern void* DAT_146577ef8;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void nsSWFFunctionHandler_destroy_CodeObj()
{
    const bool isSet = (DAT_146577ef0 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(nsSWFFunctionHandler_CodeObj, &nsSWFFunctionHandler_CodeObj, DAT_146577ef8);
        nsSWFFunctionHandler_CodeObj = 0;
    }
    DAT_146577ef0 = 0;
}
}   // namespace f4m_142c01180

// @f4 0x142c011c0
// nsSWFFunctionHandler::`dynamic atexit destructor for 'spMovie''
namespace f4m_142c011d0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* nsSWFFunctionHandler_spMovie;

void GFx_Movie_Release(void* instance);

void nsSWFFunctionHandler_destroy_spMovie()
{
    if (nsSWFFunctionHandler_spMovie) {
        GFx_Movie_Release(nsSWFFunctionHandler_spMovie);
    }
}
}   // namespace f4m_142c011d0

// @f4 0x142c011e0
// nsSWFFunctionHandler::`dynamic atexit destructor for 'strCleanupFuncName''
namespace f4m_142c011f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCleanupFuncName_f;
void BSFixedString_dtor(void *object);

void nsSWFFunctionHandler_destroy_strCleanupFuncName() { BSFixedString_dtor(&strCleanupFuncName_f); }
}   // namespace f4m_142c011f0

// @f4 0x142c011f0
// nsSWFFunctionHandler::`dynamic atexit destructor for 'strCodeObjName''
namespace f4m_142c01200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCodeObjName_f;
void BSFixedString_dtor(void *object);

void nsSWFFunctionHandler_destroy_strCodeObjName() { BSFixedString_dtor(&strCodeObjName_f); }
}   // namespace f4m_142c01200

// @f4 0x142c01200
// nsSWFFunctionHandler::`dynamic atexit destructor for 'strCreateFuncName''
namespace f4m_142c01210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCreateFuncName_f;
void BSFixedString_dtor(void *object);

void nsSWFFunctionHandler_destroy_strCreateFuncName() { BSFixedString_dtor(&strCreateFuncName_f); }
}   // namespace f4m_142c01210

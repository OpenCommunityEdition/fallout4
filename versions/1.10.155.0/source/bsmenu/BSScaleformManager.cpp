#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142110960
// BSScaleformManager::~BSScaleformManager   bsscaleformmanager.cpp:278
namespace f4m_142110970 {
extern "C" const unsigned char DAT_142eb9078[];
extern "C" const unsigned char DAT_142eb9090[];
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned DAT_1438cce00;
extern "C" unsigned __int64 DAT_1458de410;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" unsigned __int64 DAT_146577f10;

extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool isStack);
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* pFence);
extern "C" void BSGraphics_Renderer_Lock(void* renderer);
extern "C" void BSGraphics_Renderer_Unlock(void* renderer);
extern "C" void GFx_System_Destroy();
extern "C" void BSScaleformRenderer_dtor(void* pRenderer);
extern "C" void Scaleform_RefCountImpl_Release(void* pObject);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* pObject);
extern "C" void BSTEventSource_UnregisterSink(void* pRenderer, void* pThis);

// BSScaleformManager layout from the PDB, offsets taken from the disassembly.
struct BSScaleformManager {
    void* vftable;             // 0x00
    char pad08[0x8];           // 0x08
    void* pLoader;             // 0x10
    void* pRenderer;           // 0x18
    void* spTextManager;       // 0x20
    void* spImageLoader;       // 0x28
    char* pValidNameChars;     // 0x30
};

// BSScaleformManager::~BSScaleformManager  // src: PDB 1.10.155
void BSScaleformManager_dtor(BSScaleformManager* self)
{
    self->vftable = (void*)DAT_142eb9090;
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    BSTEventSource_UnregisterSink(self->pRenderer, self);

    void** pSlot = &self->spImageLoader;
    void* pObject = *pSlot;
    if (pObject != nullptr)
        Scaleform_RefCountImpl_Release(pObject);
    *pSlot = nullptr;

    pSlot = &self->spTextManager;
    pObject = *pSlot;
    if (pObject != nullptr)
        Scaleform_RefCountNTSImpl_Release(pObject);
    *pSlot = nullptr;

    pSlot = &self->pLoader;
    pObject = *pSlot;
    if (pObject != nullptr) {
        void** vtable = *(void***)pObject;
        ((void (*)(void*, int))vtable[1])(pObject, 1);
    }

    void* pRenderer = self->pRenderer;
    self->pLoader = nullptr;
    if (pRenderer != nullptr) {
        BSScaleformRenderer_dtor(pRenderer);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pRenderer, false);
    }
    self->pRenderer = nullptr;
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    GFx_System_Destroy();

    void* pAllocator = (void*)DAT_146577f10;
    if (pAllocator != nullptr) {
        void** vtable = *(void***)pAllocator;
        ((void (*)(void*, int))vtable[0])(pAllocator, 0);
        DAT_146577f10 = 0;
    }

    char* pString = self->pValidNameChars;
    if (pString != nullptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pString, false);
        self->pValidNameChars = nullptr;
    }

    void* pImageLoader2 = self->spImageLoader;
    if (pImageLoader2 != nullptr)
        Scaleform_RefCountImpl_Release(pImageLoader2);
    void* pTextManager2 = self->spTextManager;
    if (pTextManager2 != nullptr)
        Scaleform_RefCountNTSImpl_Release(pTextManager2);
    self->vftable = (void*)DAT_142eb9078;
    DAT_1458de410 = 0;
}
}   // namespace f4m_142110970

// @f4 0x142110de0
// BSScaleformManager::GetTextManager   bsscaleformmanager.cpp:310
namespace f4m_142110df0 {
// src: reasoned (a counted object: count at 0x08, not atomic)
struct Counted_142110df0
{
    uint64_t unk00;
    int32_t  refCount; // 0x08
};

void Scaleform_RefCountNTSImpl_Release(Counted_142110df0* object); // releases a reference

// src: reasoned
struct Owner_142110df0
{
    void BSScaleformManager_GetTextManager(Counted_142110df0** out) const;

    uint8_t            unk00[0x20];
    Counted_142110df0* object; // 0x20
};

// Hands out a counted reference to the object, releasing what out held.
void Owner_142110df0::BSScaleformManager_GetTextManager(Counted_142110df0** out) const
{
    if (object)
        ++object->refCount;
    if (*out)
        Scaleform_RefCountNTSImpl_Release(*out);
    *out = object;
}
}   // namespace f4m_142110df0

// @f4 0x142110f20
// BSScaleformManager::IsNameValid   bsscaleformmanager.cpp:640
namespace f4m_142110f30 {
namespace Scaleform {
namespace UTF8Util {
    unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
}
}

static inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long c = Scaleform::UTF8Util::DecodeNextChar_Advance0(putf8Buffer);
    if (c == 0)
        (*putf8Buffer)--;
    return c;
}

class BSScaleformManager
{
public:
    bool IsNameValid(const char* apName);

protected:
    bool IsNameValidANSI(const char* apName);
    bool IsNameValidUTF8(const char* apName);
};

// src: PC_PDB_2019 0x142110f30
bool BSScaleformManager::IsNameValid(const char* apName)
{
    bool bInvalid = false;
    bool bAnsi = false;
    const char* ptext = apName;
    if (ptext)
    {
        int ch = *ptext;
        unsigned long c = DecodeNextChar(&ptext);
        bool done = false;
        if (c == 0 && ch != 0)
            bAnsi = true;
        else
        {
            while (!done)
            {
                if (c == 0)
                    done = true;
                else
                {
                    if (c == 0xfffd)
                        bInvalid = true;
                    ch = ptext ? *ptext : 0;
                    c = DecodeNextChar(&ptext);
                    if ((c == 0 && ch != 0) || bInvalid)
                    {
                        bAnsi = true;
                        done = true;
                    }
                }
            }
        }
    }
    if (bAnsi)
        return IsNameValidANSI(apName);
    return IsNameValidUTF8(apName);
}
}   // namespace f4m_142110f30

// @f4 0x142111090
// BSScaleformManager::GetMovieFilename   bsscaleformmanager.cpp:484
namespace f4m_1421110a0 {
uint64_t BSStringT_SPrintF(uint64_t, uint64_t, uint64_t);
uint64_t BSScaleformFileOpener_ExistsIn(uint64_t);

extern unsigned char DAT_142eb93f0[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142eb9408[];
extern unsigned char DAT_142eb9418[];
extern unsigned char DAT_142eb9428[];

uint64_t BSScaleformManager_GetMovieFilename(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSStringT_SPrintF(arg3, reinterpret_cast<uintptr_t>(DAT_142eb93f0), arg2);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
    const uint64_t callResult631 = BSScaleformFileOpener_ExistsIn((value391 != 0) ? value391 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
    if (static_cast<uint8_t>(callResult631) != 0) {
        return callResult631;
    } else {
        BSStringT_SPrintF(arg3, reinterpret_cast<uintptr_t>(DAT_142eb9408), arg2);
        const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
        const uint64_t callResult1111 = BSScaleformFileOpener_ExistsIn((value941 != 0) ? value941 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
        if (static_cast<uint8_t>(callResult1111) != 0) {
            return callResult1111;
        } else {
            BSStringT_SPrintF(arg3, reinterpret_cast<uintptr_t>(DAT_142eb9418), arg2);
            const uint64_t value1381 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
            const uint64_t callResult1551 = BSScaleformFileOpener_ExistsIn((value1381 != 0) ? value1381 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
            if (static_cast<uint8_t>(callResult1551) != 0) {
                return callResult1551;
            } else {
                BSStringT_SPrintF(arg3, reinterpret_cast<uintptr_t>(DAT_142eb9428), arg2);
                const uint64_t value1821 = *reinterpret_cast<const uint64_t*>(arg3 + 0x108);
                const uint64_t callResult1991 = BSScaleformFileOpener_ExistsIn((value1821 != 0) ? value1821 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
                return callResult1991;
            }
        }
    }
}
}   // namespace f4m_1421110a0

// @f4 0x142111180
// BSScaleformManager::LoadMovieDef   bsscaleformmanager.cpp:535
namespace f4m_142111190 {
namespace Scaleform { namespace GFx {

class MovieDef;

class Loader {
public:
    MovieDef* CreateMovie(const char* path, unsigned int flags, unsigned long long arena);
};

} }

void GFx_Loader_CreateMovie();
void GFx_Resource_AddRef(Scaleform::GFx::MovieDef* movie);
void GFx_Resource_Release(Scaleform::GFx::MovieDef* movie);

struct MovieLoader_142111190 {
    char pad[0x10];
    Scaleform::GFx::Loader* loader;     // 0x10

    bool BSScaleformManager_LoadMovieDef(Scaleform::GFx::MovieDef** out, const char* path);
};

bool MovieLoader_142111190::BSScaleformManager_LoadMovieDef(Scaleform::GFx::MovieDef** out, const char* path)
{
    if (path && *path) {
        Scaleform::GFx::MovieDef* movie = loader->CreateMovie(path, 0x82, 0);
        if (movie) {
            GFx_Resource_AddRef(movie);
            if (*out)
                GFx_Resource_Release(*out);
            *out = movie;
            GFx_Resource_Release(movie);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_142111190

// @f4 0x142111a80
// BSScaleformManager::IsNameValidANSI   bsscaleformmanager.cpp:672
namespace f4m_142111a90 {
extern const char DAT_142c4bb83[];

struct NamedObject {
    bool BSScaleformManager_IsNameValidANSI(const char* characters);


    uint8_t unk00[0x30];
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// Whether every one of the characters occurs in the name.
bool NamedObject::BSScaleformManager_IsNameValidANSI(const char* characters) {
    size_t count = strlen(characters);
    bool found = count != 0;
    const char* text = data ? data : DAT_142c4bb83;
    if (found) {
        do {
            char c = *characters;
            if (!c) {
                break;
            }
            found = false;
            uint32_t i = 0;
            do {
                if (i >= (length == 0xffff ? static_cast<uint32_t>(strlen(data)) : length)) {
                    break;
                }
                if (c == text[i]) {
                    found = true;
                }
                ++i;
            } while (!found);
            ++characters;
        } while (found);
    }
    return found;
}
}   // namespace f4m_142111a90

// @f4 0x142111b50
// BSScaleformManager::IsNameValidUTF8   bsscaleformmanager.cpp:693
namespace f4m_142111b60 {
namespace Scaleform
{
	namespace UTF8Util
	{
		unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
		inline unsigned long DecodeNextChar(const char** putf8Buffer)
		{
			unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
			if (ch == 0)
				(*putf8Buffer)--;
			return ch;
		}
	}
}

extern const char DAT_142c4bb83[];  // ""

class BSScaleformManager
{
public:
	bool IsNameValidUTF8(const char* astrName);
	uint8_t unk00[0x30];
	const char* pValidNameChars;  // 30
};

// src: PC_PDB_2019 0x142111b60
bool BSScaleformManager::IsNameValidUTF8(const char* astrName)
{
	bool bValid = strlen(astrName) != 0;
	const char* pchar = astrName;
	unsigned long c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	while (bValid) {
		if (!c)
			break;
		bValid = false;
		const char* pvalidChar = pValidNameChars ? pValidNameChars : "";
		unsigned long v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		while (!bValid && v) {
			if (c == v)
				bValid = true;
			v = Scaleform::UTF8Util::DecodeNextChar(&pvalidChar);
		}
		c = Scaleform::UTF8Util::DecodeNextChar(&pchar);
	}
	return bValid;
}
}   // namespace f4m_142111b60

// @f4 0x142111d20
// BSStreamParser<char>::BSStreamParser<char>   bsstreamparser.inl:22
namespace f4m_142111d30 {
// src: reasoned
struct StreamInfo {
    unsigned long long a;
    unsigned long long size;
    unsigned long long c, d, e, f;
};

// src: reasoned
class IStream {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void GetInfo(StreamInfo* info);  // slot 4, 0x20
};

// src: reasoned
class BSStreamParserData {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual IStream* GetStream();  // slot 3, 0x18
};

// src: PC_PDB_2019 0x142111d30
template <class T>
class BSStreamParser {
public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned long long StreamSizeInBytes;
    BSStreamParser(BSStreamParserData* apParserData);
};

template <class T>
BSStreamParser<T>::BSStreamParser(BSStreamParserData* apParserData)
    : pReadPosition(0), pData(apParserData), StreamSizeInBytes(0) {
    pReadBufferA[0] = 0;
    IStream* s = pData->GetStream();
    if (s) {
        StreamInfo info = {0, 0, 0, 0, 0, 0};
        s->GetInfo(&info);
        StreamSizeInBytes = info.size;
    }
}

template BSStreamParser<char>::BSStreamParser(BSStreamParserData*);
}   // namespace f4m_142111d30

// @f4 0x142111da0
// BSStreamParser<wchar_t>::BSStreamParser<wchar_t>   bsstreamparser.inl:22
namespace f4m_142111db0 {
// Types below follow the 1.10.155 PDB layouts.  // src: PDB 1.10.155

class NiBinaryStream
{
public:
	class BufferInfo
	{
	public:
		void* pvBuffer;                     // 00
		unsigned __int64 uiTotalSize;       // 08
		unsigned __int64 uiBufferAllocSize; // 10
		unsigned __int64 uiBufferReadSize;  // 18
		unsigned __int64 uiBufferPos;       // 20
		unsigned __int64 uiStreamPos;       // 28
	};

	virtual ~NiBinaryStream();
	virtual bool operatorBool() const;
	virtual void Seek(__int64 a_offset);
	virtual unsigned __int64 GetPosition() const;
	virtual void GetBufferInfo(BufferInfo& a_info);
};

class BSStreamParserData
{
public:
	virtual ~BSStreamParserData();
	virtual bool Begin();
	virtual void End();
	virtual NiBinaryStream* GetStream();
};

// Streaming text parser over a BSStreamParserData source.  // src: PDB 1.10.155
// BSStreamParser_ctor is BSStreamParser<wchar_t>::BSStreamParser<wchar_t>, the wide-character
// constructor (the char twin sits at 0x142111d30).  // src: PDB 1.10.155
template <class T>
struct BSStreamParser
{
	T pReadBufferA[256];                // 000
	T* pReadPosition;                   // 200 for wchar_t, 100 for char
	BSStreamParserData* pData;          // 208 / 108
	unsigned __int64 StreamSizeInBytes; // 210 / 110

	BSStreamParser<T>* BSStreamParser_ctor(BSStreamParserData* apParserData);
};

template <>
BSStreamParser<wchar_t>* BSStreamParser<wchar_t>::BSStreamParser_ctor(BSStreamParserData* apParserData)
{
	pData = apParserData;
	pReadPosition = 0;
	StreamSizeInBytes = 0;
	pReadBufferA[0] = 0;

	NiBinaryStream* stream = pData->GetStream();
	if (stream)
	{
		NiBinaryStream::BufferInfo info;
		info.pvBuffer = 0;
		info.uiTotalSize = 0;
		info.uiBufferAllocSize = 0;
		info.uiBufferReadSize = 0;
		info.uiBufferPos = 0;
		info.uiStreamPos = 0;
		stream->GetBufferInfo(info);
		StreamSizeInBytes = info.uiTotalSize;
	}
	return this;
}
}   // namespace f4m_142111db0

// @f4 0x142112070
// BSResourceStreamParser::BSResourceStreamParser   bsresourcestreamparser.h:29
namespace f4m_142112080 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
};

extern void* DAT_142eb9108[];
extern void* DAT_142eb9148[];
void BSResourceNiBinaryStream_ctor(Object*, unsigned __int64, unsigned int, unsigned int, unsigned char);

Object* BSResourceStreamParser_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	BSResourceNiBinaryStream_ctor(apThis, auiArg1, 0, 0, 0);
	apThis->pVtable = DAT_142eb9108;
	apThis->pVtable30 = DAT_142eb9148;
	return apThis;
}
}   // namespace f4m_142112080

// @f4 0x1421120b0
// `anonymous namespace'::BSScaleformAllocatorPaged::BSScaleformAllocatorPaged   bsscaleformmanager.cpp:158
namespace f4m_1421120c0 {
extern const void* const DAT_142eb8f08;
extern const void* const DAT_142eb9308;
extern const void* const DAT_142eb92c8;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_146577f10;

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t flags, bool zero);
void* Scaleform_SysAllocMapper_ctor(void* mapper, void* sysMemMapper, size_t granularity, size_t heapSize, bool autoAlign);

struct ScaleformSysAllocPaged {
    const void* vtable;
};

struct BSScaleformAllocatorPaged {
    const void* vtable;
    uint8_t pad08[8];
    const void* sysMemMapperVtable;
    void* mapper;

    BSScaleformAllocatorPaged();
};

// src: PC_PDB_2019 0x1421120c0
BSScaleformAllocatorPaged::BSScaleformAllocatorPaged()
{
    ScaleformSysAllocPaged* base = (ScaleformSysAllocPaged*)this;
    base->vtable = &DAT_142eb8f08;

    ScaleformSysAllocPaged* afterBase = (ScaleformSysAllocPaged*)((uint8_t*)this + 8);
    if (afterBase) {
        DAT_146577f10 = (uint8_t*)afterBase - 8;
    } else {
        DAT_146577f10 = nullptr;
    }

    vtable = &DAT_142eb9308;
    sysMemMapperVtable = &DAT_142eb92c8;

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    void* block = MemoryManager_Allocate(DAT_1438cc980, 0x358u, 0u, false);
    if (block) {
        mapper = Scaleform_SysAllocMapper_ctor(block, (uint8_t*)this + 0x10, 0x8000000u, 0x10000u, true);
    } else {
        mapper = nullptr;
    }
}
}   // namespace f4m_1421120c0

// @f4 0x142112350
// BSStreamParser<char>::~BSStreamParser<char>   bsstreamparser.inl:37
namespace f4m_142112360 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSStreamParser_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x108));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0x108)) = 0;
}
}   // namespace f4m_142112360

// @f4 0x142112380
// BSStreamParser<wchar_t>::~BSStreamParser<wchar_t>   bsstreamparser.inl:37
namespace f4m_142112390 {
struct BSStreamParserData;

// Virtual function table of BSStreamParserData.  src: PDB 1.10.155
struct BSStreamParserData_vtbl
{
    void (__fastcall *dtr_BSStreamParserData)(BSStreamParserData *pData, __int64 flag);
    bool (__fastcall *Begin)(BSStreamParserData *pData);
    void (__fastcall *End)(BSStreamParserData *pData);
    void *(__fastcall *GetStream)(BSStreamParserData *pData);
};

// Parses characters out of a byte stream source.  src: PDB 1.10.155
struct BSStreamParserData
{
    BSStreamParserData_vtbl *__vftable;
};

// Reads characters from a BSStreamParserData.  src: PDB 1.10.155
template <typename T>
struct BSStreamParser
{
    T pReadBufferA[256];
    T *pReadPosition;
    BSStreamParserData *pData;
    unsigned __int64 StreamSizeInBytes;
};

// BSStreamParser<wchar_t>::~BSStreamParser<wchar_t> - releases the parser's backing data.
// src: PDB 1.10.155
void __fastcall BSStreamParser_dtor_2(BSStreamParser<wchar_t> *pParser)
{
    BSStreamParserData *pData = pParser->pData;
    if (pData != nullptr)
    {
        pData->__vftable->dtr_BSStreamParserData(pData, 1);
    }
    pParser->pData = nullptr;
}
}   // namespace f4m_142112390

// @f4 0x142112440
// BSTScatterTableDefaultKVStorage<BSFixedStringWCS,BSFixedStringWCS>::~BSTScatterTableDefaultKVStorage<BSFixedStringWCS,BSFixedStringWCS>
namespace f4m_142112450 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedStringWCS_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor(Object* obj)
{
    BSFixedStringWCS_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedStringWCS_dtor(obj);
}
}   // namespace f4m_142112450

// @f4 0x142112460
// BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage>   bstscattertable.h:73
namespace f4m_142112470 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u10;
};
void BSFixedStringWCS_dtor(void* apThis);

void BSTScatterTableEntry_dtor(Object* apThis)
{
	apThis->u10 = 0;
	BSFixedStringWCS_dtor(&apThis->k8);
	BSFixedStringWCS_dtor(apThis);
}
}   // namespace f4m_142112470

// @f4 0x142112560
// `anonymous namespace'::BSScaleformAllocatorPaged::~BSScaleformAllocatorPaged   bsscaleformmanager.cpp:163
namespace f4m_142112570 {
extern "C" void* DAT_142eb9308;
extern "C" void* DAT_142eb8f88;
extern "C" void* DAT_142c54c78;
extern "C" void* DAT_146577f10;

struct Cls_142112570 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    void* ptr18;
};

extern "C" void BSScaleformAllocatorPaged_dtor(Cls_142112570* self)
{
    self->vtable = &DAT_142eb9308;
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
        self->ptr18 = nullptr;
    }
    self->vtable10 = &DAT_142eb8f88;
    DAT_146577f10 = nullptr;
    self->vtable = &DAT_142c54c78;
}
}   // namespace f4m_142112570

// @f4 0x142112680
// Scaleform::Ptr<BSScaleformImageLoader>::operator=   sf_refcount.h:462
namespace f4m_142112690 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142112690

// @f4 0x1421126c0
// Scaleform::Ptr<BSScaleformImageLoader>::operator=   sf_refcount.h:455
namespace f4m_1421126d0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_2(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1421126d0

// @f4 0x142112700
// Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator=   sf_refcount.h:462
namespace f4m_142112710 {
struct Object;
void Scaleform_RefCountNTSImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_3(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_3(Object* other)
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142112710

// @f4 0x142112740
// Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator=   sf_refcount.h:447
namespace f4m_142112750 {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct RefCounted_142050850 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted_142050850* Scaleform_Ptr_op_assign_4(RefCounted_142050850** self, RefCounted_142050850** other)
{
    RefCounted_142050850* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142050850* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted_142050850*>(self);
}
}   // namespace f4m_142112750

// @f4 0x142112780
// Scaleform::Ptr<Scaleform::GFx::DrawTextManager>::operator=   sf_refcount.h:455
namespace f4m_142112790 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_5(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142112790

// @f4 0x1421127d0
// Scaleform::Ptr<Scaleform::GFx::Movie>::operator=   sf_refcount.h:462
namespace f4m_1421127e0 {
struct Object;
void GFx_Movie_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_6(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_6(Object* other)
{
    if (object)
        GFx_Movie_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1421127e0

// @f4 0x142112810
// Scaleform::Ptr<Scaleform::GFx::Movie>::operator=   sf_refcount.h:447
namespace f4m_142112820 {
void Scaleform_RefCountImpl_AddRef(void* object);
void GFx_Movie_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_7(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        GFx_Movie_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142112820

// @f4 0x142112850
// Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator=   sf_refcount.h:462
namespace f4m_142112860 {
struct Object;
void GFx_Resource_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_8(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_8(Object* other)
{
    if (object)
        GFx_Resource_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_142112860

// @f4 0x142112890
// Scaleform::Ptr<Scaleform::GFx::MovieDef>::operator=   sf_refcount.h:447
namespace f4m_1421128a0 {
void GFx_Resource_AddRef(void* object);
void GFx_Resource_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_9(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        GFx_Resource_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        GFx_Resource_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421128a0

// @f4 0x142112970
// BSTEventSink<SFRendererInitializedEvent>::`scalar deleting destructor'
namespace f4m_142112980 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct SFRendererInitializedEvent;

// src: RTTI (BSTEventSink<SFRendererInitializedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<SFRendererInitializedEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142112980

// @f4 0x1421129c0
// BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1421129d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u10;
};
void BSFixedStringWCS_dtor(void* apThis);

Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	BSFixedStringWCS_dtor(&apThis->k8);
	BSFixedStringWCS_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1421129d0

// @f4 0x142112a30
// Scaleform::RefCountBase<Scaleform::Log,2>::`scalar deleting destructor'
namespace f4m_142112a40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112a40

// @f4 0x142112a70
// BSResourceStreamParser::`scalar deleting destructor'
namespace f4m_142112a80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSResourceStreamParser;

void BSResourceStreamParser_dtor(BSResourceStreamParser* object);  // BSResourceStreamParser's destructor

// src: RTTI (slot 0 of BSResourceStreamParser's vtable, .?AVBSResourceStreamParser@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResourceStreamParser* object, unsigned int flags)
{
    BSResourceStreamParser_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142112a80

// @f4 0x142112ad0
// `anonymous namespace'::BSScaleformAllocatorPaged::`scalar deleting destructor'
namespace f4m_142112ae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_142eb8f88[];
extern unsigned char DAT_142eb9308[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_146577f10;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScaleformAllocatorPaged_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb9308;
    if (apArg1->m18 != 0)
    {
        apArg1->m18->vf0(1);
        apArg1->m18 = 0;
    }
    apArg1->m10 = DAT_142eb8f88;
    DAT_146577f10 = 0;
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142112ae0

// @f4 0x142112b70
// BSScaleformManager::`scalar deleting destructor'
namespace f4m_142112b80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScaleformManager_dtor(void*, int);

void* BSScaleformManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScaleformManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142112b80

// @f4 0x142112bd0
// BSScaleformRenderer::`scalar deleting destructor'
namespace f4m_142112be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScaleformRenderer_dtor(void*, int);

void* BSScaleformRenderer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScaleformRenderer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142112be0

// @f4 0x142112c30
// `anonymous namespace'::BSScaleformSysMemMapper::`scalar deleting destructor'
namespace f4m_142112c40 {
// The event sink's virtual table.
extern const void* const DAT_142eb8f88[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSScaleformSysMemMapper_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142eb8f88;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142112c40

// @f4 0x142112c80
// BSScaleformTranslator::`scalar deleting destructor'
namespace f4m_142112c90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void BSScaleformTranslator_dtor(void*, int);

void* BSScaleformTranslator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScaleformTranslator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112c90

// @f4 0x142112cc0
// BSStreamParserData::`scalar deleting destructor'
namespace f4m_142112cd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSStreamParserData;

void BSStreamParserData_dtor(BSStreamParserData* object);  // BSStreamParserData's destructor

// src: RTTI (slot 0 of BSStreamParserData's vtable, .?AVBSStreamParserData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSStreamParserData* object, unsigned int flags)
{
    BSStreamParserData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_142112cd0

// @f4 0x142112d20
// Scaleform::Log::`scalar deleting destructor'
namespace f4m_142112d30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_Log_dtor(void*, int);

void* Scaleform_Log_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_Log_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112d30

// @f4 0x142112d60
// `anonymous namespace'::LoggingDisabler::`scalar deleting destructor'
namespace f4m_142112d70 {
extern "C" void Scaleform_Log_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LoggingDisabler_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::LoggingDisabler_scalar_deleting_destructor(unsigned int flag)
{
    Scaleform_Log_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_142112d70

// @f4 0x142112da0
// Scaleform::SysMemMapper::`scalar deleting destructor'
namespace f4m_142112db0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142eb8f88[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysMemMapper_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eb8f88;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142112db0

// @f4 0x142112df0
// Scaleform::GFx::Translator::`scalar deleting destructor'
namespace f4m_142112e00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_Translator_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112e00

// @f4 0x142112e40
// Scaleform::GFx::ZlibSupport::`scalar deleting destructor'
namespace f4m_142112e50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_ZlibSupport_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112e50

// @f4 0x142112e90
// Scaleform::GFx::ZlibSupportBase::`scalar deleting destructor'
namespace f4m_142112ea0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eb8ff8[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* GFx_ZlibSupportBase_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142112ea0

// @f4 0x142112ee0
// `anonymous namespace'::BSScaleformAllocatorPaged::Alloc   bsscaleformmanager.cpp:184
namespace f4m_142112ef0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void BSScaleformAllocatorPaged_Alloc(Object* apArg1)
{
    apArg1->m18->vf4();
}
}   // namespace f4m_142112ef0

// @f4 0x142112ef0
// BSStreamParser<char>::BeginParse   bsstreamparser.h:53
namespace f4m_142112f00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void BSStreamParser_BeginParse(Object* apArg1)
{
    apArg1->m100 = apArg1;
    apArg1->m108->vf1();
}
}   // namespace f4m_142112f00

// @f4 0x142112f10
// BSStreamParser<char>::BufferStream   bsstreamparser.inl:47
namespace f4m_142112f20 {
struct Source_142112f20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();     
};

struct Sink_142112f20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18();     
    virtual void unk20();
    virtual void* unk28(void* owner, uint64_t count);  
    uint64_t offset;             
};

struct Owner_142112f20 {
    uint8_t unk00[0x100];
    Owner_142112f20* self;       
    Source_142112f20* source;    
    uint64_t limit;              
};

bool BSStreamParser_BufferStream(Owner_142112f20* owner)
{
    Source_142112f20* source = owner->source;
    void* result = 0;

    void* data = source->unk18();
    Sink_142112f20* sink = (Sink_142112f20*)data;
    if (sink != 0)
    {
        uint64_t base = (uint64_t)sink->unk18();
        uint64_t remaining = owner->limit - base;
        if (remaining > 0xff)
            remaining = 0xff;

        result = sink->unk28(owner, remaining);
        sink->offset += (uint64_t)result;
        ((uint8_t*)result)[(uint64_t)owner] = 0;
        owner->self = owner;
    }

    return result != 0;
}
}   // namespace f4m_142112f20

// @f4 0x142112ff0
// Scaleform::GFx::MovieDef::CreateInstance   gfx_player.h:292
namespace f4m_142113000 {
extern float DAT_142c5fdb0;

struct Object2_142113000 {
    uint32_t unk00;          
    uint32_t unk04;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    void* unk38;             
    float unk40;             
    uint32_t unk44;          
    uint32_t unk48;          
    uint32_t unk4c;          
    uint32_t unk50;          
    uint32_t unk54;          
    uint32_t unk58;          
};

struct Object_142113000 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(Object2_142113000& config, uint8_t flag, void* arg4, void* arg5) = 0;
};

void GFx_MovieDef_CreateInstance(Object_142113000* __restrict self, uint8_t flag, void* ptr, void* arg4, void* arg5)
{
    Object2_142113000 config;
    config.unk00 = 0;
    config.unk28 = 0;
    config.unk30 = 0;
    config.unk08 = 0x10;
    config.unk10 = 0x2000;
    config.unk18 = 0x2000;
    config.unk20 = (uint64_t)-1;
    config.unk40 = DAT_142c5fdb0;
    config.unk38 = ptr;
    config.unk44 = 0xffffffff;
    config.unk48 = 0xffffffff;
    config.unk4c = 0xffffffff;
    config.unk50 = 0xffffffff;
    config.unk54 = 0xffffffff;
    config.unk58 = 0xffffffff;
    self->unkc0(config, flag, arg4, arg5);
}
}   // namespace f4m_142113000

// @f4 0x142113080
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_142113090 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_142113090

// @f4 0x1421130d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:211
namespace f4m_1421130e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void BSFixedStringWCS_dtor(void*);

void BSTScatterTableKernel_DestructEntry(Object* apArg1)
{
    apArg1->m10 = 0;
    BSFixedStringWCS_dtor(&apArg1->m8);
    BSFixedStringWCS_dtor(apArg1);
}
}   // namespace f4m_1421130e0

// @f4 0x142113100
// BSStreamParser<char>::EndParse   bsstreamparser.h:54
namespace f4m_142113110 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void BSStreamParser_EndParse(Object* apArg1)
{
    apArg1->m108->vf2();
    apArg1->m100 = 0;
}
}   // namespace f4m_142113110

// @f4 0x142113130
// `anonymous namespace'::BSScaleformAllocatorPaged::Free   bsscaleformmanager.cpp:205
namespace f4m_142113140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void BSScaleformAllocatorPaged_Free(Object* apArg1)
{
    apArg1->m18->vf5();
}
}   // namespace f4m_142113140

// @f4 0x142113140
// Scaleform::GFx::Translator::GetCaps   gfx_loader.h:285
namespace f4m_142113150 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int GFx_Translator_GetCaps();
};

int BGSActionData::GFx_Translator_GetCaps() {
    return 0;
}
}   // namespace f4m_142113150

// @f4 0x142113150
// BSStreamParser<char>::GetDelimiterBit   bsstreamparser.inl:72
namespace f4m_142113160 {
extern __declspec(thread) uint32_t uiMatchTableG_f[8];

class BSStreamParserData;

template <typename T>
class BSStreamParser
{
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    uint64_t StreamSizeInBytes;

    unsigned int GetDelimiterBit(unsigned int auiCharValue);
};

// src: PC_PDB_2019 0x142113160
template <>
unsigned int BSStreamParser<char>::GetDelimiterBit(unsigned int auiCharValue)
{
    return uiMatchTableG_f[(auiCharValue >> 5) & 7] & (1u << (auiCharValue & 31));
}
}   // namespace f4m_142113160

// @f4 0x142113190
// Scaleform::GFx::StateBag::GetFontLib   gfx_fontlib.h:114
namespace f4m_1421131a0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetFontLib(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x14);
    return apArg2;
}
}   // namespace f4m_1421131a0

// @f4 0x1421131b0
// Scaleform::GFx::StateBag::GetFontMap   gfx_loader.h:1393
namespace f4m_1421131c0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetFontMap(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x17);
    return apArg2;
}
}   // namespace f4m_1421131c0

// @f4 0x1421131d0
// `anonymous namespace'::BSScaleformAllocatorPaged::GetFootprint   bsscaleformmanager.cpp:212
namespace f4m_1421131e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void BSScaleformAllocatorPaged_GetFootprint(Object* apArg1)
{
    apArg1->m18->vf11();
}
}   // namespace f4m_1421131e0

// @f4 0x1421131e0
// `anonymous namespace'::BSScaleformAllocatorPaged::GetInfo   bsscaleformmanager.cpp:175
namespace f4m_1421131f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void BSScaleformAllocatorPaged_GetInfo(Object* apArg1)
{
    apArg1->m18->vf3();
}
}   // namespace f4m_1421131f0

// @f4 0x1421131f0
// `anonymous namespace'::BSScaleformSysMemMapper::GetPageSize   bsscaleformmanager.cpp:100
namespace f4m_142113200 {
// src: PC_PDB_2019 0x142113200
// `anonymous namespace'::BSScaleformSysMemMapper::GetPageSize() const
unsigned __int64 BSScaleformSysMemMapper_GetPageSize()
{
    return 0x10000;
}
}   // namespace f4m_142113200

// @f4 0x142113200
// BSStreamParser<char>::GetToken   bsstreamparser.inl:100
namespace f4m_142113210 {
// src: PC_PDB_2019 0x142113210 (function name, the parameters arToken and apDelimiters)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter name auiCharValue)

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int uiMatchTableG_f[2048];

class BSStreamParserData;

// src: PDB 1.10.155 (class template)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template, its base, members, Set, QLength and operator+=)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
    unsigned __int64 QLength() const;
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

private:
    static const unsigned int uiMatchIndexMaskC;

    bool BufferStream();

    unsigned int GetDelimiterBit(unsigned int auiCharValue)
    {
        return uiMatchTableG_f[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG_f[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG_f[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
    }

public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

template <class T>
const T BSStreamParser<T>::NullValueC = 0;

template <class T>
const unsigned int BSStreamParser<T>::uiMatchIndexMaskC = BSStreamParser<T>::uiDelimiterTableSizeC - 1;

template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    bool bFound = false;
    T cChar;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pMark = apDelimiters;
        if (apDelimiters)
        {
            while ((cChar = *pMark) != NullValueC)
            {
                SetDelimiterBit(cChar);
                ++pMark;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((cChar = *pReadPosition) != NullValueC && !bFound && GetDelimiterBit(cChar))
                ++pReadPosition;

            if (cChar != NullValueC)
            {
                T* pStart = pReadPosition;
                while ((cChar = *pReadPosition) != NullValueC && !GetDelimiterBit(cChar))
                    ++pReadPosition;

                if (cChar != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!bFound)
                        arToken.Set(pStart, 0);
                    else
                        arToken += pStart;
                    bFound = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!bFound)
                    arToken.Set(pStart, 0);
                else
                    arToken += pStart;
                bFound = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pMark = apDelimiters;
            while ((cChar = *pMark) != NullValueC)
            {
                ClearDelimiterBit(cChar);
                ++pMark;
            }
        }
    }
    return bFound;
}

// the narrow parser's instance
template bool BSStreamParser<char>::GetToken(BSStringT<char, -1, DynamicMemoryManagementPol>& arToken,
                                             const char* apDelimiters);
}   // namespace f4m_142113210

// @f4 0x142113460
// `anonymous namespace'::BSScaleformAllocatorPaged::GetUsedSpace   bsscaleformmanager.cpp:219
namespace f4m_142113470 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void BSScaleformAllocatorPaged_GetUsedSpace(Object* apArg1)
{
    apArg1->m18->vf12();
}
}   // namespace f4m_142113470

// @f4 0x1421134b0
// BSTSingletonSDM<`anonymous namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1421134c0 {
extern unsigned char DAT_146577f20[];
extern void* DAT_146577f10;
void* BSScaleformAllocatorPaged_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_146577f10 == 0)
    {
        DAT_146577f10 = BSScaleformAllocatorPaged_ctor(DAT_146577f20);
    }
}
}   // namespace f4m_1421134c0

// @f4 0x1421134e0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BSScaleformAllocatorPaged> > >::InitSDM   bstsingleton.h:101
namespace f4m_1421134f0 {
extern unsigned char DAT_146577f20[];
extern void* DAT_146577f10;
void* BSScaleformAllocatorPaged_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_146577f10 == 0)
    {
        DAT_146577f10 = BSScaleformAllocatorPaged_ctor(DAT_146577f20);
    }
}
}   // namespace f4m_1421134f0

// @f4 0x142113510
// BSTSingletonSDM<`anonymous namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_142113520 {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSScaleformAllocatorPaged {
public:
    virtual ~Anonymous_namespace_BSScaleformAllocatorPaged();
};

extern Anonymous_namespace_BSScaleformAllocatorPaged* g_146577f10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDM::KillSDM()
{
    if (g_146577f10) {
        g_146577f10->~Anonymous_namespace_BSScaleformAllocatorPaged();
        g_146577f10 = nullptr;
    }
}
}   // namespace f4m_142113520

// @f4 0x142113540
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BSScaleformAllocatorPaged> > >::KillSDM   bstsingleton.h:128
namespace f4m_142113550 {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSScaleformAllocatorPaged {
public:
    virtual ~Anonymous_namespace_BSScaleformAllocatorPaged();
};

extern Anonymous_namespace_BSScaleformAllocatorPaged* g_146577f10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSScaleformAllocatorPaged>>>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDMBase::KillSDM()
{
    if (g_146577f10) {
        g_146577f10->~Anonymous_namespace_BSScaleformAllocatorPaged();
        g_146577f10 = nullptr;
    }
}
}   // namespace f4m_142113550

// @f4 0x142113570
// `anonymous namespace'::LoggingDisabler::LogMessageVarg   bsscaleformmanager.cpp:230
namespace f4m_142113580 {
// Does nothing (an empty override or callback).
void LoggingDisabler_LogMessageVarg()
{
}
}   // namespace f4m_142113580

// @f4 0x142113580
// `anonymous namespace'::BSScaleformSysMemMapper::MapPages   bsscaleformmanager.cpp:126
namespace f4m_142113590 {
extern void* imp_VirtualAlloc;

void* BSScaleformSysMemMapper_MapPages(void* unused, void* address, SIZE_T size)
{
    void* result = ((void* (*)(void*, SIZE_T, DWORD, DWORD))imp_VirtualAlloc)(address, size, 0x1000, 4);
    return (result != 0) ? address : 0;
}
}   // namespace f4m_142113590

// @f4 0x1421135c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_1421135d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1421135d0

// @f4 0x142113660
// `anonymous namespace'::BSScaleformAllocatorPaged::ReallocInPlace   bsscaleformmanager.cpp:195
namespace f4m_142113670 {
struct Impl
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual bool ReallocInPlace(void*, unsigned __int64, unsigned __int64, unsigned __int64) = 0;
};

struct Owner
{
    void* m_vtable;
    __int64 m_f1;
    __int64 m_f2;
    Impl* m_impl;
};

// src: PC_PDB_2019 0x142113670
bool BSScaleformAllocatorPaged_ReallocInPlace(Owner* self, void* p, unsigned __int64 a, unsigned __int64 b, unsigned __int64 c)
{
    return self->m_impl->ReallocInPlace(p, a, b, c);
}
}   // namespace f4m_142113670

// @f4 0x142113670
// BSTEventSource<SFRendererInitializedEvent>::RegisterSink   bstevent.h:131
namespace f4m_142113680 {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

struct SFRendererInitializedEvent;

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<SFRendererInitializedEvent>::RegisterSink(BSTEventSink<SFRendererInitializedEvent>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace f4m_142113680

// @f4 0x142113820
// `anonymous namespace'::BSScaleformSysMemMapper::ReleaseAddrSpace   bsscaleformmanager.cpp:116
namespace f4m_142113830 {
bool BSScaleformSysMemMapper_ReleaseAddrSpace(void* unused, void* address)
{
    VirtualFree(address, 0, MEM_RELEASE);
    return true;
}
}   // namespace f4m_142113830

// @f4 0x142113840
// `anonymous namespace'::BSScaleformSysMemMapper::ReserveAddrSpace   bsscaleformmanager.cpp:108
namespace f4m_142113850 {
void* BSScaleformSysMemMapper_ReserveAddrSpace(void* object, uint64_t size)
{
    return VirtualAlloc(nullptr, size, MEM_RESERVE, PAGE_READWRITE);
}
}   // namespace f4m_142113850

// @f4 0x142113860
// Scaleform::GFx::StateBag::SetAS3Support   gfx_loader.h:1440
namespace f4m_142113870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void GFx_StateBag_SetAS3Support(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x27, apArg2);
}
}   // namespace f4m_142113870

// @f4 0x142113870
// Scaleform::Render::Color::SetColorRGB   render_color.h:209
namespace f4m_142113880 {
// src: PC_PDB_2019 0x142113880

namespace Scaleform
{
namespace Render
{
class Color
{
public:
    struct Rgb32
    {
        unsigned char Red;
        unsigned char Green;
        unsigned char Blue;
        unsigned char Alpha;
    };

    void SetColorRGB(const Color& c);

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };
};

void Color::SetColorRGB(const Color& c)
{
    Raw = (Raw & 0xFF000000) | (c.Raw & 0x00FFFFFF);
}
}
}
}   // namespace f4m_142113880

// @f4 0x142113880
// BSStreamParser<char>::SetDelimiterBit   bsstreamparser.inl:90
namespace f4m_142113890 {
extern __declspec(thread) unsigned uiMatchTableG_f[8];

template <class Char>
class BSStreamParser {
    void SetDelimiterBit(unsigned character);
};

// src: PC_PDB_2019 0x142113890
template <>
void BSStreamParser<char>::SetDelimiterBit(unsigned character)
{
    uiMatchTableG_f[(character >> 5) & 7] |= 1u << (character & 31);
}
}   // namespace f4m_142113890

// @f4 0x1421138c0
// Scaleform::GFx::StateBag::SetFontLib   gfx_fontlib.h:110
namespace f4m_1421138d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void GFx_StateBag_SetFontLib(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x14, apArg2);
}
}   // namespace f4m_1421138d0

// @f4 0x1421138d0
// Scaleform::GFx::StateBag::SetFontMap   gfx_loader.h:1392
namespace f4m_1421138e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void GFx_StateBag_SetFontMap(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x17, apArg2);
}
}   // namespace f4m_1421138e0

// @f4 0x1421138e0
// Scaleform::GFx::StateBag::SetImageCreator   gfx_imagecreator.h:192
namespace f4m_1421138f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void GFx_StateBag_SetImageCreator(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0xe, apArg2);
}
}   // namespace f4m_1421138f0

// @f4 0x1421138f0
// Scaleform::GFx::StateBag::SetTranslator   gfx_loader.h:1299
namespace f4m_142113900 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void GFx_StateBag_SetTranslator(Object* apArg1, void* apArg2)
{
    apArg1->vf2(1, apArg2);
}
}   // namespace f4m_142113900

// @f4 0x142113900
// Scaleform::GFx::Translator::Translate   gfx_loader.h:354
namespace f4m_142113910 {
// Empty stub: returns immediately without touching any state.
void GFx_Translator_Translate() {
}
}   // namespace f4m_142113910

// @f4 0x142113910
// `anonymous namespace'::BSScaleformSysMemMapper::UnmapPages   bsscaleformmanager.cpp:143
namespace f4m_142113920 {
bool BSScaleformSysMemMapper_UnmapPages(void* object, void* address, SIZE_T size)
{
    return VirtualFree(address, size, MEM_DECOMMIT) == 1;
}
}   // namespace f4m_142113920

// @f4 0x142113940
// BSTEventSource<SFRendererInitializedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_142113950 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_142113950

// @f4 0x142c01290
// `anonymous namespace'::`dynamic atexit destructor for 'fSafeZoneX''
namespace f4m_142c012a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143866bd8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneX:Interface" (the key of the setting at DAT_143866bd8)
void DestroyINISetting_fSafeZoneX_Interface()
{
	DAT_143866bd8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143866bd8));
	Setting_dtor(&DAT_143866bd8);
}
}   // namespace f4m_142c012a0

// @f4 0x142c012d0
// `anonymous namespace'::`dynamic atexit destructor for 'fSafeZoneXWide16x10''
namespace f4m_142c012e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143866c38;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneXWide16x10:Interface" (the key of the setting at DAT_143866c38)
void DestroyINISetting_fSafeZoneXWide16x10_Interface()
{
	DAT_143866c38 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143866c38));
	Setting_dtor(&DAT_143866c38);
}
}   // namespace f4m_142c012e0

// @f4 0x142c01310
// `anonymous namespace'::`dynamic atexit destructor for 'fSafeZoneXWide''
namespace f4m_142c01320 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143866c08;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneXWide:Interface" (the key of the setting at DAT_143866c08)
void DestroyINISetting_fSafeZoneXWide_Interface()
{
	DAT_143866c08 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143866c08));
	Setting_dtor(&DAT_143866c08);
}
}   // namespace f4m_142c01320

// @f4 0x142c01350
// `anonymous namespace'::`dynamic atexit destructor for 'fSafeZoneY''
namespace f4m_142c01360 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143866bf0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneY:Interface" (the key of the setting at DAT_143866bf0)
void DestroyINISetting_fSafeZoneY_Interface()
{
	DAT_143866bf0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143866bf0));
	Setting_dtor(&DAT_143866bf0);
}
}   // namespace f4m_142c01360

// @f4 0x142c01390
// `anonymous namespace'::`dynamic atexit destructor for 'fSafeZoneYWide16x10''
namespace f4m_142c013a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143866c50;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneYWide16x10:Interface" (the key of the setting at DAT_143866c50)
void DestroyINISetting_fSafeZoneYWide16x10_Interface()
{
	DAT_143866c50 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143866c50));
	Setting_dtor(&DAT_143866c50);
}
}   // namespace f4m_142c013a0

// @f4 0x142c013d0
// `anonymous namespace'::`dynamic atexit destructor for 'fSafeZoneYWide''
namespace f4m_142c013e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143866c20;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSafeZoneYWide:Interface" (the key of the setting at DAT_143866c20)
void DestroyINISetting_fSafeZoneYWide_Interface()
{
	DAT_143866c20 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143866c20));
	Setting_dtor(&DAT_143866c20);
}
}   // namespace f4m_142c013e0

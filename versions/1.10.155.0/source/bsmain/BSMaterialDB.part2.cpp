#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x141c9c940
// BSMaterialDB::DBTraits::Create   bsmaterialdb.cpp:46
namespace f4m_141c9c950 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    unsigned totalSize;
};
}
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSIOStreamTraits {
public:
    StreamPtr spStream;
    bool bValid;
    BSFixedString FileName;
    unsigned Read(void* apDest, unsigned auiBytes);
};
class BSIStream {
public:
    BSIStream(const StreamPtr&, bool);
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};
namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();
public:
    char* pBuffer;
    unsigned uiSize;
};
class ScrapStreamer : public ScrapAllocator {
public:
    char* pCursor;
    unsigned short usVersion;
    explicit ScrapStreamer(unsigned size) {
        uiSize = size;
        Allocate();
        pCursor = pBuffer;
        usVersion = 0;
    }
    ~ScrapStreamer() { Free(); }
};
}
namespace BSShaderManager {
enum ShaderEnum { Effect = 0, Lighting = 8 };
}
extern void* op_new(size_t);
class BSShaderData {
    unsigned char materialData[0x1e0];
public:
    static void* operator new(size_t size) throw() { return op_new(size); }
    BSShaderData();
    bool LoadFromJSONStream(const char*, BSShaderManager::ShaderEnum);
    void LoadBinary(const BSStreamer::ScrapStreamer&, BSShaderManager::ShaderEnum);
};
namespace BSMaterialDB {
struct DBTraits {
    struct ArgsType { bool effectMaterial; };
    static void Create(StreamPtr&, const char*, const ArgsType&, BSShaderData*&);
};
}
// src: PC_PDB_2019 0x141c9c950
void BSMaterialDB::DBTraits::Create(StreamPtr& arspStream, const char*, const ArgsType& arArgs, BSShaderData*& arpResult) {
    MemoryContextScope context(15);
    if (!arspStream.ptr->totalSize)
        return;
    BSIStream instream(arspStream, true);
    if (!instream.traits.bValid || !instream.traits.spStream.ptr)
        return;
    const unsigned size = instream.traits.spStream.ptr->totalSize;
    if (!size)
        return;
    char firstCharacter = 0;
    instream.traits.Read(&firstCharacter, 1);
    arpResult = new BSShaderData;
    if (firstCharacter == '{') {
        MemoryManager::AutoScrapBuffer buffer(size + 1, 8);
        char* text = static_cast<char*>(buffer.pPtr);
        text[0] = firstCharacter;
        instream.traits.Read(text + 1, size - 1);
        text[size] = 0;
        for (unsigned i = 0; i < size; ++i) {
            if (text[i] == '\\' && text[i + 1] != '\\')
                text[i] = '/';
        }
        arpResult->LoadFromJSONStream(text, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    } else {
        BSStreamer::ScrapStreamer streamer(size);
        char* data = streamer.pBuffer;
        data[0] = firstCharacter;
        instream.traits.Read(data + 1, size - 1);
        arpResult->LoadBinary(streamer, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    }
}
}   // namespace f4m_141c9c950

// @f4 0x141c9cbe0
// BSMaterialDB::InitSDM   bsmaterialdb.cpp:115
namespace f4m_141c9cbf0 {
// BSMaterialDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t etMemContextS;

struct Scope141c9cbf0 {
    Scope141c9cbf0(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope141c9cbf0() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB141c9cbf0 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB141c9cbf0* DAT_1458cf070;
extern uint32_t DAT_145efe564;
extern uint32_t DAT_145efe574;
extern char DAT_145efe580[];
EntryDB141c9cbf0* BSResource_EntryDB_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB141c9cbf0* db);

static inline void Help_1()
{
    if (!DAT_1458cf070)
        DAT_1458cf070 = BSResource_EntryDB_ctor(DAT_145efe580);
}

void BSMaterialDB_InitSDM()
{
    Scope141c9cbf0 scope(9);
    void* root = 0;
    Help_1();
    BSResource_GetLocationRoot(&root, false);
    DAT_1458cf070->root = root;
    BSResource_RegisterDBForExtension(DAT_145efe564, DAT_1458cf070);
    BSResource_RegisterDBForExtension(DAT_145efe574, DAT_1458cf070);
}
}   // namespace f4m_141c9cbf0

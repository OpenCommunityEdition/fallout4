#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141db9c50
// bhkStream::LoadBinary   bhkstream.cpp:238
namespace f4m_141db9c60 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// src: PC_PDB_2019 (MemoryContextScope)
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: Gamebryo NiBinaryStream (only the read path used here)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual size_t DoRead(void* apvBuffer, size_t auiBytes);

    size_t Read(void* apvBuffer, size_t auiBytes)
    {
        size_t uiBytesRead = DoRead(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    size_t m_uiAbsoluteCurrentPos;   // 08
};

// src: Gamebryo NiStream (only the input stream used here)
class NiStream
{
public:
    char cPad[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

template <typename T>
inline void NiStreamLoadBinary(NiStream& arStream, T& aValue)
{
    arStream.m_pkIstr->Read(&aValue, sizeof(T));
}

namespace bhkStream
{
    int LoadBinary(NiStream& arStream, hkArray<unsigned int, hkContainerHeapAllocator>& arArray);
}

// src: PC_PDB_2019 0x141db9c60
int bhkStream::LoadBinary(NiStream& arStream, hkArray<unsigned int, hkContainerHeapAllocator>& arArray)
{
    MemoryContextScope kContext(50);
    int ielements = 0;
    NiStreamLoadBinary(arStream, ielements);
    arArray.clearAndDeallocate();
    arArray.setSize(ielements);
    int iBytes = ielements * sizeof(unsigned int);
    for (int i = 0; i < ielements; ++i)
    {
        NiStreamLoadBinary(arStream, arArray[i]);
    }
    return iBytes;
}
}   // namespace f4m_141db9c60

// @f4 0x141db9fa0
// bhkStream::LoadBinary   bhkstream.cpp:175
namespace f4m_141db9fb0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) throw() {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) throw() { m_pkIstr->Read(&value, sizeof(T)); }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
};

class hknpShape;
namespace hkSerializeUtil {
struct ErrorDetails;
}
extern hknpShape* hkSerializeUtil_loadObject(const void* buf, int bufLen, hkSerializeUtil::ErrorDetails* errorOut) throw();

template <typename T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int n) : m_data(hkAllocateStack<T>(n)), m_size(n) {}
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
    T* begin() { return m_data; }
    T* m_data;
    int m_size;
};

namespace bhkStream {
unsigned int LoadBinary(NiStream& arStream, hknpShape*& apShape);
}

// src: PC_PDB_2019 0x141db9fb0
unsigned int bhkStream::LoadBinary(NiStream& arStream, hknpShape*& apShape)
{
    MemoryContext context(0x32);
    int isize = 0;
    unsigned int uiBytesRead = sizeof(isize);
    arStream.Read(isize);
    if (isize) {
        hkLocalBuffer<char> buffer(isize);
        arStream.m_pkIstr->Read(buffer.begin(), isize);
        apShape = hkSerializeUtil_loadObject(buffer.begin(), isize, 0);
        uiBytesRead += isize;
    }
    return uiBytesRead;
}
}   // namespace f4m_141db9fb0

// @f4 0x141dba410
// bhkStream::SaveBinary   bhkstream.cpp:346
namespace f4m_141dba420 {
class hkStructureLayout {
public:
    struct LayoutRules {
        unsigned char m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization, m_emptyBaseClassOptimization;
    };
    hkStructureLayout();
    hkStructureLayout(const LayoutRules& rules);
    LayoutRules m_rules;
};

class hkPackfileWriter {
public:
    class AddObjectListener;
    struct Options {
        Options() : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0) {}
        hkUint32 m_userTag;
        hkStructureLayout m_layout;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<hkUint16> m_truePredicates;
    };
};

namespace hkSerializeUtil {
enum SaveOptionBits { SAVE_DEFAULT = 0 };
struct SaveOptions : public hkFlags<SaveOptionBits, int> {
    SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
};
hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
    const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener = 0,
    SaveOptions options = SAVE_DEFAULT);
}

class NiBinaryStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
    unsigned __int64 uiAbsoluteCurrentPos;
    void Write(const void* apBuffer, unsigned int auiBytes) { uiAbsoluteCurrentPos += DoWrite(apBuffer, auiBytes); }
};

class NiStream {
public:
    unsigned char pad00[0x3a0];
    NiBinaryStream* pOstr;
};

extern unsigned int DAT_1465442c0;
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
extern const hkStructureLayout::LayoutRules hkStructureLayout_Ps4LayoutRules;
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcAmd64LayoutRules;

static __forceinline hkStructureLayout MakeLayout(const hkStructureLayout::LayoutRules& arRules)
{
    hkStructureLayout layout(arRules);
    return layout;
}

namespace bhkStream {
unsigned int SaveBinary(NiStream& arStream, const void* apData, const hkClass& arClass);
}

// src: PC_PDB_2019 0x141dba420
unsigned int bhkStream::SaveBinary(NiStream& arStream, const void* apData, const hkClass& arClass)
{
    unsigned int uitotalSize = 0;
    if (apData) {
        unsigned int uisizeOfPackfile = 0;
        hkPackfileWriter::Options opt;
        switch (DAT_1465442c0) {
        case 1: opt.m_layout = MakeLayout(hkStructureLayout_MsvcWin32LayoutRules); break;
        case 2: opt.m_layout = MakeLayout(hkStructureLayout_Ps4LayoutRules); break;
        default: opt.m_layout = MakeLayout(hkStructureLayout_MsvcAmd64LayoutRules); break;
        }
        hkArray<char> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);
        hkSerializeUtil::savePackfile(apData, arClass, out.getStreamWriter(), opt);
        uisizeOfPackfile = tempPackfileBuffer.getSize();
        arStream.pOstr->Write(&uisizeOfPackfile, 4);
        uitotalSize += 4;
        if (uisizeOfPackfile) {
            arStream.pOstr->Write(tempPackfileBuffer.begin(), uisizeOfPackfile);
            uitotalSize += uisizeOfPackfile;
        }
    } else {
        arStream.pOstr->Write(&uitotalSize, 4);
        uitotalSize += 4;
    }
    return uitotalSize;
}
}   // namespace f4m_141dba420

// @f4 0x141dba820
// bhkStream::SaveBinary   bhkstream.cpp:429
namespace f4m_141dba830 {
class hkStructureLayout {
public:
    struct LayoutRules {
        unsigned char m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization, m_emptyBaseClassOptimization;
    };
    hkStructureLayout();
    hkStructureLayout(const LayoutRules& rules);
    LayoutRules m_rules;
};

class hkPackfileWriter {
public:
    class AddObjectListener;
    struct Options {
        Options() : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0) {}
        hkUint32 m_userTag;
        hkStructureLayout m_layout;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<hkUint16> m_truePredicates;
    };
};

namespace hkSerializeUtil {
enum SaveOptionBits { SAVE_DEFAULT = 0 };
struct SaveOptions : public hkFlags<SaveOptionBits, int> {
    SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
};
hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
    const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener = 0,
    SaveOptions options = SAVE_DEFAULT);
}

class NiBinaryStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
    unsigned __int64 uiAbsoluteCurrentPos;
    void Write(const void* apBuffer, unsigned int auiBytes) { uiAbsoluteCurrentPos += DoWrite(apBuffer, auiBytes); }
};

class hkRootLevelContainer {
public:
    struct NamedVariant;
    hkArray<NamedVariant> m_namedVariants;
};
extern const hkClass& hkRootLevelContainer_staticClass();  // hkRootLevelContainer::NamedVariant::staticClass

class NiStream {
public:
    unsigned char pad00[0x3a0];
    NiBinaryStream* pOstr;
};

extern unsigned int DAT_1465442c0;
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcWin32LayoutRules;
extern const hkStructureLayout::LayoutRules hkStructureLayout_Ps4LayoutRules;
extern const hkStructureLayout::LayoutRules hkStructureLayout_MsvcAmd64LayoutRules;

static __forceinline hkStructureLayout MakeLayout(const hkStructureLayout::LayoutRules& arRules)
{
    hkStructureLayout layout(arRules);
    return layout;
}

namespace bhkStream {
unsigned int SaveBinary(NiStream& arStream, const hkRootLevelContainer& arRootContainer);
}

// src: PC_PDB_2019 0x141dba830
unsigned int bhkStream::SaveBinary(NiStream& arStream, const hkRootLevelContainer& arRootContainer)
{
    unsigned int uitotalSize = 0;
    if (arRootContainer.m_namedVariants.getSize()) {
        unsigned int uisizeOfPackfile = 0;
        hkPackfileWriter::Options opt;
        switch (DAT_1465442c0) {
        case 1: opt.m_layout = MakeLayout(hkStructureLayout_MsvcWin32LayoutRules); break;
        case 2: opt.m_layout = MakeLayout(hkStructureLayout_Ps4LayoutRules); break;
        default: opt.m_layout = MakeLayout(hkStructureLayout_MsvcAmd64LayoutRules); break;
        }
        hkArray<char> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);
        hkSerializeUtil::savePackfile(&arRootContainer, hkRootLevelContainer_staticClass(), out.getStreamWriter(), opt);
        uisizeOfPackfile = tempPackfileBuffer.getSize();
        arStream.pOstr->Write(&uisizeOfPackfile, 4);
        uitotalSize += 4;
        if (uisizeOfPackfile) {
            arStream.pOstr->Write(tempPackfileBuffer.begin(), uisizeOfPackfile);
            uitotalSize += uisizeOfPackfile;
        }
    } else {
        arStream.pOstr->Write(&uitotalSize, 4);
        uitotalSize += 4;
    }
    return uitotalSize;
}
}   // namespace f4m_141dba830

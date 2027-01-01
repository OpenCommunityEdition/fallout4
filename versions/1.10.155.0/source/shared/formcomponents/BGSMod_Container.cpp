#include "f4_common.h"
#include <typeinfo>
#include <stdint.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14004a130
// BGSMod::Attachment::Instance::Init   bgsmod_container.cpp:53
namespace f4m_14004a130 {
extern "C" uint64_t TESForm_GetFile(void*, int32_t);
extern "C" void TESForm_AddCompileIndex(uint32_t*, uint64_t);
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual ~Mod() {} }; } }
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
struct S { void* f0; };
void Attachment_Instance_Init(S* self, void* p)
{
    uint32_t v = *(uint32_t*)self;
    if (!v || !p)
        return;
    uint64_t a = TESForm_GetFile(p, -1);
    TESForm_AddCompileIndex(&v, a);
    TESForm* f = TESForm_GetFormByNumericID(v);
    self->f0 = dynamic_cast<BGSMod::Attachment::Mod*>(f);
    if (!self->f0)
        self->f0 = nullptr;
}
}   // namespace f4m_14004a130

// @f4 0x14004a1f0
// BGSMod::Attachment::Instance::Save   bgsmod_container.cpp:83
namespace f4m_14004a1f0 {
struct Src {
    void* ptr;
    uint8_t b8;
    uint8_t b9;
};

struct Stream {
    uint8_t unk00[0x10];
    uint8_t* pos;
};

void Attachment_Instance_Save(Src* self, Stream* s)
{
    if (!self->ptr)
        return;
    uint32_t v = *(uint32_t*)((char*)self->ptr + 0x14);
    *s->pos++ = (uint8_t)v;
    uint8_t* b = (uint8_t*)&v;
    *s->pos++ = b[1];
    *s->pos++ = b[2];
    *s->pos++ = b[3];
    *s->pos++ = self->b8;
    *s->pos++ = (uint8_t)(self->b9 & 1);
    *s->pos++ = (uint8_t)((self->b9 >> 1) & 1);
}
}   // namespace f4m_14004a1f0

// @f4 0x14004a280
// BGSMod::Attachment::Instance::Load   bgsmod_container.cpp:97
namespace f4m_14004a280 {
struct SaveReader
{
    const uint8_t* start;
    const uint8_t* limit;
    const uint8_t* cursor;
    uint16_t version;

    template<class T>
    T Read()
    {
        T value;
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (size_t index = 0; index < sizeof(T); ++index)
            bytes[index] = *cursor++;
        return value;
    }
};

struct SavedReference
{
    uint64_t referenceId;
    uint8_t state;
    uint8_t active : 1;
    uint8_t visible : 1;
};

void Attachment_Instance_Load(SavedReference* reference, SaveReader* reader)
{
    reference->referenceId = reader->Read<uint32_t>();
    if (reader->version > 0x30)
    {
        reference->state = *reader->cursor;
        ++reader->cursor;
        const uint8_t active = reader->Read<uint8_t>();
        const uint8_t visible = reader->Read<uint8_t>();
        reference->active = active;
        reference->visible = visible;
    }
    else
    {
        reference->active = 1;
        reference->visible = 1;
        reference->state = 0;
    }
}
}   // namespace f4m_14004a280

// @f4 0x14004a320
// BGSMod::Container::Data::Compare   bgsmod_container.cpp:269
namespace f4m_14004a320 {
class TESForm;

namespace BGSMod
{
    namespace Property
    {
        // src: PC_PDB_2019 (BGSMod::Property::Mod: one property change, 0x10 bytes)
        class Mod
        {
        public:
            bool Compare(const Mod& arMod) const;

            char cData[0x10];
        };
    }

    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Instance: one attached object, 0x10 bytes: the mod form, its index
        // and two flags; member names assumed)
        class Instance
        {
        public:
            bool operator==(const Instance& arInstance) const
            {
                return pMod == arInstance.pMod && cIndex == arInstance.cIndex && bFlag0 == arInstance.bFlag0 && bFlag1 == arInstance.bFlag1;
            }

            TESForm* pMod;               // 0x0
            char cIndex;                 // 0x8
            unsigned char bFlag0 : 1;    // 0x9
            unsigned char bFlag1 : 1;
        };
    }

    namespace Container
    {
        // src: PC_PDB_2019 (BGSMod::Container::Data: the attachments, the property changes and their counts)
        struct Data
        {
            bool Compare(const Data& arData) const;

            Attachment::Instance* AttachmentA;   // 0x00
            Property::Mod* PropertyModA;         // 0x08
            unsigned int uiAttachmentCount;      // 0x10
            unsigned int uiPropertyModCount;     // 0x14
        };

        // Whether the two differ: in their counts, in any attachment, or in any property change.
        // src: PC_PDB_2019 0x14004a320
        bool Data::Compare(const Data& arData) const
        {
            bool bDiffers = false;
            if (uiAttachmentCount != arData.uiAttachmentCount)
                bDiffers = true;
            else if (uiPropertyModCount != arData.uiPropertyModCount)
                bDiffers = true;
            else
            {
                unsigned int i = 0;
                while (!bDiffers && i < uiAttachmentCount)
                {
                    if (AttachmentA[i] == arData.AttachmentA[i])
                        bDiffers = false;
                    else
                        bDiffers = true;
                    ++i;
                }
                i = 0;
                while (!bDiffers && i < uiPropertyModCount)
                {
                    bDiffers = PropertyModA[i].Compare(arData.PropertyModA[i]);
                    ++i;
                }
            }
            return bDiffers;
        }
    }
}
}   // namespace f4m_14004a320

// @f4 0x14004a400
// BGSMod::Container::Data::Load   bgsmod_container.cpp:370
namespace f4m_14004a400 {
struct ScrapStreamer
{
    uint8_t pad0[0x10];
    uint8_t* pCur;
    uint16_t uiRemaining;

    ScrapStreamer& operator>>(uint32_t& value)
    {
        ((uint8_t*)&value)[0] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[1] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[2] = *pCur;
        ++pCur;
        ((uint8_t*)&value)[3] = *pCur;
        ++pCur;
        return *this;
    }
};

struct Data
{
    void* AttachmentA;
    void* PropertyModA;
    uint32_t uiAttachmentCount;
    uint32_t uiPropertyModCount;

    void Container_Data_Load(ScrapStreamer& arStream);
};

void Data::Container_Data_Load(ScrapStreamer& arStream)
{
    if (arStream.uiRemaining >= 0x30)
    {
        arStream >> uiAttachmentCount >> uiPropertyModCount;
    }
}
}   // namespace f4m_14004a400

// @f4 0x14004a490
// BGSMod::Container::Data::GetSaveSize   bgsmod_container.cpp:312
namespace f4m_14004a490 {
extern "C" void Container_Data_ForEachAttachment(void*, void**);
struct S { char pad[8]; void* f8; char pad2[4]; uint32_t f14; };
uint32_t Container_Data_GetSaveSize(S* self)
{
    uint32_t v = 8;
    void* p = &v;
    Container_Data_ForEachAttachment(self, &p);
    if (self->f8 && self->f14) {
        uint32_t n3 = self->f14 + self->f14 * 2;
        return v + n3 * 8;
    }
    return v;
}
}   // namespace f4m_14004a490

// @f4 0x14004a580
// BGSMod::Container::Container   bgsmod_container.cpp:131
namespace f4m_14004a580 {
struct S { void* f0; uint32_t f8; };
struct Tmp { uint64_t a, b, c; };
extern "C" void BGSMod_Container_GetData(void* p, Tmp* t);
extern "C" void BGSMod_Container_Set(S* self, Tmp* t);
S* BGSMod_Container_ctor(S* self, void* p) {
    self->f0 = nullptr;
    self->f8 = 0;
    Tmp t = {0, 0, 0};
    BGSMod_Container_GetData(p, &t);
    BGSMod_Container_Set(self, &t);
    return self;
}
}   // namespace f4m_14004a580

// @f4 0x14004a5d0
// BGSMod::Container::Container   bgsmod_container.cpp:145
namespace f4m_14004a5d0 {
class BSDataBufferHeapAllocator;

// Template parameter and field names are guesses.
template <unsigned int ALIGNMENT, class Allocator>
class BSTDataBuffer
{
public:
    BSTDataBuffer() : pBuffer(0), uiSize(0) {}

    void* pBuffer;
    unsigned int uiSize;
};

namespace BGSMod
{
namespace Attachment { struct Instance; }
namespace Property { struct Mod; }

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    struct Data
    {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;

        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
    };

    Container(const Container& arCopy, const Data& arData);
    Data& GetData(Data& arData) const;
    void Set(const Data& arData);
};
}

// The two lambdas of the constructor; capture names are guesses.
struct lambda_e0b977ee06925b59690a47a89aa05611
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Attachment::Instance** ppSource;

    lambda_e0b977ee06925b59690a47a89aa05611(unsigned int* a, BGSMod::Container::Data* b, BGSMod::Attachment::Instance** c) : puiCount(a), pData(b), ppSource(c) {}
};

struct lambda_1586e76944aaf17bbb2946cb4482d236
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Property::Mod** ppSource;

    lambda_1586e76944aaf17bbb2946cb4482d236(unsigned int* a, BGSMod::Container::Data* b, BGSMod::Property::Mod** c) : puiCount(a), pData(b), ppSource(c) {}
};

void BGSMod_Container_ForEachAttachment(BGSMod::Container* apContainer, const lambda_e0b977ee06925b59690a47a89aa05611& aLambda);
void BGSMod_Container_ForEachPropertyMod(BGSMod::Container* apContainer, const lambda_1586e76944aaf17bbb2946cb4482d236& aLambda);

// src: PC_PDB_2019 0x14004a5d0
BGSMod::Container::Container(const BGSMod::Container& arCopy, const BGSMod::Container::Data& arData)
{
    Data copyData;
    arCopy.GetData(copyData);

    {
        Data newData = copyData;
        newData.AttachmentA = 0;
        newData.PropertyModA = 0;
        newData.uiAttachmentCount = arData.uiAttachmentCount + copyData.uiAttachmentCount;
        newData.uiPropertyModCount += arData.uiPropertyModCount;
        Set(newData);
    }

    unsigned int uicount = 0;
    Attachment::Instance* pmodA = arData.AttachmentA;
    BGSMod_Container_ForEachAttachment(this, lambda_e0b977ee06925b59690a47a89aa05611(&uicount, &copyData, &pmodA));

    Property::Mod* poModA = arData.PropertyModA;
    uicount = 0;
    BGSMod_Container_ForEachPropertyMod(this, lambda_1586e76944aaf17bbb2946cb4482d236(&uicount, &copyData, &poModA));
}
}   // namespace f4m_14004a5d0

// @f4 0x14004a6c0
// BGSMod::Container::Set   bgsmod_container.cpp:199
namespace f4m_14004a6c0 {
class BSDataBufferHeapAllocator
{
};

template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
	void* pBuffer;
	uint32_t uiSize;
	uint32_t uiPad0C;

	bool Allocate(unsigned int auiBytes)
	{
		bool bResult = (uiSize == 0);
		if (bResult)
		{
			BSTDataBuffer_AllocateBuffer(static_cast<BGSMod::Container*>(this), auiBytes);
		}
		return bResult;
	}

private:
	void _AllocateBuffer(unsigned int auiBytes);
	char* _AllocateBlock(unsigned char aucBlock, unsigned int auiBytes);

	friend class BGSMod_Container_Access;
};

namespace BGSMod
{
	namespace Attachment
	{
		struct Instance
		{
			uint64_t pMod;
			uint64_t uiIndexAndFlags;
		};
	}

	namespace Property
	{
		struct Mod
		{
			uint32_t uiValue1;
			uint32_t uiValue2;
			uint32_t uiFlags;
			uint32_t uiPad0C;
		};
	}

	class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
	{
	public:
		struct Data
		{
			Attachment::Instance* AttachmentA;
			Property::Mod* PropertyModA;
			unsigned int uiAttachmentCount;
			unsigned int uiPropertyModCount;
		};

		void Set(Data const& arData);
	};
}

struct AttachmentCapture
{
	BGSMod::Attachment::Instance** ppMods;
};

struct PropertyModCapture
{
	BGSMod::Property::Mod** ppMods;
};

extern void BGSMod_Container_ForEachAttachment_2(BGSMod::Container* apThis, const AttachmentCapture& arFunctor);
extern void BGSMod_Container_ForEachPropertyMod_2(BGSMod::Container* apThis, const PropertyModCapture& arFunctor);
extern void BSTDataBuffer_AllocateBuffer(BGSMod::Container* apThis, unsigned int auiBytes);
extern char* BSTDataBuffer_AllocateBlock(BGSMod::Container* apThis, unsigned char aucBlock, unsigned int auiBytes);

// src: PC_PDB_2019 0x14004a6c0
void BGSMod::Container::Set(Data const& arData)
{
	unsigned int uiAttachmentCount = arData.uiAttachmentCount;
	unsigned int uiPropertyModCount = arData.uiPropertyModCount;
	unsigned int uiValidPropertyMods = uiPropertyModCount;

	if (arData.AttachmentA)
	{
		for (unsigned int i = 0; i < arData.uiAttachmentCount; ++i)
		{
			if (!arData.AttachmentA[i].pMod)
			{
				--uiAttachmentCount;
			}
		}
	}

	if (arData.PropertyModA)
	{
		for (unsigned int i = 0; i < arData.uiPropertyModCount; ++i)
		{
			if ((arData.PropertyModA[i].uiFlags & 0xe000) == 0
				&& arData.PropertyModA[i].uiValue1 >= 0xFFFFFFFFu
				&& arData.PropertyModA[i].uiValue2 >= 0xFFFFFFFFu)
			{
				--uiValidPropertyMods;
			}
		}
	}

	if (Allocate((uiPropertyModCount + uiAttachmentCount) * 16))
	{
		BSTDataBuffer_AllocateBlock(this, 0, uiAttachmentCount * 16);
		BSTDataBuffer_AllocateBlock(this, 1, uiValidPropertyMods * 16);

		if (arData.AttachmentA)
		{
			Attachment::Instance* pmods = arData.AttachmentA;
			AttachmentCapture capture = { &pmods };
			BGSMod_Container_ForEachAttachment_2(this, capture);
		}

		if (arData.PropertyModA)
		{
			Property::Mod* pmods = arData.PropertyModA;
			PropertyModCapture capture = { &pmods };
			BGSMod_Container_ForEachPropertyMod_2(this, capture);
		}
	}
}
}   // namespace f4m_14004a6c0

// @f4 0x14004a7d0
// BGSMod::Container::CollectAttachments   bgsmod_container.cpp:734
namespace f4m_14004a7d0 {
// src: PC_PDB_2019
class BGSKeyword;
struct INSTANCE_FILTER;
template <class T> class BSScrapArray;
template <class First, class Second> struct BSTTuple;

class BSDataBufferHeapAllocator;

// src: reasoned name for the packed buffer's block table entry
struct BlockHeader {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

// src: PC_PDB_2019 for the buffer type, fields inferred from its block table lookup
template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
protected:
    // src: reasoned name for the lookup of a typed block
    uint32_t FindBlock(uint8_t blockType, uint32_t elementSize, const uint8_t*& block) const
    {
        const uint8_t* data = buffer;
        if (data) {
            const BlockHeader* blockTable = reinterpret_cast<const BlockHeader*>(data + blockTableOffset);
            if (blockTable) {
                // src: reasoned names for the header cursor and cumulative payload offset
                struct BlockCursor {
                    const BlockHeader* header;
                    uint32_t offset;
                    uint32_t index;
                };
                BlockCursor cursor = { blockTable, 0, 0 };
                while (cursor.index < BlockCount) {
                    const uint8_t type = static_cast<uint8_t>(cursor.header->type);
                    if (type == blockType) {
                        block = data + cursor.offset;
                        return cursor.header->byteSize / elementSize;
                    }
                    if (type == 0xff)
                        break;
                    cursor.offset += cursor.header->byteSize;
                    ++cursor.index;
                    ++cursor.header;
                }
            }
        }
        block = nullptr;
        return 0;
    }

    const uint8_t* buffer;
    uint32_t blockTableOffset;
};

namespace BGSMod {
namespace Attachment {
struct Instance;
}

// src: PC_PDB_2019 for the container name, layout inferred from its block table lookup
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    void CollectAttachments(const INSTANCE_FILTER& arFilter,
                            BSScrapArray<Attachment::Instance>& arOutModA,
                            BSScrapArray<const BGSKeyword*>& arOutParentA,
                            BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const;
};
}

// src: PC_PDB_2019, CollectModsFromModInstance
extern "C" void BGSMod_CollectModsFromModInstance(const BGSMod::Attachment::Instance& attachment,
                              const INSTANCE_FILTER& filter,
                              BSScrapArray<BGSMod::Attachment::Instance>& mods,
                              BSScrapArray<const BGSKeyword*>& parents,
                              BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& usedParents,
                              BGSKeyword* parent, int level);

// src: PC_PDB_2019 0x14004a7d0
void BGSMod::Container::CollectAttachments(
    const INSTANCE_FILTER& arFilter,
    BSScrapArray<Attachment::Instance>& arOutModA,
    BSScrapArray<const BGSKeyword*>& arOutParentA,
    BSScrapArray<BSTTuple<const BGSKeyword*, unsigned int> >& arUsedParentsA) const
{
    // src: reasoned names from the attachment block type and record size
    const uint8_t attachmentBlockType = 0;
    const uint32_t attachmentSize = 16;
    const uint8_t* attachments;
    const uint32_t count = FindBlock(attachmentBlockType, attachmentSize, attachments);

    for (uint32_t index = 0; index < count; ++index, attachments += attachmentSize) {
        const Attachment::Instance& attachment = *reinterpret_cast<const Attachment::Instance*>(attachments);
        BGSMod_CollectModsFromModInstance(attachment, arFilter, arOutModA, arOutParentA, arUsedParentsA, nullptr, -1);
    }
}
}   // namespace f4m_14004a7d0

// @f4 0x14004b000
// BGSMod::Container::Compare   bgsmod_container.cpp:301
namespace f4m_14004b000 {
uint64_t BGSMod_Container_GetData(uint64_t, uint64_t);
uint64_t Container_Data_Compare(uint64_t, uint64_t);

uint64_t BGSMod_Container_Compare(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    localState2.value1 = static_cast<uint64_t>(0);
    localState2.value2 = static_cast<uint64_t>(0);
    localState2.value3 = static_cast<uint64_t>(0);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BGSMod_Container_GetData(arg2, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t callResult2 = BGSMod_Container_GetData(arg1, reinterpret_cast<uintptr_t>(&localState2));
    const uint64_t callResult3 = Container_Data_Compare(callResult2, callResult1);
    return callResult3;
}
}   // namespace f4m_14004b000

// @f4 0x14004b070
// BGSMod::Container::SaveMods   bgsmod_container.cpp:349
namespace f4m_14004b070 {
// addr: 0x14004b070
// src: reasoned, PC_PDB_2019 0x14004b070
// BGSMod::Container::SaveMods, runs the functor walk and then saves each property mod


namespace BSStreamer
{
    class ScrapStreamer;
}

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004b070
        {
        public:
            void Property_Mod_Save(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    enum ForEachResult_14004b070
    {
        kStop = 0,
        kContinue = 1
    };

    class SaveModDataFunctor_14004b070
    {
    public:
        SaveModDataFunctor_14004b070(BSStreamer::ScrapStreamer& arStreamer) : pStreamer(&arStreamer) {}
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        ForEachResult_14004b070 operator()(const Property::Mod_14004b070& arMod) const
        {
            arMod.Property_Mod_Save(*pStreamer);
            return kContinue;
        }
    };

    class SaveModFunctor_14004b070
    {
    public:
        SaveModFunctor_14004b070(BSStreamer::ScrapStreamer& arStreamer) : pStreamer(&arStreamer) {}
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00
    };

    struct ChunkHeader_14004b070
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container_14004b070
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        void BGSMod_Container_ForEachAttachment_3(const SaveModFunctor_14004b070& arFunctor) const;
        void BGSMod_Container_SaveMods(BSStreamer::ScrapStreamer& arStream) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004b070* pHeader = reinterpret_cast<const ChunkHeader_14004b070*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }

        template <class Functor>
        ForEachResult_14004b070 ForEachMod(const Functor& arFunctor) const
        {
            const void* pData;
            uint32_t uiModCount;
            GetChunk(1, pData, uiModCount);
            const Property::Mod_14004b070* pMods = static_cast<const Property::Mod_14004b070*>(pData);
            ForEachResult_14004b070 eResult = kContinue;
            for (uint32_t i = 0; eResult == kContinue && i < uiModCount; ++i)
                eResult = arFunctor(pMods[i]);
            return eResult;
        }
    };
}

void BGSMod::Container_14004b070::BGSMod_Container_SaveMods(BSStreamer::ScrapStreamer& arStream) const
{
    BGSMod_Container_ForEachAttachment_3(SaveModFunctor_14004b070(arStream));

    ForEachMod(SaveModDataFunctor_14004b070(arStream));
}
}   // namespace f4m_14004b070

// @f4 0x14004b120
// BGSMod::Container::LoadMods   bgsmod_container.cpp:382
namespace f4m_14004b120 {
// addr: 0x14004b120
// src: public symbol name, PC_PDB_2019 0x14004b120
// BGSMod::Container::LoadMods


namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_14004b120
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BSContainer
{
    enum ForEachResult_14004b120
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        class Instance_14004b120
        {
        public:
            void Attachment_Instance_Load(BSStreamer::ScrapStreamer& arStream);
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    namespace Property
    {
        class Mod_14004b120
        {
        public:
            void Property_Mod_Load(BSStreamer::ScrapStreamer& arStream);
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    struct ChunkHeader_14004b120
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    struct LoadFunctor_14004b120
    {
        BSStreamer::ScrapStreamer* pStream;   // 0x00

        BSContainer::ForEachResult_14004b120 operator()(Attachment::Instance_14004b120& arInstance) const
        {
            arInstance.Attachment_Instance_Load(*pStream);
            return BSContainer::kContinue;
        }

        BSContainer::ForEachResult_14004b120 operator()(Property::Mod_14004b120& arMod) const
        {
            arMod.Property_Mod_Load(*pStream);
            return BSContainer::kContinue;
        }
    };

    class Container : public BSTDataBuffer_14004b120<2, BSDataBufferHeapAllocator>
    {
    public:
        void BGSMod_Container_LoadMods(BSStreamer::ScrapStreamer& arStream);

        template <class T, class F>
        BSContainer::ForEachResult_14004b120 ForEachChunkItem(uint32_t auiType, const F& arFunctor)
        {
            void* pData;
            uint32_t uiCount;
            GetChunk(auiType, pData, uiCount);
            T* pItems = static_cast<T*>(pData);
            BSContainer::ForEachResult_14004b120 eResult = BSContainer::kContinue;
            for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
                eResult = arFunctor(pItems[i]);
            return eResult;
        }

        void GetChunk(uint32_t auiType, void*& arpData, uint32_t& auiCount)
        {
            if (data)
            {
                char* pData = static_cast<char*>(data);
                ChunkHeader_14004b120* pHeader = reinterpret_cast<ChunkHeader_14004b120*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

void BGSMod::Container::BGSMod_Container_LoadMods(BSStreamer::ScrapStreamer& arStream)
{
    LoadFunctor_14004b120 kFunctor = { &arStream };
    ForEachChunkItem<Attachment::Instance_14004b120>(0, kFunctor);
    ForEachChunkItem<Property::Mod_14004b120>(1, kFunctor);
}
}   // namespace f4m_14004b120

// @f4 0x14004b240
// BGSMod::Container::SortPropertyMods   bgsmod_container.cpp:403
namespace f4m_14004b240 {
// src: PC_PDB_2019 0x14004b240
// Shared/FormComponents/BGSMod_Container.cpp

class BSDataBufferHeapAllocator
{
};

namespace BGSMod
{
namespace Property
{
class BridgeI
{
public:
    virtual void Unk00() = 0;
};

class Mod
{
public:
    Mod() : uiValue(0), uiPriority(0), uiType(0), usValue(0) { ClearData(); }
    void ClearData();

    unsigned long long unk00;   // 0x00
    unsigned int uiValue : 11;  // 0x08
    unsigned int uiPriority : 2;
    unsigned int uiType : 3;
    unsigned int uiUnk : 16;    // 0x0a
    unsigned short usValue;     // 0x0c
    unsigned short usUnk0E;     // 0x0e
};
} // namespace Property

// The packed block buffer: the block headers sit at the end of the buffer,
// each one carrying a 24-bit byte size and an 8-bit block type.
template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
    void GetBlock(unsigned char aucType, unsigned int& auiCount,
                  Property::Mod*& apBlock)
    {
        if (pBuffer)
        {
            unsigned char* pHeader = (unsigned char*)pBuffer + uiSize;
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i)
                {
                    if (pHeader[3] == aucType)
                    {
                        apBlock = (Property::Mod*)((unsigned char*)pBuffer + uiOffset);
                        auiCount = (*(unsigned int*)pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (pHeader[3] == 0xFF)
                        break;

                    uiOffset += *(unsigned int*)pHeader & 0xFFFFFF;
                    pHeader += 4;
                }
            }
        }

        apBlock = 0;
        auiCount = 0;
    }

    void* pBuffer;          // 0x00
    unsigned int uiSize;    // 0x08
    unsigned int uiUnk0C;   // 0x0c
};

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    void SortPropertyMods(Property::BridgeI const* apBridge);
};

void Container::SortPropertyMods(Property::BridgeI const* apBridge)
{
    unsigned int uiCount;
    Property::Mod* pMods;
    GetBlock(1, uiCount, pMods);

    Property::Mod swap;

    bool swapped;
    do
    {
        swapped = false;
        for (int i = 0; i < (int)uiCount - 1; ++i)
        {
            int iPriority = (int)pMods[i].uiPriority;
            int iNextPriority = (int)pMods[i + 1].uiPriority;
            if (iPriority > iNextPriority)
            {
                memcpy_s(&swap, sizeof(swap), &pMods[i], sizeof(Property::Mod));
                memcpy_s(&pMods[i], sizeof(Property::Mod), &pMods[i + 1],
                         sizeof(Property::Mod));
                memcpy_s(&pMods[i + 1], sizeof(Property::Mod), &swap,
                         sizeof(Property::Mod));
                swapped = true;
            }
        }
    } while (swapped);
}
} // namespace BGSMod
}   // namespace f4m_14004b240

// @f4 0x14004b390
// BGSMod::Container::Init   bgsmod_container.cpp:438
namespace f4m_14004b390 {
class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 0,
        kStop = 1
    };
}

class BSDataBufferHeapAllocator {};

template <int N, class Allocator>
class BSTDataBuffer {
public:
    union Header {
        uint32_t uiRaw;
        struct {
            uint8_t ucLow[3];
            uint8_t ucType;
        };
    };

    uint8_t* pBuffer;
    uint32_t uiDataSize;
    uint32_t uiCapacity;

    template <class T>
    uint32_t GetData(uint8_t auiType, T*& arpData) const {
        if (pBuffer) {
            Header* pHeader = reinterpret_cast<Header*>(pBuffer + uiDataSize);
            if (pHeader) {
                uint32_t uiOffset = 0;
                for (uint32_t i = 0; i < static_cast<uint32_t>(N); ++i, ++pHeader) {
                    if (pHeader->ucType == auiType) {
                        arpData = reinterpret_cast<T*>(pBuffer + uiOffset);
                        return (pHeader->uiRaw & 0xFFFFFF) / sizeof(T);
                    }
                    if (pHeader->ucType == 0xFF) {
                        break;
                    }
                    uiOffset += (pHeader->uiRaw & 0xFFFFFF);
                }
            }
        }
        arpData = nullptr;
        return 0;
    }
};

namespace BGSMod {
    namespace Property {
        class BridgeI;

        class Mod {
        public:
            uint64_t data[2];
            void Init(TESForm* apOwner);
        };
    }

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
    public:
        struct InitFunctor {
            TESForm** ppOwner;
        };

        template <class Functor>
        BSContainer::ForEachResult ForEachAttachment(const Functor& arFunctor);

        Property::Mod* PropertyMods(unsigned int& auiCount) const {
            Property::Mod* pMods;
            auiCount = GetData<Property::Mod>(1, pMods);
            return pMods;
        }

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(Functor& arFunctor) {
            unsigned int uiCount;
            Property::Mod* pMods = PropertyMods(uiCount);
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (unsigned int i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
                eResult = arFunctor(pMods[i]);
            return eResult;
        }

        struct InitModFunctor {
            TESForm*& rOwner;
            BSContainer::ForEachResult operator()(Property::Mod& arMod) { arMod.Init(rOwner); return BSContainer::kContinue; }
        };

    protected:
        void SortPropertyMods(const Property::BridgeI* apBridge);
        void Init(TESForm* apOwner);
    };
}

// src: PC_PDB_2019 0x14004b390
void BGSMod::Container::Init(TESForm* apOwner) {
    InitFunctor functor = { &apOwner };
    ForEachAttachment(functor);
    InitModFunctor modFunctor = { apOwner };
    ForEachPropertyMod(modFunctor);
    SortPropertyMods(nullptr);
}
}   // namespace f4m_14004b390

// @f4 0x14004b460
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14004b460 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004b460

// @f4 0x14004b4b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14004b4b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14004b4b0

// @f4 0x14004b520
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14004b520 {
struct S { uint8_t* flag; void* obj; };
int lambda_b4f61d57_op_call(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[3])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_14004b520

// @f4 0x14004b580
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14004b580 {
struct S { uint8_t* flag; void* obj; };
int lambda_8070c6ed_op_call(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_14004b580

// @f4 0x14004b860
// <lambda_cb3a24975f4f8ba7ea7f0b697a2c0e06>::operator()   bgsmod_container.cpp:316
namespace f4m_14004b860 {
// src: PC_PDB_2019 0x14004b860 (declaration types; members are read and written at byte offsets)

uint32_t Mod_Data_GetSaveSize(uint8_t*);
uint8_t* BGSMod_Container_GetData(uint8_t*, uint8_t*);

uint32_t lambda_cb3a2497_op_call(uint64_t a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint64_t v0;
    uint32_t v1;
    uint64_t t0;
    uint64_t t1;
    uint32_t r2;
    t0 = *(uint64_t*)(a1);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l28 + 0x18) = 0x2b;
    *(uint8_t*)((uint8_t*)l28 + 0x1c) = (uint8_t)0x0;
    if ((t0 != (uint64_t)0)) {
        *(uint8_t*)((uint8_t*)l28 + 0x1b) = (uint8_t)((uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0xc6) & (uint8_t)0x1);
        *(uint8_t*)((uint8_t*)l28 + 0x1c) = (uint8_t)((uint8_t)((uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3e) >> (uint8_t)0x1) & (uint8_t)0x1);
        *(uint8_t*)((uint8_t*)l28 + 0x18) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3a);
        *(uint8_t*)((uint8_t*)l28 + 0x19) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3b);
        *(uint8_t*)((uint8_t*)l28 + 0x1a) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3c);
        BGSMod_Container_GetData((uint8_t*)(t0 + (uint64_t)0x88), ((uint8_t*)l28));
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        r2 = Mod_Data_GetSaveSize(((uint8_t*)l28));
        *(uint32_t*)((uint8_t*)(uint8_t*)t1) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1) + r2);
        v0 = t1;
        v1 = r2;
    } else {
        v0 = a0;
        v1 = 0;
    }
    return 1;
}
}   // namespace f4m_14004b860

// @f4 0x14004b930
// <lambda_06da87d93e6ffbcd5d54e417b3a5df72>::operator()   bgsmod_container.cpp:352
namespace f4m_14004b930 {
extern void Attachment_Instance_Save(void*, void*);

int lambda_06da87d9_op_call(void** pp, void* b)
{
    Attachment_Instance_Save(b, *pp);
    return 1;
}
}   // namespace f4m_14004b930

// @f4 0x14004b970
// <lambda_a328e4c7220bf88a2abfb50a8dde031e>::operator()   bgsmod_container.cpp:359
namespace f4m_14004b970 {
extern void Property_Mod_Save(void*, void*);

int lambda_a328e4c7_op_call(void** pp, void* b)
{
    Property_Mod_Save(b, *pp);
    return 1;
}
}   // namespace f4m_14004b970

// @f4 0x14004b9b0
// <lambda_81a3423cc8ffa2d56bc424745673d636>::operator()   bgsmod_container.cpp:387
namespace f4m_14004b9b0 {
void Attachment_Instance_Load(void*, void*);

int lambda_81a3423c_op_call(void* apArg1, void* apArg2)
{
    Attachment_Instance_Load(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_14004b9b0

// @f4 0x14004b9f0
// <lambda_95fc2f7a234ff99cddfd8b5052f4ce06>::operator()   bgsmod_container.cpp:393
namespace f4m_14004b9f0 {
void Property_Mod_Load(void*, void*);

int lambda_95fc2f7a_op_call(void* apArg1, void* apArg2)
{
    Property_Mod_Load(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_14004b9f0

// @f4 0x14004ba30
// <lambda_4ee126a6629ff57b8bc8d17cdcbe0255>::operator()   bgsmod_container.cpp:440
namespace f4m_14004ba30 {
// src: PDB 1.10.155
namespace BGSMod {
namespace Attachment {

struct Mod {
    void* vftable;
};

struct Instance {
    Mod* pMod;
};

} // namespace Attachment
} // namespace BGSMod

class TESForm;

// src: PDB 1.10.155 (BGSMod::Attachment::Instance::Init)
void Attachment_Instance_Init(BGSMod::Attachment::Instance* instance, TESForm* form);

// Copies the mod's form into the destination attachment instance.
// src: PDB 1.10.155 (<lambda_4ee126a6629ff57b8bc8d17cdcbe0255>::operator())
__int64 lambda_4ee126a6_op_call(BGSMod::Attachment::Instance* arMod, BGSMod::Attachment::Instance* a2)
{
    Attachment_Instance_Init(a2, (TESForm*)arMod->pMod->vftable);
    return 1;
}
}   // namespace f4m_14004ba30

// @f4 0x14004ba70
// <lambda_37a9abd6b313e6c16943f10b9a78abc1>::operator()   bgsmod_container.cpp:445
namespace f4m_14004ba70 {
extern void Property_Mod_Init(void*, void*);

int lambda_37a9abd6_op_call(void*** pp, void* b)
{
    Property_Mod_Init(b, **pp);
    return 1;
}
}   // namespace f4m_14004ba70

// @f4 0x14004c2a0
// <lambda_4067664c7d6828bd6866f8e73cc2b239>::operator()   bgsmod_container.cpp:537
namespace f4m_14004c2a0 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_f(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_14004c2a0(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        AddUnique_f(entries, entry);
    return 1;
}
}   // namespace f4m_14004c2a0

// @f4 0x14004c530
// <lambda_d416128daad4ee2229b6c14787f05cf2>::operator()   bgsmod_container.cpp:768
namespace f4m_14004c530 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t AddUnique_f(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_14004c530(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        AddUnique_f(entries, entry);
    return 1;
}
}   // namespace f4m_14004c530

// @f4 0x14004c570
// <lambda_d8d906d4c0fb5745af880c05e6253efe>::operator()   bgsmod_container.cpp:796
namespace f4m_14004c570 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

bool RemoveFirstEqual_f(ScrapPointerArray* entries, void* const& entry);

// src: the callee searches for the pointer and shifts subsequent elements down.
int RemovePointerFromCollection(ScrapPointerArray* const& entries, void* entry)
{
    RemoveFirstEqual_f(entries, entry);
    return 1;
}
}   // namespace f4m_14004c570

// @f4 0x14004c5b0
// <lambda_8b4cec3597abf2e1a36deb41a08a64d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14004c5b0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8b4cec35_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004c5b0

// @f4 0x14004c630
// <lambda_91d201243eb24354be7ff6ced21d6ba4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14004c630 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_91d20124_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004c630

// @f4 0x14004c6c0
// <lambda_b9324350004c26b8936b3f20c363832e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14004c6c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b9324350_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14004c6c0

// @f4 0x14004c710
// <lambda_b9324350004c26b8936b3f20c363832e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14004c710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b9324350(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14004c710

// @f4 0x14004c790
// <lambda_205a75fc9c58824359274878ac6792ab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14004c790 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_205a75fc_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14004c790

// @f4 0x14004c7b0
// <lambda_205a75fc9c58824359274878ac6792ab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14004c7b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_205a75fc(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14004c7b0

// @f4 0x14004c8a0
// AddUnique<BGSKeyword const *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14004c8a0 {
class ScrapHeap;

struct BSScrapArrayOfPointers_14004c8a0 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_14004c8a0::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_14004c8a0

// @f4 0x14004c950
// AddUnique<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14004c950 {
// src: PC_PDB_2019 0x14004c950
// Shared/FormComponents/BGSMod_Container.cpp

class BGSKeyword;

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;             // 0x08
    uint32_t capacity;      // 0x10
};

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // after the allocator
};


typedef BSTTuple<BGSKeyword const*, unsigned int> KeywordIndexPair;
typedef BSTArray<KeywordIndexPair, BSScrapArrayAllocator> KeywordIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}
template unsigned int AddUnique<KeywordIndexPair, BSScrapArrayAllocator>(KeywordIndexArray& arArray, KeywordIndexPair const& arValue);
}   // namespace f4m_14004c950

// @f4 0x14004caf0
// Find<BSTTuple<BGSKeyword const *,unsigned int>,ArrayEqualFunctor<BSTTuple<BGSKeyword const *,unsigned int>,BSTTuple<BGSKeyword const *,unsigned int> >,BSScrapArrayAllocator,BSTTuple<BGSKeyword const *   bstarrayalg.h:197
namespace f4m_14004caf0 {
struct SearchEntry
{
    void* value;
    uint32_t key;
    uint8_t unknown00c[0x4];
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint32_t key;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_14004caf0

// @f4 0x14004cb50
// Find<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator,BSTTuple<BGSKeyword const *,unsigned int> >   bstarrayalg.h:220
namespace f4m_14004cb50 {
// Key of 16 bytes: a pointer-sized id and a 32-bit sub id.
struct EntryKey
{
    uint64_t id;
    uint32_t subId;
};

// Array of keys with the count at 0x18.
struct EntryKeyList
{
    void* unk00;
    EntryKey* entries;  // 0x08
    uint8_t unk10[8];
    uint32_t count;     // 0x18
};

// Returns the index of the entry equal to key, or 0xffffffff.
uint32_t Find_2(EntryKeyList* list, const EntryKey* key)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < list->count && found == (uint32_t)-1; ++i) {
        if (list->entries[i].id == key->id && list->entries[i].subId == key->subId)
            found = i;
    }
    return found;
}
}   // namespace f4m_14004cb50

// @f4 0x14004cbb0
// BGSMod::Container::ForEachAttachment<<lambda_06da87d93e6ffbcd5d54e417b3a5df72> >   bgsmod_container.h:282
namespace f4m_14004cbb0 {
// addr: 0x14004cbb0
// src: reasoned, PC_PDB_2019 0x14004cbb0
// BGSMod::Container::ForEachAttachment, instantiated for the attachment saving functor

namespace BSContainer
{
    enum ForEachResult_14004cbb0
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    struct ScrapStreamer_14004cbb0
    {
        char pad00[0x10];
        uint8_t* pCursor;   // 0x10

    };
}

namespace BGSMod
{
    struct AttachmentForm_14004cbb0
    {
        char pad00[0x14];
        uint32_t uiFormID;   // 0x14
    };

    struct Attachment_14004cbb0
    {
        AttachmentForm_14004cbb0* pMod;   // 0x00
        uint8_t ucIndex;                  // 0x08
        uint8_t bFlag0 : 1;               // 0x09
        uint8_t bFlag1 : 1;
    };

    class SaveAttachmentFunctor_14004cbb0
    {
    public:
        BSStreamer::ScrapStreamer_14004cbb0* pStreamer;   // 0x00

        BSContainer::ForEachResult_14004cbb0 operator()(const Attachment_14004cbb0& arAttachment) const
        {
            BSStreamer::ScrapStreamer_14004cbb0& rStreamer = *pStreamer;
            if (arAttachment.pMod)
            {
                uint32_t uiFormID = arAttachment.pMod->uiFormID;
                const uint8_t* pBytes = (const uint8_t*)&uiFormID;
                *rStreamer.pCursor++ = pBytes[0];
                *rStreamer.pCursor++ = pBytes[1];
                *rStreamer.pCursor++ = pBytes[2];
                *rStreamer.pCursor++ = pBytes[3];
                *rStreamer.pCursor++ = arAttachment.ucIndex;
                *rStreamer.pCursor++ = arAttachment.bFlag0;
                *rStreamer.pCursor++ = arAttachment.bFlag1;
            }
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004cbb0
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container_14004cbb0
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        BSContainer::ForEachResult_14004cbb0 BGSMod_Container_ForEachAttachment_3(const SaveAttachmentFunctor_14004cbb0& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004cbb0* pHeader = reinterpret_cast<const ChunkHeader_14004cbb0*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_14004cbb0 BGSMod::Container_14004cbb0::BGSMod_Container_ForEachAttachment_3(const SaveAttachmentFunctor_14004cbb0& arFunctor) const
{
    const void* pData;
    uint32_t uiCount;
    GetChunk(0, pData, uiCount);
    const Attachment_14004cbb0* pAttachments = static_cast<const Attachment_14004cbb0*>(pData);
    BSContainer::ForEachResult_14004cbb0 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
        eResult = arFunctor(pAttachments[i]);
    return eResult;
}
}   // namespace f4m_14004cbb0

// @f4 0x14004ccc0
// BGSMod::Container::ForEachAttachment<<lambda_4ee126a6629ff57b8bc8d17cdcbe0255> >   bgsmod_container.h:208
namespace f4m_14004ccc0 {
namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
} // namespace BSContainer

class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

namespace BGSMod {

namespace Attachment {
class Mod : public TESForm {
public:
    virtual ~Mod();
};
} // namespace Attachment

class Container {
public:
    struct AttachmentEntry {
        union {
            uint32_t uiFormID;
            Attachment::Mod* pMod;
        };
        uint64_t f08;
    };

    struct BlockHeader {
        uint32_t uiSize : 24;
        uint32_t uiType : 8;
    };

    struct InitFunctor {
        TESForm** ppOwner;

        BSContainer::ForEachResult operator()(AttachmentEntry& arEntry) const {
            TESForm* pOwner = *ppOwner;
            uint32_t uiFormID = arEntry.uiFormID;
            if (uiFormID != 0 && pOwner != 0) {
                TESFile* pFile = pOwner->GetFile(-1);
                TESForm::AddCompileIndex(uiFormID, pFile);
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                Attachment::Mod* pMod = dynamic_cast<Attachment::Mod*>(pForm);
                arEntry.pMod = pMod;
                if (!pMod) {
                    arEntry.pMod = 0;
                }
            }
            return BSContainer::kContinue;
        }
    };

    BlockHeader* GetHeaders() const {
        if (pBuffer) {
            return reinterpret_cast<BlockHeader*>(pBuffer + uiBufferSize);
        }
        return 0;
    }

    void GetData(uint8_t aucType, AttachmentEntry*& arpData, uint32_t& aruiCount) const {
        BlockHeader* pHeader = GetHeaders();
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < 2; ++i) {
                uint8_t ucType = static_cast<uint8_t>(pHeader->uiType);
                if (ucType == aucType) {
                    arpData = reinterpret_cast<AttachmentEntry*>(pBuffer + uiOffset);
                    aruiCount = pHeader->uiSize / sizeof(AttachmentEntry);
                    return;
                }
                if (ucType == 0xff) {
                    break;
                }
                uiOffset += pHeader->uiSize;
                ++pHeader;
            }
        }
        arpData = 0;
        aruiCount = 0;
    }

    // src: PC_PDB_2019 0x14004ccc0
    template <class Functor>
    BSContainer::ForEachResult ForEachAttachment(const Functor& arFunctor);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 0x14004ccc0
template <>
BSContainer::ForEachResult Container::ForEachAttachment<Container::InitFunctor>(const InitFunctor& arFunctor) {
    AttachmentEntry* pData;
    uint32_t uiCount;
    GetData(0, pData, uiCount);

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    uint32_t i = 0;
    do {
        if (i >= uiCount) {
            break;
        }
        eResult = arFunctor(pData[i]);
        ++i;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

} // namespace BGSMod
}   // namespace f4m_14004ccc0

// @f4 0x14004cdd0
// BGSMod::Container::ForEachAttachment<<lambda_505f0c714c41c2990f633f19743ce878> >   bgsmod_container.h:208
namespace f4m_14004cdd0 {
// addr: 0x14004cdd0
// src: PC_PDB_2019 0x14004cdd0
// src: reasoned from the function's data layout
// BGSMod::Container::ForEachAttachment<<lambda_505f0c714c41c2990f633f19743ce878> >
// Shared/FormComponents/BGSMod_Container.cpp

enum ForEachResult_14004cdd0
{
    kStop_14004cdd0 = 0,
    kContinue_14004cdd0 = 1
};

// One attachment slot in the container's packed data.
struct Instance_14004cdd0
{
    void* pMod;
    uint64_t unk08;
};

struct Container_14004cdd0
{
    const uint8_t* data;
    uint32_t chunkOffset;
    uint32_t unk0C;
};

// The lambda captures a cursor into a slot array by reference.
struct Functor_14004cdd0
{
    Instance_14004cdd0** ppCursor;
};

ForEachResult_14004cdd0 BGSMod_Container_ForEachAttachment_2(const Container_14004cdd0* apThis, Functor_14004cdd0& arFunctor)
{
    // Locate the attachment chunk (type 0) in the chunk header table.
    const uint32_t* header = 0;
    uint32_t offset;
    const uint8_t* data = apThis->data;
    if (data != 0)
    {
        const uint8_t* chunk = data + apThis->chunkOffset;
        if (chunk != 0)
        {
            uint32_t chunkStart = 0;
            for (uint32_t i = 0; i < 2; ++i)
            {
                uint8_t type = chunk[3];
                if (type == 0)
                {
                    offset = chunkStart;
                    header = (const uint32_t*)chunk;
                    break;
                }
                if (type == 0xFF)
                    break;
                chunkStart += *(const uint32_t*)chunk & 0xFFFFFF;
                chunk += 4;
            }
        }
    }

    Instance_14004cdd0* instances;
    uint32_t count;
    if (header != 0)
    {
        instances = (Instance_14004cdd0*)(apThis->data + offset);
        count = (*header >> 4) & 0xFFFFF;
    }
    else
    {
        instances = 0;
        count = 0;
    }

    ForEachResult_14004cdd0 result = kContinue_14004cdd0;
    uint32_t i = 0;
    while (result == kContinue_14004cdd0 && i < count)
    {
        while ((*arFunctor.ppCursor)->pMod == 0)
            ++*arFunctor.ppCursor;
        instances[i] = **arFunctor.ppCursor;
        ++*arFunctor.ppCursor;
        result = kContinue_14004cdd0;
        ++i;
    }
    return result;
}
}   // namespace f4m_14004cdd0

// @f4 0x14004ce90
// BGSMod::Container::ForEachAttachment<<lambda_81a3423cc8ffa2d56bc424745673d636> >   bgsmod_container.h:208
namespace f4m_14004ce90 {
void Attachment_Instance_Load(void*, void*);

namespace BSContainer
{
    enum ForEachResult_14004d570
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_14004d570
{
public:
    void* data;
    uint32_t uiCapacity;
    uint32_t uiUnknown;
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004d570
        {
        public:
            uint64_t uiData0;
            uint64_t uiData1;
        };
    }

    class SaveModFunctor_14004d570
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;

        BSContainer::ForEachResult_14004d570 operator()(const Property::Mod_14004d570& arMod) const
        {
            Attachment_Instance_Load((void*)&arMod, pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004d570
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer_14004d570<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_14004d570 BGSMod_Container_ForEachAttachment_4(const SaveModFunctor_14004d570& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004d570* pHeader = reinterpret_cast<const ChunkHeader_14004d570*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        uint8_t ucType = pHeader->ucType;
                        if (ucType == 0)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_14004d570 BGSMod::Container::BGSMod_Container_ForEachAttachment_4(const SaveModFunctor_14004d570& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_14004d570* pMods = static_cast<const Property::Mod_14004d570*>(pData);
    BSContainer::ForEachResult_14004d570 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_14004ce90

// @f4 0x14004cf30
// BGSMod::Container::Data::ForEachAttachment<<lambda_cb3a24975f4f8ba7ea7f0b697a2c0e06> >   bgsmod_container.h:148
namespace f4m_14004cf30 {
namespace BGSMod {
namespace Property { struct Mod; }
namespace Attachment { struct Instance; }

class Container {
public:
    struct Data {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned uiAttachmentCount;
        unsigned uiPropertyModCount;

        Data() : AttachmentA(0), PropertyModA(0), uiAttachmentCount(0), uiPropertyModCount(0) {}
        template<class F> void ForEachAttachment(const F& arFunctor) const;
    };
    Data& GetData(Data&) const;
};

namespace Attachment {
struct Mod {
    struct Data : Container::Data {
        unsigned char target, priority, rank, flag0, flag1;
        Data() : Container::Data(), target(43), priority(0), rank(0), flag0(0), flag1(0) {}
        unsigned GetSaveSize() const;
    };
    unsigned char unknown[0x88];
    Container container;
    unsigned char unknown89[0x39];
    unsigned char target, priority, rank, unknownC5, flags;
};
struct Instance {
    Mod* attachment;
    unsigned long long unknown;

    static void GetData(const Mod& mod, Mod::Data& data) {
        data.flag0 = mod.flags & 1;
        data.flag1 = (mod.flags >> 1) & 1;
        data.target = mod.target;
        data.priority = mod.priority;
        data.rank = mod.rank;
        mod.container.GetData(data);
    }
};
}

struct SaveSizeFunctor { unsigned& size; };

// src: PC_PDB_2019 0x14004cf30
template<> void Container::Data::ForEachAttachment(const SaveSizeFunctor& arFunctor) const
{
    if (!AttachmentA) return;
    for (unsigned i = 0; i < uiAttachmentCount; ++i) {
        Attachment::Mod::Data data;
        const Attachment::Instance& instance = AttachmentA[i];
        if (instance.attachment) {
            instance.GetData(*instance.attachment, data);
            arFunctor.size += data.GetSaveSize();
        }
    }
}
}
}   // namespace f4m_14004cf30

// @f4 0x14004d020
// BGSMod::Container::ForEachAttachment<<lambda_e0b977ee06925b59690a47a89aa05611> >   bgsmod_container.h:208
namespace f4m_14004d020 {
// addr: 0x14004d020
// src: reasoned, PC_PDB_2019 0x14004d020
// BGSMod::Container::ForEachAttachment, instantiated for an attachment copying functor

namespace BSContainer
{
    enum ForEachResult_14004d020
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSMod
{
    struct Attachment_14004d020
    {
        uint64_t uiData0;   // 0x00
        uint64_t uiData1;   // 0x08
    };

    struct AttachmentSource_14004d020
    {
        Attachment_14004d020* pCurrent;   // 0x00
        uint64_t uiUnknown08;                              // 0x08
        uint32_t uiCount;                                  // 0x10
    };

    class CopyAttachmentFunctor_14004d020
    {
    public:
        uint32_t* pIndex;                                       // 0x00
        AttachmentSource_14004d020* pSource;                    // 0x08
        Attachment_14004d020** ppFallback;     // 0x10

        BSContainer::ForEachResult_14004d020 operator()(Attachment_14004d020& arAttachment) const
        {
            if (*pIndex < pSource->uiCount)
            {
                ++*pIndex;
                arAttachment = *pSource->pCurrent++;
            }
            else
            {
                arAttachment = *(*ppFallback)++;
            }
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004d020
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container_14004d020
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        BSContainer::ForEachResult_14004d020 BGSMod_Container_ForEachAttachment(const CopyAttachmentFunctor_14004d020& arFunctor) const;

        void GetChunk(uint32_t auiType, void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                char* pData = static_cast<char*>(data);
                const ChunkHeader_14004d020* pHeader = reinterpret_cast<const ChunkHeader_14004d020*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_14004d020 BGSMod::Container_14004d020::BGSMod_Container_ForEachAttachment(const CopyAttachmentFunctor_14004d020& arFunctor) const
{
    void* pData;
    uint32_t uiCount;
    GetChunk(0, pData, uiCount);
    Attachment_14004d020* pAttachments = static_cast<Attachment_14004d020*>(pData);
    BSContainer::ForEachResult_14004d020 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
        eResult = arFunctor(pAttachments[i]);
    return eResult;
}
}   // namespace f4m_14004d020

// @f4 0x14004d140
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_4067664c7d6828bd6866f8e73cc2b239> >   bgskeyword.h:463
namespace f4m_14004d140 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint16_t);
void AddUnique_f(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void BGSTypedKeywordValueArray_ForEachKeyword(S* self, void** out)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (r)
            AddUnique_f(*out, &r);
    }
}
}   // namespace f4m_14004d140

// @f4 0x14004d1a0
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_d416128daad4ee2229b6c14787f05cf2> >   bgskeyword.h:463
namespace f4m_14004d1a0 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint16_t);
void AddUnique_f(void*, void**);

struct S {
    uint16_t* data;
    uint32_t count;
};

void BGSTypedKeywordValueArray_ForEachKeyword_2(S* self, void** out)
{
    for (uint32_t i = 0; i < self->count; i++) {
        void* r = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (r)
            AddUnique_f(*out, &r);
    }
}
}   // namespace f4m_14004d1a0

// @f4 0x14004d200
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_d8d906d4c0fb5745af880c05e6253efe> >   bgskeyword.h:463
namespace f4m_14004d200 {
struct HandleList_14004d200
{
    uint16_t* keys;              
    uint32_t count;              
    uint32_t unk0c;              
};

struct HandleSet_14004d200
{
    uint8_t unk00[8];                       
    BSTArrayHeapAllocator heap;             
    BSTArrayBase items;                     
};

struct HandleHolder_14004d200
{
    HandleSet_14004d200* set;               
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

void BGSTypedKeywordValueArray_ForEachKeyword_3(HandleList_14004d200* list, HandleHolder_14004d200* holder)
{
    for (uint32_t i = 0; i < list->count; ++i)
    {
        uint64_t handle = BGSKeyword_GetTypedKeywordByIndex(2, list->keys[i]);
        HandleSet_14004d200* set = holder->set;
        uint32_t count = set->items.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const uint64_t*>(set->heap.data)[index] == handle)
                found = index;
        }
        if (found != UINT32_MAX)
        {
            if (count == 1)
            {
                if (set->heap.data)
                    set->items.size = 0;
            }
            else
            {
                set->items.MoveItems(set->heap.data, found, found + 1, count - found - 1, sizeof(uint64_t));
                --set->items.size;
            }
        }
    }
}
}   // namespace f4m_14004d200

// @f4 0x14004d310
// BGSMod::Container::ForEachPropertyMod<<lambda_1586e76944aaf17bbb2946cb4482d236> >   bgsmod_container.h:269
namespace f4m_14004d310 {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSDataBufferHeapAllocator;

template<int N, class Allocator>
class BSTDataBuffer
{
public:
    unsigned char* pBuffer;   // name guessed
    unsigned int uiSize;      // name guessed: blocks before the block headers

    // Name guessed: finds the block of the given type (0 attachments, 1 property mods).
    void GetEntry(unsigned int auiType, void*& arpData, unsigned int& auiCount) const
    {
        if (pBuffer)
        {
            const unsigned int* pHeader = reinterpret_cast<const unsigned int*>(pBuffer + uiSize);
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; i++, pHeader++)
                {
                    unsigned char ucType = reinterpret_cast<const unsigned char*>(pHeader)[3];
                    if (ucType == auiType)
                    {
                        arpData = pBuffer + uiOffset;
                        auiCount = (*pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (ucType == 0xFF)
                        break;
                    uiOffset += *pHeader & 0xFFFFFF;
                }
            }
        }
        arpData = 0;
        auiCount = 0;
    }
};

namespace BGSMod
{
namespace Attachment { struct Instance; }
namespace Property { struct Mod
{
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
}; }

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    struct Data
    {
        Attachment::Instance* AttachmentA;
        Property::Mod* PropertyModA;
        unsigned int uiAttachmentCount;
        unsigned int uiPropertyModCount;
    };

    template<class T> BSContainer::ForEachResult ForEachPropertyMod(const T& arFunctor);
};
}

struct lambda_1586e76944aaf17bbb2946cb4482d236
{
    unsigned int* puiCount;
    BGSMod::Container::Data* pData;
    BGSMod::Property::Mod** ppSource;

    BSContainer::ForEachResult operator()(BGSMod::Property::Mod& arMod) const
    {
        if (*puiCount < pData->uiPropertyModCount)
        {
            ++*puiCount;
            arMod = *pData->PropertyModA++;
        }
        else
        {
            arMod = **ppSource;
            ++*ppSource;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14004d310
template<class T>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const T& arFunctor)
{
    void* pData;
    unsigned int uiCount;
    GetEntry(1, pData, uiCount);
    Property::Mod* pMods = static_cast<Property::Mod*>(pData);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < uiCount; i++)
        eResult = arFunctor(pMods[i]);
    return eResult;
}


template BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod(const lambda_1586e76944aaf17bbb2946cb4482d236&);
}   // namespace f4m_14004d310

// @f4 0x14004d3f0
// BGSMod::Container::ForEachPropertyMod<<lambda_37a9abd6b313e6c16943f10b9a78abc1> >   bgsmod_container.h:269
namespace f4m_14004d3f0 {
class TESForm;

// A 16-byte record of the type-1 section.
struct SectionRecord {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

// Resolves the record's form reference against the owning form.
void Property_Mod_Init(SectionRecord* record, TESForm* owner);

// Fixes up each record against the captured owning form.
struct RecordFixup {
    TESForm*& owner;

    int operator()(SectionRecord& record) const
    {
        Property_Mod_Init(&record, owner);
        return 1;
    }
};

// One entry of the section table: 24-bit byte size, 8-bit type (0xFF ends the table).
struct SectionHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// The records of one section.
struct SectionRange {
    SectionRecord* records;
    uint32_t count;

    SectionRange(SectionRecord* r, uint32_t c) : records(r), count(c) {}
};

// A block of packed sections with a section table at headerOffset.
struct SectionBlock {
    uint8_t* data;
    uint32_t headerOffset;

    SectionRange GetRecords() const
    {
        const uint8_t* base = data;
        if (base) {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + headerOffset);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i) {
                    if (header->type == 1)
                        return SectionRange(reinterpret_cast<SectionRecord*>(data + offset), header->size / sizeof(SectionRecord));
                    if (header->type == 0xff)
                        break;
                    offset += header->size;
                    ++header;
                }
            }
        }
        return SectionRange(0, 0);
    }


    int BGSMod_Container_ForEachPropertyMod_3(RecordFixup& fixup);
};

// Runs the fixup over every record of the type-1 section, stopping when it returns 0.
int SectionBlock::BGSMod_Container_ForEachPropertyMod_3(RecordFixup& fixup)
{
    SectionRange range = GetRecords();
    int result = 1;
    for (uint32_t i = 0; result && i < range.count; ++i)
        result = fixup(range.records[i]);
    return result;
}
}   // namespace f4m_14004d3f0

// @f4 0x14004d4d0
// BGSMod::Container::ForEachPropertyMod<<lambda_95fc2f7a234ff99cddfd8b5052f4ce06> >   bgsmod_container.h:269
namespace f4m_14004d4d0 {
// addr: 0x14004d570
// src: reasoned, PC_PDB_2019 0x14004d570
// BGSMod::Container::ForEachPropertyMod, instantiated for the mod-saving functor


namespace BSContainer
{
    enum ForEachResult_14004d570
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_14004d570
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004d570
        {
        public:
            void Property_Mod_Load(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    class SaveModFunctor_14004d570
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult_14004d570 operator()(const Property::Mod_14004d570& arMod) const
        {
            arMod.Property_Mod_Load(*pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004d570
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer_14004d570<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_14004d570 BGSMod_Container_ForEachPropertyMod_4(const SaveModFunctor_14004d570& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004d570* pHeader = reinterpret_cast<const ChunkHeader_14004d570*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_14004d570 BGSMod::Container::BGSMod_Container_ForEachPropertyMod_4(const SaveModFunctor_14004d570& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_14004d570* pMods = static_cast<const Property::Mod_14004d570*>(pData);
    BSContainer::ForEachResult_14004d570 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_14004d4d0

// @f4 0x14004d570
// BGSMod::Container::ForEachPropertyMod<<lambda_a328e4c7220bf88a2abfb50a8dde031e> >   bgsmod_container.h:312
namespace f4m_14004d570 {
// addr: 0x14004d570
// src: reasoned, PC_PDB_2019 0x14004d570
// BGSMod::Container::ForEachPropertyMod, instantiated for the mod-saving functor


namespace BSContainer
{
    enum ForEachResult_14004d570
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_14004d570
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004d570
        {
        public:
            void Property_Mod_Save(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    class SaveModFunctor_14004d570
    {
    public:
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        BSContainer::ForEachResult_14004d570 operator()(const Property::Mod_14004d570& arMod) const
        {
            arMod.Property_Mod_Save(*pStreamer);
            return BSContainer::kContinue;
        }
    };

    struct ChunkHeader_14004d570
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container : public BSTDataBuffer_14004d570<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_14004d570 BGSMod_Container_ForEachPropertyMod_5(const SaveModFunctor_14004d570& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004d570* pHeader = reinterpret_cast<const ChunkHeader_14004d570*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_14004d570 BGSMod::Container::BGSMod_Container_ForEachPropertyMod_5(const SaveModFunctor_14004d570& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_14004d570* pMods = static_cast<const Property::Mod_14004d570*>(pData);
    BSContainer::ForEachResult_14004d570 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_14004d570

// @f4 0x14004d610
// BGSMod::Container::ForEachPropertyMod<<lambda_bb92ab3f07a1dbfd504ae52a7fa3206d> >   bgsmod_container.h:269
namespace f4m_14004d610 {
// Shared/FormComponents/BGSMod_Container.cpp

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}

class BSDataBufferHeapAllocator
{
};

// a growable byte buffer
template <unsigned int NUM_DESCRIPTORS, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    unsigned char* m_pvBuffer;  // 0x00
    unsigned int   m_uiLength;  // 0x08
};

// walks the property mods of a mod container
class BGSModPropertyModReader
{
public:
    struct Entry
    {
        union
        {
            void*         pForm;    // 0x00
            struct
            {
                unsigned int  uiFormLo;   // 0x00
                unsigned int  uiFormHi;   // 0x04
            };
        };
        unsigned int  uiFlags;  // 0x08
        unsigned int  uiValue;  // 0x0c

        bool IsEmpty() const
        {
            return (uiFlags & 0xE000) == 0 && uiFormLo >= 0xFFFFFFFF && uiFormHi >= 0xFFFFFFFF;
        }
    };

    void Skip()
    {
        m_pEntry += 1;
    }

    Entry* m_pEntry;
};

// copies the next used property mod out of the reader
struct BGSModPropertyModCopyFunctor
{
    void operator()(BGSModPropertyModReader::Entry& arEntry) const
    {
        while (m_pReader->m_pEntry->IsEmpty())
            m_pReader->m_pEntry += 1;

        arEntry = *m_pReader->m_pEntry;
        m_pReader->Skip();
    }

    BGSModPropertyModReader* m_pReader;
};

namespace BGSMod
{
    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    public:
        // four bytes at the end of the buffer: the size of a block and its type
        struct Descriptor
        {
            unsigned int uiSize : 24;
            unsigned int uiType : 8;
        };

        // the descriptor of the property mod block: the number of mods
        struct PropertyModDescriptor
        {
            unsigned int uiUnknown : 4;
            unsigned int uiCount : 20;
            unsigned int uiType : 8;
        };

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(const Functor& arFunctor) const;
    };

    template <class Functor>
    // src: PC_PDB_2019 0x14004d610
    BSContainer::ForEachResult Container::ForEachPropertyMod(const Functor& arFunctor) const
    {
        BGSModPropertyModReader::Entry* pMods = 0;
        unsigned int uiCount = 0;
        bool bFound = false;
        Descriptor* pDescriptor;
        if (m_pvBuffer != 0)
            pDescriptor = (Descriptor*)(m_pvBuffer + m_uiLength);
        else
            pDescriptor = 0;
        if (pDescriptor != 0)
        {
            unsigned int uiOffset = 0;
            for (unsigned int uiIndex = 0; uiIndex < 2; ++uiIndex, ++pDescriptor)
            {
                if (pDescriptor->uiType == 1)
                {
                    pMods = (BGSModPropertyModReader::Entry*)(m_pvBuffer + uiOffset);
                    uiCount = ((PropertyModDescriptor*)pDescriptor)->uiCount;
                    bFound = true;
                    break;
                }
                if (pDescriptor->uiType == 0xFF)
                    break;

                uiOffset += pDescriptor->uiSize;
            }
        }

        if (!bFound)
        {
            pMods = 0;
            uiCount = 0;
        }

        unsigned int uiIndex = 0;
        bool bDone = false;
        while (!bDone)
        {
            if (uiIndex >= uiCount)
            {
                bDone = true;
                break;
            }

            const unsigned int uiElement = uiIndex;
            arFunctor(pMods[uiElement]);
            ++uiIndex;
        }

        return BSContainer::kContinue;
    }

    template BSContainer::ForEachResult Container::ForEachPropertyMod<BGSModPropertyModCopyFunctor>(const BGSModPropertyModCopyFunctor&) const;
}
}   // namespace f4m_14004d610

// @f4 0x14004d750
// TESForm::InitItemTT<BGSMod::Attachment::Mod,TESForm::DefaultFormIDResolver<BGSMod::Attachment::Mod> >   tesform.h:1165
namespace f4m_14004d750 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
};
}
}

union FUN_14004d750_Slot {
    uint32_t formId;
    BGSMod::Attachment::Mod* mod;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

// Resolves a stored form id into a mod form, remapping the id through the owning file's compile index first.
bool TESForm_InitItemTT(FUN_14004d750_Slot* slot, uint32_t* resolvedId, TESForm* owner)
{
    uint32_t formId = slot->formId;
    *resolvedId = formId;
    if (formId && owner) {
        TESForm::AddCompileIndex(*resolvedId, owner->GetFile(-1));
        BGSMod::Attachment::Mod* mod = dynamic_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(*resolvedId));
        slot->mod = mod;
        return mod ? true : false;
    }
    return true;
}
}   // namespace f4m_14004d750

// @f4 0x14004d7e0
// RemoveFirstEqual<BGSKeyword const *,ArrayEqualFunctor<BGSKeyword const *,BGSKeyword const *>,BSScrapArrayAllocator,BGSKeyword const *>   bstarrayalg.h:409
namespace f4m_14004d7e0 {
struct Resource;
struct ArrayAllocator;

void BSTArrayBase_MoveItems(uint32_t* count, Resource** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct ResourceArray
{
    ArrayAllocator* allocator;
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find(Resource* const& resource) const
    {
        int32_t found = -1;
        uint32_t index = 0;
        if (count)
        {
            size_t offset = 0;
            do
            {
                if (found != -1)
                    break;
                const char* bytes = reinterpret_cast<const char*>(entries);
                if (*reinterpret_cast<Resource* const*>(bytes + offset) == resource)
                    found = index;
                ++index;
                offset += sizeof(*entries);
            } while (index < count);
        }
        return found;
    }

    void Erase(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
    }

    bool RemoveFirstEqual_2(Resource* const& resource);
};

bool ResourceArray::RemoveFirstEqual_2(Resource* const& resource)
{
    const int32_t found = Find(resource);
    if (found != -1)
        Erase(found);
    return found != -1;
}
}   // namespace f4m_14004d7e0

// @f4 0x14004d890
// RemoveFirstEqual<BGSKeyword const *,BSScrapArrayAllocator,BGSKeyword const *>   bstarrayalg.h:417
namespace f4m_14004d890 {
// Ordered erase: finds the first element equal to the value, then shifts the
// rest down by one and shrinks the array.
// src: reasoned name (ordered erase by value)

struct PointerList_14004d890 {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

bool RemoveFirstEqual_f(PointerList_14004d890* list, void** value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<void**>(list->allocator.data)[i] == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(void*));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace f4m_14004d890

// @f4 0x14004d960
// BSScrapArray<unsigned int>::BSScrapArray<unsigned int>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14004d960 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 4);
    return storage;
}
}   // namespace f4m_14004d960
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14004d9d0
// BSScrapArray<BSTTuple<BGSKeyword const *,unsigned int> >::BSScrapArray<BSTTuple<BGSKeyword const *,unsigned int> >   bsscraparray.inl:23
namespace f4m_14004d9d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14004d9d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14004d9d0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14004d9d0* Cls14004d9d0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14004d9d0

// @f4 0x14004da00
// BSScrapArray<BGSMod::Attachment::Instance>::BSScrapArray<BGSMod::Attachment::Instance>   bsscraparray.inl:23
namespace f4m_14004da00 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14004da00 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14004da00* BSScrapArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls14004da00* Cls14004da00::BSScrapArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14004da00

// @f4 0x14004da30
// BSTArray<unsigned int,BSScrapArrayAllocator>::BSTArray<unsigned int,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14004da30 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSTArray_ctor(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_14004da30

// @f4 0x14004daa0
// BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14004daa0 {
struct ScrapArrayAllocator
{
    void* heap;
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

ArrayCount* BSTArrayBase_ctor(ArrayCount* size);

struct ScrapArray
{
    ScrapArrayAllocator allocator;
    ArrayCount size;

    ScrapArray* BSTArray_ctor_2();
};

ScrapArray* ScrapArray::BSTArray_ctor_2()
{
    allocator.heap = 0;
    allocator.entries = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&size);
    return this;
}
}   // namespace f4m_14004daa0

// @f4 0x14004dad0
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14004dad0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14004dad0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14004dad0* BSTArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls14004dad0* Cls14004dad0::BSTArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14004dad0

// @f4 0x14004db00
// BSTDataBuffer<2,BSDataBufferHeapAllocator>::BSTDataBuffer<2,BSDataBufferHeapAllocator>   bsdatabuffer.h:97
namespace f4m_14004db00 {
extern "C" void BSTDataBuffer_AllocateBuffer(void*);
struct S { uint64_t f00; uint32_t f08; };
S* BSTDataBuffer_ctor(S* self)
{
    self->f00 = 0;
    self->f08 = 0;
    BSTDataBuffer_AllocateBuffer(self);
    return self;
}
}   // namespace f4m_14004db00

// @f4 0x14004db20
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_14004db20 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14004db20

// @f4 0x14004db80
// SettingT<GameSettingCollection>::SettingT<GameSettingCollection>   setting.h:998
namespace f4m_14004db80 {
extern "C" {
    extern void* DAT_142c4a918[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_InitCollection();
}

struct _14004db80_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _14004db80_Coll* SettingT_pCollection;

struct _14004db80_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _14004db80_Setting(void* a2, uint32_t a3);
};

_14004db80_Setting::_14004db80_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c4a918)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace f4m_14004db80

// @f4 0x14004dca0
// BGSMod::Property::Mod::Mod   bgsmod_property.h:158
namespace f4m_14004dca0 {
struct Obj_14004dca0
{
    char pad00[8];
    uint32_t index : 11;    // 0x08
    uint32_t extra : 5;
    uint32_t high : 16;
    uint16_t word0c;        // 0x0c
};

void Property_Mod_ClearData(Obj_14004dca0* self);

Obj_14004dca0* Property_Mod_ctor(Obj_14004dca0* self, uint32_t value)
{
    self->index = value;
    self->extra = 0;
    self->word0c = 0;
    Property_Mod_ClearData(self);
    return self;
}
}   // namespace f4m_14004dca0

// @f4 0x14004dd10
// BSScrapArray<BSTTuple<BGSKeyword const *,unsigned int> >::~BSScrapArray<BSTTuple<BGSKeyword const *,unsigned int> >
namespace f4m_14004dd10 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSKeywordUintArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14004dd10

// @f4 0x14004dd40
// BSScrapArray<BGSMod::Attachment::Instance>::~BSScrapArray<BGSMod::Attachment::Instance>
namespace f4m_14004dd40 {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_InstanceArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14004dd40

// @f4 0x14004dd70
// BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14004dd70 {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_dtor(S* self)
{
    if (self->field08) {
        BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
    return BSTArrayBase_dtor(&self->field18);
}
}   // namespace f4m_14004dd70

// @f4 0x14004dda0
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::~BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14004dda0 {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_dtor_2(S* self)
{
    if (self->field08) {
        BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
    return BSTArrayBase_dtor(&self->field18);
}
}   // namespace f4m_14004dda0

// @f4 0x14004dde0
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_14004dde0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_14004dde0

// @f4 0x14004dfe0
// TESForm::DefaultFormIDResolver<BGSMod::Attachment::Mod>::operator()   tesform.h:1147
namespace f4m_14004dfe0 {
class TESForm { public: virtual void f() {} };
namespace BGSMod { namespace Attachment { class Mod : public TESForm { public: virtual void g() {} }; } }
extern void* TESForm_GetFormByNumericID(uint32_t);
BGSMod::Attachment::Mod* TESForm_DefaultFormIDResolver_op_call(void* a, uint32_t* p)
{
    TESForm* obj = (TESForm*)TESForm_GetFormByNumericID(*p);
    return dynamic_cast<BGSMod::Attachment::Mod*>(obj);
}
}   // namespace f4m_14004dfe0

// @f4 0x14004e010
// BSTArray<unsigned int,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14004e010 {
class BSScrapArrayAllocator {};
struct Outer { char pad[8]; void* data; uint32_t count; uint32_t f14; BSTArrayBase array; };
uint32_t BSTArray_Add(Outer* self, uint32_t* value)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 4);
    if (idx != 0xFFFFFFFFu) {
        uint32_t* slot = &((uint32_t*)self->data)[idx];
        if (slot) *slot = *value;
    }
    return idx;
}
}   // namespace f4m_14004e010

// @f4 0x14004e070
// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14004e070 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14004e070

// @f4 0x14004e0d0
// BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14004e0d0 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,uint>,BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword*,uint>&) (0x14015f120); the declarations below are named after that copy's types.

// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::BSTArray_Add_3(const BSTTupleBGSKeywordUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(item);
    }
    return index;
}
}   // namespace f4m_14004e0d0

// @f4 0x14004e140
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14004e140 {
// BGSMod::Attachment::Instance
struct BGSMod_Attachment_Instance {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSMod_Attachment_Instance& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSMod_Attachment_InstanceArrayScrap::Add(const BGSMod_Attachment_Instance& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Attachment_Instance));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMod_Attachment_Instance*>(data)[index]) BGSMod_Attachment_Instance(item);
    }
    return index;
}
}   // namespace f4m_14004e140

// @f4 0x14004e1b0
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_14004e1b0 {
extern "C" void* BSTObjectArena_Reserve(void*);
struct S { char pad[0x38]; uint32_t field38; };
uint32_t BSTObjectArena_Add(S* self, uint64_t* value)
{
    uint64_t* p = (uint64_t*)BSTObjectArena_Reserve(self);
    if (p) { p[0] = value[0]; p[1] = value[1]; }
    return self->field38 - 1;
}
}   // namespace f4m_14004e1b0

// @f4 0x14004e1f0
// BSTArray<unsigned int,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14004e1f0 {
class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(uint) */);
}
}   // namespace f4m_14004e1f0

// @f4 0x14004e230
// BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14004e230 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace f4m_14004e230

// @f4 0x14004e270
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14004e270 {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Attachment_InstanceArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSMod::Attachment::Instance) */);
}
}   // namespace f4m_14004e270

// @f4 0x14004e320
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14004e320 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14004e320

// @f4 0x14004e390
// BSTArray<BSTTuple<BGSKeyword const *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14004e390 {
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct S { char pad[8]; void* field08; char pad10[8]; uint32_t field18; };
void BSTArray_Clear(S* self, uint8_t flag)
{
    if (self->field08) {
        if (flag)
            BSScrapArrayAllocator_Deallocate(self);
        self->field18 = 0;
    }
}
}   // namespace f4m_14004e390

// @f4 0x14004e3c0
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14004e3c0 {
extern "C" void BSScrapArrayAllocator_Deallocate(void* a);

void BSTArray_Clear_2(char* self, bool b)
{
    if (*(void**)(self + 8)) {
        if (b)
            BSScrapArrayAllocator_Deallocate(self);
        *(uint32_t*)(self + 0x18) = 0;
    }
}
}   // namespace f4m_14004e3c0

// @f4 0x14004e3f0
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14004e3f0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_14004e3f0

// @f4 0x14004e540
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14004e540 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BGSMod::Attachment::Instance (16 bytes, read from the page size).  src: reasoned
struct BGSMod_Attachment_InstanceItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSMod_Attachment_InstanceItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSMod_Attachment_InstanceItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_14004e540

// @f4 0x14004e630
// BSTDataBuffer<2,BSDataBufferHeapAllocator>::FreeBuffer   bsdatabuffer.h:267
namespace f4m_14004e630 {
struct Object
{
    void* allocation;
    uint32_t size;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BSTDataBuffer_FreeBuffer(Object* object)
{
    void* allocation = object->allocation;
    if (allocation != NULL)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(allocation, false);
    }
    object->allocation = NULL;
    object->size = 0;
}
}   // namespace f4m_14004e630

// @f4 0x14004e6a0
// BGSMod::Container::GetData   bgsmod_container.h:190
namespace f4m_14004e6a0 {
// addr: 0x14004e6a0
// src: PC_PDB_2019 0x14004e6a0
// src: public symbol name BGSMod::Container::GetData, PC_PDB_2019 0x14004e6a0

struct SectionHeader_14004e6a0
{
    uint8_t bytes[4];

    uint32_t Word() const { return *(const uint32_t*)this; }
    uint32_t Size() const { return Word() & 0xFFFFFF; }
    uint32_t Count() const { return (Word() >> 4) & 0xFFFFF; }
    uint8_t Type() const { return bytes[3]; }
};

struct Data_14004e6a0
{
    void* AttachmentA;              // 0x00
    void* PropertyModA;             // 0x08
    uint32_t uiAttachmentCount;     // 0x10
    uint32_t uiPropertyModCount;    // 0x14
};

struct Container_14004e6a0
{
    uint8_t* pData;                 // 0x00
    uint32_t uiHeaderOffset;        // 0x08

    void* FindSection(uint8_t type, uint32_t& count) const
    {
        void* result;
        uint8_t* base = pData;
        if (base)
        {
            const SectionHeader_14004e6a0* hdr = (const SectionHeader_14004e6a0*)(base + uiHeaderOffset);
            if (hdr)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i, ++hdr)
                {
                    uint8_t t = hdr->Type();
                    if (t == type)
                    {
                        result = base + offset;
                        count = hdr->Count();
                        goto done;
                    }
                    if (t == 0xFF)
                        break;
                    offset += hdr->Size();
                }
            }
        }
        result = 0;
        count = 0;
    done:
        return result;
    }

    Data_14004e6a0& BGSMod_Container_GetData(Data_14004e6a0& arDest) const;
};

Data_14004e6a0& Container_14004e6a0::BGSMod_Container_GetData(Data_14004e6a0& arDest) const
{
    arDest.AttachmentA = FindSection(0, arDest.uiAttachmentCount);
    arDest.PropertyModA = FindSection(1, arDest.uiPropertyModCount);
    return arDest;
}
}   // namespace f4m_14004e6a0

// @f4 0x14004e770
// BGSMod::Attachment::Mod::GetData   bgsmod_object.h:258
namespace f4m_14004e770 {
uint64_t BGSMod_Container_GetData(uint64_t);

uint64_t Attachment_Mod_GetData(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xc6);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1b) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3e);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1c) = ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) >> 1) & 1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3a);
    *reinterpret_cast<uint8_t*>(arg2 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3b);
    *reinterpret_cast<uint8_t*>(arg2 + 0x19) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3c);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1a) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    BGSMod_Container_GetData((arg1 + 0x88));
    return arg2;
}
}   // namespace f4m_14004e770

// @f4 0x14004e7f0
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14004e7f0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_14004e7f0

// @f4 0x14004e8d0
// BSTArray<BGSMod::Attachment::Instance,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_14004e8d0 {
struct ArrayStorage
{
    void* allocator;
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

void BSTArrayBase_MoveItems(uint32_t* size, void* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

void BSTArray_Remove(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        BSTArrayBase_MoveItems(&array->size, array->entries, first, first + count,
                      array->size - first - count, 16);
        array->size -= count;
    }
}
}   // namespace f4m_14004e8d0

// @f4 0x14004e940
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14004e940 {
struct QueueRecord
{
    uint64_t firstWord;
    uint64_t secondWord;
};

struct QueueNode
{
    QueueRecord records[32];
    QueueNode* next;
};

struct NodeQueue
{
    void* allocator;
    QueueNode* front;
    QueueNode** tailLink;
    QueueNode* last;
    QueueNode* freeList;
    QueueRecord* writePosition;
    QueueRecord* readPosition;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue);

void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool releaseNode)
{
    QueueNode*& front = queue->front;
    const unsigned shouldRelease = releaseNode;
    QueueNode* node = front;
    QueueNode* next = node->next;
    if (node == queue->last)
    {
        queue->tailLink = &front;
        queue->writePosition = 0;
        queue->readPosition = 0;
        queue->last = 0;
    }
    else
    {
        queue->readPosition = reinterpret_cast<QueueRecord*>(next);
    }

    if (static_cast<uint8_t>(shouldRelease))
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue);
        front = next;
    }
    else
    {
        node->next = queue->freeList;
        QueueNode* recycled = front;
        front = next;
        queue->freeList = recycled;
    }
}
}   // namespace f4m_14004e940

// @f4 0x14004e9c0
// BSTObjectArena<BGSMod::Attachment::Instance,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14004e9c0 {
struct Pool_14004e9c0;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_14004e9c0* pool, unsigned int size);

struct Block_14004e9c0
{
    unsigned char data[0x200];
    Block_14004e9c0* next;
};

struct Pool_14004e9c0
{
    unsigned char header[0x10];
    Block_14004e9c0** tail;
    Block_14004e9c0* current;
    Block_14004e9c0* recycled;
    unsigned char* cursor;
    Block_14004e9c0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_14004e9c0(Pool_14004e9c0* pool)
{
    Block_14004e9c0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x200)
    {
        Block_14004e9c0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_14004e9c0*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x208);
        }
        if (fresh != 0)
        {
            Block_14004e9c0** link = &fresh->next;
            *link = 0;
            Block_14004e9c0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x10;
    return result;
}
}   // namespace f4m_14004e9c0

// @f4 0x14004ea50
// BSTDataBuffer<2,BSDataBufferHeapAllocator>::SetSize   bsdatabuffer.h:128
namespace f4m_14004ea50 {
extern "C" void BSTDataBuffer_AllocateBuffer(void* a);

bool BSTDataBuffer_SetSize(uint32_t* self)
{
    bool empty = (*(uint32_t*)((char*)self + 8) == 0);
    if (empty)
        BSTDataBuffer_AllocateBuffer(self);
    return empty;
}
}   // namespace f4m_14004ea50

// @f4 0x14004eaa0
// BSTDataBuffer<2,BSDataBufferHeapAllocator>::_AllocateBlock   bsdatabuffer.h:369
namespace f4m_14004eaa0 {
class BSDataBufferHeapAllocator;

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
    struct Block {
        unsigned int size : 24;
        unsigned int id : 8;
    };

    enum { unused = 0xff };

    char* pBuffer;
    unsigned int uiSize;

    Block* Blocks() const
    {
        return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0;
    }

    Block* FindBlock(unsigned char id, unsigned int& offset) const
    {
        Block* block = Blocks();
        if (block) {
            unsigned int size = 0;
            for (unsigned int i = 0; i < BlockCount; ++i, ++block) {
                if (block->id == id) {
                    offset = size;
                    return block;
                }
                if (block->id == unused)
                    break;
                size += block->size;
            }
        }
        offset = 0;
        return 0;
    }

    char* _AllocateBlock(unsigned char aucID, unsigned int auiSize);
};

// src: PC_PDB_2019 0x14004eaa0
template <>
char* BSTDataBuffer<2, BSDataBufferHeapAllocator>::_AllocateBlock(unsigned char aucID, unsigned int auiSize)
{
    unsigned int offset;
    // The existing-ID lookup does not prevent allocation in the release build.
    FindBlock(aucID, offset);
    Block* block = FindBlock(unused, offset);
    char* result = 0;
    if (block) {
        result = pBuffer + offset;
        if (result + auiSize <= reinterpret_cast<char*>(Blocks())) {
            block->size = auiSize;
            block->id = aucID;
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14004eaa0

// @f4 0x14004eb70
// BSTDataBuffer<2,BSDataBufferHeapAllocator>::_AllocateBuffer   bsdatabuffer.h:306
namespace f4m_14004eb70 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

struct Buffer_14004eb70
{
    uint32_t* data;   
    uint32_t count;   
};

void BSTDataBuffer_AllocateBuffer(Buffer_14004eb70* buffer, uint32_t count)
{
    if (count == 0)
        return;

    buffer->count = count;

    uint32_t size = count + 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    uint32_t* data = (uint32_t*)MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
    buffer->data = data;

    uint32_t* end;
    if (data)
        end = (uint32_t*)((uint8_t*)data + buffer->count);
    else
        end = 0;

    if (end)
        *end = 0xff000000;

    uint32_t* tail = end + 1;
    if (tail)
        *tail = 0xff000000;
}
}   // namespace f4m_14004eb70

// @f4 0x1429a27f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2800 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2800

// @f4 0x1429a2800
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2810 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2810

// @f4 0x1429a2810
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a2820 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a2820

// @f4 0x1429a2820
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2830 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2830

// @f4 0x1429a2830
// `anonymous namespace'::`dynamic initializer for 'iLootJoyEpicCollectionLevelsAllowedBelow''   bgsmod_container.cpp:37
namespace f4m_1429a2840 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436ce0f8[];
void SettingT_InitCollection();
void destroy_iLootJoyEpicCollectionLevelsAllowedBelow();
int atexit_f(void (*callback)());

// src: string iLootJoyEpicCollectionLevelsAllowedBelow; registers the game setting and its exit handler.
int RegisterILootJoyEpicCollectionLevelsAllowedBelow() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436ce0f8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iLootJoyEpicCollectionLevelsAllowedBelow);
}
}   // namespace f4m_1429a2840

// @f4 0x142b527b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b527c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b527c0

// @f4 0x142b527c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b527d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b527d0

// @f4 0x142b527d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b527e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b527e0

// @f4 0x142b527e0
// `anonymous namespace'::`dynamic atexit destructor for 'iLootJoyEpicCollectionLevelsAllowedBelow''
namespace f4m_142b527f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iLootJoyEpicCollectionLevelsAllowedBelow".
extern SettingT<GameSettingCollection> DAT_1436ce0f8;

// Exit-time destructor of the game setting "iLootJoyEpicCollectionLevelsAllowedBelow".  src: STRING "iLootJoyEpicCollectionLevelsAllowedBelow" (the setting's key)
void DestroyGameSetting_iLootJoyEpicCollectionLevelsAllowedBelow()
{
    DAT_1436ce0f8.~SettingT();
}
}   // namespace f4m_142b527f0

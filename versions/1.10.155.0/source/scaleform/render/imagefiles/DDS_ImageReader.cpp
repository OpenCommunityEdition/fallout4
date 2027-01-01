#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1424204d0
// Scaleform::Render::FileHeaderReader<4>::FileHeaderReader<4>   render_imagefileutil.h:142
namespace f4m_1424204e0 {
// Render_FileHeaderReader_ctor: initialises the object through the shared initialiser, handing it the
// member at +8 and the kind 4.

struct SharedInitTarget
{
    SharedInitTarget* Render_FileHeaderReader_ctor(void* a_arg1, void* a_arg2, void* a_arg3);
    void Render_FileHeaderReaderImpl_ctor(void* a_arg1, void* a_arg2, void* a_arg3, void* a_member, unsigned char a_kind);

    void* unk00;
    void* member;
};

SharedInitTarget* SharedInitTarget::Render_FileHeaderReader_ctor(void* a_arg1, void* a_arg2, void* a_arg3)
{
    Render_FileHeaderReaderImpl_ctor(a_arg1, a_arg2, a_arg3, &member, 4);
    return this;
}
}   // namespace f4m_1424204e0

// @f4 0x142420540
// Scaleform::Render::DDS::DDSFileImageSource::DDSFileImageSource   dds_imagereader.cpp:163
namespace f4m_142420550 {
extern uint8_t DAT_142f1a8f0;

struct PackedQword_142420550 {
    uint8_t storage[8];  
    PackedQword_142420550& operator=(uint64_t value) {
        *reinterpret_cast<uint64_t*>(storage) = value;
        return *this;
    }
};

struct State_142420550 {
    void* vtable;                       
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint8_t flag38;                     
    uint8_t unk39;                      
    uint8_t unk3a;                      
    uint8_t unk3b;                      
    PackedQword_142420550 field3c;      
    PackedQword_142420550 field44;      
    PackedQword_142420550 field4c;      
    PackedQword_142420550 field54;      
    PackedQword_142420550 field5c;      
    uint8_t field64;                    
    uint8_t field65;                    
    uint8_t field66;                    
    uint8_t field67;                    
    uint8_t field68;                    
    uint8_t unk69;                      
    uint8_t unk6a;                      
    uint8_t unk6b;                      
    uint8_t field6c;                    
};

void Render_FileImageSource_ctor(State_142420550* object, void* arg1, void* arg2, uint32_t arg3);

State_142420550* DDS_DDSFileImageSource_ctor(State_142420550* object, void* arg1, void* arg2)
{
    Render_FileImageSource_ctor(object, arg1, arg2, 0);
    object->flag38 = 0;
    object->vtable = &DAT_142f1a8f0;
    object->field4c = 1;
    object->field3c = 0;
    object->field44 = 0;
    object->field5c = 0;
    object->field54 = 0;
    uint8_t value = object->field68;
    object->field64 = 0;
    object->field67 = value;
    object->field66 = value;
    object->field65 = value;
    (&object->field6c)[0] = 0;
    return object;
}
}   // namespace f4m_142420550

// @f4 0x142420640
// Scaleform::Render::ImageFileReader_Mixin<Scaleform::Render::DDS::FileReader,Scaleform::Render::ImageFileReader>::`scalar deleting destructor'
namespace f4m_142420650 {
void op_delete(void *object);

extern void *DAT_142f1a740;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_ImageFileReader_Mixin_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f1a740;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142420650

// @f4 0x142420670
// Scaleform::Render::DDS::DDSFileImageSource::`scalar deleting destructor'
namespace f4m_142420680 {
extern "C" void Render_FileImageSource_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* DAT_142f1a8f0;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* DDS_DDSFileImageSource_scalar_deleting_destructor(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142f1a8f0;
    Render_FileImageSource_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_142420680

// @f4 0x1424206c0
// Scaleform::Render::DDS::FileReader::`scalar deleting destructor'
namespace f4m_1424206d0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** DDS_FileReader_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424206d0

// @f4 0x142420740
// Scaleform::Render::DDS::DDSDescr::CalcShifts   dds_imagereader.cpp:121
namespace f4m_142420750 {
struct BitWidths_142420750 {
    uint32_t unk00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint8_t unk14;
    uint8_t width15;
    uint8_t width16;
    uint8_t width17;
    uint8_t width18;
};

static inline uint32_t bit_width_142420750(uint32_t value)
{
    uint32_t shift = 0;
    if (value != 0)
    {
        if ((value & 0xffffff) == 0)
        {
            value >>= 24;
            shift = 24;
        }
        else if ((value & 0xffff) == 0)
        {
            value >>= 16;
            shift = 16;
        }
        else if ((value & 0xff) == 0)
        {
            value >>= 8;
            shift = 8;
        }
        while ((value & 1) == 0)
        {
            value >>= 1;
            ++shift;
        }
    }
    return shift;
}

void DDS_DDSDescr_CalcShifts(BitWidths_142420750* self)
{
    self->width15 = (uint8_t)bit_width_142420750(self->field04);
    self->width16 = (uint8_t)bit_width_142420750(self->field08);
    self->width17 = (uint8_t)bit_width_142420750(self->field0c);
    self->width18 = (uint8_t)bit_width_142420750(self->field10);
}
}   // namespace f4m_142420750

// @f4 0x142420ad0
// Scaleform::Render::DDS::FileReader::GetFormat   dds_imagefile.h:33
namespace f4m_142420ae0 {
// Returns the fixed value 0x3; what the value means is not known yet.
int DDS_FileReader_GetFormat()
{
    return 0x3;
}
}   // namespace f4m_142420ae0

// @f4 0x142420ae0
// Scaleform::Render::DDS::DDSFileImageSource::GetMipmapCount   dds_imagereader.cpp:168
namespace f4m_142420af0 {
struct Record_142420af0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};
int DDS_DDSFileImageSource_GetMipmapCount(const Record_142420af0* record)
{
    return record->unk4c;
}
}   // namespace f4m_142420af0

// @f4 0x142420af0
// Scaleform::Render::DDS::Image_ParseDDSHeader   dds_imagereader.cpp:183
namespace f4m_142420b00 {
namespace Scaleform { namespace Render { namespace DDS {

struct ImageInfo {
    unsigned width;
    unsigned height;
    unsigned pitch;
    unsigned format;
    unsigned mipCount;
    unsigned bitCount;
    unsigned maskR;
    unsigned maskG;
    unsigned maskB;
    unsigned maskA;
    bool hasAlphaMask;
};

// src: PC_PDB_2019 0x142420b00
bool Image_ParseDDSHeader(ImageInfo* pinfo, const unsigned* buf, const void** pdata)
{
    const unsigned* cur = buf;
    unsigned flags = *buf++;
    unsigned height = *buf++;
    if (flags & 2)
        pinfo->height = height;
    unsigned width = *buf++;
    if (flags & 4)
        pinfo->width = width;
    unsigned pitch = *buf++;
    unsigned hasPitch = flags & 8;
    if (hasPitch)
        pinfo->pitch = pitch;
    else if (flags & 0x80000)
        pinfo->pitch = (pitch / pinfo->height) * 4;
    cur += 5;
    unsigned mips = *cur++;
    if (flags & 0x20000)
        pinfo->mipCount = mips;
    if (flags & 0x1000) {
        cur += 11;
        unsigned pfSize = *cur++;
        if (pfSize != 32)
            return false;
        unsigned pfFlags = *cur++;
        unsigned fourCC = *cur++;
        if (pfFlags & 4) {
            if (fourCC == 0x35545844)
                pinfo->format = 0x34;
            else if (fourCC == 0x33545844)
                pinfo->format = 0x33;
            else if (fourCC == 0x31545844)
                pinfo->format = 0x32;
            else if ((fourCC - 0x32545844 & 0xFDFFFFFF) == 0)
                return false;
            else if (fourCC == 0x30315844)
                pinfo->format = 0x35;
            else
                return false;
            cur += 5;
        } else if ((pfFlags & 0x40) || (pfFlags & 2)) {
            unsigned bits = *cur++;
            pinfo->bitCount = bits;
            switch (bits) {
            case 8:
                if (!(pfFlags & 2))
                    return false;
                pinfo->format = 9;
                break;
            case 24:
                pinfo->format = 3;
                break;
            case 32:
                pinfo->format = 1;
                break;
            default:
                return false;
            }
            if (!hasPitch)
                pinfo->pitch = (bits >> 3) * pinfo->width;
            pinfo->maskR = *cur++;
            pinfo->maskG = *cur++;
            pinfo->maskB = *cur++;
            unsigned a = *cur++;
            if (pfFlags & 1) {
                pinfo->maskA = a;
                pinfo->hasAlphaMask = true;
            }
        }
        if (pinfo->format == 0)
            return false;
    } else {
        cur += 19;
    }
    if (pdata)
        *pdata = cur + 5;
    return true;
}

}}}
}   // namespace f4m_142420b00

// @f4 0x142420d10
// Scaleform::Render::DDS::ProcessUDDSData   dds_imagereader.cpp:328
namespace f4m_142420d20 {
struct Shifts_142420d20 {
    uint8_t unk00[0x14];
    uint8_t hasAlpha;
    uint8_t s15;
    uint8_t s16;
    uint8_t s17;
    uint8_t s18;
};

bool Render_DDS_ProcessUDDSData(uint8_t* buf, size_t size, uint32_t mode, const Shifts_142420d20* sh) {
    if (mode == 3) {
        for (uint32_t i = 0; (size_t)i < size; i += 3) {
            uint32_t v = ((uint32_t)buf[i + 2] << 16) | ((uint32_t)buf[i + 1] << 8) | buf[i];
            buf[i + 2] = (uint8_t)(v >> sh->s17);
            buf[i + 1] = (uint8_t)(v >> sh->s16);
            buf[i] = (uint8_t)(v >> sh->s15);
        }
    } else if (mode == 1) {
        for (uint32_t i = 0; (size_t)i < size; i += 4) {
            uint32_t v = ((uint32_t)buf[i + 3] << 24) | ((uint32_t)buf[i + 2] << 16) | ((uint32_t)buf[i + 1] << 8) | buf[i];
            buf[i + 2] = (uint8_t)(v >> sh->s17);
            buf[i + 1] = (uint8_t)(v >> sh->s16);
            buf[i] = (uint8_t)(v >> sh->s15);
            if (sh->hasAlpha) {
                buf[i + 3] = (uint8_t)(v >> sh->s18);
            } else {
                buf[i + 3] = 0xFF;
            }
        }
    }
    return true;
}
}   // namespace f4m_142420d20

// @f4 0x142420f80
// Scaleform::Render::DDS::FileReader::ReadImageSource   dds_imagereader.cpp:446
namespace f4m_142420f90 {
namespace Scaleform
{

class MemoryHeap
{
public:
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
    virtual void* Alloc(size_t size, const void* info); // +0x50
};

class File
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool IsValid(); // +0x10
};

namespace Render
{

enum ImageFormat
{
    Image_None = 0
};

class TextureManager;
class ImageUpdateSync;

struct ImageCreateArgs
{
    unsigned int Use;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    ImageFormat Format;
};

class ImageSource
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release(); // +0x10
};

namespace DDS
{

class DDSFileImageSource : public ImageSource
{
public:
    bool ReadHeader();
};

class FileReader
{
public:
    virtual ImageSource* ReadImageSource(File* file, ImageCreateArgs const& args) const;
};

} // namespace DDS
} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform::Render::DDS::DDSFileImageSource* DDS_DDSFileImageSource_ctor(
    void* mem,
    Scaleform::File* file,
    Scaleform::Render::ImageFormat format);

// src: PC_PDB_2019 0x142420f90
Scaleform::Render::ImageSource* Scaleform::Render::DDS::FileReader::ReadImageSource(
    Scaleform::File* file,
    Scaleform::Render::ImageCreateArgs const& args) const
{
    if (!file || !file->IsValid())
    {
        return 0;
    }

    void* mem = Scaleform_Memory_pGlobalHeap->Alloc(0x70, 0);
    DDSFileImageSource* source = mem ? DDS_DDSFileImageSource_ctor(mem, file, args.Format) : 0;
    if (source && !source->ReadHeader())
    {
        source->Release();
        return 0;
    }
    return source;
}
}   // namespace f4m_142420f90

// @f4 0x142b37e00
// `dynamic initializer for 'Scaleform::Render::DDS::FileReader::Instance''   dds_imagereader.cpp:461
namespace f4m_142b37e10 {
void destroy_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance()
{
    atexit_f(destroy_Instance);
}
}   // namespace f4m_142b37e10

// @f4 0x142c01b90
// `dynamic atexit destructor for 'Scaleform::Render::DDS::FileReader::Instance''
namespace f4m_142c01ba0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* DDS_FileReader_Instance;

void destroy_Instance()
{
    DDS_FileReader_Instance = &DAT_142f1a740;
}
}   // namespace f4m_142c01ba0

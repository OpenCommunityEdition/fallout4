#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141941150
// hkIArchive::hkIArchive   hkiarchive.cpp:21
namespace f4m_141941160 {
class hkStreamReader : public hkReferencedObject {
};

class hkFileSystem : public hkReferencedObject {
public:
    virtual hkRefNew<hkStreamReader> openReader(const char* name, int mode = 1);
};

extern hkFileSystem* hkSingleton_s_instance;

class hkIArchive : public hkReferencedObject {
public:
    hkIArchive(const char* filename, hkBool bs);
    virtual ~hkIArchive();

    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x141941160
hkIArchive::hkIArchive(const char* filename, hkBool bs) : m_byteSwap(bs)
{
    m_streamReader = hkSingleton_s_instance->openReader(filename);
}
}   // namespace f4m_141941160

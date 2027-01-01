#pragma once
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicstypes.h"

class BSTArrayHeapAllocator;
class NiPoint2;
namespace BSGraphics { class Texture; }

class BSTextureAtlas {
public:
    struct Entry {
        Entry();
        BSGraphics::Texture * Texture;  // 0x0
        unsigned int uiDim;  // 0x8
        char Filename[260];  // 0xc
    };
    struct Slot {
        Slot(unsigned int, unsigned int, unsigned int);
        unsigned int x;  // 0x0
        unsigned int y;  // 0x4
        unsigned int uiDim;  // 0x8
        BSGraphics::Texture * Texture;  // 0x10
    };
    BSTextureAtlas(unsigned int, unsigned int);
    ~BSTextureAtlas();
    bool AddTexture(const char *, BSGraphics::TextureFileFormat);
    bool AddTexture(BSGraphics::Texture *);
    bool Build(const char *, BSGraphics::TextureFileFormat);
    bool RemapTextureCoordinate(const char *, NiPoint2 &);
    bool RemapTextureCoordinate(BSGraphics::Texture *, NiPoint2 &);
    void OutputStats();
    bool ContainsTexture(BSGraphics::Texture *);
    bool ContainsTexture(const char *);
private:
    BSTextureAtlas::Entry * FindEntryByFilename(const char *);
    BSTextureAtlas::Entry * FindEntryByTexture(BSGraphics::Texture *);
    bool PlaceEntryInSlot(const BSTextureAtlas::Entry &);
    void CreateTexture(const char *, BSGraphics::TextureFileFormat);
    unsigned int uiMaxDimX;  // 0x0
    unsigned int uiMaxDimY;  // 0x4
    unsigned int LongDim;  // 0x8
    unsigned int ShortDim;  // 0xc
    BSTArray<BSTextureAtlas::Entry, BSTArrayHeapAllocator> Entries;  // 0x10
    BSTArray<BSTextureAtlas::Slot, BSTArrayHeapAllocator> EmptySlots;  // 0x28
    BSTArray<BSTextureAtlas::Slot, BSTArrayHeapAllocator> FilledSlots;  // 0x40
};

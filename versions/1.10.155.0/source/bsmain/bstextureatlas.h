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
        BSGraphics::Texture *Texture;
        unsigned int uiDim;
        char Filename[260];
    };
    struct Slot {
        Slot(unsigned int, unsigned int, unsigned int);
        unsigned int x;
        unsigned int y;
        unsigned int uiDim;
        BSGraphics::Texture *Texture;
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
    BSTextureAtlas::Entry *FindEntryByFilename(const char *);
    BSTextureAtlas::Entry *FindEntryByTexture(BSGraphics::Texture *);
    bool PlaceEntryInSlot(const BSTextureAtlas::Entry &);
    void CreateTexture(const char *, BSGraphics::TextureFileFormat);
    unsigned int uiMaxDimX;
    unsigned int uiMaxDimY;
    unsigned int LongDim;
    unsigned int ShortDim;
    BSTArray<BSTextureAtlas::Entry, BSTArrayHeapAllocator> Entries;
    BSTArray<BSTextureAtlas::Slot, BSTArrayHeapAllocator> EmptySlots;
    BSTArray<BSTextureAtlas::Slot, BSTArrayHeapAllocator> FilledSlots;
};

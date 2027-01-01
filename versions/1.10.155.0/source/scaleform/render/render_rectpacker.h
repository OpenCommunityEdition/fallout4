#pragma once
#include "scaleform/kernel/sf_arraypaged.h"

namespace Scaleform {

namespace Render {

class RectPacker {
public:
    struct RectType {
        unsigned int x;  // 0x0
        unsigned int y;  // 0x4
        unsigned int Id;  // 0x8
    };
    struct PackType {
        unsigned int StartRect;  // 0x0
        unsigned int NumRects;  // 0x4
    };
    struct NodeType {
        unsigned int x;  // 0x0
        unsigned int y;  // 0x4
        unsigned int Width;  // 0x8
        unsigned int Height;  // 0xc
        unsigned int Id;  // 0x10
        unsigned int Node1;  // 0x14
        unsigned int Node2;  // 0x18
    };
    RectPacker();
    unsigned __int64 GetNumBytes() const;
    void SetWidth(unsigned int auiValue) { Width = auiValue; }
    void SetHeight(unsigned int auiValue) { Height = auiValue; }
    unsigned int GetWidth() const;
    unsigned int GetHeight() const;
    void Clear();
    void ClearAndRelease();
    void AddRect(unsigned int, unsigned int, unsigned int);
    void Pack();
    unsigned __int64 GetNumPacks() const { return Packs.GetSize(); }
    const Scaleform::Render::RectPacker::PackType & GetPack(unsigned __int64) const;
    const Scaleform::Render::RectPacker::RectType & GetRect(const Scaleform::Render::RectPacker::PackType &, unsigned int) const;
    unsigned __int64 GetNumFailed() const;
    unsigned int GetFailed(unsigned __int64) const;
private:
    static bool cmpRects(const Scaleform::Render::RectPacker::RectType &arRectType, const Scaleform::Render::RectPacker::RectType &arRectType2) {
        if (arRectType2.y != arRectType.y)
            return arRectType2.y < arRectType.y;
        return arRectType2.x < arRectType.x;
    }
    void packRects(unsigned int, unsigned int);
    void splitSpace(unsigned int, const Scaleform::Render::RectPacker::RectType &);
    void emitPacked();
    unsigned int Width;  // 0x0
    unsigned int Height;  // 0x4
    unsigned int NumPacked;  // 0x8
    unsigned int MinWidth;  // 0xc
    unsigned int MinHeight;  // 0x10
    Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::RectType, 8, 64, 2> SrcRects;  // 0x18
    Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::RectType, 8, 64, 2> PackedRects;  // 0x40
    Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::PackType, 4, 16, 2> Packs;  // 0x68
    Scaleform::ArrayPagedLH_POD<Scaleform::Render::RectPacker::NodeType, 8, 64, 2> PackTree;  // 0x90
    Scaleform::ArrayPagedLH_POD<unsigned int, 6, 64, 2> Failed;  // 0xb8
};

}  // namespace Render

}  // namespace Scaleform

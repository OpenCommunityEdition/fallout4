#pragma once

class HeapBlockFreeHead;

namespace `anonymous-namespace' {

struct LeftRight {
    typedef `anonymous-namespace'::RightLeft Flipped;
    static HeapBlockFreeHead * QThisSide(HeapBlockFreeHead *);
    static HeapBlockFreeHead * QOtherSide(HeapBlockFreeHead *);
    static void SetThisSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
    static void SetOtherSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
};

struct RightLeft {
    typedef `anonymous-namespace'::LeftRight Flipped;
    static HeapBlockFreeHead * QThisSide(HeapBlockFreeHead *);
    static HeapBlockFreeHead * QOtherSide(HeapBlockFreeHead *);
    static void SetThisSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
    static void SetOtherSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
};

}  // namespace `anonymous-namespace'

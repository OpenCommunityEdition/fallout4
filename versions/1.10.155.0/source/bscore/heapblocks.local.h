#pragma once

class HeapBlockFreeHead;

namespace {

struct RightLeft;

struct LeftRight {
    typedef RightLeft Flipped;
    static HeapBlockFreeHead * QThisSide(HeapBlockFreeHead *);
    static HeapBlockFreeHead * QOtherSide(HeapBlockFreeHead *);
    static void SetThisSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
    static void SetOtherSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
};

struct RightLeft {
    typedef LeftRight Flipped;
    static HeapBlockFreeHead * QThisSide(HeapBlockFreeHead *);
    static HeapBlockFreeHead * QOtherSide(HeapBlockFreeHead *);
    static void SetThisSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
    static void SetOtherSide(HeapBlockFreeHead *, HeapBlockFreeHead *);
};

}  // namespace

#pragma once

class GridArray {
public:
    virtual ~GridArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);
    virtual void Shift(int aiCols, int aiRows);
    virtual void Detach(unsigned int, unsigned int) = 0;
    virtual void ClearItem(unsigned int, unsigned int) = 0;
    virtual void MoveItem(unsigned int, unsigned int, unsigned int, unsigned int) = 0;
    virtual void SwapItem(unsigned int, unsigned int, unsigned int, unsigned int) = 0;
    GridArray();
    int CenterX() const { return iCenterX; }
    int CenterY() const { return iCenterY; }
    unsigned int GetDimension() const { return iDimension; }
    void SetDimension(unsigned int aiVal) { iDimension = aiVal; }
    void Init();
protected:
    int iCenterX;  // 0x8
    int iCenterY;  // 0xc
    unsigned int iDimension;  // 0x10
};

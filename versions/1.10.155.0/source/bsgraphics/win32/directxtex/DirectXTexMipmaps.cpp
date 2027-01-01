
namespace DirectX {

bool _CalculateMipLevels(unsigned __int64 width, unsigned __int64 height, unsigned __int64 &mipLevels) {
    unsigned __int64 count = 1;
    if (mipLevels > 1) {
        while (height > 1 || width > 1) {
            if (height > 1)
                height >>= 1;
            if (width > 1)
                width >>= 1;
            ++count;
        }
        if (mipLevels > count)
            return false;
    } else {
        if (!mipLevels) {
            while (height > 1 || width > 1) {
                if (height > 1)
                    height >>= 1;
                if (width > 1)
                    width >>= 1;
                ++count;
            }
        }
        mipLevels = count;
    }
    return true;
}

}  // namespace DirectX

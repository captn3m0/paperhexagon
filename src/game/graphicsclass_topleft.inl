// HUD text-position setters. Each positions cached-text element `idx` of the
// texts member array. When the 3D/screen-transform flag (+0x40) is set the
// coordinate is mapped through the scale/offset transform (sx,sy / ox,oy);
// otherwise it is used raw. ofTexture::draw is virtual and the calls go
// through the array element (GCC 4.7 keeps the vtable dispatch).

void graphicsclass::updatetopleft(int idx, int a) {
    if (transformflag != 0) {
        texts[idx].draw((float)((double)(a + 15) * sx + ox), (float)(6.0 * sy + oy));
    } else {
        texts[idx].draw((float)(a + 15), 6.0f);
    }
}

void graphicsclass::updatebigtopleft(int idx, int a) {
    if (transformflag != 0) {
        texts[idx].draw((float)(15.0 * sx + ox), (float)((double)(a + 4) * sy + oy));
    } else {
        texts[idx].draw(15.0f, (float)(a + 4));
    }
}

void graphicsclass::updatetopright(int idx, int a) {
    char *self = reinterpret_cast<char *>(this);
    if (transformflag != 0) {
        texts[idx].draw((float)((double)((*reinterpret_cast<int *>(self) -
                                 *reinterpret_cast<int *>(self + 0xb0)) - a) * sx -
                       (double)texts[idx].getWidth() + ox),
               (float)(6.0 * sy + oy));
    } else {
        texts[idx].draw((float)((*reinterpret_cast<int *>(self) -
                        *reinterpret_cast<int *>(self + 0xb0)) - a) - texts[idx].getWidth(),
               6.0f);
    }
}

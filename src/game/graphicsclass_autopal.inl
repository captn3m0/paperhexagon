// Auto-generate the derived palette entries from the base colours of the
// start and end palettes. Slot [1] is a brightened base (x1.5, clamped),
// [3]/[4]/[5] are shades of slot [2] (x0.88 / x0.64 / x0.37), the optional
// "strong" slots [6]/[7] brighten [2] and [3] (x1.84 / x1.4, clamped), and
// [8] is the average of [0] and the clamped [1].
static const double DAT_00788160=1.5,  DAT_00788168=0.88, DAT_00788170=0.64,
                    DAT_00788178=0.37, DAT_00788180=1.84, DAT_00788188=1.4;

void graphicsclass::autopal(bool param_1)
{
    start_r[1] = (int)((double)start_r[0] * DAT_00788160);
    start_g[1] = (int)((double)start_g[0] * DAT_00788160);
    start_b[1] = (int)((double)start_b[0] * DAT_00788160);
    if (255 < start_r[1]) start_r[1] = 255;
    if (255 < start_g[1]) start_g[1] = 255;
    if (255 < start_b[1]) start_b[1] = 255;
    end_r[1] = (int)((double)end_r[0] * DAT_00788160);
    end_g[1] = (int)((double)end_g[0] * DAT_00788160);
    end_b[1] = (int)((double)end_b[0] * DAT_00788160);
    if (255 < end_r[1]) end_r[1] = 255;
    if (255 < end_g[1]) end_g[1] = 255;
    if (255 < end_b[1]) end_b[1] = 255;

    double sr2 = (double)start_r[2];
    double sg2 = (double)start_g[2];
    double sb2 = (double)start_b[2];
    double er2 = (double)end_r[2];
    double eg2 = (double)end_g[2];

    start_r[3] = (int)(sr2 * DAT_00788168);
    start_g[3] = (int)(sg2 * DAT_00788168);
    start_b[3] = (int)(sb2 * DAT_00788168);
    double eb2 = (double)end_b[2];
    end_r[3] = (int)(er2 * DAT_00788168);
    end_g[3] = (int)(eg2 * DAT_00788168);
    end_b[3] = (int)(DAT_00788168 * eb2);

    start_r[4] = (int)(sr2 * DAT_00788170);
    start_g[4] = (int)(sg2 * DAT_00788170);
    start_b[4] = (int)(sb2 * DAT_00788170);
    end_r[4] = (int)(er2 * DAT_00788170);
    end_g[4] = (int)(eg2 * DAT_00788170);
    end_b[4] = (int)(DAT_00788170 * eb2);

    start_r[5] = (int)(sr2 * DAT_00788178);
    start_g[5] = (int)(sg2 * DAT_00788178);
    start_b[5] = (int)(sb2 * DAT_00788178);
    end_r[5] = (int)(er2 * DAT_00788178);
    end_g[5] = (int)(eg2 * DAT_00788178);
    end_b[5] = (int)(DAT_00788178 * eb2);

    if (param_1) {
        start_r[6] = (int)(sr2 * DAT_00788180);
        start_g[6] = (int)(sg2 * DAT_00788180);
        start_b[6] = (int)(sb2 * DAT_00788180);
        if (255 < start_r[6]) start_r[6] = 255;
        if (255 < start_g[6]) start_g[6] = 255;
        if (255 < start_b[6]) start_b[6] = 255;
        end_r[6] = (int)(er2 * DAT_00788180);
        end_g[6] = (int)(eg2 * DAT_00788180);
        end_b[6] = (int)(eb2 * DAT_00788180);
        if (255 < end_r[6]) end_r[6] = 255;
        if (255 < end_g[6]) end_g[6] = 255;
        if (255 < end_b[6]) end_b[6] = 255;

        start_r[7] = (int)((double)start_r[3] * DAT_00788188);
        start_g[7] = (int)((double)start_g[3] * DAT_00788188);
        start_b[7] = (int)((double)start_b[3] * DAT_00788188);
        if (255 < start_r[7]) start_r[7] = 255;
        if (255 < start_g[7]) start_g[7] = 255;
        if (255 < start_b[7]) start_b[7] = 255;
        end_r[7] = (int)((double)end_r[3] * DAT_00788188);
        end_g[7] = (int)((double)end_g[3] * DAT_00788188);
        end_b[7] = (int)((double)end_b[3] * DAT_00788188);
        if (255 < end_r[7]) end_r[7] = 255;
        if (255 < end_g[7]) end_g[7] = 255;
        if (255 < end_b[7]) end_b[7] = 255;
    }

    start_r[8] = (start_r[1] + start_r[0]) / 2;
    start_g[8] = (start_g[1] + start_g[0]) / 2;
    start_b[8] = (start_b[1] + start_b[0]) / 2;
    if (255 < start_r[8]) start_r[8] = 255;
    if (255 < start_g[8]) start_g[8] = 255;
    if (255 < start_b[8]) start_b[8] = 255;
    end_r[8] = (end_r[1] + end_r[0]) / 2;
    end_g[8] = (end_g[1] + end_g[0]) / 2;
    end_b[8] = (end_b[1] + end_b[0]) / 2;
    if (255 < end_r[8]) end_r[8] = 255;
    if (255 < end_g[8]) end_g[8] = 255;
    if (255 < end_b[8]) end_b[8] = 255;
}

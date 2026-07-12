// Zero every live record in the two draw buffers, then reset the counters:
// for each used slot, the 6-int vertex-attribute record at vindex[i] and the
// 3-double position record at index_map[i]. Each element index is widened
// separately: the 32-bit add is done unsigned then sign-extended
// ((long)(int)((unsigned)base + k)), which cannot fold to (long)base + k, so
// the per-element movslq of the original survives -fno-strict-overflow. The
// loop-end pointers use unsigned-int pointer offsets (zero-extension).
void graphicsclass::clearbuffers() {
    int n;

    n = vcount;
    for (int i = 0; i < n; i++) {
        int j = vindex[i];
        vdata[j] = 0;
        vdata[(int)((unsigned int)j + 1)] = 0;
        vdata[(int)((unsigned int)j + 2)] = 0;
        vdata[(int)((unsigned int)j + 3)] = 0;
        vdata[(int)((unsigned int)j + 4)] = 0;
        vdata[(int)((unsigned int)j + 5)] = 0;
    }
    n = index_count;
    vcount = 0;
    for (int i = 0; i < n; i++) {
        int j = index_map[i];
        verts[j] = 0;
        verts[(int)((unsigned int)j + 1)] = 0;
        verts[(int)((unsigned int)j + 2)] = 0;
    }
    index_count = 0;
}

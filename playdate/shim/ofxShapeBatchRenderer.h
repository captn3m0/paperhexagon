// Playdate drop-in for ofxShapeBatchRenderer (the game's one and only geometry
// interface — see clean/vendor/addons/ofxShapeBatchRenderer for the GL
// original). Same public API; the batch is a plain vertex list in device
// coordinates that draw() hands to SDL_RenderGeometry (software renderer),
// which the sdl-playdate fork dithers onto the 1-bit LCD.
//
// The logical->device transform (0.5x + letterbox offset) is applied when a
// triangle is ADDED, so the stored floats are ready for SDL as-is.
#ifndef OFX_SHAPE_BATCH_RENDERER_H
#define OFX_SHAPE_BATCH_RENDERER_H

#include "ofMain.h"
#include <vector>

#define DEFAULT_LAYER 0

enum SHAPEMODE_t { SBR_LINE = 2, SBR_TRIANGLE = 3 };

class ofxShapeBatchRenderer {
public:
    ofxShapeBatchRenderer(SHAPEMODE_t mode, int _numObjectsPerLayer, int _numLayers);
    ~ofxShapeBatchRenderer();

    bool addTriangle(ofPoint a, ofPoint b, ofPoint c, int layer = DEFAULT_LAYER);
    inline bool addTriangle(float x1, float y1, float x2, float y2,
                            float x3, float y3, int layer = DEFAULT_LAYER) {
        return addTriangle(ofPoint(x1, y1), ofPoint(x2, y2), ofPoint(x3, y3), layer);
    }

    void draw();
    void clear();
    void setColor(int r, int g, int b, int a = 255);

    // one vertex, already in device coordinates
    struct V {
        float x, y;
        unsigned char r, g, b, a;
    };

private:
    std::vector<V> tris;    // 3 entries per triangle
    int red, green, blue, alpha;
};

#endif

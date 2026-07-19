// FreeImage stub implementations - no-op returns for linking only
// System headers may define _WINDOWS_, causing FreeImage.h to skip its own typedefs
#include <inttypes.h>
typedef int32_t BOOL;
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef int32_t LONG;
#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#include "FreeImage.h"

void DLL_CALLCONV FreeImage_Initialise(BOOL load_local_plugins_only) {}
void DLL_CALLCONV FreeImage_DeInitialise(void) {}
void DLL_CALLCONV FreeImage_Unload(FIBITMAP *dib) {}
FIBITMAP * DLL_CALLCONV FreeImage_AllocateT(FREE_IMAGE_TYPE type, int width, int height, int bpp, unsigned red_mask, unsigned green_mask, unsigned blue_mask) { return NULL; }
FIBITMAP * DLL_CALLCONV FreeImage_Load(FREE_IMAGE_FORMAT fif, const char *filename, int flags) { return NULL; }
BOOL DLL_CALLCONV FreeImage_Save(FREE_IMAGE_FORMAT fif, FIBITMAP *dib, const char *filename, int flags) { return FALSE; }
unsigned DLL_CALLCONV FreeImage_GetWidth(FIBITMAP *dib) { return 0; }
unsigned DLL_CALLCONV FreeImage_GetHeight(FIBITMAP *dib) { return 0; }
unsigned DLL_CALLCONV FreeImage_GetBPP(FIBITMAP *dib) { return 0; }
unsigned DLL_CALLCONV FreeImage_GetPitch(FIBITMAP *dib) { return 0; }
BYTE * DLL_CALLCONV FreeImage_GetBits(FIBITMAP *dib) { return NULL; }
FREE_IMAGE_COLOR_TYPE DLL_CALLCONV FreeImage_GetColorType(FIBITMAP *dib) { return FIC_RGB; }
FREE_IMAGE_TYPE DLL_CALLCONV FreeImage_GetImageType(FIBITMAP *dib) { return FIT_UNKNOWN; }  /* OF 0.8 ofImage.cpp */
FIBITMAP * DLL_CALLCONV FreeImage_ConvertToType(FIBITMAP *src, FREE_IMAGE_TYPE dst_type, BOOL scale_linear) { return NULL; }  /* OF 0.8 */
FREE_IMAGE_FORMAT DLL_CALLCONV FreeImage_GetFIFFromFilename(const char *filename) { return FIF_UNKNOWN; }
FREE_IMAGE_FORMAT DLL_CALLCONV FreeImage_GetFileType(const char *filename, int size) { return FIF_UNKNOWN; }
BOOL DLL_CALLCONV FreeImage_FIFSupportsReading(FREE_IMAGE_FORMAT fif) { return FALSE; }
BOOL DLL_CALLCONV FreeImage_FlipVertical(FIBITMAP *dib) { return FALSE; }
BOOL DLL_CALLCONV FreeImage_IsTransparent(FIBITMAP *dib) { return FALSE; }
FIBITMAP * DLL_CALLCONV FreeImage_ConvertTo24Bits(FIBITMAP *dib) { return NULL; }
FIBITMAP * DLL_CALLCONV FreeImage_ConvertTo32Bits(FIBITMAP *dib) { return NULL; }
FIBITMAP * DLL_CALLCONV FreeImage_ConvertTo8Bits(FIBITMAP *dib) { return NULL; }
FIBITMAP * DLL_CALLCONV FreeImage_ConvertToGreyscale(FIBITMAP *dib) { return NULL; }
FIBITMAP * DLL_CALLCONV FreeImage_Rescale(FIBITMAP *dib, int dst_width, int dst_height, FREE_IMAGE_FILTER filter) { return NULL; }
FIBITMAP * DLL_CALLCONV FreeImage_ColorQuantize(FIBITMAP *dib, FREE_IMAGE_QUANTIZE quantif_method) { return NULL; }
FIMEMORY * DLL_CALLCONV FreeImage_OpenMemory(BYTE *data, DWORD size_in_bytes) { return NULL; }
void DLL_CALLCONV FreeImage_CloseMemory(FIMEMORY *stream) {}
FIBITMAP * DLL_CALLCONV FreeImage_LoadFromMemory(FREE_IMAGE_FORMAT fif, FIMEMORY *stream, int flags) { return NULL; }
BOOL DLL_CALLCONV FreeImage_SaveToMemory(FREE_IMAGE_FORMAT fif, FIBITMAP *dib, FIMEMORY *stream, int flags) { return FALSE; }
FREE_IMAGE_FORMAT DLL_CALLCONV FreeImage_GetFileTypeFromMemory(FIMEMORY *stream, int size) { return FIF_UNKNOWN; }
BOOL DLL_CALLCONV FreeImage_AcquireMemory(FIMEMORY *stream, BYTE **data, DWORD *size_in_bytes) { return FALSE; }

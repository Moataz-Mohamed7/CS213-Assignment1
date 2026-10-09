#ifndef FILTERS_H
#define FILTERS_H

// IMPORTANT: this header must NOT include Image_Class.h.
// Only filters.cpp includes it (it defines the stb library inside the header,
// so including it in two .cpp files causes "multiple definition" linker errors).

#include <QImage>

namespace Filters {

// Filters with no extra input
QImage grayscale(const QImage& src);
QImage blackAndWhite(const QImage& src);
QImage invert(const QImage& src);
QImage detectEdges(const QImage& src);
QImage wanoLight(const QImage& src);
QImage purple(const QImage& src);
QImage infrared(const QImage& src);
QImage oldTV(const QImage& src);
QImage oilPaint(const QImage& src, int radius, int numLevels);   // radius 1-10, levels 2-256
// Filters that need input (what used to be cin)
QImage flip(const QImage& src, int choice);                       // 1 = horizontal, 2 = vertical
QImage rotate(const QImage& src, int choice);                     // 1 = 90, 2 = 180, 3 = 270
QImage darkenAndLighten(const QImage& src, int op);               // 1 = darken, 2 = lighten
QImage crop(const QImage& src, int x, int y, int w, int h);
QImage frame(const QImage& src, int frameType, int size, int colorChoice); // type 1/2, size 1-10, color 1=R 2=G 3=B
QImage resizeImage(const QImage& src, int newWidth, int newHeight);
QImage blur(const QImage& src, int radius);                       // 1-10
QImage merge(const QImage& src, const QImage& other, int choice); // choice used only if sizes differ: 1 = resize, 2 = common area
QImage skew(const QImage& src, double angle);

} // namespace Filters

#endif // FILTERS_H

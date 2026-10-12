#ifndef FILTERS_H
#define FILTERS_H

#include <QImage>

namespace Filters {

QImage grayscale(const QImage& src);
QImage blackAndWhite(const QImage& src);
QImage invert(const QImage& src);
QImage detectEdges(const QImage& src);
QImage wanoLight(const QImage& src);
QImage purple(const QImage& src);
QImage infrared(const QImage& src);
QImage oldTV(const QImage& src);

QImage oilPaint(const QImage& src, int radius, int numLevels);   
QImage flip(const QImage& src, int choice);                        
QImage rotate(const QImage& src, int choice);                      
QImage darkenAndLighten(const QImage& src, int op);               
QImage crop(const QImage& src, int x, int y, int w, int h);
QImage frame(const QImage& src, int frameType, int size, int colorChoice);  
QImage resizeImage(const QImage& src, int newWidth, int newHeight);
QImage blur(const QImage& src, int radius);                       
QImage merge(const QImage& src, const QImage& other, int choice);  
QImage skew(const QImage& src, double angle);

}  

#endif  
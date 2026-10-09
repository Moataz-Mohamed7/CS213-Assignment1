// Qt headers FIRST, then Image_Class.h.
// Image_Class.h defines macros like "pixel" and "ll" that could break Qt headers if they came after it.
#include "filters.h"

#include <cstring>
#include <cstdlib>
#include <vector>
#include "Image_Class.h"
#include <algorithm>
#include <iostream>
#include <cmath>

using namespace std;

// =====================================================================
// PART 1: Bridge between Qt's QImage and your Image class
// =====================================================================

// QImage -> Image
static Image toImage(const QImage& q)
{
    // Force RGB, 3 bytes per pixel (same layout as your Image class)
    QImage rgb = q.convertToFormat(QImage::Format_RGB888);
    int w = rgb.width();
    int h = rgb.height();

    Image img(w, h);
    for (int y = 0; y < h; ++y) {
        // QImage rows can have padding at the end, so we copy row by row
        memcpy(img.imageData + (size_t)y * w * 3, rgb.constScanLine(y), (size_t)w * 3);
    }
    return img;
}

// Image -> QImage
static QImage toQImage(const Image& img)
{
    if (img.width <= 0 || img.height <= 0 || img.imageData == nullptr)
        return QImage();

    QImage out(img.width, img.height, QImage::Format_RGB888);
    for (int y = 0; y < img.height; ++y) {
        memcpy(out.scanLine(y), img.imageData + (size_t)y * img.width * 3, (size_t)img.width * 3);
    }
    return out;
}

// =====================================================================
// PART 2: Your original filters (logic unchanged)
// Only change: cin/cout removed, and the values the user used to type
// now arrive as function parameters.
// =====================================================================

void Grayscale(Image& img){
    for ( int i = 0, w = img.width; i < w; ++i)
    {
        for (int j = 0, h = img.height; j < h; ++j)
        {
            float avg = (img(i, j, 0) + img(i, j, 1) + img(i, j, 2)) / 3.0;
            img.setPixel(i , j , 0, avg);
            img.setPixel(i , j , 1, avg);
            img.setPixel(i , j , 2, avg);
        }
    }
}

void Flip(Image& img, int choice){
    if (choice == 1)
    {
        for (int i = 0, w = img.width / 2; i < w; ++i)
        {
            for (int j = 0, h = img.height; j < h; ++j)
            {
                for (int k = 0; k < 3; ++k)
                {
                    unsigned char temp = img.getPixel(i, j, k);
                    img.setPixel(i, j, k, img.getPixel(img.width - 1 - i, j, k));
                    img.setPixel(img.width - 1 - i, j, k, temp);
                }
            }
        }
        return;
    }
    else
    {
        for (int i = 0, w = img.width; i < w; ++i)
        {
            for (int j = 0, h = img.height / 2; j < h; ++j)
            {
                for (int k = 0; k < 3; ++k)
                {
                    unsigned char temp = img.getPixel(i, j, k);
                    img.setPixel(i, j, k , img.getPixel(i, img.height - 1 - j, k));
                    img.setPixel(i, img.height - 1 - j, k, temp);
                }
            }
        }
        return;
    }
}

void resizelogic (Image& img, int maxWidth ,int maxHeight) {
    if (img.width == maxWidth && img.height == maxHeight) {
        return;
    }
    Image newImg(maxWidth, maxHeight);

    for (int x = 0; x < maxWidth; ++x) {
        for (int y = 0; y < maxHeight; ++y) {
            int origX = x * img.width / maxWidth;
            int origY = y * img.height / maxHeight;

            unsigned char red = img.getPixel(origX, origY, 0);
            unsigned char green = img.getPixel(origX, origY, 1);
            unsigned char blue = img.getPixel(origX, origY, 2);

            newImg.setPixel(x, y, 0, red);
            newImg.setPixel(x, y, 1, green);
            newImg.setPixel(x, y, 2, blue);
        }
    }

    img = newImg;
}

void mergelogic(Image& img, Image& img2) {
    for (int i = 0, w = img.width; i < w; ++i)
    {
        for (int j = 0, h = img.height; j < h; ++j)
        {
            for(int k = 0; k < 3 ; ++k)
            {
                unsigned char newpixel = (img.getPixel(i, j, k) + img2.getPixel(i, j, k)) / 2;
                img.setPixel(i, j, k, newpixel);
            }
        }
    }
}

// Merge: img2 (the second image) now comes from the GUI instead of loadImage(),
// and "choice" comes from the GUI instead of cin.
void Merge(Image& img, Image& img2, int choice){
    if (img.width != img2.width || img.height != img2.height)
    {
        if (choice == 1){
            int maxWidth = max(img.width, img2.width);
            int maxHeight = max(img.height, img2.height);

            resizelogic(img, maxWidth, maxHeight);
            resizelogic(img2, maxWidth, maxHeight);
            // now they are the same size so we can merge them.
            mergelogic(img, img2);
        }
        else
        {
            int minwidth = min (img.width , img2.width);
            int minheight = min (img.height , img2.height);

            Image merged (minwidth, minheight);

            for (int i = 0, w = minwidth; i < w; ++i)
            {
                for (int j = 0, h = minheight; j < h; ++j)
                {
                    for(int k = 0; k < 3; ++k)
                    {
                        unsigned char newpixel = (img.getPixel(i, j, k) + img2.getPixel(i, j, k)) / 2;
                        merged.setPixel(i, j, k, newpixel);
                    }
                }
            }

            img = merged;
        }
    }
    else
    {
        mergelogic(img, img2);
    }
}

void WanoLight(Image& img){
    for (int i = 0, w = img.width ; i < w ; i++){

        for (int j = 0, h = img.height ; j < h ; j++){
            for (int k = 0; k < 2; ++k){
                if ((img.getPixel(i, j, k) + 50) >= 255)
                {
                    img.setPixel(i, j, k, 255);
                }
                else
                {
                    img.setPixel(i ,j , k, img.getPixel(i, j, k) + 50);
                }
            }
        }
    }
}

void BlackandWhite(Image& img){

    for (int i = 0, w = img.width; i < w; ++i) {
        for (int j = 0, h = img.height; j < h; ++j) {
            unsigned avg = 0;

            for (int k = 0; k < 3; ++k) {
                avg += img(i, j, k);
            }
            avg /= 3;
            img(i, j, 0) = avg;
            img(i, j, 1) = avg;
            img(i, j, 2) = avg;

            int threshold = 122;
            if (avg >= threshold) {
                img.setPixel(i, j, 0, 255);
                img.setPixel(i, j, 1, 255);
                img.setPixel(i, j, 2, 255);
            }
            else {
                img.setPixel(i, j, 0, 0);
                img.setPixel(i, j, 1, 0);
                img.setPixel(i, j, 2, 0);
            }
        }
    }
}

Image Rotate_90(Image& img) {
    Image filtered(img.height, img.width);
    for (int i = 0, h = img.height; i < h; ++i) {
        for (int j = 0, w = img.width; j < w; ++j) {
            for (int k = 0; k < 3; ++k) {
                filtered.setPixel(img.height - 1 - i, j, k, (img.getPixel(j, i, k)));
            }
        }
    }
    return filtered;
}
Image Rotate_180(Image& img) {
    Image filtered(img.width, img.height);
    for (int i = 0, h = img.height; i < h; ++i) {
        for (int j = 0, w = img.width; j < w; ++j) {
            for (int k = 0; k < 3; ++k) {
                filtered.setPixel(img.width - 1 - j, img.height - 1 - i, k, (img.getPixel(j, i, k)));
            }
        }
    }
    return filtered;
}
Image Rotate_270(Image& img) {
    Image filtered(img.height, img.width);
    for (int i = 0, h = img.height; i < h; ++i) {
        for (int j = 0, w = img.width; j < w; ++j) {
            for (int k = 0; k < 3; ++k) {
                filtered.setPixel(i, img.width - 1 - j, k, (img.getPixel(j, i, k)));
            }
        }
    }
    return filtered;
}

void Rotate(Image& img, int choice2){
    Image filtered;

    if (choice2 == 1) {
        filtered = Rotate_90(img);
    }
    else if (choice2 == 2) {
        filtered = Rotate_180(img);
    }
    else if (choice2 == 3) {
        filtered = Rotate_270(img);
    }
    img = filtered;
}

void DetectEdges(Image& img){
    Image filtered = img;
    for (int i = 0; i < img.width; ++i) {
        for (int j = 0; j < img.height; ++j) {
            unsigned avg = 0;

            for (int k = 0; k < 3; ++k) {
                avg += img(i, j, k);
            }
            avg /= 3;
            img(i, j, 0) = avg;
            img(i, j, 1) = avg;
            img(i, j, 2) = avg;
            int threshold = 122;
            if (avg >= threshold) {
                img.setPixel(i, j, 0, 255);
                img.setPixel(i, j, 1, 255);
                img.setPixel(i, j, 2, 255);
            }
            else {
                img.setPixel(i, j, 0, 0);
                img.setPixel(i, j, 1, 0);
                img.setPixel(i, j, 2, 0);
            }
        }
    }
    for (int i = 1; i < img.width - 1; ++i) {
        for (int j = 1; j < img.height - 1; ++j) {
            int thresholed = 35;

            int center = img(i, j, 0);
            int left = img(i - 1, j, 0);
            int right = img(i + 1, j, 0);
            int top = img(i, j - 1, 0);
            int bottom = img(i, j + 1, 0);

            int diffleft = abs(center - left);
            int diffright = abs(center - right);
            int difftop = abs(center - top);
            int diffbottom = abs(center - bottom);

            int maxdiff = max({ diffleft, diffright, difftop, diffbottom });

            if (maxdiff >= thresholed) {
                filtered.setPixel(i, j, 0, 0);
                filtered.setPixel(i, j, 1, 0);
                filtered.setPixel(i, j, 2, 0);
            }
            else {
                filtered.setPixel(i, j, 0, 255);
                filtered.setPixel(i, j, 1, 255);
                filtered.setPixel(i, j, 2, 255);
            }
        }
    }

    img = filtered;
}

void OldTVEffect(Image& img){
    Image filtered = img;
    for (int i = 0; i < img.width; ++i) {
        for (int j = 0; j < img.height; ++j) {
            int r = filtered(i, j, 0);
            int g = filtered(i, j, 1);
            int b = filtered(i, j, 2);

            if (j % 3 == 0) {
                r  *= 0.2;
                g  *= 0.2;
                b  *= 0.2;
            }

            int noise = (rand() %101 - 50); // generate random numbers between -50 and 50
            r = max(0, min(r + noise , 255));
            g = max(0, min(g + noise , 255)); // to insure r,g,b between 0 and 255 and add light noise by adding random numbers to the channels
            b = max(0, min(b + noise , 255));

            filtered.setPixel(i, j, 0, r);
            filtered.setPixel(i, j, 1, g);
            filtered.setPixel(i, j, 2, b);
        }
    }

    img = filtered;
}

void Invert(Image& img){
    for (int x=0 , w = img.width; x < w; ++x){
        for (int y=0 , h = img.height; y < h; ++y){
            for (int c =0;c<3;c++){
                img(x,y,c) = 255- img(x,y,c);
            }//will take every pixel , then take each channel value, returns 255 - channel value
        }
    }
}

// op: 1 = Darken, 2 = Lighten  (direction fixed: darken subtracts, lighten adds)
void DarkenandLighten(Image& img, int op){
    if(op==1){
        for (int x=0 , w = img.width; x < w; ++x){
            for (int y=0 , h = img.height; y < h; ++y){
                for (int c =0;c<3;++c){
                    if((img(x,y,c) - 40) > 0){
                        img(x,y,c) -= 40;
                    }
                    else{
                        img(x,y,c) = 0;
                    }
                }
            }
        }
    }
    else if(op==2){
        for (int x=0 , w = img.width; x < w; ++x){
            for (int y=0 , h = img.height; y < h; ++y){
                for (int c =0;c<3;++c){
                    if((img(x,y,c) + 40) < 255){
                        img(x,y,c) += 40;
                    }
                    else{
                        img(x,y,c) = 255;
                    }
                }
            }
        }
    }
}

// The bounds check (x + W <= width ...) moved to the wrapper Filters::crop below.
void Crop(Image& img, int x, int y, int W, int H){
    int cx, cy;
    cx=0;
    Image cropped(W,H);
    for (; cx < W ;cx++){
        cy=0;
        for (; cy < H ;cy++){
            for(int c=0;c<3;c++){
                cropped(cx,cy,c) = img(x+cx,y+cy,c) ;
            }
        }
    }
    img = cropped;
}

void Purple(Image& img){
    for (int i = 0, w = img.width ; i < w ; i++){
        for (int j = 0, h = img.height ; j < h ; j++){

            unsigned char newRed = img.getPixel(i,j,0) * 0.7 ;
            unsigned char newGreen = img.getPixel(i,j,1) * 0.2;
            unsigned char newBlue = img.getPixel(i,j,2) * 0.9;

            img.setPixel(i,j,0,newRed);
            img.setPixel(i,j,1,newGreen);
            img.setPixel(i,j,2,newBlue);
        }
    }
}

// frameType: 1 simple / 2 fancy, size: 1-10, choice: 1 red / 2 green / 3 blue
void Frame(Image& img, int frameType, int size, int choice) {
    unsigned char red = 0, green = 0, blue = 0;
    switch (choice) {
    case 1:
        red = 255;
        break;
    case 2:
        green = 255;
        break;
    case 3:
        blue = 255;
        break;
    }

    int frameSize = size * 10;

    int newWidth = img.width + (2 * frameSize);
    int newHeight = img.height + (2 * frameSize);

    Image newImg(newWidth, newHeight);

    for (int x = 0; x < newWidth; x++) {
        for (int y = 0; y < newHeight; y++) {

            if (frameType == 1){
                newImg.setPixel(x, y, 0, red);
                newImg.setPixel(x, y, 1, green);
                newImg.setPixel(x, y, 2, blue);
            }
            else if (frameType == 2) {
                int borderOuter = frameSize / 4;
                int borderInner = frameSize / 2;

                if ((x >= borderOuter && x <= borderOuter + 3) ||
                    (x >= newWidth - borderOuter - 3 && x <= newWidth - borderOuter) ||
                    (y >= borderOuter && y <= borderOuter + 3) ||
                    (y >= newHeight - borderOuter - 3 && y <= newHeight - borderOuter) ||
                    (x >= borderInner && x <= borderInner + 3) ||
                    (x >= newWidth - borderInner- 3 && x <= newWidth - borderInner) ||
                    (y >= borderInner && y <= borderInner + 3) ||
                    (y >= newHeight - borderInner - 3 && y <= newHeight - borderInner)){

                    newImg.setPixel(x, y, 0, 255);
                    newImg.setPixel(x, y, 1, 255);
                    newImg.setPixel(x, y, 2, 255);
                } else {
                    newImg.setPixel(x, y, 0, red);
                    newImg.setPixel(x, y, 1, green);
                    newImg.setPixel(x, y, 2, blue);
                }
            }
        }
    }

    for (int x = 0; x < img.width; ++x) {
        for (int y = 0; y < img.height; ++y) {
            unsigned char origRed = img.getPixel(x, y, 0);
            unsigned char origGreen = img.getPixel(x, y, 1);
            unsigned char origBlue = img.getPixel(x, y, 2);

            newImg.setPixel(x + frameSize, y + frameSize, 0, origRed);
            newImg.setPixel(x + frameSize, y + frameSize, 1, origGreen);
            newImg.setPixel(x + frameSize, y + frameSize, 2, origBlue);
        }
    }

    img = newImg;
}

void Resizing(Image& img, int newWidth, int newHeight){
    Image newImg(newWidth, newHeight);

    for (int x = 0; x < newWidth; ++x) {
        for (int y = 0; y < newHeight; ++y) {
            int origX = x * img.width / newWidth;
            int origY = y * img.height / newHeight;

            unsigned char red = img.getPixel(origX, origY, 0);
            unsigned char green = img.getPixel(origX, origY, 1);
            unsigned char blue = img.getPixel(origX, origY, 2);

            newImg.setPixel(x, y, 0, red);
            newImg.setPixel(x, y, 1, green);
            newImg.setPixel(x, y, 2, blue);
        }
    }

    img = newImg;
}

void Blur(Image& img, int radius){

    if (radius < 1){
        radius = 1;
    }

    if (radius > 10){
        radius = 10;
    }

    Image original = img;

    for (int y = 0, h = img.height; y < h; ++y){
        for (int x = 0, w = img.width; x < w; ++x){
            for (int c = 0; c < 3; ++c){

                int sum = 0;
                int count = 0;

                for (int dy = -radius; dy <= radius; dy++){
                    for (int dx = -radius; dx <= radius; dx++){

                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < img.width && ny >= 0 && ny < img.height){
                            sum += original.getPixel(nx, ny, c);
                            count++;
                        }
                    }
                }

                img.setPixel(x, y, c, sum / count);
            }
        }
    }
}

void Infrared(Image& img){
    for( int i = 0 , w = img.width; i < w; ++i){
        for ( int j = 0 , h = img.height; j < h; ++j){

            unsigned char Green = img.getPixel(i,j,1);
            unsigned char Blue = img.getPixel(i,j,2);

            unsigned char newRed = 255;
            unsigned char newGreen = 255 - Green;
            unsigned char newBlue = 255 - Blue;

            img.setPixel(i,j,0,newRed);
            img.setPixel(i,j,1,newGreen);
            img.setPixel(i,j,2,newBlue);
        }
    }
}

void skewing(Image& img , double angle){
    int a = angle ;
    if(abs(a) % 90 == 0){
        return;
    }

    double radian = angle *  3.141592653589793/ 180;

    double tangent = tan(radian); // calculate slope that the image will shift with it
    int set_negative_pixels =0 ; // handles -ve shift or prevent newcolumn from being -ve

    int maxshift = (img.height -1) * tangent; // maximum shift that the image can reach (last row * tangent)

    if(maxshift<0){
        set_negative_pixels = - maxshift;
    }

    int newWidth = img.width +abs(maxshift); // maximum width that the image can reach after shifting

    Image result (newWidth,img.height);

    for (int i = 0; i < newWidth; ++i) {
        for (int j = 0; j < img.height; ++j) { // this nested  loops to fill background to avoid leftover pixels or garbage values
            for (int c = 0; c < 3; ++c) {
                result.setPixel(i, j, c, 0);
            }
        }
    }

    for(int y=0 ; y<img.height ; y++){

        int shift =(img.height - 1 - y) * tangent;

        for(int x =0 ; x <img.width ; x++){

            int newX = x + shift + set_negative_pixels ; // new column = old column + shift (+ offset for negative angles)

            if (newX >= 0 && newX < newWidth){
                for (int c = 0; c < 3; c++){
                    result.setPixel(newX, y, c, img.getPixel(x, y, c));
                }
            }
        }
    }
    img = result;
}
void OilPaintFilter(Image& img, int radius, int numLevels) {
    const int width = img.width;
    const int height = img.height;

    Image output(width, height);

    const unsigned char* src = img.imageData;
    unsigned char* dst = output.imageData;

    // 1) Work out the intensity bin of every pixel ONCE
    vector<unsigned char> bins(static_cast<size_t>(width) * height);
    for (int i = 0, n = width * height; i < n; i++) {
        int r = src[i * 3];
        int g = src[i * 3 + 1];
        int b = src[i * 3 + 2];
        int luminance = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);
        int bin = (luminance * numLevels) / 256;
        if (bin >= numLevels) bin = numLevels - 1;
        bins[i] = static_cast<unsigned char>(bin);
    }

    // 2) Counters created ONCE (not once per pixel)
    vector<int> intensityCount(numLevels);
    vector<int> sumR(numLevels);
    vector<int> sumG(numLevels);
    vector<int> sumB(numLevels);

    for (int y = 0; y < height; y++) {
        const int yStart = max(0, y - radius);
        const int yEnd = min(height - 1, y + radius);

        for (int x = 0; x < width; x++) {
            const int xStart = max(0, x - radius);
            const int xEnd = min(width - 1, x + radius);

            fill(intensityCount.begin(), intensityCount.end(), 0);
            fill(sumR.begin(), sumR.end(), 0);
            fill(sumG.begin(), sumG.end(), 0);
            fill(sumB.begin(), sumB.end(), 0);

            // 3) Neighborhood limits are already clamped: no per-pixel boundary check
            for (int ny = yStart; ny <= yEnd; ny++) {
                const int rowStart = ny * width;
                for (int nx = xStart; nx <= xEnd; nx++) {
                    const int idx = rowStart + nx;
                    const int bin = bins[idx];
                    intensityCount[bin]++;
                    sumR[bin] += src[idx * 3];
                    sumG[bin] += src[idx * 3 + 1];
                    sumB[bin] += src[idx * 3 + 2];
                }
            }

            int maxBin = 0;
            int maxCount = 0;
            for (int i = 0; i < numLevels; i++) {
                if (intensityCount[i] > maxCount) {
                    maxCount = intensityCount[i];
                    maxBin = i;
                }
            }

            if (maxCount > 0) {
                const int outIdx = (y * width + x) * 3;
                dst[outIdx]     = sumR[maxBin] / maxCount;
                dst[outIdx + 1] = sumG[maxBin] / maxCount;
                dst[outIdx + 2] = sumB[maxBin] / maxCount;
            }
        }
    }

    img = output;
}

// =====================================================================
// PART 3: Public functions the GUI calls (QImage in -> QImage out)
// Pattern: QImage -> Image, run your filter, Image -> QImage.
// =====================================================================

QImage Filters::grayscale(const QImage& src)
{
    Image img = toImage(src);
    Grayscale(img);
    return toQImage(img);
}

QImage Filters::blackAndWhite(const QImage& src)
{
    Image img = toImage(src);
    BlackandWhite(img);
    return toQImage(img);
}

QImage Filters::invert(const QImage& src)
{
    Image img = toImage(src);
    Invert(img);
    return toQImage(img);
}

QImage Filters::detectEdges(const QImage& src)
{
    Image img = toImage(src);
    DetectEdges(img);
    return toQImage(img);
}

QImage Filters::wanoLight(const QImage& src)
{
    Image img = toImage(src);
    WanoLight(img);
    return toQImage(img);
}

QImage Filters::purple(const QImage& src)
{
    Image img = toImage(src);
    Purple(img);
    return toQImage(img);
}

QImage Filters::infrared(const QImage& src)
{
    Image img = toImage(src);
    Infrared(img);
    return toQImage(img);
}

QImage Filters::oldTV(const QImage& src)
{
    Image img = toImage(src);
    OldTVEffect(img);
    return toQImage(img);
}

QImage Filters::flip(const QImage& src, int choice)
{
    Image img = toImage(src);
    Flip(img, choice);
    return toQImage(img);
}

QImage Filters::rotate(const QImage& src, int choice)
{
    if (choice < 1 || choice > 3) return src;
    Image img = toImage(src);
    Rotate(img, choice);
    return toQImage(img);
}

QImage Filters::darkenAndLighten(const QImage& src, int op)
{
    if (op != 1 && op != 2) return src;
    Image img = toImage(src);
    DarkenandLighten(img, op);
    return toQImage(img);
}

QImage Filters::crop(const QImage& src, int x, int y, int w, int h)
{
    // same check we added to Crop earlier: the area must be inside the image
    if (x < 0 || y < 0 || w <= 0 || h <= 0 ||
        x + w > src.width() || y + h > src.height())
        return src;

    Image img = toImage(src);
    Crop(img, x, y, w, h);
    return toQImage(img);
}

QImage Filters::frame(const QImage& src, int frameType, int size, int colorChoice)
{
    if ((frameType != 1 && frameType != 2) || size < 1 || size > 10 ||
        colorChoice < 1 || colorChoice > 3)
        return src;

    Image img = toImage(src);
    Frame(img, frameType, size, colorChoice);
    return toQImage(img);
}

QImage Filters::resizeImage(const QImage& src, int newWidth, int newHeight)
{
    if (newWidth <= 0 || newHeight <= 0) return src;
    Image img = toImage(src);
    Resizing(img, newWidth, newHeight);
    return toQImage(img);
}

QImage Filters::blur(const QImage& src, int radius)
{
    Image img = toImage(src);
    Blur(img, radius);
    return toQImage(img);
}

QImage Filters::merge(const QImage& src, const QImage& other, int choice)
{
    if (src.isNull() || other.isNull()) return src;
    Image img = toImage(src);
    Image img2 = toImage(other);
    Merge(img, img2, choice);
    return toQImage(img);
}

QImage Filters::skew(const QImage& src, double angle)
{
    Image img = toImage(src);
    skewing(img, angle);
    return toQImage(img);
}
QImage Filters::oilPaint(const QImage& src, int radius, int numLevels)
{
    if (radius < 1 || numLevels < 2 || numLevels > 256) return src;
    Image img = toImage(src);
    OilPaintFilter(img, radius, numLevels);
    return toQImage(img);
}
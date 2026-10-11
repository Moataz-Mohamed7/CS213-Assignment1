// Team Members: 1. Moataz Mohamed Fouad.  ID: 20250656 
//               worked on: Infrared, Frame, Resize and Blur Filters.

//               2. Hazem Mohamed Hamed. ID: 20250178
//               worked on: Grayscale, Merge, Wanolight and Flip Filters.
// 
//               3. Kareem Ashraf Abd-alkaliq. ID: 20250482
//               worked on: Invert, Crop, Purple and DarkenandLighten Filters.
// 
//               4. Habiba Roshdy Abd-Elader. ID: 20250181 
//               worked on: Rotate, DetectEdges, OldTVEffect and BlackandWhite Filters.
// 
//   Section 31,32 Object Oriented Programming (OOP) 

#include "Image_Class.h"
#include <algorithm>
#include <iostream>
#include <string>
#include<stdlib.h>
#include<cmath>
#include<vector>


using namespace std;

int displayMenu();
void loadImage(Image& img, string& img_name);
void saveImage(Image& img, const string& img_name);

void Grayscale(Image& img);
void Flip(Image& img);
void Merge(Image& img);
void resizelogic (Image& img, int maxWidth ,int maxHeight); // small function to keep the code clean
void mergelogic(Image& img, Image& img2); // small function to keep the code clean
void WanoLight(Image& img);
void BlackandWhite(Image& img);
void Rotate(Image& img);
void DetectEdges(Image& img);
void OldTVEffect(Image& img);
void Invert(Image& img);
void DarkenandLighten(Image& img);
void Crop(Image& img);
void Purple(Image& img);
void Frame(Image& img);
void Resizing(Image& img);
void Blur(Image& img);
void Infrared(Image& img);
void skewing(Image& img , double angle);
void OilPaintFilter(Image& img, int radius = 2, int numLevels = 30);

int main() 
{
    int choice;
    char save;
    string img_name;
    double angle;

    cout << "Welcome to Baby Photoshop!\n";
    //i declared here the Current Image variable after i got the img_name to avoid setting the default parameters in the Image class. 
    // anything you can't understand in the code feel free to ask me. make sure u understand every line of code and that you can write it yourself if you had to so you be ready for the presentation
    Image CurrentImage;

    loadImage(CurrentImage, img_name);

    do {
        choice = displayMenu();
       
        switch (choice) {
            case 1:
                cout << "Save current image before loading new image? (y/n): ";
                cin >> save;
                if ( save =='y' || save == 'Y' ){
                    saveImage(CurrentImage, img_name);
                }
                loadImage(CurrentImage, img_name);
                break;
            case 2:
                Grayscale(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 3:
                BlackandWhite(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 4:
                Invert(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 5:
                Flip(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 6:
                Rotate(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 7:
                DarkenandLighten(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 8:
                Crop(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 9:
                Frame(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 10:
                DetectEdges(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 11:
                Resizing(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 12:
                Blur(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 13:
                WanoLight(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 14:
                Purple(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 15:
                Infrared(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 16:
                Merge(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 17:
                OldTVEffect(CurrentImage);
                saveImage(CurrentImage, img_name);
                break;
            case 18:
            skewing(CurrentImage,angle);
            saveImage(CurrentImage, img_name);
            break;
            case 19:
            OilPaintFilter(CurrentImage);
            saveImage(CurrentImage, img_name);
            break;
            case 20:
                saveImage(CurrentImage, img_name);
                break;
            case 0:
                cout << "Save current image before exit? (y/n): ";
                cin >> save;
                if( save == 'y' || save == 'Y'){
                    saveImage(CurrentImage, img_name);
                }
                break;
                default:
                    cout << "Invalid choice! Please try again.\n";
                    break;
        }
        
    } while (choice != 0);
    
    return 0;
}

// now this function keeps track of the name of the image that we have now in the image object and if we loaded a new image with a different name it will save it.
void loadImage(Image& img, string& img_name){
bool loaded = false;
while (!loaded) {
    try {
        cout << "Please enter an image to work on. (with extension): ";
        cin >> img_name;
        img.loadNewImage(img_name);
        loaded = true;
    } catch (const exception& error) {
        cout << "Error: File does not exist or invalid format. Try again!\n";
    }
}
}
// why i passed as a const string& img_name to avoid copying the string and allocating more memory every time i call it this takes a bit more time and to ensure that the function does not change the original string /image_name.
// increases performace
void saveImage(Image& img, const string &img_name){
    int choice;
    string Path;

    cout << "\nHow would you like to save the image?\n";
    cout << "1. Save on the same file (" << img_name << ")\n";
    cout << "2. Save with a new name\n";
    cout << "Enter your choice (1 or 2): ";

    
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();            
        cin.ignore(1000, '\n');  
        cout << "Invalid choice! Please enter 1 to save on same file or 2 to change name: ";
    }

    if (choice == 1) {
        Path = img_name;
    } else {
        cout << "Enter new image name (with extension .bmp/ .jpeg/ .png/ .jpg): ";
        cin >> Path;
    }

    img.saveImage(Path);
    cout << "\nImage saved successfully to: " << Path << "\n";
}


int displayMenu() {
    int choice;
    
    cout << "\n---- Baby Photoshop Menu ----\n";
    cout << "1. Load a new image\n";
    cout << "2. Grayscale\n";
    cout << "3. Black & White\n";
    cout << "4. Invert\n";
    cout << "5. Flip\n";
    cout << "6. Rotate\n";
    cout << "7. Darken and Lighten\n";
    cout << "8. Crop\n";
    cout << "9. Frame\n";
    cout << "10. Edge Detect\n";
    cout << "11. Resize\n";
    cout << "12. Blur\n";
    cout << "13. Wano (Sunlight)\n";
    cout << "14. Purple\n";
    cout << "15. Infrared\n";
    cout << "16. Merge\n";
    cout << "17. Old TV\n";
    cout << "18. skewing\n";
    cout << "19. oil paint\n";
    cout << "20. Save image\n";
    cout << "0. Exit\n";
    
    
    cout << "Enter your choice (number from menu): ";
    while (!(cin >> choice)) {
        cin.clear();           
        cin.ignore(10000, '\n');   
        cout << "\nInvalid input! Please enter a valid number: ";
    }
    
    return choice;
}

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

void Flip(Image& img){
    int choice;   
    
    cout << "\nHow to flip your image:\n";
    cout << "-------------------------\n";
    cout << "1-Horizontal\n";
    cout << "2-Vertical\n";
    cout << "Enter your choice: ";
        
    while (!(cin >> choice) || (choice != 1 && choice != 2 )) {
        cin.clear();            
        cin.ignore(1000, '\n');  
        cout << "Invalid choice! Please enter 1 for horizontal or 2 for vertical: ";
    }
    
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
    

void Merge(Image& img){    
    Image img2; string image_name;
   loadImage(img2, image_name);

   if (img.width != img2.width || img.height != img2.height)
   {
        int choice;
        cout << "1 Resize and then Merge\n";
        cout << "2 Merge the common area between both\n";

        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();            
            cin.ignore(1000, '\n');  
            cout << "Invalid choice! Please enter 1 to resize or 2 to merge common area: ";
        }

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

void Rotate(Image& img){
    
    int choice2;
    cout << "\n--Please Select Filter From menu--\n";
    cout << "1- For Rotate_90   Filter\n";
    cout << "2- for Rotate_180  Filter\n";
    cout << "3- for Rotate_270  Filter\n";
    cout << "Enter your choice: ";
    
    while (!(cin >> choice2) || (choice2 != 1 && choice2 != 2 && choice2 != 3)) {
        cin.clear();            
        cin.ignore(1000, '\n');  
        cout << "Invalid choice! Please enter a valid choice: ";
    }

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

void DarkenandLighten(Image& img){
    int op;
    cout << "\n--Please Select Filter From menu--\n";
    cout << "1- Darken\n";
    cout << "2- Lighten\n";
    cout << "Enter your choice: ";
    cin>>op;
    if(op==1){
        for (int x=0 , w = img.width; x < w; ++x){
            for (int y=0 , h = img.height; y < h; ++y){
                for (int c =0;c<3;++c){
                    if((img(x,y,c) - 40) > 0){
                        img(x,y,c) -=40;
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
                        img(x,y,c) +=40;
                    }
                    else{
                        img(x,y,c) = 255;
                    }
                }
            }
        }
    }

}

void Crop(Image& img){
    int W,H,cx,cy,x,y;
    cout<<"please enter the starting point X,Y: ";
    cin>>x>>y;
    cout<<"Please enter the desired dimensions W*H : ";
    cin>>W>>H;
    while(x <= 0 || y <= 0 || W <= 0 || H <= 0 || (x+W) > img.width || (y+H) > img.height) {
        cout<<"invalid dimensions , try again.";
        cout<<"please enter the starting point X,Y: ";
        cin>>x>>y;
        cout<<"Please enter the desired dimensions W*H : ";
        cin>>W>>H;
    }
    Image cropped(W,H);
    for (cx = 0 ; cx < W ; cx++){
        for (cy=0 ; cy < H ;cy++){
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

void Frame(Image& img) {
    int frameType;
    cout << "\n--- Choose Frame Type ---\n";
    cout << "1. Simple Frame\n";
    cout << "2. Fancy Frame\n";
    cout << "Enter choice (1 or 2): ";

    while (!(cin >> frameType) || (frameType != 1 && frameType != 2)) {
        cout << "Invalid choice, please enter 1 or 2: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int size, choice;
    cout << "Enter the size of your frame (1-10): ";
    while (!(cin >> size) || size < 1 || size > 10) {
        cout << "Invalid size! Enter a value between 1 and 10: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "\n-- Enter the main color of the frame --\n";
    cout << "1- Red\n";
    cout << "2- Green\n";
    cout << "3- Blue\n";
    cout << "Enter your choice: ";

    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cout << "\nInvalid choice, please try again: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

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

void Resizing(Image& img){
    int newWidth, newHeight;

    cout << "Enter new width: ";
    while (!(cin >> newWidth) || newWidth <= 0 ) {
        cout << "Invalid dimension, please enter positive value: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    
    cout << "Enter new height: ";
    while (!(cin >> newHeight) || newHeight <= 0) {
        cout << "Invalid dimension, please enter positive value: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    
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

void Blur(Image& img){
    int w = img.width;
    int h = img.height;
    int choice;
    cout << "Please choose blur scale from(1-10): ";
    cin >> choice;
    vector<vector<long long>> arrRed(w+1,vector<long long>(h + 1, 0));
    vector<vector<long long>> arrGreen(w+1,vector<long long>(h + 1, 0));
    vector<vector<long long>> arrBlue(w+1,vector<long long>(h + 1, 0));

    for (int i = 1; i <= w; i++) {
        for (int j = 1; j <= h; j++) {
            unsigned char red = img.getPixel(i - 1, j - 1, 0);
            unsigned char green = img.getPixel(i - 1, j - 1, 1);
            unsigned char blue = img.getPixel(i - 1, j - 1, 2);

            arrRed[i][j] = red + arrRed[i - 1][j] + arrRed[i][j - 1] - arrRed[i - 1][j - 1];
            arrGreen[i][j] = green + arrGreen[i - 1][j] + arrGreen[i][j - 1] - arrGreen[i - 1][j - 1];
            arrBlue[i][j] = blue + arrBlue[i - 1][j] + arrBlue[i][j - 1] - arrBlue[i - 1][j - 1];
        }
    }
    
    for (int i = 1; i <= w; i++) {
        for (int j = 1; j <= h; j++) {
            
            int x1 = max<int>(1, i - choice);
            int y1 = max<int>(1, j - choice);
            int x2 = min<int>(w, i + choice);
            int y2 = min<int>(h, j + choice);

            long long count = (x2 - x1 + 1) * (y2 - y1 + 1);

            long long r_sum = arrRed[x2][y2] - arrRed[x1 - 1][y2] - arrRed[x2][y1 - 1] + arrRed[x1 - 1][y1 - 1];
            long long g_sum = arrGreen[x2][y2] - arrGreen[x1 - 1][y2] - arrGreen[x2][y1 - 1] + arrGreen[x1 - 1][y1 - 1];
            long long b_sum = arrBlue[x2][y2] - arrBlue[x1 - 1][y2] - arrBlue[x2][y1 - 1] + arrBlue[x1 - 1][y1 - 1];
            
            unsigned char blurred_r = r_sum / count;
            unsigned char blurred_g = g_sum / count;
            unsigned char blurred_b = b_sum / count;

            img.setPixel(i - 1, j - 1, 0, blurred_r);
            img.setPixel(i - 1, j - 1, 1, blurred_g);
            img.setPixel(i - 1, j - 1, 2, blurred_b);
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
    for (int j = 0; j < img.height; ++j) { // this nested  loops to fill background with white to avoid leftover pixels or garbage values
        for (int c = 0; c < 3; ++c) {
            result.setPixel(i, j, c, 0); 
            }
       }
}

for(int y=0 ; y<img.height ; y++){

    int shift =(img.height - 1 - y) * tangent;

     for(int x =0 ; x <img.width ; x++){

        int newX = x + shift + set_negative_pixels ; // make new column = old column + shift +0 for +ve angles
                                                     // make new column = old column + shift + set_negative_pexils for handling -ve pixels resulting from tan(-ve angle)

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
    int width = img.width;
    int height = img.height;
    int channels = img.channels;

    // Create a destination canvas of the same dimensions
    Image output(width, height);

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {

            // Frequency counter and RGB sum accumulators for each intensity level
            vector<int> intensityCount(numLevels, 0);
            vector<int> sumR(numLevels, 0);
            vector<int> sumG(numLevels, 0);
            vector<int> sumB(numLevels, 0);

            // 1. Iterate over the local neighborhood [-radius, +radius]
            for (int dx = -radius; dx <= radius; dx++) {
                for (int dy = -radius; dy <= radius; dy++) {
                    
                    int nx = x + dx;
                    int ny = y + dy;

                    // Boundary check to prevent reading out-of-bounds memory
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                        
                        int r = img(nx, ny, 0);
                        int g = img(nx, ny, 1);
                        int b = img(nx, ny, 2);

                        // Calculate brightness / luminance
                        int luminance = static_cast<int>(0.299 * r + 0.587 * g + 0.114 * b);

                        // Quantize luminance into one of the numLevels bins
                        int bin = (luminance * numLevels) / 256;
                        if (bin >= numLevels) bin = numLevels - 1; // Clamp boundary edge case

                        // Accumulate bin frequency and color sums
                        intensityCount[bin]++;
                        sumR[bin] += r;
                        sumG[bin] += g;
                        sumB[bin] += b;
                    }
                }
            }

            // 2. Find the intensity bin with the maximum frequency (most common tone)
            int maxBin = 0;
            int maxCount = 0;

            for (int i = 0; i < numLevels; i++) {
                if (intensityCount[i] > maxCount) {
                    maxCount = intensityCount[i];
                    maxBin = i;
                }
            }

            // 3. Compute average color for the most dominant bin and write to output
            if (maxCount > 0) {
                output(x, y, 0) = sumR[maxBin] / maxCount;
                output(x, y, 1) = sumG[maxBin] / maxCount;
                output(x, y, 2) = sumB[maxBin] / maxCount;
                
                // Copy Alpha channel if using 4-channel RGBA images
                if (channels == 4) {
                    output(x, y, 3) = img(x, y, 3);
                }
            }
        }
    }

    // Overwrite the original image reference with the output
    img = output;
}






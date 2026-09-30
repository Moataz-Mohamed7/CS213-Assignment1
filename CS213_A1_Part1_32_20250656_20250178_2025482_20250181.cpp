#include "Image_Class.h"
#include <iostream>

using namespace std;

void loadImage(Image& img);
void saveImage(Image& img);

void Grayscale(Image& img);
void Flip(Image& img);
void Merge(Image& img);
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


void loadImage(Image& img){
    string Path;
    cout << "Enter image name (with extension): ";
    cin >> Path;
    img.loadNewImage(Path);
}

void saveImage(Image& img){
    string Path;
    cout << "Enter new image name (with extension.jpg/ .png/ .bmp/): ";
    cin >> Path;
    img.saveImage(Path);
    cout << "Image saved to: " << Path << endl;
}


void Grayscale(Image& img){

}

void Flip(Image& img){

}

void Merge(Image& img){

}

void WanoLight(Image& img){

}

void BlackandWhite(Image& img){
    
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
	
}

Image Rotate_90(Image& img) {
	Image filtered(img.height, img.width);
	for (int i = 0; i < img.height; ++i) {
		for (int j = 0; j < img.width; ++j) {
			for (int k = 0; k < 3; ++k) {
				filtered.setPixel(img.height - 1 - i, j, k, (img.getPixel(j, i, k)));


			}

		}
	}
	return filtered;
}
Image Rotate_180(Image& img) {
	Image filtered(img.width, img.height);
	for (int i = 0; i < img.height; ++i) {
		for (int j = 0; j < img.width; ++j) {
			for (int k = 0; k < 3; ++k) {
				filtered.setPixel(img.width - 1 - j, img.height - 1 - i, k, (img.getPixel(j, i, k)));


			}

		}
	}

	return filtered;
}
Image Rotate_270(Image& img) {
	Image filtered(img.height, img.width);
	for (int i = 0; i < img.height; ++i) {
		for (int j = 0; j < img.width; ++j) {
			for (int k = 0; k < 3; ++k) {
				filtered.setPixel(i, img.width - 1 - j, k, (img.getPixel(j, i, k)));


			}

		}
	}
	return filtered;


}

void Rotate(Image& img){
int choice2;
cout << "Select Filter:\n";
cout << "90  for Rotate_90  Filter\n";
cout << "180 for Rotate_180  Filter\n";
cout << "270 for Rotate_270  Filter\n";
cout << "Enter choice2: ";
cin >> choice2;

Image filtered;

if (choice2 == 90) {
	filtered = Rotate_90(img);
}
else if (choice2 == 180) {
	filtered = Rotate_180(img);
}
else if (choice2 == 270) {
	filtered = Rotate_270(img);
}
img = filtered;

}

void DetectEdges(Image& img){

}

void OldTVEffect(Image& img){

}

void Invert(Image& img){

}

void DarkenandLighten(Image& img){

}

void Crop(Image& img){

}

void Purple(Image& img){

}

void Frame(Image& img){

}

void Resizing(Image& img){

}

void Blur(Image& img){

}

void Infrared(Image& img){

}




int main(){
    Image CurrentImage;
    string choice;

    cout << "Welcome to Baby Photoshop!\n";
    cout << "Please load an image.\n";

    while(true){
        cout << "\n----Menu----\n";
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
        cout << "s. Save image\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == "1"){
            char save;
            cout << "Save current image before loading new image? (y/n): ";
            cin >> save;
            if ( save =='y' || save == 'Y' ){
                saveImage(CurrentImage);
            }
            loadImage(CurrentImage);
        }
            else if( choice == "2" ){
                Grayscale(CurrentImage);
            }
            else if( choice == "3" ){
                BlackandWhite(CurrentImage);
            }
            else if( choice == "4" ){
                Invert(CurrentImage);
            }
            else if( choice == "5" ){
                Flip(CurrentImage);
            }
            else if( choice == "6" ){
                Rotate(CurrentImage);
            }
            else if( choice == "7" ){
                DarkenandLighten(CurrentImage);
            }
            else if( choice == "8" ){
                Crop(CurrentImage);
            }
            else if( choice == "9" ){
                Frame(CurrentImage);
            }
            else if( choice == "10" ){
                DetectEdges(CurrentImage);
            }
            else if( choice == "11" ){
                Resizing(CurrentImage);
            }
            else if( choice == "12" ){
                Blur(CurrentImage);
            }
            else if( choice == "13" ){
                WanoLight(CurrentImage);
            }
            else if( choice == "14" ){
                Purple(CurrentImage);
            }
            else if( choice == "15" ){
                Infrared(CurrentImage);
            }
            else if( choice == "16" ){
                Merge(CurrentImage);
            }
            else if( choice == "17" ){
                OldTVEffect(CurrentImage);
            }
            else if( choice == "s" || choice == "S"){
                saveImage(CurrentImage);
            }
            else if( choice == "0" ){
                char save;
                cout << "Save before exit? (y/n): ";
                cin >> save;
                if( save == 'y' || save == 'Y'){
                    saveImage(CurrentImage);
                }
                    break;
            }
            else{
                cout << "Invalid choice!\n";
            }
            
        }
        
        return 0;
    }

    


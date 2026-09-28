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
    img.loadImage(Path);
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

}

void Rotate(Image& img){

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

    


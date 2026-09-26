#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include"Image_Class.h"
#include<cmath>
#include<algorithm>
using namespace std;

void BlackAndWhite(Image& img, Image& filtered)
{
	string filename;
	cout << "Pls enter colored image name to turn to Black and White filter: ";
	cin >> filename;
	img.loadNewImage(filename);
	filtered = img;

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
				filtered.setPixel(i, j, 0, 255);
				filtered.setPixel(i, j, 1, 255);
				filtered.setPixel(i, j, 2, 255);
			}
			else {
				filtered.setPixel(i, j, 0, 0);
				filtered.setPixel(i, j, 1, 0);
				filtered.setPixel(i, j, 2, 0);

			}
		}
	}
	cout << "Plz enter image name to store new image\n";
	cout << "and determine extension .jpg, .bmp, .png, .tga: ";

	cin >> filename;
	filtered.saveImage(filename);


}
//
//
	int main() {
		Image img, filtered;
		int choice ,choice2;
	    char again;

			do {
				
				cout << "Select Filter:\n";
				cout << "2. Black and White Filter\n";
				cout << "4. Rotate Filter\n";
				cout << "10. Edge Detection Filter\n";
				cout << "14. Old TV Filter\n";
				
				cout << "Enter choice: ";
				cin >> choice;
				if (choice == 2) {
					cout << "Applying Black and White Filter...\n";
					BlackAndWhite(img, filtered);
				}
				
				
			   

				cout << "Do you want to apply another filter? (y/n): ";
				cin >> again;

			} while (again == 'y' || again == 'Y');

			return 0;

}
	
	
	














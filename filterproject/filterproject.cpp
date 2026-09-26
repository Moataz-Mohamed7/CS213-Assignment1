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



/*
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
Image Rotate_filter(Image& img, int& choice2) {
	Image filtered;
	string filename;
	cout << "Pls enter colored image name to turn to Rotate_filter: ";
	cin >> filename;
	img.loadNewImage(filename);
	if (choice2 == 90) {
		filtered = Rotate_90(img);
	}
	else if (choice2 == 180) {
		filtered = Rotate_180(img);
	}
	else if (choice2 == 270) {
		filtered = Rotate_270(img);
	}
	cout << "Plz enter image name to store new image\n";
	cout << "and determine extension .jpg, .bmp, .png, .tga: ";
	cin >> filename;
	filtered.saveImage(filename);
	return filtered;

}








void EdgeDection(Image& img, Image& filtered)
{
	string filename;
	cout << "Pls enter colored image name to turn to EdgeDection filter: ";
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

		}
	}
	for (int i = 1; i < img.width - 1; ++i) {
		for (int j = 1; j < img.height - 1; ++j) {
			int thresholed = 30;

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

	cout << "Plz enter image name to store new image\n";
	cout << "and determine extension .jpg, .bmp, .png, .tga: ";

	cin >> filename;
	filtered.saveImage(filename);


}
void old_Tv(Image& img, Image& filtered) {
	
	string filename;
	cout << "Pls enter colored image name to turn to Old_Tv filter: ";
	cin >> filename;
	img.loadNewImage(filename);
	filtered = img;
	for (int i = 0; i < img.width; ++i) {
		unsigned img_filtered = 0;
		for (int j = 0; j < img.height; ++j) {
			int r = filtered(i, j,0) + 25;
			int g = filtered(i, j, 1) -15;
			int b = filtered(i, j, 2) - 30;

			if (j % 2 == 1) {
				 r *= 0.6;
				 g *= 0.6;
				 b *= 0.6;
			}

			r = max(0, min(r, 255));
			g = max(0, min(g, 255));
			b = max(0, min(b, 255));

				filtered.setPixel(i, j, 0, r);
				filtered.setPixel(i, j, 1, g);
				filtered.setPixel(i, j, 2, b);


	
		}
	}

	cout << "Plz enter image name to store new image\n";
	cout << "and determine extension .jpg, .bmp, .png, .tga: ";

	cin >> filename;
	filtered.saveImage(filename);
}

*/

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
				/*
				else if (choice == 4) {
					cout << "Applying  Rotate Filter...\n";
					cout << "Select Filter:\n";
					cout << "90  for Rotate_90  Filter\n";
					cout << "180 for Rotate_180  Filter\n";
					cout << "270 for Rotate_270  Filter\n";
					cout << "Enter choice2: ";
					cin >> choice2;

					filtered = Rotate_filter(img, choice2);
				}

			   else if (choice == 10) {
					cout << "Applying Edge Detection Filter...\n";
					EdgeDection(img, filtered);

				}

			   else if (choice == 14) {
				   cout << "Applying Old TV Filter...\n";
				   old_Tv(img, filtered);
			   }
			   */

				cout << "Do you want to apply another filter? (y/n): ";
				cin >> again;

			} while (again == 'y' || again == 'Y');

			return 0;

}
	
	
	














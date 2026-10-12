# Baby Photoshop

BabyPhotoshop built in two ways:

| Version | What it is | Folder |
|---|---|---|
| **Console** | Menu-driven C++ program (17 filters) | [`BabyPhotoshop_Console/`](BabyPhotoshop_Console) |
| **GUI** | Qt 6 desktop app with live preview, Undo and themes (18 filters). A ready-to-run Windows build is included | [`BabyPhotoshop_Qt/`](BabyPhotoshop_Qt) |

![GUI screenshot](CS213-Assignment1/BabyPhotoshop_Qt/images/Screenshot.png)


## Try it now (no installation)

**GUI (Windows 64-bit):**

1. Clone the repo, or download it as a ZIP and extract everything.
2. Open `BabyPhotoshop_Qt/app/BabyPhotoshop.exe`.

Windows may show "Windows protected your PC" because the app is not code-signed: click **More info**, then **Run anyway**. Keep the exe inside its `app` folder, it needs the files next to it.

**Console:** needs a C++17 compiler. See [`BabyPhotoshop_Console/README.md`](BabyPhotoshop_Console/README.md).

## Filters

| Filter | Description | Console | GUI |
|---|---|:---:|:---:|
| Grayscale | Shades of gray | yes | yes |
| Black & White | Pure black and white | yes | yes |
| Invert | Negative | yes | yes |
| Flip | Horizontal or vertical mirror | yes | yes |
| Rotate | 90, 180 or 270 degrees | yes | yes |
| Darken / Lighten | Darker or lighter | yes | yes |
| Crop | Cut out a rectangle | yes | yes |
| Frame | Simple or fancy frame, in a chosen color | yes | yes |
| Detect Edges | Edge lines on white | yes | yes |
| Resize | New width and height | yes | yes |
| Blur | Box blur, strength 1-10 | yes | yes |
| Wano Light | Warm yellow tint | yes | yes |
| Purple | Purple tone | yes | yes |
| Infrared | Infrared look | yes | yes |
| Merge | Blend two images, even with different sizes | yes | yes |
| Old TV | Scan lines and noise | yes | yes |
| Skew | Slant the image by an angle | yes | yes |
| Oil Paint | Oil painting effect (radius and intensity levels) | no | yes |

The GUI also adds Open / Save / Save As, Undo (last 20 steps), Reset to original, and 8 color themes (View > Theme).


 

 

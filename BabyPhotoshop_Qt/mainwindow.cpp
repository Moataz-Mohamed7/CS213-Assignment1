#include "mainwindow.h"
#include "filters.h"

#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QSpinBox>
#include <QStatusBar>
#include <QStringList>
#include <QVBoxLayout>
#include <exception>
#include <QActionGroup>

namespace {

struct Theme {
    const char* name;
    const char* window;        // background of the main window
    const char* panel;         // side panel, menus, input boxes
    const char* imageArea;     // area behind the picture
    const char* text;          // main text color
    const char* muted;         // secondary text color
    const char* accent;        // buttons
    const char* accentHover;   // button when mouse is over it
    const char* accentPressed; // button while pressed
    const char* border;        // thin lines and borders
};

const Theme kThemes[] = {
    // name              window     panel      imageArea  text       muted      accent     hover      pressed    border
    { "Midnight Purple", "#14121f", "#1d1a2e", "#0e0c18", "#ece8f7", "#8d86a8", "#8b5cf6", "#a78bfa", "#7c3aed", "#34304d" },
    { "Ocean Blue",      "#0f1720", "#162330", "#0a1118", "#e6f0f7", "#7f94a6", "#3b82f6", "#60a5fa", "#2563eb", "#26384a" },
    { "Emerald Dark",    "#0f1a17", "#15251f", "#0a1210", "#e6f4ee", "#7fa093", "#10b981", "#34d399", "#059669", "#234036" },
    { "Sunset",          "#1c1517", "#271c20", "#130d0f", "#f7ece8", "#a88c86", "#f97316", "#fb923c", "#ea580c", "#4a3036" },
    { "Cyber Pink",      "#160f1c", "#21162b", "#0d0811", "#f5e9fb", "#a58bb5", "#ec4899", "#f472b6", "#db2777", "#3d2a4d" },
    { "Graphite",        "#1b1c1f", "#232427", "#111214", "#e8e9ec", "#8b8d94", "#0ea5e9", "#38bdf8", "#0284c7", "#37393f" },
    { "Clean Light",     "#f3f4f8", "#ffffff", "#e4e6ee", "#1f2430", "#6b7280", "#4f46e5", "#6366f1", "#4338ca", "#d5d8e2" },
    { "Purple and Green","#2a1040", "#37175a", "#1d0a30", "#f3eafc", "#bda3d9", "#16a34a", "#22c55e", "#15803d", "#55307f" },
    };

constexpr int kThemeCount = static_cast<int>(sizeof(kThemes) / sizeof(kThemes[0]));

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    resize(1100, 700);
    createCentralArea();   // لازم الأول: بيعمل imageLabel_ والأزرار
    createMenus();         // بيعمل عناصر القوايم اللي updateUi بتستخدمها
    applyStyle();          // الستايل
    updateUi();            // لازم آخر واحد: بيعتمد على اللي قبله
}

// ---------------------------------------------------------------------
// Layout: [ filters panel | image ]
// ---------------------------------------------------------------------
void MainWindow::createCentralArea()
{
    auto* central = new QWidget(this);
    auto* mainLayout = new QHBoxLayout(central);

    // ----- left side: the filter buttons -----
    auto* panel = new QWidget;
    panel->setObjectName("sidePanel");
    panelLayout_ = new QVBoxLayout(panel);
    panelLayout_->addWidget(new QLabel("<b>Filters</b>"));

    // Filters that need no extra input: one click and done
    addFilterButton("Grayscale",     Filters::grayscale);
    addFilterButton("Black && White", Filters::blackAndWhite);   // && shows a single &
    addFilterButton("Invert",        Filters::invert);
    addFilterButton("Detect Edges",  Filters::detectEdges);
    addFilterButton("Wano Light",    Filters::wanoLight);
    addFilterButton("Purple",        Filters::purple);
    addFilterButton("Infrared",      Filters::infrared);
    addFilterButton("Old TV",        Filters::oldTV);

    panelLayout_->addSpacing(10);
    panelLayout_->addWidget(new QLabel("<b>Filters with options</b>"));

    // These open a small dialog first, then run the filter
    addDialogButton("Flip",             &MainWindow::flipFilter);
    addDialogButton("Rotate",           &MainWindow::rotateFilter);
    addDialogButton("Darken / Lighten", &MainWindow::darkenLightenFilter);
    addDialogButton("Crop",             &MainWindow::cropFilter);
    addDialogButton("Frame",            &MainWindow::frameFilter);
    addDialogButton("Resize",           &MainWindow::resizeFilter);
    addDialogButton("Blur",             &MainWindow::blurFilter);
    addDialogButton("Merge",            &MainWindow::mergeFilter);
    addDialogButton("Skew",             &MainWindow::skewFilter);
    addDialogButton("Oil Paint", &MainWindow::oilPaintFilter);

    panelLayout_->addStretch();   // pushes the buttons to the top

    // Scroll area so the panel still works on small screens
    auto* scroll = new QScrollArea;
    scroll->setWidget(panel);
    scroll->setWidgetResizable(true);
    scroll->setFixedWidth(240);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // ----- right side: the image -----
    imageLabel_ = new QLabel("Open an image from File > Open");
    imageLabel_->setAlignment(Qt::AlignCenter);
    imageLabel_->setObjectName("imageArea");    // "Ignored" = the label never forces the window to grow because of a big picture
    imageLabel_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel_->setMinimumSize(300, 300);

    mainLayout->addWidget(scroll);
    mainLayout->addWidget(imageLabel_, 1);   // 1 = takes all the remaining space
    setCentralWidget(central);
}

// Creates one button and connects it to a filter function
void MainWindow::addFilterButton(const QString& text, FilterFunc filter)
{
    auto* button = new QPushButton(text);
    panelLayout_->addWidget(button);

    connect(button, &QPushButton::clicked, this, [this, filter]() {
        applyFilter(filter);
    });
}

// Same idea, but the button calls one of our own functions (which opens a dialog)
void MainWindow::addDialogButton(const QString& text, void (MainWindow::*handler)())
{
    auto* button = new QPushButton(text);
    panelLayout_->addWidget(button);
    connect(button, &QPushButton::clicked, this, handler);
}

// ---------------------------------------------------------------------
// Menus
// ---------------------------------------------------------------------
void MainWindow::createMenus()
{
    QMenu* fileMenu = menuBar()->addMenu("&File");

    QAction* openAct = fileMenu->addAction("&Open...");
    openAct->setShortcut(QKeySequence::Open);
    connect(openAct, &QAction::triggered, this, &MainWindow::openImage);

    saveAct_ = fileMenu->addAction("&Save");
    saveAct_->setShortcut(QKeySequence::Save);
    connect(saveAct_, &QAction::triggered, this, &MainWindow::saveImage);

    saveAsAct_ = fileMenu->addAction("Save &As...");
    saveAsAct_->setShortcut(QKeySequence("Ctrl+Shift+S"));
    connect(saveAsAct_, &QAction::triggered, this, &MainWindow::saveImageAs);

    fileMenu->addSeparator();

    QAction* exitAct = fileMenu->addAction("E&xit");
    exitAct->setShortcut(QKeySequence("Ctrl+Q"));
    connect(exitAct, &QAction::triggered, this, &QWidget::close);

    QMenu* editMenu = menuBar()->addMenu("&Edit");

    undoAct_ = editMenu->addAction("&Undo");
    undoAct_->setShortcut(QKeySequence::Undo);
    connect(undoAct_, &QAction::triggered, this, &MainWindow::undo);

    resetAct_ = editMenu->addAction("&Reset to original");
    resetAct_->setShortcut(QKeySequence("Ctrl+R"));
    connect(resetAct_, &QAction::triggered, this, &MainWindow::resetImage);
    QMenu* viewMenu = menuBar()->addMenu("&View");
    QMenu* themeMenu = viewMenu->addMenu("&Theme");
    auto* themeGroup = new QActionGroup(this);
    themeGroup->setExclusive(true);
    for (int i = 0; i < kThemeCount; ++i) {
        QAction* act = themeMenu->addAction(kThemes[i].name);
        act->setCheckable(true);
        act->setChecked(i == themeIndex_);
        themeGroup->addAction(act);
        connect(act, &QAction::triggered, this, [this, i]() { setTheme(i); });
    }
}


// ---------------------------------------------------------------------
// Open / Save
// ---------------------------------------------------------------------
void MainWindow::openImage()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Open Image", QString(), "Images (*.png *.jpg *.jpeg *.bmp)");
    if (path.isEmpty())
        return;   // user pressed Cancel

    QImage img;
    if (!img.load(path)) {
        QMessageBox::warning(this, "Error", "Could not load this image.");
        return;
    }

    // Same format your Image class uses: 3 bytes per pixel (R, G, B)
    current_ = img.convertToFormat(QImage::Format_RGB888);
    original_ = current_;
    currentPath_ = path;
    history_.clear();

    showImage();
    updateUi();
}

void MainWindow::saveImage()
{
    if (current_.isNull() || currentPath_.isEmpty())
        return;

    auto answer = QMessageBox::question(
        this, "Save", "Overwrite the original file?\n" + currentPath_);
    if (answer != QMessageBox::Yes)
        return;

    if (!current_.save(currentPath_, nullptr, 95))
        QMessageBox::warning(this, "Error", "Could not save the image.");
}

void MainWindow::saveImageAs()
{
    if (current_.isNull())
        return;

    QString path = QFileDialog::getSaveFileName(
        this, "Save Image As", currentPath_,
        "PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)");
    if (path.isEmpty())
        return;

    if (QFileInfo(path).suffix().isEmpty())
        path += ".png";   // user typed a name with no extension

    if (!current_.save(path, nullptr, 95)) {
        QMessageBox::warning(this, "Error", "Could not save the image.");
        return;
    }

    currentPath_ = path;
    updateUi();
}

// ---------------------------------------------------------------------
// Applying filters, Undo, Reset
// ---------------------------------------------------------------------
void MainWindow::applyFilter(const FilterFunc& filter)
{
    if (!requireImage())
        return;

    QImage result;
    QApplication::setOverrideCursor(Qt::WaitCursor);   // hourglass while working
    try {
        result = filter(current_);
    } catch (const std::exception& e) {
        QApplication::restoreOverrideCursor();
        QMessageBox::critical(this, "Filter error", e.what());
        return;
    }
    QApplication::restoreOverrideCursor();

    if (result.isNull())
        return;

    history_.push_back(current_);          // remember the old version for Undo
    if (history_.size() > 20)
        history_.erase(history_.begin());  // keep only the last 20 steps

    current_ = result;
    showImage();
    updateUi();
}

void MainWindow::undo()
{
    if (history_.empty())
        return;

    current_ = history_.back();
    history_.pop_back();
    showImage();
    updateUi();
}

void MainWindow::resetImage()
{
    if (original_.isNull())
        return;

    history_.push_back(current_);   // so Reset itself can be undone
    if (history_.size() > 20)
        history_.erase(history_.begin());

    current_ = original_;
    showImage();
    updateUi();
}

// ---------------------------------------------------------------------
// Display helpers
// ---------------------------------------------------------------------
void MainWindow::showImage()
{
    if (current_.isNull()) {
        imageLabel_->setPixmap(QPixmap());
        imageLabel_->setText("Open an image from File > Open");
        return;
    }

    // Scale the picture to fit the label while keeping its proportions
    QPixmap pix = QPixmap::fromImage(current_);
    imageLabel_->setPixmap(
        pix.scaled(imageLabel_->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (imageLabel_)
        showImage();   // re-scale the picture to the new window size
}

// Enables/disables menu items and updates title + status bar
void MainWindow::updateUi()
{
    const bool hasImage = !current_.isNull();

    saveAct_->setEnabled(hasImage && !currentPath_.isEmpty());
    saveAsAct_->setEnabled(hasImage);
    undoAct_->setEnabled(!history_.empty());
    resetAct_->setEnabled(hasImage && !history_.empty());

    if (hasImage) {
        setWindowTitle("Baby Photoshop - " + QFileInfo(currentPath_).fileName());
        statusBar()->showMessage(
            QString("%1 x %2").arg(current_.width()).arg(current_.height()));
    } else {
        setWindowTitle("Baby Photoshop");
        statusBar()->showMessage("No image loaded");
    }
}

// =====================================================================
// Filters with options: ask the user (this replaces your old cin),
// then hand the answers to the filter through a lambda.
// =====================================================================

// Shows a message and returns false when no image is open
bool MainWindow::requireImage()
{
    if (current_.isNull()) {
        QMessageBox::information(this, "No image", "Please open an image first (File > Open).");
        return false;
    }
    return true;
}

void MainWindow::flipFilter()
{
    if (!requireImage())
        return;

    QStringList options = {"Horizontal (left <-> right)", "Vertical (top <-> bottom)"};
    bool ok = false;
    QString item = QInputDialog::getItem(
        this, "Flip", "How to flip your image:", options, 0, false, &ok);
    if (!ok)
        return;   // Cancel

    int choice = int(options.indexOf(item)) + 1;   // 1 or 2, exactly what Flip() expects
    applyFilter([choice](const QImage& img) { return Filters::flip(img, choice); });
}

void MainWindow::rotateFilter()
{
    if (!requireImage())
        return;

    QStringList options = {"90 degrees clockwise", "180 degrees", "270 degrees clockwise"};
    bool ok = false;
    QString item = QInputDialog::getItem(
        this, "Rotate", "Rotate by:", options, 0, false, &ok);
    if (!ok)
        return;

    int choice = int(options.indexOf(item)) + 1;   // 1 = 90, 2 = 180, 3 = 270
    applyFilter([choice](const QImage& img) { return Filters::rotate(img, choice); });
}

void MainWindow::darkenLightenFilter()
{
    if (!requireImage())
        return;

    QStringList options = {"Darken", "Lighten"};
    bool ok = false;
    QString item = QInputDialog::getItem(
        this, "Darken / Lighten", "Choose:", options, 0, false, &ok);
    if (!ok)
        return;

    int op = int(options.indexOf(item)) + 1;   // 1 = darken, 2 = lighten
    applyFilter([op](const QImage& img) { return Filters::darkenAndLighten(img, op); });
}

void MainWindow::cropFilter()
{
    if (!requireImage())
        return;

    const int imgW = current_.width();
    const int imgH = current_.height();

    // A custom dialog: 4 number boxes (SpinBox) in a form
    QDialog dialog(this);
    dialog.setWindowTitle("Crop");

    auto* xSpin = new QSpinBox;
    xSpin->setRange(0, imgW - 1);
    auto* ySpin = new QSpinBox;
    ySpin->setRange(0, imgH - 1);
    auto* wSpin = new QSpinBox;
    wSpin->setRange(1, imgW);
    wSpin->setValue(imgW);
    auto* hSpin = new QSpinBox;
    hSpin->setRange(1, imgH);
    hSpin->setValue(imgH);

    // Keep the crop area INSIDE the image: when X moves, the max width shrinks
    connect(xSpin, &QSpinBox::valueChanged, &dialog,
            [wSpin, imgW](int x) { wSpin->setMaximum(imgW - x); });
    connect(ySpin, &QSpinBox::valueChanged, &dialog,
            [hSpin, imgH](int y) { hSpin->setMaximum(imgH - y); });

    auto* form = new QFormLayout(&dialog);
    form->addRow("Start X:", xSpin);
    form->addRow("Start Y:", ySpin);
    form->addRow("Width:", wSpin);
    form->addRow("Height:", hSpin);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    int x = xSpin->value();
    int y = ySpin->value();
    int w = wSpin->value();
    int h = hSpin->value();
    applyFilter([x, y, w, h](const QImage& img) { return Filters::crop(img, x, y, w, h); });
}

void MainWindow::frameFilter()
{
    if (!requireImage())
        return;

    QDialog dialog(this);
    dialog.setWindowTitle("Frame");

    auto* typeBox = new QComboBox;
    typeBox->addItems({"Simple", "Fancy"});
    auto* sizeSpin = new QSpinBox;
    sizeSpin->setRange(1, 10);
    sizeSpin->setValue(3);
    auto* colorBox = new QComboBox;
    colorBox->addItems({"Red", "Green", "Blue"});

    auto* form = new QFormLayout(&dialog);
    form->addRow("Frame type:", typeBox);
    form->addRow("Size (1-10):", sizeSpin);
    form->addRow("Color:", colorBox);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    int frameType = typeBox->currentIndex() + 1;   // 1 = simple, 2 = fancy
    int size = sizeSpin->value();
    int color = colorBox->currentIndex() + 1;      // 1 = red, 2 = green, 3 = blue
    applyFilter([frameType, size, color](const QImage& img) {
        return Filters::frame(img, frameType, size, color);
    });
}

void MainWindow::resizeFilter()
{
    if (!requireImage())
        return;

    bool ok = false;
    int w = QInputDialog::getInt(this, "Resize", "New width (pixels):",
                                 current_.width(), 1, 4000, 1, &ok);
    if (!ok)
        return;

    int h = QInputDialog::getInt(this, "Resize", "New height (pixels):",
                                 current_.height(), 1, 4000, 1, &ok);
    if (!ok)
        return;

    applyFilter([w, h](const QImage& img) { return Filters::resizeImage(img, w, h); });
}

void MainWindow::blurFilter()
{
    if (!requireImage())
        return;

    bool ok = false;
    int radius = QInputDialog::getInt(this, "Blur", "Blur strength (1 - 10):",
                                      3, 1, 10, 1, &ok);
    if (!ok)
        return;

    applyFilter([radius](const QImage& img) { return Filters::blur(img, radius); });
}

void MainWindow::mergeFilter()
{
    if (!requireImage())
        return;

    // The second image comes from a file dialog (this replaces loadImage + cin)
    QString path = QFileDialog::getOpenFileName(
        this, "Choose the second image", QString(), "Images (*.png *.jpg *.jpeg *.bmp)");
    if (path.isEmpty())
        return;

    QImage other;
    if (!other.load(path)) {
        QMessageBox::warning(this, "Error", "Could not load the second image.");
        return;
    }
    other = other.convertToFormat(QImage::Format_RGB888);

    // We only ask about sizes when they differ (same as your original code)
    int choice = 1;
    if (other.size() != current_.size()) {
        QStringList options = {"Resize both images to the larger size",
                               "Merge only the common area"};
        bool ok = false;
        QString item = QInputDialog::getItem(
            this, "Merge", "The images have different sizes. What do you want to do?",
            options, 0, false, &ok);
        if (!ok)
            return;
        choice = int(options.indexOf(item)) + 1;   // 1 = resize, 2 = common area
    }

    applyFilter([other, choice](const QImage& img) {
        return Filters::merge(img, other, choice);
    });
}

void MainWindow::skewFilter()
{
    if (!requireImage())
        return;

    // Limited to +-60: tan() explodes near 90 degrees and the result image
    // would become enormous (tan(89) is about 57 times the image height).
    bool ok = false;
    double angle = QInputDialog::getDouble(this, "Skew", "Angle in degrees (-60 to 60):",
                                           20.0, -60.0, 60.0, 1, &ok);
    if (!ok)
        return;

    applyFilter([angle](const QImage& img) { return Filters::skew(img, angle); });
}
void MainWindow::oilPaintFilter()
{
    if (!requireImage())
        return;

    QDialog dialog(this);
    dialog.setWindowTitle("Oil Paint");

    auto* radiusSpin = new QSpinBox;
    radiusSpin->setRange(1, 10);
    radiusSpin->setValue(3);
    auto* levelsSpin = new QSpinBox;
    levelsSpin->setRange(2, 256);
    levelsSpin->setValue(20);

    auto* form = new QFormLayout(&dialog);
    form->addRow("Radius (1-10):", radiusSpin);
    form->addRow("Intensity levels (2-256):", levelsSpin);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    int radius = radiusSpin->value();
    int levels = levelsSpin->value();
    applyFilter([radius, levels](const QImage& img) {
        return Filters::oilPaint(img, radius, levels);
    });
}
void MainWindow::setTheme(int index)
{
    if (index < 0 || index >= kThemeCount)
        return;
    themeIndex_ = index;
    applyStyle();
}

void MainWindow::applyStyle()
{
    const Theme& t = kThemes[themeIndex_];

    // ====== numbers you can change freely ======
    const int radius   = 10;   // roundness of buttons and areas (0 = square)
    const int padV     = 9;    // button height (vertical padding)
    const int padH     = 14;   // button width (horizontal padding)
    const int fontSize = 0;    // 0 = default font. Try 14 LAST, after everything else works
    // ===========================================

    const int smallRadius = qMax(2, radius - 4);

    QString css = R"CSS(
QMainWindow, QDialog { background: @window@; }
QWidget { color: @text@; }

#sidePanel { background: @panel@; }
QScrollArea { background: @panel@; border: none; }

QLabel#imageArea {
    background: @imageArea@;
    color: @muted@;
    border-radius: @radius@px;
}

QPushButton {
    background: @accent@;
    color: white;
    border: none;
    border-radius: @radius@px;
    padding: @padV@px @padH@px;
}
QPushButton:hover    { background: @accentHover@; }
QPushButton:pressed  { background: @accentPressed@; }
QPushButton:disabled { background: @border@; color: @muted@; }

QMenuBar { background: @panel@; }
QMenuBar::item { padding: 6px 12px; background: transparent; }
QMenuBar::item:selected { background: @accent@; border-radius: 6px; }
QMenu { background: @panel@; border: 1px solid @border@; padding: 4px; }
QMenu::item { padding: 6px 24px; border-radius: 6px; }
QMenu::item:selected { background: @accent@; color: white; }
QMenu::item:disabled { color: @muted@; }
QMenu::separator { height: 1px; background: @border@; margin: 4px 8px; }

QStatusBar { background: @panel@; color: @muted@; }

QSpinBox, QComboBox {
    background: @panel@;
    border: 1px solid @border@;
    border-radius: @smallRadius@px;
    padding: 4px 8px;
}
QSpinBox:focus, QComboBox:focus { border: 1px solid @accent@; }
QComboBox QAbstractItemView {
    background: @panel@;
    color: @text@;
    selection-background-color: @accent@;
    border: 1px solid @border@;
}

QScrollBar:vertical { background: transparent; width: 10px; margin: 0; }
QScrollBar::handle:vertical { background: @border@; border-radius: 5px; min-height: 24px; }
QScrollBar::handle:vertical:hover { background: @muted@; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
)CSS";

    // Replace each @token@ with the theme value
    auto put = [&css](const char* token, const QString& value) {
        css.replace(QString(token), value);
    };
    put("@window@",        t.window);
    put("@panel@",         t.panel);
    put("@imageArea@",     t.imageArea);
    put("@text@",          t.text);
    put("@muted@",         t.muted);
    put("@accent@",        t.accent);
    put("@accentHover@",   t.accentHover);
    put("@accentPressed@", t.accentPressed);
    put("@border@",        t.border);
    put("@radius@",        QString::number(radius));
    put("@smallRadius@",   QString::number(smallRadius));
    put("@padV@",          QString::number(padV));
    put("@padH@",          QString::number(padH));

    if (fontSize > 0)
        css += QString("QWidget { font-size: %1px; }").arg(fontSize);

    setStyleSheet(css);
}
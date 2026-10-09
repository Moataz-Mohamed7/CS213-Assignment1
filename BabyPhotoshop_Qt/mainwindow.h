#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <functional>
#include <vector>

class QLabel;
class QVBoxLayout;
class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    // Called by Qt every time the window size changes (we re-scale the picture here)
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void openImage();
    void saveImage();
    void saveImageAs();
    void undo();
    void resetImage();

private:
    // A "filter" = any function that takes a QImage and returns a new QImage
    using FilterFunc = std::function<QImage(const QImage&)>;

    void createCentralArea();
    void createMenus();
    void addFilterButton(const QString& text, FilterFunc filter);
    void applyFilter(const FilterFunc& filter);
    void showImage();
    void updateUi();
    void applyStyle();
    bool requireImage();
    void addDialogButton(const QString& text, void (MainWindow::*handler)());
    void setTheme(int index);
    int themeIndex_ = 0;   // which theme is active (0 = the first one)
    // Filters that first ask the user for input (a dialog), then run
    void flipFilter();
    void rotateFilter();
    void darkenLightenFilter();
    void cropFilter();
    void frameFilter();
    void resizeFilter();
    void blurFilter();
    void mergeFilter();
    void skewFilter();
    void oilPaintFilter();

    QImage current_;               // the image we are editing right now
    QImage original_;              // the image as it was when opened (for Reset)
    QString currentPath_;          // file path of the opened/saved image
    std::vector<QImage> history_;  // previous versions (for Undo)

    QLabel* imageLabel_ = nullptr;
    QVBoxLayout* panelLayout_ = nullptr;

    QAction* saveAct_ = nullptr;
    QAction* saveAsAct_ = nullptr;
    QAction* undoAct_ = nullptr;
    QAction* resetAct_ = nullptr;
};

#endif // MAINWINDOW_H
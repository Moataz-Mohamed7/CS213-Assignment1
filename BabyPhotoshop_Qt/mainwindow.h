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
  
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void openImage();
    void saveImage();
    void saveImageAs();
    void undo();
    void resetImage();

private:
  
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
    int themeIndex_ = 0;   
  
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

    QImage current_;              
    QImage original_;              
    QString currentPath_;          
    std::vector<QImage> history_;   

    QLabel* imageLabel_ = nullptr;
    QVBoxLayout* panelLayout_ = nullptr;

    QAction* saveAct_ = nullptr;
    QAction* saveAsAct_ = nullptr;
    QAction* undoAct_ = nullptr;
    QAction* resetAct_ = nullptr;
};

#endif  
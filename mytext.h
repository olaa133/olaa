#ifndef MYTEXT_H
#define MYTEXT_H
#include <QWidget>
#include <QTextEdit>
#include <QMenuBar>
#include <QStatusBar>
#include <QAction>
#include <QKeySequence>
#include <QMenu>
#include <QFileDialog>
#include <QMessageBox>
#include <QCloseEvent>
#include <QToolBar>
#include <QFont>
#include <QStyle>
#include <QColorDialog>
#include <QColor>
#include <QVBoxLayout>

class MyText : public QWidget
{
    Q_OBJECT
public:
    explicit MyText(QWidget *parent = nullptr);
    ~MyText();
protected:
    void closeEvent(QCloseEvent *event) override;
private slots:
    void onNewFile();
    void onOpenFile();
    void onSaveFile();
    void onSaveAsFile();
    void onCopy();
    void onPaste();
    void onCut();
    void onUndo();
    void onRedo();
    void onSelectAll();
    void onAbout();
    void onSetBackgroundColor();
private:
    void initUI();
    void createActions();
    void createMenus();
    void createToolBar();
    void setupConnections();
    void applyStyleSheet();
    void applyDefaultFont();
    void applyBackgroundColor();

    QTextEdit *textEdit;
    QMenuBar *menuBar;
    QStatusBar *statusBar;
    QToolBar *mainToolBar;

    QMenu *fileMenu;
    QMenu *editMenu;
    QMenu *formatMenu;
    QMenu *helpMenu;

    QAction *newAction;
    QAction *openAction;
    QAction *saveAction;
    QAction *saveAsAction;
    QAction *exitAction;

    QAction *copyAction;
    QAction *pasteAction;
    QAction *cutAction;
    QAction *undoAction;
    QAction *redoAction;
    QAction *selectAllAction;

    QAction *backgroundColorAction;
    QAction *aboutAction;

    QString currentFilePath;
    bool isUntitled;
    QColor currentBackgroundColor;
};
#endif // MYTEXT_H

#include "mytext.h"
#include <QApplication>
#include <QTextStream>
#include <QFileInfo>

MyText::MyText(QWidget *parent)
    : QWidget(parent), currentBackgroundColor(Qt::white)
{
    initUI();
    createActions();
    createMenus();
    createToolBar();
    setupConnections();
    applyStyleSheet();
    applyDefaultFont();
    applyBackgroundColor();
    statusBar->showMessage(tr("就绪"));
}

MyText::~MyText() {}

void MyText::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    menuBar = new QMenuBar;
    mainToolBar = new QToolBar;
    textEdit = new QTextEdit;
    statusBar = new QStatusBar;

    mainLayout->addWidget(menuBar);
    mainLayout->addWidget(mainToolBar);
    mainLayout->addWidget(textEdit);
    mainLayout->addWidget(statusBar);

    currentFilePath.clear();
    isUntitled = true;
}

void MyText::createActions()
{
    newAction = new QAction(style()->standardIcon(QStyle::SP_FileIcon), tr("新建(&N)"), this);
    newAction->setShortcut(QKeySequence::New);
    newAction->setStatusTip(tr("创建新文档"));
    connect(newAction, &QAction::triggered, this, &MyText::onNewFile);

    openAction = new QAction(style()->standardIcon(QStyle::SP_DirOpenIcon), tr("打开(&O)..."), this);
    openAction->setShortcut(QKeySequence::Open);
    openAction->setStatusTip(tr("打开现有文档"));
    connect(openAction, &QAction::triggered, this, &MyText::onOpenFile);

    saveAction = new QAction(style()->standardIcon(QStyle::SP_DialogSaveButton), tr("保存(&S)"), this);
    saveAction->setShortcut(QKeySequence::Save);
    saveAction->setStatusTip(tr("保存当前文档"));
    connect(saveAction, &QAction::triggered, this, &MyText::onSaveFile);

    saveAsAction = new QAction(tr("另存为(&A)..."), this);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    saveAsAction->setStatusTip(tr("将文档另存为新文件"));
    connect(saveAsAction, &QAction::triggered, this, &MyText::onSaveAsFile);

    exitAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton), tr("退出(&Q)"), this);
    exitAction->setShortcut(QKeySequence::Quit);
    exitAction->setStatusTip(tr("退出程序"));
    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);

    copyAction = new QAction(style()->standardIcon(QStyle::SP_FileIcon), tr("复制(&C)"), this);
    copyAction->setShortcut(QKeySequence::Copy);
    copyAction->setStatusTip(tr("复制选中的文本"));
    connect(copyAction, &QAction::triggered, this, &MyText::onCopy);

    cutAction = new QAction(style()->standardIcon(QStyle::SP_FileIcon), tr("剪切(&X)"), this);
    cutAction->setShortcut(QKeySequence::Cut);
    cutAction->setStatusTip(tr("剪切选中的文本"));
    connect(cutAction, &QAction::triggered, this, &MyText::onCut);

    pasteAction = new QAction(style()->standardIcon(QStyle::SP_FileIcon), tr("粘贴(&V)"), this);
    pasteAction->setShortcut(QKeySequence::Paste);
    pasteAction->setStatusTip(tr("粘贴剪贴板内容"));
    connect(pasteAction, &QAction::triggered, this, &MyText::onPaste);

    undoAction = new QAction(style()->standardIcon(QStyle::SP_ArrowBack), tr("撤销(&Z)"), this);
    undoAction->setShortcut(QKeySequence::Undo);
    undoAction->setStatusTip(tr("撤销上一次操作"));
    connect(undoAction, &QAction::triggered, this, &MyText::onUndo);

    redoAction = new QAction(style()->standardIcon(QStyle::SP_ArrowForward), tr("重做(&Y)"), this);
    redoAction->setShortcut(QKeySequence::Redo);
    redoAction->setStatusTip(tr("恢复撤销的操作"));
    connect(redoAction, &QAction::triggered, this, &MyText::onRedo);

    selectAllAction = new QAction(tr("全选(&A)"), this);
    selectAllAction->setShortcut(QKeySequence::SelectAll);
    selectAllAction->setStatusTip(tr("选中全部文本"));
    connect(selectAllAction, &QAction::triggered, this, &MyText::onSelectAll);

    backgroundColorAction = new QAction(tr("背景颜色(&B)..."), this);
    backgroundColorAction->setStatusTip(tr("设置编辑区背景颜色"));
    connect(backgroundColorAction, &QAction::triggered, this, &MyText::onSetBackgroundColor);

    aboutAction = new QAction(style()->standardIcon(QStyle::SP_MessageBoxInformation), tr("关于(&A)"), this);
    aboutAction->setStatusTip(tr("关于本程序"));
    connect(aboutAction, &QAction::triggered, this, &MyText::onAbout);
}

void MyText::createMenus()
{
    fileMenu = menuBar->addMenu(tr("文件(&F)"));
    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addSeparator();
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    editMenu = menuBar->addMenu(tr("编辑(&E)"));
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);
    editMenu->addSeparator();
    editMenu->addAction(cutAction);
    editMenu->addAction(copyAction);
    editMenu->addAction(pasteAction);
    editMenu->addSeparator();
    editMenu->addAction(selectAllAction);

    formatMenu = menuBar->addMenu(tr("格式(&M)"));
    formatMenu->addAction(backgroundColorAction);

    helpMenu = menuBar->addMenu(tr("帮助(&H)"));
    helpMenu->addAction(aboutAction);
}

void MyText::createToolBar()
{
    mainToolBar->setMovable(false);
    mainToolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    mainToolBar->addAction(newAction);
    mainToolBar->addAction(openAction);
    mainToolBar->addAction(saveAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(cutAction);
    mainToolBar->addAction(copyAction);
    mainToolBar->addAction(pasteAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(undoAction);
    mainToolBar->addAction(redoAction);
}

void MyText::setupConnections()
{
    connect(textEdit, &QTextEdit::copyAvailable, copyAction, &QAction::setEnabled);
    connect(textEdit, &QTextEdit::copyAvailable, cutAction, &QAction::setEnabled);
    copyAction->setEnabled(false);
    cutAction->setEnabled(false);
}

void MyText::applyStyleSheet()
{
    this->setStyleSheet(R"(
        QMenuBar {
            background-color: #f0f0f0;
            color: #333333;
            font-size: 13px;
            border-bottom: 1px solid #d0d0d0;
        }
        QMenuBar::item { padding: 4px 12px; background: transparent; }
        QMenuBar::item:selected { background-color: #d0e0f0; border-radius:4px; }
        QMenu { background-color: #fafafa; border:1px solid #c0c0c0; padding:4px; }
        QMenu::item { padding:6px 20px; border-radius:3px; }
        QMenu::item:selected { background-color:#0078d4; color:white; }
        QToolBar { background-color:#f5f5f5; border-bottom:1px solid #d0d0d0; padding:2px; spacing:4px; }
        QToolBar QToolButton { background:transparent; border:1px solid transparent; border-radius:4px; padding:4px 8px; }
        QToolBar QToolButton:hover { background:#d0e0f0; }
        QStatusBar { background:#f0f0f0; color:#555; border-top:1px solid #d0d0d0; font-size:12px; }
        QTextEdit { border:none; font-size:14px; padding:8px; }
    )");
}

void MyText::applyDefaultFont()
{
    QFont font("Microsoft YaHei", 11);
    font.setStyleHint(QFont::SansSerif);
    textEdit->setFont(font);
}

void MyText::applyBackgroundColor()
{
    QString colorName = currentBackgroundColor.name();
    textEdit->setStyleSheet(QString("QTextEdit { background-color: %1; }").arg(colorName));
}

void MyText::onSetBackgroundColor()
{
    QColor color = QColorDialog::getColor(currentBackgroundColor, this, tr("选择背景颜色"));
    if (color.isValid()) {
        currentBackgroundColor = color;
        applyBackgroundColor();
    }
}

void MyText::onNewFile()
{
    textEdit->clear();
    currentFilePath.clear();
    isUntitled = true;
    statusBar->showMessage(tr("新建空白文档"),2000);
}

void MyText::onOpenFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,tr("打开文本文件"),"",tr("文本文件 (*.txt);;所有文件 (*.*)"));
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("错误"),tr("无法打开文件 %1:\n%2.").arg(fileName).arg(file.errorString()));
        return;
    }
    QTextStream in(&file);
    textEdit->setPlainText(in.readAll());
    file.close();
    currentFilePath = fileName;
    isUntitled = false;
    statusBar->showMessage(tr("已打开：%1").arg(QFileInfo(fileName).fileName()),3000);
}

void MyText::onSaveFile()
{
    if (isUntitled) {
        onSaveAsFile();
    } else {
        QFile file(currentFilePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, tr("错误"),tr("无法保存文件 %1:\n%2.").arg(currentFilePath).arg(file.errorString()));
            return;
        }
        QTextStream out(&file);
        out << textEdit->toPlainText();
        file.close();
        statusBar->showMessage(tr("文件已保存"),3000);
    }
}

void MyText::onSaveAsFile()
{
    QString fileName = QFileDialog::getSaveFileName(this,tr("保存文件"),"",tr("文本文件 (*.txt);;所有文件 (*.*)"));
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("错误"),tr("无法保存文件 %1:\n%2.").arg(fileName).arg(file.errorString()));
        return;
    }
    QTextStream out(&file);
    out << textEdit->toPlainText();
    file.close();
    currentFilePath = fileName;
    isUntitled = false;
    statusBar->showMessage(tr("文件已另存"),3000);
}

void MyText::onCopy()     { textEdit->copy(); }
void MyText::onPaste()    { textEdit->paste(); }
void MyText::onCut()      { textEdit->cut(); }
void MyText::onUndo()     { textEdit->undo(); }
void MyText::onRedo()     { textEdit->redo(); }
void MyText::onSelectAll() { textEdit->selectAll(); }

void MyText::onAbout()
{
    QMessageBox::about(this, tr("关于 MyText"),
        tr("<h2>MyText 1.0</h2>"
        "<p>简易文本编辑器，支持新建/打开/保存/格式设置</p>"));
}

void MyText::closeEvent(QCloseEvent *event)
{
    if (!textEdit->document()->isModified()) {
        event->accept();
        return;
    }
    QMessageBox::StandardButton ret = QMessageBox::warning(this, tr("提示"),
        tr("文档已修改，是否保存？"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    switch (ret) {
    case QMessageBox::Save:
        onSaveFile();
        event->accept();
        break;
    case QMessageBox::Discard:
        event->accept();
        break;
    case QMessageBox::Cancel:
    default:
        event->ignore();
        break;
    }
}

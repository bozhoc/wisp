#include "MainWindow.h"

QString title = "wisp - ";

MainWindow::MainWindow()
{
    setWindowTitle(title + __DATE__);
    resize(800, 600);

    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    editor.setFont(font);

    QMenu *file_menu = menuBar()->addMenu("&File");

    QAction *new_file = file_menu->addAction("&New File");
    new_file->setShortcut(QKeySequence::New);
    connect(new_file, &QAction::triggered, this, &MainWindow::NewFile);

    QAction *open_file = file_menu->addAction("&Open File");
    open_file->setShortcut(QKeySequence::Open);
    connect(open_file, &QAction::triggered, this, &MainWindow::OpenFile);

    QAction *open_folder = file_menu->addAction("&Open Folder");
    open_folder->setShortcut(QKeySequence("Ctrl+Shift+O"));
    connect(open_folder, &QAction::triggered, this, &MainWindow::OpenFolder);

    QAction *save_file = file_menu->addAction("&Save File");
    save_file->setShortcut(QKeySequence::Save);
    connect(save_file, &QAction::triggered, this, &MainWindow::SaveFile);

    QAction *save_file_as = file_menu->addAction("&Save File As");
    save_file_as->setShortcut(QKeySequence::SaveAs);
    connect(save_file_as, &QAction::triggered, this, &MainWindow::SaveFileAs);

    menuBar()->setCornerWidget(&cursor_label, Qt::TopRightCorner);
    cursor_label.setMinimumWidth(150);
    cursor_label.setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    connect(&editor, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::UpdateCursorLabel);

    file_tree.setModel(&filesys_model);
    file_tree.setHeaderHidden(true);

    file_tree.hideColumn(1);
    file_tree.hideColumn(2);
    file_tree.hideColumn(3);

    folder_dock.setWidget(&file_tree);
    folder_dock.setFeatures(QDockWidget::NoDockWidgetFeatures);

    addDockWidget(Qt::LeftDockWidgetArea, &folder_dock);
    folder_dock.hide();

    connect(&file_tree, &QTreeView::doubleClicked, this, &MainWindow::OpenFromTree);
    connect(editor.document(), &QTextDocument::modificationChanged, this, &MainWindow::UpdateTitle);

    setCentralWidget(&editor);
    UpdateCursorLabel();
}

void MainWindow::UpdateTitle()
{
    QString message = title;

    if (current_file.isEmpty())
        message += "empty";
    else
        message += current_file;

    if (editor.document()->isModified())
        message += " *";

    setWindowTitle(message);
}

void MainWindow::UpdateCursorLabel()
{
    QTextCursor cursor = editor.textCursor();
    cursor_label.setText(QString("Ln %1 Col %2").arg(cursor.blockNumber() + 1).arg(cursor.columnNumber() + 1));
}

void MainWindow::SetCurrentPath(const QString &path)
{
    current_file = path;
    editor.document()->setModified(false);
    UpdateTitle();
}

bool MainWindow::ConfirmDiscard()
{
    if (!editor.document()->isModified())
        return true;

    QMessageBox::StandardButton answer =
        QMessageBox::question(this, "Unsaved changes", "Save your changes?",
                              QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (answer == QMessageBox::Save)
    {
        SaveFile();
        return !editor.document()->isModified();
    }
    else if (answer == QMessageBox::Discard)
        return true;
    else
        return false;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    ConfirmDiscard() ? event->accept() : event->ignore();
}

void MainWindow::LoadFile(const QString &path)
{
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Could not open file.");
        return;
    }

    QByteArray data = file.readAll();

    if (data.contains('\0'))
    {
        QMessageBox::warning(this, "Error", "Could not read file. Make sure it is a text file");
        return;
    }

    editor.setPlainText(QString::fromUtf8(data));

    bool file_readonly = !QFileInfo(path).isWritable();
    editor.setReadOnly(file_readonly);

    SetCurrentPath(path);
}

void MainWindow::OpenFromTree(const QModelIndex &index)
{
    if (!ConfirmDiscard())
        return;

    if (filesys_model.isDir(index))
        return;

    LoadFile(filesys_model.filePath(index));
}

void MainWindow::NewFile()
{
    if (!ConfirmDiscard())
        return;

    editor.clear();
    editor.setReadOnly(false);
    SetCurrentPath("");
}

void MainWindow::OpenFile()
{
    if (!ConfirmDiscard())
        return;

    QString path = QFileDialog::getOpenFileName(this, "Open File");

    if (path.isEmpty())
        return;

    LoadFile(path);
}

void MainWindow::OpenFolder()
{
    if (!ConfirmDiscard())
        return;

    QString folder_directory = QFileDialog::getExistingDirectory(this, "Open Folder");

    // didn't select a folder
    if (folder_directory.isEmpty())
        return;

    filesys_model.setRootPath(folder_directory);
    file_tree.setRootIndex(filesys_model.index(folder_directory));

    folder_dock.setWindowTitle(">: " + QFileInfo(folder_directory).fileName());
    folder_dock.show();
}

void MainWindow::SaveFile()
{
    if (current_file.isEmpty())
        SaveFileAs();
    else
        WriteToFile(current_file);
}

void MainWindow::SaveFileAs()
{
    QString path = QFileDialog::getSaveFileName(this, "Save File As");

    if (path.isEmpty())
        return;

    WriteToFile(path);
}

void MainWindow::WriteToFile(const QString &path)
{
    QFile file(path);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "Error", "Could not save the file");
        return;
    }

    QTextStream output(&file);
    output << editor.toPlainText();

    SetCurrentPath(path);
}
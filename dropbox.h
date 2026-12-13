#ifndef DROPBOX_H
#define DROPBOX_H

#include <QFrame>
#include <QDropEvent>
#include <QDragEnterEvent>
#include <QList>
#include <QIcon>

struct FileInfo {
    QString path;
    QIcon icon;
    QString name;
};

using FileList = QList<FileInfo>;

class DropBox : public QFrame
{
    Q_OBJECT
public:
    explicit DropBox(QWidget *parent = nullptr);
    static void appendFiles(FileList& droppedFiles);
    static FileList& getFiles();
    static void removeFile(int index);
signals:
    void dropFiles(FileList& filesInfo);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    static FileList files;
};

#endif // DROPBOX_H
#include "dropbox.h"
#include "QMimeData"
#include "QList"
#include "QUrl"
#include "QFileInfo"
#include "QFileIconProvider"

DropBox::DropBox(QWidget *parent)
    : QFrame(parent)
{
    setAcceptDrops(true);
    setFrameShape(QFrame::StyledPanel);
}

void DropBox::dragEnterEvent(QDragEnterEvent* event){
    if (event->mimeData() && event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}


FileList DropBox::files;

void DropBox::dropEvent(QDropEvent* event){
    const QMimeData* mime = event->mimeData();

    if (!mime || !mime->hasUrls()){
        event->ignore();
        return;
    };

    const QList<QUrl> urls = mime->urls();
    QStringList validPaths;
    FileList validFiles;
    QStringList allPaths;

    for (const FileInfo& fileInfo : files){
      allPaths.append(fileInfo.path);
    };

    for (const QUrl& url : urls){
        if (url.isLocalFile()){
            const QString path = url.toLocalFile();
            const QFileInfo info = QFileInfo(path);
            if(info.exists() && !validPaths.contains(path) && !allPaths.contains(path)){
                validPaths.append(path);
                QFileIconProvider iconProvider;
                QIcon icon = iconProvider.icon(info);
                QString name = info.fileName();
                FileInfo fileInfo {path, icon, name};
                validFiles.append(fileInfo);
            }
        }
    }
    if (validPaths.empty() || validFiles.empty()){
        event->ignore();
    }

    emit dropFiles(validFiles);
    event->acceptProposedAction();
}


void DropBox::appendFiles(FileList& droppedFiles){
    files.append(droppedFiles);
}

FileList& DropBox::getFiles(){
    return files;
}

void DropBox::removeFile(int index)
{
    if (index < 0 || index >= files.size()) {
        return;
    }
    files.removeAt(index);
}
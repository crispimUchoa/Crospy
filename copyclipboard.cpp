#include "copyclipboard.h"
#include "QMimeData"
#include "QFileInfo"
#include "QList"
#include "QUrl"
#include "QApplication"

CopyClipboard::CopyClipboard() {}

void CopyClipboard::copyFiles(const QStringList& filePaths) {
    QList<QUrl> urls;
    for (const QString& path : filePaths){
        if (!path.isEmpty() && QFileInfo::exists(path)){
            urls.append(QUrl::fromLocalFile(path));
        }
    }
    if (urls.empty()){
        return;
    }

    auto *mimeData = new QMimeData();
    mimeData->setUrls(urls);
    QApplication::clipboard()->setMimeData(mimeData);
}
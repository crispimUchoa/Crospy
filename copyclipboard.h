#ifndef COPYCLIPBOARD_H
#define COPYCLIPBOARD_H

#include <QClipboard>
#include <QGuiApplication>
#include <QStringList>

class CopyClipboard
{
public:
    CopyClipboard();
    static void copyFiles(const QStringList& filePaths);
};

#endif // COPYCLIPBOARD_H

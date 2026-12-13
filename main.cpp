#include "mainwindow.h"

#include <QApplication>
#include "QByteArray"
#include <QLocalServer>
#include <QLocalSocket>
#include "QString"

namespace {
constexpr const char* kServerName = "crospy_unique_window";

bool tryWakeInstance(){
    QLocalSocket socket;
    socket.connectToServer(QString::fromLatin1(kServerName));
    if (!socket.waitForConnected(250)){
        return false;
    }
    socket.write("SHOW\n");
    socket.flush();
    socket.waitForBytesWritten(250);
    socket.disconnectFromServer();
    return true;
}
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setQuitOnLastWindowClosed(false);

    if (tryWakeInstance()){
        return 0;
    }

    MainWindow w;
    w.show();

    QLocalServer server;

    QLocalServer::removeServer(QString::fromLatin1(kServerName));

    if (server.listen(QString::fromLatin1(kServerName))) {
        QObject::connect(&server, &QLocalServer::newConnection, &w, [&server, &w]() {
            while (QLocalSocket *client = server.nextPendingConnection()) {
                QObject::connect(client, &QLocalSocket::readyRead, &w, [client, &w]() {
                    const QByteArray msg = client->readAll();
                    if (msg.contains("SHOW")) {
                        w.show();
                        w.raise();
                        w.activateWindow();
                    }
                    client->deleteLater();
                });
            }
        });
    }

    return QApplication::exec();
}

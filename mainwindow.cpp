#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "QPushButton"
#include "copyclipboard.h"
#include "QLabel"
#include <QGridLayout>
#include "QLayoutItem"
#include "QWidget"
#include "iostream"
#include "QDebug"
#include "QPixmap"
#include "QSet"
#include "QFileInfo"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Crospy");
    setWindowIcon(QIcon(":icons/icone_pequeno.png"));
    configurarBandeja();
    ui->centralwidget->setLayout(ui->layout);



    connect(ui->dropFrame, &DropBox::dropFiles, this, [this](FileList& filesInfo){
        DropBox::appendFiles(filesInfo);
        refreshGrid();
    });
    QObject::connect(ui->copyButton, &QPushButton::clicked, this, [this](){
        QStringList urls;

        for (const FileInfo& fileInfo : DropBox::getFiles()){
            urls.append(fileInfo.path);
        }
        CopyClipboard::copyFiles(urls);
    });

}

void MainWindow::configurarBandeja() {
    trayMenu = new QMenu(this);

    QAction *acaoAbrir = trayMenu->addAction("Abrir / Ocultar");
    QAction *acaoSair = trayMenu->addAction("Sair");

    connect(acaoAbrir, &QAction::triggered, this, &MainWindow::alternarVisibilidade);
    connect(acaoSair, &QAction::triggered, this, [this]() {
        saindoDeFato = true;
        qApp->quit();
    });

    trayIcon = new QSystemTrayIcon(this);
    // Use um ícone do tema do sistema (ou QIcon(":/icone.png") de um arquivo .qrc)
    QIcon icone = QIcon(":icons/icone_pequeno.png");
    if (icone.isNull()) {
        icone = windowIcon();
    }
    trayIcon->setIcon(icone);
    trayIcon->setToolTip("Crospy");
    trayIcon->setContextMenu(trayMenu);

    connect(trayIcon, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
            alternarVisibilidade();
        }
    });

    trayIcon->show();
}

void MainWindow::alternarVisibilidade() {
    if (isVisible()) {
        hide();
    } else {
        show();
        raise();
        activateWindow();
    }
}

void MainWindow::closeEvent(QCloseEvent *event) {
    if (!saindoDeFato && trayIcon && trayIcon->isSystemTrayAvailable()) {
        hide();
        event->ignore();
        return;
    }
    QMainWindow::closeEvent(event);
}

void MainWindow::refreshGrid()
{
    auto *grid = qobject_cast<QGridLayout *>(ui->dropFrame->layout());
    if (!grid) {
        grid = new QGridLayout(ui->dropFrame);
    }

    while (QLayoutItem *item = grid->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->deleteLater();
        }
        delete item;
    }

    static const QSet<QString> imageExtensions {
        "png", "jpg", "jpeg", "webp", "bmp", "gif", "svg", "pdf"
    };

    const int columns {4};
    const int cardWidth {96};
    int idx {0};

    for (const FileInfo &fileInfo : DropBox::getFiles()) {
        auto *card = new QWidget(ui->dropFrame);
        card->setFixedWidth(cardWidth);
        card->setProperty("fileIndex", idx);
        card->setCursor(Qt::PointingHandCursor);

        auto *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(2, 4, 2, 4);
        cardLayout->setSpacing(2);
        cardLayout->setAlignment(Qt::AlignHCenter);

        const QFileInfo infoArquivo(fileInfo.path);
        QPixmap pixmapCard;

        if (imageExtensions.contains(infoArquivo.suffix().toLower())) {
            QPixmap thumb(fileInfo.path);
            if (!thumb.isNull()) {
                pixmapCard = thumb.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            }
        }

        if (pixmapCard.isNull()) {
            pixmapCard = fileInfo.icon.pixmap(32, 32);
        }

        auto *iconLabel = new QLabel(card);
        iconLabel->setPixmap(pixmapCard);
        iconLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);

        auto *nameLabel = new QLabel(card);
        nameLabel->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        nameLabel->setFixedWidth(cardWidth - 4);
        nameLabel->setText(QFontMetrics(nameLabel->font())
                               .elidedText(fileInfo.name, Qt::ElideRight, nameLabel->width()));

        cardLayout->addWidget(iconLabel, 0, Qt::AlignHCenter);
        cardLayout->addWidget(nameLabel, 0, Qt::AlignHCenter);
        card->setToolTip(fileInfo.name + "\n" + fileInfo.path);

        card->installEventFilter(this);
        iconLabel->installEventFilter(this);
        nameLabel->installEventFilter(this);

        grid->addWidget(card, idx / columns, idx % columns, Qt::AlignHCenter | Qt::AlignTop);
        ++idx;
    }
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        auto *mouseEvent = static_cast<QMouseEvent *>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            for (QObject *obj = watched; obj != nullptr; obj = obj->parent()) {
                QVariant prop = obj->property("fileIndex");
                if (prop.isValid()) {
                    DropBox::removeFile(prop.toInt());
                    refreshGrid();
                    return true;
                }
            }
        }
    }

    return QMainWindow::eventFilter(watched, event);
}

MainWindow::~MainWindow()
{
    delete ui;
}

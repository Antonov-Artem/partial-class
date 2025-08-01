#ifndef DROPWIDGET_H
#define DROPWIDGET_H

#include <QDebug>
#include <QDropEvent>
#include <QFrame>
#include <QMimeData>
#include <QPainterPath>

#include "ClassParser.h"
#include "EditGeneratedClassWindow.h"

class DropWidget final : public QFrame {
    Q_OBJECT

    EditGeneratedClassWindow *editGeneratedClassWindow;

public:
    explicit DropWidget(QWidget *parent = nullptr) : QFrame(parent) { setAcceptDrops(true); }

protected:
    void dragEnterEvent(QDragEnterEvent *event) override {
        if (event->mimeData()->hasUrls()) {
            event->acceptProposedAction();
        }
    }

    void dropEvent(QDropEvent *event) override {
        QList<QUrl> urls = event->mimeData()->urls();

        for (const QUrl &url: urls) {
            QString filePath = url.toLocalFile();

            // qDebug() << "Dropped file:" << filePath;

            ClassParser parser;

            if (!parser.loadSource(filePath.toStdString())) {
                return;
            }

            editGeneratedClassWindow = new EditGeneratedClassWindow(parser);
            editGeneratedClassWindow->show();
        }
    }
};

#endif // DROPWIDGET_H

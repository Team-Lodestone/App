//
// Created by zero on 12/17/26.
//

#include <QMimeData>

#include "Lodestone.App/gui/widgets/DragAndDropWidget.h"

lodestone::app::gui::widgets::DragAndDropWidget::DragAndDropWidget(QWidget *parent): QWidget(parent) {
    this->setAcceptDrops(true);
    this->m_layout = new QVBoxLayout(this);
}

void lodestone::app::gui::widgets::DragAndDropWidget::dragEnterEvent(QDragEnterEvent *event) {
    if (event->mimeData()->hasFormat("application/x-widget-ptr") ||
        event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void lodestone::app::gui::widgets::DragAndDropWidget::dragMoveEvent(QDragMoveEvent *event) {
    event->accept();
}

void lodestone::app::gui::widgets::DragAndDropWidget::dropEvent(QDropEvent *event) {
    const auto mimeData = event->mimeData();

    qInfo() << "MIME formats:" << mimeData->formats();
    qInfo() << "URLs:" << mimeData->urls();
    qInfo() << "Text:" << mimeData->text();
    qInfo() << "Has HTML:" << mimeData->hasHtml();

    const QByteArray uriData = mimeData->data("text/uri-list");
    const QByteArray gnomeData =
        mimeData->data("x-special/gnome-copied-files");

    qInfo() << "URI list raw:" << uriData;
    qInfo() << "GNOME file data:" << gnomeData;

    qInfo() << "Portal transfer data size:"
            << mimeData->data("application/vnd.portal.filetransfer").size();


    for (const QString &format : mimeData->formats()) {
        qInfo() << "Requesting:" << format;

        const QByteArray data = mimeData->data(format);

        qInfo() << "Received:" << format
                << "Size:" << data.size()
                << "Data:" << data;
    }

    qInfo() << "Qt version:" << qVersion();
    qInfo() << "Platform:" << QGuiApplication::platformName();

    if (mimeData->hasFormat("application/x-widget-ptr")) {
        const auto bytes = mimeData->data("application/x-widget-ptr");
        quintptr ptrVal = 0;
        if (bytes.size() == sizeof(ptrVal)) {
            memcpy(&ptrVal, bytes.constData(), sizeof(ptrVal));
            if (auto *widget = reinterpret_cast<QWidget *>(ptrVal); widget && widget->parentWidget() != this) {
                m_layout->addWidget(widget);
                event->acceptProposedAction();
                return;
            }
        }
    }

    if (mimeData->hasUrls()) {
        for (const QUrl &url : mimeData->urls()) {
            if (QString filePath = url.toLocalFile(); !filePath.isEmpty()) {
                qInfo() << "Dropped file:" << filePath;
            }
        }
        event->acceptProposedAction();
        return;
    }
    event->ignore();
}

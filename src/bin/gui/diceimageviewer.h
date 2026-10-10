// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEIMAGEVIEWER_H
#define DICEIMAGEVIEWER_H

#include <QByteArray>
#include <QImage>
#include <QQuickPaintedItem>

class DiceImageViewer : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QByteArray imageData READ imageData WRITE setImageData NOTIFY imageDataChanged)

public:
    explicit DiceImageViewer(QQuickItem* parent= nullptr);

    QByteArray imageData() const;
    void setImageData(const QByteArray& data);

    void paint(QPainter* painter) override;

signals:
    void imageDataChanged();

private:
    QByteArray m_imageData;
    QImage m_image;
};

#endif // DICEIMAGEVIEWER_H

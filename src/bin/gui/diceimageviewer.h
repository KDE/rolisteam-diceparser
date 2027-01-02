// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEIMAGEVIEWER_H
#define DICEIMAGEVIEWER_H

#include <QByteArray>
#include <QImage>
#include <QPointF>
#include <QQuickPaintedItem>

class DiceImageViewer : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QByteArray imageData READ imageData WRITE setImageData NOTIFY imageDataChanged)
    // Zoom factor applied on top of the fit-to-view scaling (1.0 means fitted in the view).
    Q_PROPERTY(qreal zoom READ zoom WRITE setZoom NOTIFY zoomChanged)
    // Pan of the image, in item coordinates, on top of the centered fit.
    Q_PROPERTY(QPointF offset READ offset WRITE setOffset NOTIFY offsetChanged)

public:
    explicit DiceImageViewer(QQuickItem* parent= nullptr);

    QByteArray imageData() const;
    void setImageData(const QByteArray& data);

    qreal zoom() const;
    void setZoom(qreal zoom);

    QPointF offset() const;
    void setOffset(const QPointF& offset);

    void paint(QPainter* painter) override;

signals:
    void imageDataChanged();
    void zoomChanged();
    void offsetChanged();

private:
    QSizeF fittedSize() const;
    QPointF boundedOffset(const QSizeF& displayedSize) const;

    QByteArray m_imageData;
    QImage m_image;
    qreal m_zoom= 1.0;
    QPointF m_offset;

    static constexpr qreal MinimumZoom= 0.1;
    static constexpr qreal MaximumZoom= 10.0;
};

#endif // DICEIMAGEVIEWER_H
// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "diceimageviewer.h"

#include <QPainter>

DiceImageViewer::DiceImageViewer(QQuickItem* parent) : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
}

QByteArray DiceImageViewer::imageData() const
{
    return m_imageData;
}

void DiceImageViewer::setImageData(const QByteArray& data)
{
    if(m_imageData == data)
        return;

    m_imageData= data;

    m_image= QImage();
    m_image.loadFromData(m_imageData);

    // A new image is always displayed fitted, centered and unzoomed.
    setZoom(1.0);
    setOffset(QPointF());

    emit imageDataChanged();
    update();
}

qreal DiceImageViewer::zoom() const
{
    return m_zoom;
}

void DiceImageViewer::setZoom(qreal zoom)
{
    const qreal clampedZoom= qBound(MinimumZoom, zoom, MaximumZoom);
    if(qFuzzyCompare(m_zoom, clampedZoom))
        return;

    m_zoom= clampedZoom;
    emit zoomChanged();
    update();
}

QPointF DiceImageViewer::offset() const
{
    return m_offset;
}

void DiceImageViewer::setOffset(const QPointF& offset)
{
    if(m_offset == offset)
        return;

    m_offset= offset;
    emit offsetChanged();
    update();
}

// Size of the image fitted in the item with the aspect ratio kept, without zoom.
QSizeF DiceImageViewer::fittedSize() const
{
    QSizeF scaledSize= m_image.size();
    scaledSize.scale(boundingRect().size(), Qt::KeepAspectRatio);
    return scaledSize;
}

// The pan is limited so the image always covers the item once zoomed in,
// and stays centered while it fits in the view.
QPointF DiceImageViewer::boundedOffset(const QSizeF& displayedSize) const
{
    const QSizeF viewSize= boundingRect().size();
    const qreal maxX= qMax(0.0, (displayedSize.width() - viewSize.width()) / 2.0);
    const qreal maxY= qMax(0.0, (displayedSize.height() - viewSize.height()) / 2.0);
    return QPointF(qBound(-maxX, m_offset.x(), maxX), qBound(-maxY, m_offset.y(), maxY));
}

void DiceImageViewer::paint(QPainter* painter)
{
    if(m_image.isNull())
        return;

    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    const QRectF targetRect= boundingRect();

    QSizeF scaledSize= fittedSize();
    scaledSize *= m_zoom;

    const QPointF offset= boundedOffset(scaledSize);
    const QRectF imageRect(targetRect.center().x() - scaledSize.width() / 2.0 + offset.x(),
                           targetRect.center().y() - scaledSize.height() / 2.0 + offset.y(), scaledSize.width(),
                           scaledSize.height());

    painter->drawImage(imageRect, m_image);
}

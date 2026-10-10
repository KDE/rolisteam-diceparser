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

    setWidth(m_image.width());
    setHeight(m_image.height());
    emit imageDataChanged();
    update();
}

void DiceImageViewer::paint(QPainter* painter)
{
    if(m_image.isNull())
        return;

    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    painter->drawImage(boundingRect(), m_image, m_image.rect());
}

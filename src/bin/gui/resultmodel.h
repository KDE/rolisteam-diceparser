// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef RESULTMODEL_H
#define RESULTMODEL_H

#include <QAbstractListModel>

struct ResultInfo
{
    QString result;
    QString json;
    QString objectTree;
    QByteArray imageData;
};

class ResultModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles
    {
        JSonDataRole= Qt::UserRole + 1,
        ResultRole,
        ObjectTreeRole,
        ImageRole
    };
    explicit ResultModel(QObject* parent= nullptr);

    // Basic functionality:
    int rowCount(const QModelIndex& parent= QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role= Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void addResult(const QString& rawResult, const QString& tree);

    const ResultInfo latestResult() const;

private:
    QList<ResultInfo> m_data;
};

#endif // RESULTMODEL_H

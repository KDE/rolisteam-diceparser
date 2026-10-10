// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEALIASMODEL_H
#define DICEALIASMODEL_H

#include <QAbstractListModel>

#include <memory>
#include <vector>
class DiceAlias;
/**
 * @brief The DiceAliasModel class
 */
class DiceAliasModel : public QAbstractListModel
{
    Q_OBJECT
public:
    /**
     * @brief The COLUMN_TYPE enum
     */
    enum COLUMN_TYPE
    {
        PATTERN= Qt::UserRole + 1,
        COMMAND,
        METHOD,
        DISABLED,
        COMMENT
    };
    /**
     * @brief DiceAliasModel
     */
    explicit DiceAliasModel(QObject* parent= nullptr);
    /**
     *
     * */
    ~DiceAliasModel() override;

    /**
     * @brief data
     * @param index
     * @param role
     * @return
     */
    QVariant data(const QModelIndex& index, int role) const override;
    /**
     * @brief rowCount
     * @param parent
     * @return
     */
    int rowCount(const QModelIndex& parent= QModelIndex()) const override;
    /**
     * @brief columnCount
     * @param parent
     * @return
     */
    int columnCount(const QModelIndex& parent) const override;
    /**
     * @brief headerData
     * @param section
     * @param orientation
     * @param role
     * @return
     */
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    /**
     * @brief flags
     * @param index
     * @return
     */
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    /**
     * @brief setData
     * @param index
     * @param value
     * @param role
     * @return
     */
    Q_INVOKABLE bool setData(const QModelIndex& index, const QVariant& value, int role) override;

    const std::vector<std::unique_ptr<DiceAlias>>& aliases() const;

    void clear();
    void setModified(bool);

    QHash<int, QByteArray> roleNames() const override;

public slots:
    void upAlias(int idx);
    void downAlias(int idx);
    void topAlias(int idx);
    void bottomAlias(int idx);
    void appendAlias(QString pattern, QString command, QString comment= QString{}, bool isReplace= true,
                     bool isDisable= false);

    QString convert(const QString& str);
    void deleteAt(int index);
    void writeSettings();

signals:
    void aliasAdded(DiceAlias* alias, int i);
    void aliasRemoved(int i);
    void aliasMoved(int, int);
    void aliasChanged(DiceAlias* alias, int i);

private:
    void readSettings();

private:
    std::vector<std::unique_ptr<DiceAlias>> m_diceAliasList;
    QStringList m_header;
};

#endif // DICEALIASMODEL_H

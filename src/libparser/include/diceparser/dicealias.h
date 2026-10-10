// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEALIAS_H
#define DICEALIAS_H

#include <QString>

#include <diceparser/diceparser_global.h>
/**
 * @brief The DiceAlias class is dedicated to store aliases, alias is mainly two QString. The Alias and its replacement.
 * The replacement can be a simple QString or a RegExp.
 */
class DICEPARSER_EXPORT DiceAlias
{
public:
    enum RESOLUTION_TYPE
    {
        REPLACE,
        REGEXP
    };
    /**
     * @brief DiceAlias
     * @param cmd
     * @param key
     * @param isReplace
     */
    DiceAlias(QString pattern, QString command, QString comment= QString{}, bool isReplace= true,
              bool isDisable= false);
    DiceAlias(const DiceAlias& alias);
    /**
     * @brief ~DiceAlias
     */
    virtual ~DiceAlias();
    /**
     * @brief resolved
     * @param str
     * @return
     */
    bool resolved(QString& str);
    /**
     * @brief setCommand
     * @param key
     */
    void setPattern(const QString& pattern);
    /**
     * @brief setValue
     * @param value
     */
    void setCommand(QString command);
    /**
     * @brief setType
     */
    void setType(RESOLUTION_TYPE);

    /**
     * @brief getCommand
     * @return
     */
    QString pattern() const;
    /**
     * @brief getValue
     * @return
     */
    QString command() const;
    /**
     * @brief isReplace
     * @return
     */
    bool isReplace() const;
    /**
     * @brief setReplace
     */
    void setReplace(bool);

    /**
     * @brief isEnable
     * @return
     */
    bool isDisable() const;
    /**
     * @brief setEnable
     * @param b
     */
    void setDisable(bool b);
    /**
     * @brief getComment
     * @return
     */
    QString comment() const;
    /**
     * @brief setComment
     * @param comment
     */
    void setComment(const QString& comment);

private:
    QString m_pattern;
    QString m_command;
    QString m_comment;
    RESOLUTION_TYPE m_type;
    bool m_disable{false};
};

#endif // DICEALIAS_H

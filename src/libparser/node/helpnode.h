// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef HELPNODE_H
#define HELPNODE_H
#include "executionnode.h"

#include <QObject>
#include <QString>

#include "result/stringresult.h"

/**
 * @brief The HelpNode class
 */
class HelpNode : public ExecutionNode
{
public:
    /**
     * @brief HelpNode
     */
    HelpNode();
    /**
     * @brief run
     * @param previous
     */
    void run(ExecutionNode* previous);
    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool) const;
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const;
    /**
     * @brief setHelpPath
     * @param path
     */
    void setHelpPath(QString path);
    /**
     * @brief getCopy
     * @return
     */
    virtual ExecutionNode* getCopy() const;

private:
    QString m_path;
    StringResult* m_stringResult;
};

#endif // HELPNODE_H

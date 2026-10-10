// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef RESULT_H
#define RESULT_H

#include <QString>
#include <QVariant>
#include <diceparser/diceparserhelper.h>
/**
 * @brief The Result class
 */
class Result
{
public:
    /**
     * @brief Result
     */
    Result();
    /**
     * @brief ~Result
     */
    virtual ~Result();

    /**
     * @brief isScalar
     * @return
     */
    virtual bool hasResultOfType(Dice::RESULT_TYPE) const;
    /**
     * @brief getScalar
     * @return
     */
    virtual QVariant getResult(Dice::RESULT_TYPE)= 0;
    /**
     * @brief getPrevious
     * @return
     */
    virtual Result* getPrevious() const;
    /**
     * @brief setPrevious
     */
    virtual void setPrevious(Result*);
    /**
     * @brief isStringResult
     * @return
     */
    virtual bool isStringResult() const;

    virtual void clear();

    /**
     * @brief getStringResult
     * @return
     */
    virtual QString getStringResult() const;
    /**
     * @brief generateDotTree
     */
    void generateDotTree(QString&);
    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool wl)= 0;
    virtual Result* getCopy() const= 0;

    QString getId() const;

protected:
    int m_resultTypes; /// @brief
    QString m_id;

private:
    Result* m_previous= nullptr; /// @brief
};

#endif // RESULT_H

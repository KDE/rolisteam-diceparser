/***************************************************************************
 *	Copyright (C) 2022 by Renaud Guezennec                               *
 *   http://www.rolisteam.org/contact                                      *
 *                                                                         *
 *   This software is free software; you can redistribute it and/or modify *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/
#ifndef ORDEREDKEYVALUE_H
#define ORDEREDKEYVALUE_H

#include <QHash>
#include <QList>
#include <QReadLocker>
#include <QReadWriteLock>
#include <QWriteLocker>

template <class T, class Y>
class OrderedKeyValue
{
public:
    OrderedKeyValue()= default;

    OrderedKeyValue(const OrderedKeyValue& other) : m_keys(other.keys<T>()), m_data(other.m_data) {}

    OrderedKeyValue& operator=(const OrderedKeyValue& other)
    {
        if(this != &other)
        {
            QWriteLocker locker(&m_lock);
            m_keys= other.keys<QList<T>>();
            m_data= other.m_data;
        }

        return *this;
    }

    void reserve(qsizetype size)
    {
        QWriteLocker locker(&m_lock);
        m_keys.reserve(size);
        m_data.reserve(size);
    };

    qsizetype size() const
    {
        QReadLocker locker(&m_lock);
        return m_data.size();
    };

    bool isEmpty() const
    {
        QReadLocker locker(&m_lock);
        return m_data.isEmpty();
    };

    bool contains(const T& key) const
    {
        QReadLocker locker(&m_lock);
        return m_data.contains(key);
    }

    /*auto begin() const { return m_data.keyValueBegin(); };
    auto end() const { return m_data.keyValueEnd(); };*/

    Y operator[](qsizetype idx) const
    {
        QReadLocker locker(&m_lock);

        Q_ASSERT(idx >= 0 && idx < m_keys.size());

        if(idx < 0 || idx >= m_keys.size())
            return Y{};

        return m_data.value(m_keys.at(idx));
    }

    Y operator[](const T& key) const { return value(key); }

    Y value(const T& key) const
    {
        QReadLocker locker(&m_lock);
        return m_data.value(key);
    }

    T key(qsizetype idx) const
    {
        QReadLocker locker(&m_lock);

        Q_ASSERT(idx >= 0 && idx < m_keys.size());

        if(idx < 0 || idx >= m_keys.size())
            return T{};

        return m_keys.at(idx);
    }

    qsizetype index(const T& key) const
    {
        QReadLocker locker(&m_lock);
        return m_keys.indexOf(key);
    }

    qsizetype index(const T& key, const Y& expected) const
    {
        QReadLocker locker(&m_lock);

        const qsizetype i= m_keys.indexOf(key);

        if(i < 0)
            return -1;

        return m_data.value(key) == expected ? i : -1;
    }

    bool append(const T& key, const Y& value)
    {
        QWriteLocker locker(&m_lock);

        if(m_data.contains(key))
            return false;

        m_data.insert(key, value);
        m_keys.append(key);

        return true;
    };

    bool changeKey(const T& oldKey, const T& newKey, const Y& child)
    {
        QWriteLocker locker(&m_lock);

        const qsizetype index= m_keys.indexOf(oldKey);

        if(index < 0)
            return false;

        // Nothing to change.
        if(oldKey == newKey)
        {
            m_data.insert(oldKey, child);
            return true;
        }

        // A key must be unique because m_data is a QHash.
        if(m_data.contains(newKey))
            return false;

        m_data.remove(oldKey);
        m_data.insert(newKey, child);
        m_keys[index]= newKey;

        return true;
    }

    bool insert(int i, const T& key, const Y& value)
    {
        QWriteLocker locker(&m_lock);

        if(i < 0 || i > m_keys.size())
            return false;

        if(m_data.contains(key))
            return false;

        m_data.insert(key, value);
        m_keys.insert(i, key);

        return true;
    };

    bool swapItemsAt(qsizetype i, qsizetype j)
    {
        QWriteLocker locker(&m_lock);

        if(i < 0 || i >= m_keys.size() || j < 0 || j >= m_keys.size())
        {
            return false;
        }

        m_keys.swapItemsAt(i, j);
        return true;
    }

    bool remove(const T& key)
    {
        QWriteLocker locker(&m_lock);

        if(!m_data.contains(key))
            return false;

        m_data.remove(key);
        m_keys.removeAll(key);

        return true;
    }

    template <typename Container, std::enable_if_t<std::is_same_v<QList<T>, Container>, bool> = true>
    Container keys() const
    {
        QReadLocker locker(&m_lock);
        return m_keys;
    }

    template <typename Container, std::enable_if_t<std::is_same_v<QList<Y>, Container>, bool> = true>
    Container values() const
    {
        QReadLocker locker(&m_lock);
        return m_data.values();
    }

    template <typename Container, std::enable_if_t<!std::is_same_v<QList<T>, Container>, bool> = true>
    Container keys() const
    {
        QReadLocker locker(&m_lock);
        return {m_keys.cbegin(), m_keys.cend()};
    }

    void clear()
    {
        QWriteLocker locker(&m_lock);
        m_data.clear();
        m_keys.clear();
    };

    template <typename Functor>
    void sortKeys(Functor functor)
    {
        QWriteLocker locker(&m_lock);
        std::sort(std::begin(m_keys), std::end(m_keys), functor);
    }

    template <typename Functor>
    void forEachOrdered(Functor&& functor) const
    {
        QReadLocker locker(&m_lock);

        for(const T& key : m_keys)
        {
            auto it= m_data.constFind(key);

            if(it != m_data.cend())
                std::invoke(std::forward<Functor>(functor), key, it.value());
        }
    }

    template <typename Functor>
    void forEach(Functor&& functor) const
    {
        QReadLocker locker(&m_lock);

        for(auto it= m_data.cbegin(); it != m_data.cend(); ++it)
            std::invoke(std::forward<Functor>(functor), it.key(), it.value());
    }

    QHash<T, Y> data() const
    {
        QReadLocker locker(&m_lock);
        return m_data;
    }

    bool isValid() const
    {
        QReadLocker locker(&m_lock);

        if(m_keys.size() != m_data.size())
            return false;

        QHash<T, bool> seen;
        seen.reserve(m_keys.size());

        for(const T& key : m_keys)
        {
            if(seen.contains(key))
                return false;

            if(!m_data.contains(key))
                return false;

            seen.insert(key, true);
        }

        return true;
    }

private:
    QList<T> m_keys;
    QHash<T, Y> m_data;

    mutable QReadWriteLock m_lock;
};

#endif // ORDEREDKEYVALUE_H

#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariantList>
#include <QDebug>

class Database : public QObject
{
    Q_OBJECT

public:
    explicit Database(QObject *parent = nullptr);
    ~Database();

    Q_INVOKABLE bool saveCalculation(const QString &expression, const QString &result);
    Q_INVOKABLE QVariantList getHistory();
    Q_INVOKABLE bool clearHistory();

private:
    QSqlDatabase db;
    bool initDatabase();
};

#endif // DATABASE_H

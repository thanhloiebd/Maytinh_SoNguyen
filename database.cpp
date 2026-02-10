#include "database.h"
#include <QStandardPaths>
#include <QDir>

Database::Database(QObject *parent)
    : QObject(parent)
{
    initDatabase();
}

Database::~Database()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool Database::initDatabase()
{
    // Tạo thư mục để lưu database
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    // Khởi tạo SQLite database
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dataPath + "/calculator.db");

    if (!db.open()) {
        qDebug() << "Error: Không thể mở database" << db.lastError();
        return false;
    }

    // Tạo bảng lưu lịch sử tính toán
    QSqlQuery query;
    QString createTable = R"(
        CREATE TABLE IF NOT EXISTS history (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            expression TEXT NOT NULL,
            result TEXT NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";

    if (!query.exec(createTable)) {
        qDebug() << "Error: Không thể tạo bảng" << query.lastError();
        return false;
    }

    return true;
}

bool Database::saveCalculation(const QString &expression, const QString &result)
{
    QSqlQuery query;
    query.prepare("INSERT INTO history (expression, result) VALUES (:expression, :result)");
    query.bindValue(":expression", expression);
    query.bindValue(":result", result);

    if (!query.exec()) {
        qDebug() << "Error: Không thể lưu tính toán" << query.lastError();
        return false;
    }

    return true;
}

QVariantList Database::getHistory()
{
    QVariantList historyList;
    QSqlQuery query("SELECT expression, result, timestamp FROM history ORDER BY id DESC LIMIT 50");

    while (query.next()) {
        QVariantMap item;
        item["expression"] = query.value(0).toString();
        item["result"] = query.value(1).toString();
        item["timestamp"] = query.value(2).toString();
        historyList.append(item);
    }

    return historyList;
}

bool Database::clearHistory()
{
    QSqlQuery query;
    if (!query.exec("DELETE FROM history")) {
        qDebug() << "Error: Không thể xóa lịch sử" << query.lastError();
        return false;
    }

    return true;
}

#pragma once
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

class JsonFileStore {
public:
    explicit JsonFileStore(QString path) : m_path(std::move(path)) {}

    QJsonObject read() const {
        QFile f(m_path);
        if (!f.open(QIODevice::ReadOnly)) return {};
        QJsonParseError err;
        const auto doc = QJsonDocument::fromJson(f.readAll(), &err);
        return (err.error == QJsonParseError::NoError && doc.isObject()) ? doc.object(): QJsonObject{};
    }

    bool write(const QJsonObject& root) const {
        QDir().mkpath(QFileInfo(m_path).absolutePath());
        QSaveFile f(m_path);                      
        if (!f.open(QIODevice::WriteOnly)) return false;
        f.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
        return f.commit();
    }

private:
    QString m_path;
};

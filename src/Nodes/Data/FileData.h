//
// Created by pablo on 3/1/24.
//

#ifndef FILEDATA_H
#define FILEDATA_H

#include <QtNodes/internal/NodeData.hpp>

#include <QFile>
#include <QTemporaryFile>

class FileData final : public QtNodes::NodeData {
public:
    FileData() {
        m_file.setAutoRemove(true);
    }

    explicit FileData(const QString &filename) {
        m_file.setAutoRemove(true);
        // if the file exists, load the content into the temp file
        if (QFile::exists(filename)) {
            QFile file(filename);
            if (file.open(QIODevice::ReadOnly)) {
                writeData(file.readAll());
            }
        }
    }

    void setData(const QString &data) {
        writeData(data.toUtf8());
    }

    void setData(const QByteArray &data) {
        writeData(data);
    }

    QtNodes::NodeDataType type() const override {
        return QtNodes::NodeDataType{"file", "File"};
    }

    bool exists() const {
        return m_file.exists();
    }

    QString fileName() const {
        return m_file.fileName();
    }

private:
    bool writeData(const QByteArray& data) {
        m_file.setAutoRemove(true);
        if (!m_file.open()) {
            return false;
        }

        m_file.resize(0);
        const qint64 written = m_file.write(data);
        m_file.close();
        return written == data.size();
    }

    QTemporaryFile m_file;
};

#endif //FILEDATA_H

#ifndef NOTESMODEL_H
#define NOTESMODEL_H

#include <QAbstractListModel>
#include <QByteArray>
#include <QDateTime>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QUrl>
#include <QVariant>
#include <qqmlregistration.h>
#include <vector>

class NotesModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString activeFileName READ activeFileName NOTIFY activeFileChanged)

public:
    explicit NotesModel(QObject* parent = nullptr);

    enum Roles { TitleRole = Qt::UserRole + 1, ContentRole, TimestampRole };

    struct Note {
        QString title {};
        QString content {};
        QDateTime timestamp {};

        QJsonObject toJson() const;
        static Note fromJson(const QJsonObject& json);
    };

    virtual int rowCount(const QModelIndex& parent = QModelIndex {}) const override;
    virtual QVariant data(const QModelIndex& index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;
    virtual bool setData(const QModelIndex& index, const QVariant& value, int role) override;

    // CRUD:
    Q_INVOKABLE void addNote(const QString& title);
    Q_INVOKABLE void removeNote(int index);
    Q_INVOKABLE void updateNote(int index, const QString& newContent);
    Q_INVOKABLE void updateTitle(int index, const QString& newTitle);

    // getters:
    int count() const;
    QUrl activeFile() const;
    QString activeFileName() const;

    // persistence:
    Q_INVOKABLE bool load(const QUrl& loadUrl);
    Q_INVOKABLE bool saveAs(const QUrl& saveUrl);

signals:
    void countChanged();
    void activeFileChanged();

private:
    std::vector<Note> m_notes {};
    QUrl m_activeFileUrl {};
    bool save(const QUrl& saveUrl);

    QJsonArray toJson() const;
    void fromJson(const QJsonArray& notesJsonArr);

    bool isValidRow(int row) const;
    void updateTimestamp(Note& note);
};

#endif // NOTESMODEL_H

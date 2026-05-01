#ifndef NOTESMODEL_H
#define NOTESMODEL_H

#include <QAbstractListModel>
#include <QByteArray>
#include <QDateTime>
#include <QHash>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>
#include <qqmlregistration.h>
#include <vector>

class NotesModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    explicit NotesModel(QObject* parent = nullptr);

    enum Roles { TitleRole = Qt::UserRole + 1, ContentRole, TimestampRole };

    struct Note {
        QString title {};
        QString content {};
        QDateTime timestamp {};
    };

    virtual int rowCount(const QModelIndex& parent = QModelIndex {}) const override;
    virtual QVariant data(const QModelIndex& index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;
    virtual bool setData(const QModelIndex& index, const QVariant& value, int role) override;

    Q_INVOKABLE void addNote(const QString& title);
    Q_INVOKABLE void removeNote(int index);
    Q_INVOKABLE void updateNote(int index, const QString& newContent);
    Q_INVOKABLE void updateTitle(int index, const QString& newTitle);

    int count() const;

signals:
    void countChanged();

private:
    std::vector<Note> m_notes {};

    bool isValidRow(int row) const;
    void updateTimestamp(Note& note);
};

#endif // NOTESMODEL_H

#include <QAbstractListModel>
#include <QByteArray>
#include <QDateTime>
#include <QHash>
#include <QList>
#include <QModelIndex>
#include <QObject>
#include <QString>
#include <QVariant>
#include <NotesModel.h>

NotesModel::NotesModel(QObject* parent)
    : QAbstractListModel {parent} {
}

int NotesModel::rowCount(const QModelIndex& parent) const {
    return m_notes.size();
}

QVariant NotesModel::data(const QModelIndex& index, int role) const {
    const int row {index.row()};
    if (!index.isValid() || !isValidRow(row)) {
        return QVariant {false};
    }

    const Note& note {m_notes[row]};
    switch (role) {
    case TitleRole:
        return note.title;
    case ContentRole:
        return note.content;
    case TimestampRole:
        return note.timestamp.toString("dd.MM.yyyy HH:mm");
    default:
        return QVariant {false};
    }
}

QHash<int, QByteArray> NotesModel::roleNames() const {
    QHash<int, QByteArray> propNames {};
    propNames[TitleRole] = "title";
    propNames[ContentRole] = "content";
    propNames[TimestampRole] = "timestamp";
    return propNames;
}

bool NotesModel::setData(const QModelIndex& index, const QVariant& value, int role) {
    const int row {index.row()};
    if (!index.isValid() || !isValidRow(row)) {
        return false;
    }

    Note& note {m_notes[row]};
    QList<int> changedRoles {};
    switch (role) {
    case TitleRole: {
        const QString newTitle {value.toString()};
        if (note.title == newTitle) {
            return false;
        }
        note.title = newTitle;
        updateTimestamp(note);
        changedRoles = {TitleRole, TimestampRole};
        break;
    }
    case ContentRole: {
        const QString newContent {value.toString()};
        if (note.content == newContent) {
            return false;
        }
        note.content = newContent;
        updateTimestamp(note);
        changedRoles = {ContentRole, TimestampRole};
        break;
    }
    default:
        return false;
    }

    emit dataChanged(index, index, changedRoles);
    return true;
}

int NotesModel::count() const {
    return rowCount();
}

void NotesModel::addNote(const QString& title) {
    const int row {rowCount()};
    beginInsertRows(QModelIndex {}, row, row);
    QString titleTrimmed = title.trimmed();
    if (titleTrimmed.isEmpty())
        titleTrimmed = tr("New Note");
    m_notes.push_back({titleTrimmed, QString {}, QDateTime::currentDateTime()});
    endInsertRows();

    emit countChanged();
}

void NotesModel::removeNote(int index) {
    if (!isValidRow(index)) {
        return;
    }

    beginRemoveRows(QModelIndex {}, index, index);
    m_notes.erase(m_notes.begin() + index, m_notes.begin() + index + 1);
    endRemoveRows();

    emit countChanged();
}

void NotesModel::updateNote(int index, const QString& newContent) {
    setData(this->index(index, 0), newContent, ContentRole);
}

void NotesModel::updateTitle(int index, const QString& newTitle) {
    setData(this->index(index, 0), newTitle, TitleRole);
}

bool NotesModel::isValidRow(int row) const {
    return row >= 0 && row < m_notes.size();
}

void NotesModel::updateTimestamp(Note& note) {
    note.timestamp = QDateTime::currentDateTime();
}

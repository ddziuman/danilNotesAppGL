#include <QAbstractListModel>
#include <QByteArray>
#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QIODevice>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <QList>
#include <QModelIndex>
#include <QObject>
#include <QStandardPaths>
#include <QString>
#include <QUrl>
#include <QVariant>
#include <NotesModel.h>

NotesModel::NotesModel(QObject* parent)
    : QAbstractListModel {parent} {}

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

QUrl NotesModel::activeFile() const {
    return m_activeFileUrl;
}

QString NotesModel::activeFileName() const {
    if (m_activeFileUrl.isEmpty())
        return QString("(Untitled)");
    return QFileInfo(m_activeFileUrl.toLocalFile()).fileName();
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

QJsonObject NotesModel::Note::toJson() const {
    QJsonObject json {};
    json["title"] = title;
    json["content"] = content;
    json["timestamp"] = timestamp.toString("dd.MM.yyyy HH:mm");
    return json;
}

NotesModel::Note NotesModel::Note::fromJson(const QJsonObject& json) {
    NotesModel::Note result {};
    if (const QJsonValue v {json["title"]}; v.isString()) {
        qDebug() << "parsed title: " << v.toString();
        result.title = v.toString();
    }
    if (const QJsonValue v {json["content"]}; v.isString())
        result.content = v.toString();
    if (const QJsonValue v {json["timestamp"]}; v.isString()) {
        QDateTime timestamp {QDateTime::fromString(v.toString(), "dd.MM.yyyy HH:mm")};
        if (timestamp.isValid())
            result.timestamp = timestamp;
        else
            result.timestamp = QDateTime::currentDateTime();
    }
    return result;
}

QJsonArray NotesModel::toJson() const {
    QJsonArray json {};
    for (const Note& note : m_notes) {
        json.append(note.toJson());
    }
    return json;
}

void NotesModel::fromJson(const QJsonArray& notesJsonArr) {
    m_notes.clear();
    m_notes.reserve(notesJsonArr.size());
    for (const QJsonValue& noteJson : notesJsonArr) {
        m_notes.push_back(NotesModel::Note::fromJson(noteJson.toObject()));
    }
}

bool NotesModel::save(const QUrl& saveUrl) {
    QFile saveFile {saveUrl.toLocalFile()};
    if (!saveFile.open(QIODevice::WriteOnly)) {
        qWarning() << "Couldn't open save file: " << saveFile.fileName() << saveFile.errorString();
        return false;
    }
    QJsonArray notesJsonArr(toJson());
    if (saveFile.write(QJsonDocument(notesJsonArr).toJson()) == -1) {
        qWarning() << "Couldn't write JSON to the opened file: " << saveFile.fileName()
                   << saveFile.errorString();
        return false;
    }
    return true;
}

bool NotesModel::load(const QUrl& loadUrl) {
    if (!m_activeFileUrl.isEmpty() && m_activeFileUrl != loadUrl)
        save(m_activeFileUrl);

    QFile loadFile {loadUrl.toLocalFile()};
    if (!loadFile.open(QIODevice::ReadOnly)) {
        qWarning() << "Couldn't open load file: " << loadFile.fileName() << loadFile.errorString();
        return false;
    }
    QJsonParseError parseError {};
    QJsonDocument notesJsonDoc(QJsonDocument::fromJson(loadFile.readAll(), &parseError));
    if (notesJsonDoc.isNull()) {
        qWarning() << "Couldn't parse load file: " << loadFile.fileName()
                   << parseError.errorString();
        return false;
    }
    if (!notesJsonDoc.isArray()) {
        qWarning() << "Couldn't load file: wrong format (not JSON array)" << loadFile.fileName();
        return false;
    }

    beginResetModel();
    fromJson(notesJsonDoc.array());
    qDebug() << "parsed title after 'fromJson' on model: " << m_notes[0].title;
    endResetModel();
    m_activeFileUrl = loadUrl;
    emit countChanged();
    emit activeFileChanged();
    return true;
}

bool NotesModel::saveAs(const QUrl& saveUrl) {
    if (!save(saveUrl)) {
        qWarning() << "Couldn't save file: " << saveUrl.toLocalFile();
        return false;
    }

    m_activeFileUrl = saveUrl;
    emit activeFileChanged();
    return true;
}
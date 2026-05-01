import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import DanilNotesApp 1.0

Window {
    id: window
    width: 1100
    height: 720
    visible: true
    title: qsTr("Danil's Notion")

    NotesModel {
        id: notesModel
    }

    SplitView {
        anchors.fill: parent

        Pane {
            SplitView.preferredWidth: 340
            SplitView.minimumWidth: 260
            palette.window: "#758abd"

            ColumnLayout {
                anchors.fill: parent
                spacing: 12

                Label {
                    text: qsTr("Notes List (Count: %L1)").arg(notesModel.count)
                    font.pixelSize: 18
                    font.bold: true
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                }

                NotesView {
                    id: notesList
                    model: notesModel
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                }

                RowLayout {
                    Layout.fillWidth: true

                    Button {
                        text: qsTr("Add Note")
                        Layout.fillWidth: true
                        onClicked: {
                            notesModel.addNote(qsTr("New Note"))
                            notesList.currentIndex = notesModel.count - 1
                            titleField.forceActiveFocus()
                            titleField.selectAll()
                        }
                    }

                    Button {
                        text: qsTr("Delete")
                        enabled: notesList.currentIndex >= 0
                        onClicked: {
                            const removedRow = notesList.currentIndex
                            notesModel.removeNote(removedRow)
                            if (notesModel.count === 0) {
                                notesList.currentIndex = -1
                            } else {
                                notesList.currentIndex = Math.min(removedRow, notesModel.count - 1)
                            }
                        }
                    }
                }
            }
        }

        Pane {
            SplitView.fillWidth: true
            palette.window: "#dce5f7"

            ColumnLayout {
                anchors.fill: parent
                spacing: 12

                Label {
                    text: notesList.currentIndex >= 0 ? qsTr("Note Editor") : qsTr("<Choose the Note>")
                    font.pixelSize: 18
                    font.bold: true
                }

                TextField {
                    id: titleField
                    Layout.fillWidth: true
                    text: notesList.currentItem ? notesList.currentItem.title : ""
                    enabled: notesList.currentIndex >= 0
                    placeholderText: qsTr("Title")
                    leftPadding: 12
                    rightPadding: 12
                    topPadding: 8
                    bottomPadding: 8
                    font.bold: true
                    onTextChanged: {
                        if (notesList.currentIndex >= 0) {
                            notesModel.updateTitle(notesList.currentIndex, text)
                        }
                    }
                }

                TextArea {
                    id: contentArea
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    text: notesList.currentItem ? notesList.currentItem.content : ""
                    enabled: notesList.currentIndex >= 0
                    placeholderText: qsTr("Note content...")
                    wrapMode: TextEdit.Wrap
                    selectByMouse: true
                    onTextChanged: {
                        if (notesList.currentIndex >= 0) {
                            notesModel.updateNote(notesList.currentIndex, text)
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        if (notesModel.count === 0)
            notesModel.addNote(qsTr("New Note"))
        notesList.currentIndex = notesModel.count > 0 ? 0 : -1
    }
}
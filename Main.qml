import QtCore
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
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

                Label {
                    text: notesModel.activeFileName
                    wrapMode: Text.Wrap
                    font.pixelSize: 16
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

                    Button {
                        id: saveAsButton
                        text: qsTr("Save as...")
                        onClicked: {
                            saveAsDialog.open();
                        }
                    }

                    Button {
                        id: openFileButton
                        text: qsTr("Open file...")
                        onClicked: {
                            loadDialog.open();
                        }
                    }

                    FileDialog {
                        id: saveAsDialog
                        currentFolder: StandardPaths.writableLocation(StandardPaths.AppDataLocation)
                        fileMode: FileDialog.SaveFile
                        nameFilters: ["JSON files (*.json)"]
                        defaultSuffix: "json"
                        onAccepted: {
                            notesModel.saveAs(currentFile);
                        }
                    }

                    FileDialog {
                        id: loadDialog
                        currentFolder: StandardPaths.writableLocation(StandardPaths.AppDataLocation)
                        fileMode: FileDialog.ReadOnly
                        nameFilters: ["JSON files (*.json)"]
                        defaultSuffix: "json"
                        onAccepted: {
                            notesModel.load(currentFile);
                            notesList.currentIndex = notesModel.count > 0 ? 0 : -1;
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
                    enabled: notesList.currentIndex >= 0
                    placeholderText: qsTr("Title")
                    leftPadding: 12
                    rightPadding: 12
                    topPadding: 8
                    bottomPadding: 8
                    font.bold: true
                    onTextEdited: {
                        if (notesList.currentIndex >= 0) {
                            notesModel.updateTitle(notesList.currentIndex, text)
                        }
                    }

                    Binding {
                        target: titleField
                        property: "text"
                        value: notesList.currentItem ? notesList.currentItem.title : ""
                    }
                }

                TextArea {
                    id: contentArea
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    enabled: notesList.currentIndex >= 0
                    placeholderText: qsTr("Note content...")
                    wrapMode: TextEdit.Wrap
                    selectByMouse: true
                    onTextEdited: {
                        if (notesList.currentIndex >= 0) {
                            notesModel.updateNote(notesList.currentIndex, text)
                        }
                    }

                    Binding {
                        target: contentArea
                        property: "text"
                        value: notesList.currentItem ? notesList.currentItem.content : ""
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
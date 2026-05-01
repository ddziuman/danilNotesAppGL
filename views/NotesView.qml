import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import DanilNotesApp 1.0

ListView {
    id: notesList
    clip: true
    spacing: 8

    delegate: Rectangle {
        required property int index
        required property string title
        required property string content
        required property string timestamp

        width: ListView.view.width
        height: 86
        radius: 14
        border.width: 3
        border.color: ListView.isCurrentItem ? "#3b82f6" : "#d1d5db"
        color: ListView.isCurrentItem ? "#eff6ff" : "#ffffff"

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 4

            Label {
                text: title.length > 0 ? title : qsTr("<Untitled>")
                font.bold: true
                elide: Text.ElideRight
                Layout.fillWidth: true
            }

            Label {
                text: content.length > 0 ? content : qsTr("<Empty>")
                color: "#6b7280"
                elide: Text.ElideRight
                Layout.fillWidth: true
                maximumLineCount: 1
            }

            Label {
                text: timestamp
                color: "#9ca3af"
                font.pixelSize: 12
            }
        }

        MouseArea {
            anchors.fill: parent
            onClicked: currentIndex = index
        }
    }
}

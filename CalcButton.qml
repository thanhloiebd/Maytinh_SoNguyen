import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Button {
    id: control

    property bool isOperator: false
    property bool isEquals: false

    Layout.fillWidth: true
    Layout.fillHeight: true
    Layout.minimumHeight: 60

    font.pixelSize: 18
    font.bold: isEquals

    background: Rectangle {
        color: {
            if (isEquals) {
                return control.pressed ? "#0066cc" : "#0078d4"
            } else if (isOperator) {
                return control.pressed ? "#e0e0e0" : "#f0f0f0"
            } else {
                return control.pressed ? "#e0e0e0" : "#fafafa"
            }
        }
        border.color: "#d0d0d0"
        border.width: 1
        radius: 2

        // Hover effect
        Rectangle {
            anchors.fill: parent
            color: "black"
            opacity: control.hovered ? 0.05 : 0
            radius: 2
        }
    }

    contentItem: Text {
        text: control.text
        font: control.font
        color: {
            if (isEquals) {
                return "#ffffff"
            } else if (control.enabled) {
                return "#000000"
            } else {
                return "#999999"
            }
        }
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}
